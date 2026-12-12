"""Compare uninterrupted gameplay with the same scenario after Oddysee F5/F6."""

import argparse
from collections import Counter
import hashlib
import json
import math
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile
from types import SimpleNamespace
import uuid

import replay
import run
from coverage_inventory import AO_LEVEL_NAMES, inventory
from quikload_trace import read_trace


class ScenarioError(Exception):
    """A capture could not establish the requested comparison."""


def write_json(path, data):
    path.write_text(json.dumps(data, indent=2) + '\n', encoding='utf-8')


def integer(value, low, high):
    return type(value) is int and low <= value <= high


def location(value):
    if not isinstance(value, list) or len(value) != 3 or not all(integer(i, 1, 32767) for i in value):
        raise ValueError('location must be [engine level ID, path, camera]')
    return tuple(value)


def validate_keys(keys, first, last):
    previous = first
    held = set()
    for step, scan, down, modifiers in keys:
        if (not integer(step, previous, last) or not integer(scan, 1, 511)
                or scan in {62, 63, 66, 67, 68, 69} or type(down) is not bool
                or not integer(modifiers, 0, 65535) or down == (scan in held)):
            raise ValueError('invalid or unbalanced scripted key event')
        held.symmetric_difference_update({scan})
        previous = step
    if held:
        raise ValueError('each key phase must release all its keys')


def validate(case):
    start, target = location(case['start']), location(case['target'])
    save, load, frames = (case[key] for key in ('save_step', 'load_step', 'observe_steps'))
    if not (integer(save, 3, 5000) and integer(load, save + 6, 6000) and integer(frames, 5, 3000)):
        raise ValueError('expected a bounded F5/F6 interval and observation window')
    validate_keys(case.get('setup_keys', []), 1, save - 1)
    validate_keys(case.get('between_keys', []), save + 2, load - 1)
    validate_keys(case.get('probe_keys', []), 0, frames - 1)
    captures = case.get('captures', [])
    if (len(captures) > 32 or any(not integer(i, 0, frames - 1) for i in captures)
            or sorted(set(captures)) != captures):
        raise ValueError('captures must be unique, sorted observation offsets')
    for check in case.get('expect', []):
        if (not integer(check['offset'], 0, frames - 1) or not isinstance(check['label'], str)
                or not check['fields'] or any(not isinstance(key, str) for key in check['fields'])):
            raise ValueError('invalid outcome assertion')
    return start, target


def key_tap(step, scancode):
    return [[step, scancode, True, 0], [step + 1, scancode, False, 0]]


def observed_fields(state):
    if state is None:
        return {'pump_state': False}
    fields = {'pump_state': True, 'world_frame': state['frame'], 'location': list(state['location']),
              'abe.x_fp': state['abe'][0], 'abe.y_fp': state['abe'][1], 'abe.health_fp': state['abe'][2],
              'modal': state['modal'], 'object_sample': 'objects' in state}
    for type_id, count in state.get('objects', {}).items():
        fields[f'count.{type_id}'] = count
    for type_id, objects in state.get('alive', {}).items():
        fields[f'alive.{type_id}'] = [list(obj) for obj in objects]
    return fields


def field_value(fields, key):
    return fields.get(key, 0 if key.startswith('count.') and fields.get('object_sample') else None)


def bitmap(stage, step):
    path = stage / f'ao-capture-{step}.bmp'
    if not path.is_file():
        return None
    data = path.read_bytes()
    if len(data) < 54 or data[:2] != b'BM':
        raise ScenarioError(f'unreadable bitmap {path}')
    pixels, = struct.unpack_from('<I', data, 10)
    if not 54 <= pixels < len(data):
        raise ScenarioError(f'invalid bitmap pixel offset in {path}')
    return hashlib.sha256(data[18:30] + data[pixels:]).hexdigest()


def compare(samples):
    groups = {}
    for index, fields in enumerate(zip(*samples, strict=True)):
        for key in sorted(set().union(*fields)):
            a, b, c, d = (field_value(sample, key) for sample in fields)
            if a == b == c == d:
                continue
            category = 'repeatable_difference' if a == b and c == d else 'variable'
            if key == 'pixels' and None in (a, b, c, d):
                category = 'missing_capture'
            group = groups.setdefault((category, key), {
                'kind': category, 'field': key, 'first_offset': index, 'last_offset': index,
                'samples': 0, 'first_values': {'fresh': [a, b], 'reloaded': [c, d]},
            })
            group['last_offset'] = index
            group['samples'] += 1
    return sorted(groups.values(), key=lambda item: (item['first_offset'], item['field'], item['kind']))


def type_names():
    header = (run.REPO / 'Source/relive_lib/ObjectTypes.hpp').read_text(encoding='utf-8')
    ao_enum = header.split('enum class AOTypes', 1)[1].split('};', 1)[0]
    return {int(value): name for name, value in re.findall(r'^\s*(\w+)\s*=\s*(-?\d+)\s*,', ao_enum, re.M)}


def scope_coverage(plan, conversion, results):
    if 'scope' not in plan:
        return None
    scope = plan['scope']
    if (not isinstance(scope, list) or not 1 <= len(scope) <= 3
            or not all(integer(item, 1, 32767) for item in scope) or scope[0] not in AO_LEVEL_NAMES):
        raise ValueError('scope must contain engine level ID and optional path and camera IDs')
    level_name = AO_LEVEL_NAMES[scope[0]]
    camera_rows = []
    for entry in inventory(conversion, [], [])['cameras']:
        coordinates = [scope[0], entry['path'], entry['camera']]
        if entry['level'] != level_name or entry['camera'] is None or coordinates[:len(scope)] != scope:
            continue
        checks = [{'case': item['case'], 'status': item['status']} for item in results
                  if list(item.get('target', ())) == coordinates]
        camera_rows.append({'location': coordinates, 'authored_objects': entry['objects'], 'cases': checks})
    if not camera_rows:
        raise ValueError(f'no numbered cameras in scope {scope}')
    return {'scope': scope, 'cameras': camera_rows, 'without_cases': sum(not c['cases'] for c in camera_rows)}


def anchor(trace, frame, target, epoch, after):
    for step, state in trace.items():
        if (step >= after and state['frame'] == frame and state['epoch'] == epoch
                and state['location'] == target and state['modal'] == 0 and 'objects' in state):
            return step
    raise ScenarioError(f'missing gameplay anchor at world frame {frame}, epoch {epoch}, camera {target}')


def trial(args, directory, fixture, name, keys, end, captures, start):
    keys_path = directory / f'{name}-keys.json'
    write_json(keys_path, {'end_step': end, 'keys': keys, 'captures': captures})
    evidence = {'runs': [], 'overlap_observed': False, 'exit_code': 3}
    trial_args = SimpleNamespace(**dict(vars(args), fixture=fixture, keys=keys_path, recording=None,
                                        profile='all-mods', record_only=True, expectations=None,
                                        probe_keyboard=False, probe_divergence=False))
    retained = directory / name
    with tempfile.TemporaryDirectory(prefix='trial-', dir=args.stage_root) as scratch:
        trial_args.stage_root = Path(scratch).resolve()
        try:
            replay.run_replays(trial_args, evidence)
            events = run.verify_event_profiles(evidence['runs'][0]['profile_events'], 'all-mods')
            named = events['named_restore']
            if tuple(named[key] for key in ('level', 'path', 'camera')) != start:
                raise ScenarioError(f'{name} did not load the declared start camera')
            trace = read_trace(Path(evidence['recording']).read_bytes(), end)
            evidence['exit_code'] = 0
            return trace, retained
        finally:
            # Each game has private writable data. Retain the small artifacts
            # so a level run needs only one active copy of the stock assets.
            for result in evidence['runs']:
                stage = Path(result['stage'])
                retained.mkdir()
                for path in stage.iterdir():
                    if path.is_file() and path.suffix.lower() in {'.ao', '.bmp', '.ini', '.json', '.jsonl', '.log', '.sav'}:
                        shutil.copy2(path, retained / path.name)
                result['stage'] = str(retained)
            if 'recording' in evidence:
                evidence['recording'] = str(retained / Path(evidence['recording']).name)
            write_json(directory / f'{name}-evidence.json', evidence)


def run_case(args, directory, fixture, case):
    start, target = validate(case)
    save, load, window = (case[key] for key in ('save_step', 'load_step', 'observe_steps'))
    fresh_keys = case.get('setup_keys', []) + key_tap(save, 62)
    loaded_keys = fresh_keys + case.get('between_keys', []) + key_tap(load, 63)
    try:
        calibration, _ = trial(args, directory, fixture, 'calibration', loaded_keys, load + 24, [], start)
    except run.CheckFailed as error:
        failures = [str(error)]
        try:
            trial(args, directory, fixture, 'calibration-repeat', loaded_keys, load + 24, [], start)
        except run.CheckFailed as repeat_error:
            failures.append(str(repeat_error))
        if len(failures) == 2:
            # A short control follows the entire route to F6 including any
            # camera changes, but continues straight through the F6 step.
            trial(args, directory, fixture, 'no-f6-control', loaded_keys[:-2], load + 24, [], start)
            for name in ('calibration', 'calibration-repeat'):
                evidence = json.loads((directory / f'{name}-evidence.json').read_bytes())
                if not evidence['runs'] or not evidence['runs'][0]['exit_code'] or evidence['runs'][0]['timed_out']:
                    break
                log = Path(evidence['runs'][0]['stage']) / 'game.log'
                if 'Load next frame for 117' not in log.read_text(encoding='utf-8', errors='replace'):
                    break
            else:
                return {'status': 'reproduced_reload_failure', 'detail': 'Two processes exited after F6; '
                        'the same route completed without F6', 'failures': failures}
        raise ScenarioError(f'calibration could not finish: {failures}') from error
    saved = calibration.get(save)
    if saved is None or saved['location'] != target or saved['modal'] or saved['epoch'] != 0:
        raise ScenarioError(f'F5 at pump {save} did not start in live gameplay at {target}')
    rewind = next(((step, state) for step, state in calibration.items() if state['epoch'] > 0), None)
    if rewind is None:
        raise ScenarioError(f'no F6 rewind observed after pump {load}')
    rewind_step, restored = rewind
    if rewind_step < load or not 0 <= restored['frame'] - saved['frame'] <= 3:
        raise ScenarioError(f'unexpected rewind at pump {rewind_step} to frame {restored["frame"]}; '
                            f'F5 was at pump {save}, frame {saved["frame"]}')
    # Let the camera finish the restore transition, then use the same actual
    # world frame in both arms. An input offset is relative to this anchor.
    frame = restored['frame'] + 3
    fresh = anchor(calibration, frame, target, 0, save + 2)
    loaded = anchor(calibration, frame, target, 1, rewind_step)
    samples, errors = [], []
    for name, keys, step, epoch in [('fresh-a', fresh_keys, fresh, 0), ('fresh-b', fresh_keys, fresh, 0),
                                     ('reload-a', loaded_keys, loaded, 1), ('reload-b', loaded_keys, loaded, 1)]:
        scripted = [[step + offset, *event] for offset, *event in case.get('probe_keys', [])]
        screenshots = [step + offset for offset in case.get('captures', [])]
        try:
            trace, stage = trial(args, directory, fixture, name, keys + scripted, step + window, screenshots, start)
            if anchor(trace, frame, target, epoch, step) != step:
                raise ScenarioError(f'{name} did not reach the calibrated anchor at pump {step}')
            series = [observed_fields(trace.get(i)) for i in range(step, step + window)]
            for offset in case.get('captures', []):
                series[offset]['pixels'] = bitmap(stage, step + offset)
            samples.append(series)
        except (run.CheckFailed, ScenarioError) as error:
            errors.append({'trial': name, 'detail': str(error)})
    result = {'fixture': str(fixture), 'target': target, 'anchor': {'world_frame': frame, 'fresh_pump': fresh,
              'reload_pump': loaded, 'rewind_pump': rewind_step}, 'trial_errors': errors,
              'exercises': case.get('exercises', []), 'observe_steps': window}
    if errors:
        result['status'] = ('reproduced_reload_failure' if [item['trial'] for item in errors] ==
                            ['reload-a', 'reload-b'] else 'incomplete')
        return result
    comparable = ('executable_sha256', 'sdl3_sha256', 'fixture_sha256', 'converted_manifest_sha256',
                  'stock_game_data', 'source_revision', 'tracked_diff_sha256', 'video_driver', 'audio_driver')
    evidence = [json.loads((directory / f'{name}-evidence.json').read_bytes())
                for name in ('calibration', 'fresh-a', 'fresh-b', 'reload-a', 'reload-b')]
    if any(record[key] != evidence[0][key] for record in evidence[1:] for key in comparable):
        raise ScenarioError('fixture, assets, build, or runtime environment changed between captures')
    findings = compare(samples)
    names = type_names()
    for finding in findings:
        field, _, suffix = finding['field'].partition('.')
        if field in {'count', 'alive'} and int(suffix) in names:
            finding['ao_type'] = names[int(suffix)]
    missing = [{'offset': i, 'trials': [name for name, series in zip(
        ('fresh-a', 'fresh-b', 'reload-a', 'reload-b'), samples) if series[i]['pixels'] is None]}
        for i in case.get('captures', []) if any(series[i]['pixels'] is None for series in samples)]
    assertions = []
    for check in case.get('expect', []):
        offset = check['offset']
        for key, expected in check['fields'].items():
            values = [field_value(series[offset], key) for series in samples]
            assertions.append({'label': check['label'], 'offset': offset, 'field': key, 'expected': expected,
                               'actual': values, 'passed': values == [expected] * 4})
    if any(f['kind'] == 'repeatable_difference' for f in findings) or any(not a['passed'] for a in assertions):
        status = 'differences'
    elif findings or missing:
        status = 'inconclusive'
    else:
        status = 'matched'
    write_json(directory / 'observations.json', dict(zip(('fresh-a', 'fresh-b', 'reload-a', 'reload-b'), samples)))
    return dict(result, status=status, findings=findings, assertions=assertions, missing_captures=missing)


def write_report(output, report):
    write_json(output / 'report.json', report)
    lines = ['# Oddysee QuikLoad audit', '', 'Full evidence and first values are in `report.json`.', '']
    if report.get('error'):
        lines += [f'Audit error: {report["error"]}', '']
    for case in report['cases']:
        lines += [f'## {case["case"]}', '', f'Status: **{case["status"].replace("_", " ")}**', '']
        if 'target' in case:
            lines += ['Camera: ' + '/'.join(map(str, case['target'])), '']
        if 'anchor' in case:
            lines += [f'Comparison starts at world frame {case["anchor"]["world_frame"]}.', '']
        if case.get('detail'):
            lines += [case['detail'], '']
        lines += [f'- {item["trial"]}: {item["detail"]}' for item in case.get('trial_errors', [])]
        lines += [f'- {item["kind"].replace("_", " ")} in `{item["field"]}`'
                  f'{" (" + item["ao_type"] + ")" if "ao_type" in item else ""} at offsets '
                  f'{item["first_offset"]} through {item["last_offset"]} ({item["samples"]} samples)'
                  for item in case.get('findings', [])]
        lines += [f'- Assertion failed at offset {item["offset"]}: {item["label"]} (`{item["field"]}`)'
                  for item in case.get('assertions', []) if not item['passed']]
        lines += [f'- Missing screenshot at offset {item["offset"]} in {", ".join(item["trials"])}'
                  for item in case.get('missing_captures', [])]
        evidence = Path(case['evidence']).name
        lines += ['', f'Evidence in `{evidence}/`.', '']
    coverage = report.get('coverage')
    if coverage:
        lines += ['## Camera coverage', '', f'{coverage["without_cases"]} of {len(coverage["cameras"])} '
                  'numbered cameras in scope have no case.', '']
        lines += ['- ' + '/'.join(map(str, row['location'])) for row in coverage['cameras'] if not row['cases']]
    (output / 'report.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('plan', 'executable', 'game-data', 'converted-from'):
        parser.add_argument(f'--{name}', required=True, type=Path)
    parser.add_argument('--fixture', type=Path, help='Default named save for cases without a fixture')
    parser.add_argument('--timeout', type=float, default=120, help='Seconds per capture')
    args = parser.parse_args()
    for key, value in vars(args).items():
        if isinstance(value, Path):
            setattr(args, key, value.resolve())
    output = run.REPO / 'build' / 'playtests' / f'quikload-audit-{uuid.uuid4().hex}'
    output.mkdir(parents=True)
    args.stage_root = output / 'stages'
    report = {'schema': 1, 'plan': str(args.plan), 'cases': []}
    args.stage_root.mkdir()
    try:
        plan = json.loads(args.plan.read_bytes())
        if (not isinstance(plan, dict) or plan.get('schema') != 1 or not isinstance(plan.get('cases'), list)
                or not plan['cases'] or any(not isinstance(case, dict) for case in plan['cases'])):
            raise ValueError('expected a nonempty schema 1 plan')
        if not math.isfinite(args.timeout) or args.timeout <= 0:
            raise ValueError('timeout must be a positive finite number')
        report['plan_sha256'] = run.sha256(args.plan)
        write_json(output / 'plan.json', plan)
        for index, case in enumerate(plan['cases'], 1):
            directory = output / f'case-{index:03}'
            directory.mkdir()
            result = {'case': case.get('name', f'case {index}'), 'evidence': str(directory)}
            try:
                result['target'] = location(case['target'])
                fixture = (args.plan.parent / case['fixture']).resolve() if 'fixture' in case else args.fixture
                if fixture is None or not fixture.is_file():
                    raise ValueError('a readable named fixture is required')
                result.update(run_case(args, directory, fixture, case))
            except (run.CheckFailed, ScenarioError, OSError, ValueError, KeyError, TypeError,
                    struct.error, subprocess.SubprocessError) as error:
                result.update(status='incomplete', detail=str(error))
            report['cases'].append(result)
            write_report(output, report)
            print(f'{result["status"]}: {result["case"]}', flush=True)
        report['coverage'] = scope_coverage(plan, args.converted_from, report['cases'])
    except (OSError, ValueError, KeyError, TypeError) as error:
        report['error'] = str(error)
    statuses = Counter(case['status'] for case in report['cases'])
    report['summary'] = statuses
    write_report(output, report)
    print(output / 'report.json', flush=True)
    if report.get('error') or not statuses:
        return 3
    if statuses['differences'] or statuses['reproduced_reload_failure']:
        return 1
    uncovered = (report['coverage'] or {}).get('without_cases', 0)
    return 3 if statuses['incomplete'] or statuses['inconclusive'] or uncovered else 0


if __name__ == '__main__':
    raise SystemExit(main())
