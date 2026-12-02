#include "stdafx.h"
#include "RescueProgress.hpp"
#include "SaveGame.hpp"

#include "BinaryPath.hpp"
#include "data_conversion/relive_tlvs.hpp"

namespace AO {

namespace {

u16 ExpectedRescues(RescueArea area)
{
    switch (area)
    {
        case RescueArea::eRuptureFarms: return 28;
        case RescueArea::eStockyardEscape: return 12;
        case RescueArea::eParamonianTemple: return 3;
        case RescueArea::eScrabanianTemple: return 6;
        case RescueArea::eZulag1: return 25;
        case RescueArea::eZulag2: return 9;
        case RescueArea::eZulag3: return 10;
        case RescueArea::eZulag4: return 5;
        case RescueArea::eBoardRoom: return 1;
        default: return 0;
    }
}

RescueArea RuptureFarmsReturnArea(u32 path)
{
    // The hub paths and their connected rooms share one chapter's rescue roster.
    switch (path)
    {
        case 15: case 16: case 18: case 19: case 20:
            return RescueArea::eZulag1;
        case 1: case 2: case 3: case 10:
            return RescueArea::eZulag2;
        case 5: case 7: case 9: case 12: case 13:
            return RescueArea::eZulag3;
        case 4: case 8: case 11: case 14:
            return RescueArea::eZulag4;
        default:
            return RescueArea::eUnknown;
    }
}

} // namespace

RescueArea RescueProgress::AreaFor(EReliveLevelIds level, u32 path)
{
    switch (level)
    {
        case EReliveLevelIds::eRuptureFarms:
            return RescueArea::eRuptureFarms;
        case EReliveLevelIds::eStockYards:
            return RescueArea::eStockyardEscape;
        case EReliveLevelIds::eForestTemple:
            return RescueArea::eParamonianTemple;
        case EReliveLevelIds::eDesertTemple:
            return RescueArea::eScrabanianTemple;
        case EReliveLevelIds::eRuptureFarmsReturn:
            return RuptureFarmsReturnArea(path);
        case EReliveLevelIds::eBoardRoom:
            return RescueArea::eBoardRoom;
        case EReliveLevelIds::eMenu:
        case EReliveLevelIds::eCredits:
        case EReliveLevelIds::eLines:
        case EReliveLevelIds::eForest:
        case EReliveLevelIds::eForestChase:
        case EReliveLevelIds::eDesert:
        case EReliveLevelIds::eDesertEscape:
        case EReliveLevelIds::eStockYardsReturn:
            return RescueArea::eNoRescues;
        default:
            return RescueArea::eUnknown;
    }
}

bool RescueProgress::AreaRoster::IsComplete(RescueArea area) const
{
    return !mHasInvalidMember && mMembers.size() == ExpectedRescues(area);
}

void RescueProgress::ObserveLevel(EReliveLevelIds level, const std::vector<std::unique_ptr<BinaryPath>>& paths)
{
    LevelRoster rosters;
    for (const auto& path : paths)
    {
        const auto area = AreaFor(level, path->GetPathId());
        if (area == RescueArea::eUnknown)
        {
            continue;
        }

        auto& roster = rosters[area];
        roster.mPaths.insert(path->GetPathId());
        for (const auto& camera : path->GetCameras())
        {
            for (const auto& tlv : camera->mTlvs.mTlvs)
            {
                if (tlv->mTlvType != ReliveTypes::eMudokon)
                {
                    continue;
                }

                const auto& mudokon = static_cast<const relive::Path_Mudokon&>(*tlv);
                if (mudokon.mJob == relive::Path_Mudokon::MudJobs::eSitChant)
                {
                    continue;
                }

                if (!mudokon.mId.IsValid() || !roster.mMembers.insert(mudokon.mId).second)
                {
                    roster.mHasInvalidMember = true;
                }
            }
        }
    }
    mRosters.insert_or_assign(level, std::move(rosters));
}

RescueAreaProgress RescueProgress::Query(EReliveLevelIds level, u32 path) const
{
    const auto levelIt = mRosters.find(level);
    if (levelIt == mRosters.end())
    {
        return {};
    }

    const auto area = AreaFor(level, path);
    const auto rosterIt = levelIt->second.find(area);
    if (rosterIt == levelIt->second.end() || mSnapshot.mIncompleteAreas.count(area))
    {
        return {};
    }

    const auto& roster = rosterIt->second;
    if (!roster.IsComplete(area) || !roster.mPaths.count(path))
    {
        return {};
    }

    RescueAreaProgress progress;
    progress.mComplete = true;
    for (const auto& id : roster.mMembers)
    {
        const auto outcome = mSnapshot.mOutcomes.find(id);
        if (outcome == mSnapshot.mOutcomes.end())
        {
            ++progress.mRemaining;
        }
        else if (outcome->second == RescueOutcome::eSaved)
        {
            ++progress.mSaved;
        }
        else
        {
            ++progress.mDead;
        }
    }
    return progress;
}

void RescueProgress::RecordSaved(const Guid& id)
{
    RecordOutcome(id, RescueOutcome::eSaved);
}

void RescueProgress::RecordDeath(const Guid& id)
{
    RecordOutcome(id, RescueOutcome::eDead);
}

void RescueProgress::RecordOutcome(const Guid& id, RescueOutcome outcome)
{
    for (const auto& level : mRosters)
    {
        for (const auto& area : level.second)
        {
            if (area.second.mMembers.count(id))
            {
                mSnapshot.mOutcomes.try_emplace(id, outcome);
                return;
            }
        }
    }
}

void RescueProgress::RecordFirstRuptureFarmsLoss()
{
    const auto level = mRosters.find(EReliveLevelIds::eRuptureFarms);
    if (level != mRosters.end())
    {
        const auto roster = level->second.find(RescueArea::eRuptureFarms);
        if (roster != level->second.end() && roster->second.IsComplete(RescueArea::eRuptureFarms)
            && !mSnapshot.mIncompleteAreas.count(RescueArea::eRuptureFarms))
        {
            for (const auto& id : roster->second.mMembers)
            {
                mSnapshot.mOutcomes.try_emplace(id, RescueOutcome::eDead);
            }
            return;
        }
    }

    mSnapshot.mIncompleteAreas.insert(RescueArea::eRuptureFarms);
}

void RescueProgress::MarkAreaIncomplete(EReliveLevelIds level, u32 path)
{
    const auto area = AreaFor(level, path);
    if (area != RescueArea::eUnknown && area != RescueArea::eNoRescues)
    {
        mSnapshot.mIncompleteAreas.insert(area);
    }
}

void RescueProgress::RecoverLegacyArea(RescueProgressSnapshot& snapshot, EReliveLevelIds level, u32 path,
                                     const NamedSaveWorld& world, s32 campaignSaved, s32 campaignDead) const
{
    const auto area = AreaFor(level, path);
    const auto levelIt = mRosters.find(level);
    if (!snapshot.mIncompleteAreas.count(area) || levelIt == mRosters.end())
    {
        return;
    }
    const auto areaIt = levelIt->second.find(area);
    if (areaIt == levelIt->second.end() || !areaIt->second.IsComplete(area) || !areaIt->second.mPaths.count(path))
    {
        return;
    }

    // The world records which workers are gone. Rescues and deaths set the same flag.
    std::vector<Guid> unclassified;
    for (const auto& id : areaIt->second.mMembers)
    {
        const auto state = world.mTlvs.find(id);
        const auto outcome = snapshot.mOutcomes.find(id);
        if (state == world.mTlvs.end() || (!state->second.mDestroyed && outcome != snapshot.mOutcomes.end()))
        {
            return;
        }
        if (state->second.mDestroyed)
        {
            if (outcome == snapshot.mOutcomes.end())
            {
                unclassified.push_back(id);
            }
            else if (outcome->second == RescueOutcome::eSaved)
            {
                --campaignSaved;
            }
            else
            {
                --campaignDead;
            }
        }
    }

    if (campaignSaved < 0 || campaignDead < 0
        || unclassified.size() > static_cast<size_t>(campaignSaved + campaignDead)
        || (!unclassified.empty() && campaignSaved > 0 && campaignDead > 0))
    {
        return;
    }
    const auto outcome = campaignDead == 0 ? RescueOutcome::eSaved : RescueOutcome::eDead;
    for (const auto& id : unclassified)
    {
        snapshot.mOutcomes.emplace(id, outcome);
    }
    snapshot.mIncompleteAreas.erase(area);
}

} // namespace AO
