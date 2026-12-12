"""Decode strict AO harness recordings into observations by input pump."""

from collections import Counter
import struct


def read_trace(data, end_step):
    # The wire format lives in BaseGameAutoPlayer and AO::Recorder. The
    # end-of-frame object list is untagged, even on camera-transition pumps.
    if struct.unpack_from('<II', data) != (0x199B, 3):
        raise ValueError('expected an all-mods named-fixture AO recording')
    offset = 8
    step = 0
    epoch = 0
    previous_frame = None
    observations = {}
    sizes = {0x696969: 4, 0x19981998: 4, 0x101010: 8, 0x445511: 8}
    while offset < len(data):
        tag, = struct.unpack_from('<I', data, offset)
        offset += 4
        if tag == 0x99445102 and offset == len(data) and step == end_step - 1:
            return observations
        if tag == 0xF00DF00D:
            point, = struct.unpack_from('<I', data, offset)
            offset += 4
            if point == 3:
                step += 1
        elif tag == 0x99445101:
            frame, level, path, camera, x, y, health, modal = struct.unpack_from('<I7i', data, offset)
            offset += 32
            if previous_frame is not None and frame < previous_frame:
                epoch += 1
            previous_frame = frame
            if step in observations or step == 0:
                raise ValueError(f'duplicate or unscoped state at pump {step}')
            observations[step] = {'frame': frame, 'epoch': epoch, 'location': (level, path, camera),
                                  'abe': (x, y, health), 'modal': modal}
        elif tag in sizes:
            offset += sizes[tag]
        elif tag == 0x99911144:
            size, = struct.unpack_from('<I', data, offset)
            offset += 4 + size
        else:
            observation = observations.get(step)
            if observation is None or 'objects' in observation or tag > (len(data) - offset) // 6:
                raise ValueError(f'unexpected AO record {tag:#x} at byte {offset - 4}, pump {step}')
            counts = Counter()
            alive = {}
            for _ in range(tag):
                type_id, has_alive_fields = struct.unpack_from('<hI', data, offset)
                offset += 6
                counts[type_id] += 1
                if has_alive_fields == 1:
                    fields = struct.unpack_from('<iiihhhi', data, offset)
                    offset += 22
                    alive.setdefault(type_id, []).append(fields)
                elif has_alive_fields != 0:
                    raise ValueError(f'invalid object flags at pump {step}')
            observation['objects'] = counts
            observation['alive'] = {key: sorted(values) for key, values in alive.items()}
    raise ValueError(f'incomplete AO recording, observed {step} of {end_step - 1} input pumps')
