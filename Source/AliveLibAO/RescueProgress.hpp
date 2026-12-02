#pragma once

#include "../relive_lib/MapWrapper.hpp"
#include "../relive_lib/data_conversion/guid.hpp"
#include <map>
#include <memory>
#include <set>
#include <vector>

class BinaryPath;

namespace AO {

struct NamedSaveWorld;

enum class RescueArea : u8
{
    eUnknown,
    eNoRescues,
    eRuptureFarms,
    eStockyardEscape,
    eParamonianTemple,
    eScrabanianTemple,
    eZulag1,
    eZulag2,
    eZulag3,
    eZulag4,
    eBoardRoom,
};

enum class RescueOutcome : u8
{
    eSaved,
    eDead,
};

struct RescueAreaProgress final
{
    u16 mSaved = 0;
    u16 mDead = 0;
    u16 mRemaining = 0;
    bool mComplete = false;
};

// Observed outcomes belong to a gameplay timeline. A loaded map's roster does not.
struct RescueProgressSnapshot final
{
    std::map<Guid, RescueOutcome> mOutcomes;
    std::set<RescueArea> mIncompleteAreas;
};

class RescueProgress final
{
public:
    static RescueArea AreaFor(EReliveLevelIds level, u32 path);

    void ObserveLevel(EReliveLevelIds level, const std::vector<std::unique_ptr<BinaryPath>>& paths);
    RescueAreaProgress Query(EReliveLevelIds level, u32 path) const;

    void RecordSaved(const Guid& id);
    void RecordDeath(const Guid& id);
    void RecordFirstRuptureFarmsLoss();

    const RescueProgressSnapshot& GetSnapshot() const { return mSnapshot; }
    void RestoreSnapshot(const RescueProgressSnapshot& snapshot) { mSnapshot = snapshot; }
    void MarkAreaIncomplete(EReliveLevelIds level, u32 path);
    void RecoverLegacyArea(RescueProgressSnapshot& snapshot, EReliveLevelIds level, u32 path,
                           const NamedSaveWorld& world, s32 campaignSaved, s32 campaignDead) const;
    void Reset() { mSnapshot = {}; }

private:
    struct AreaRoster final
    {
        std::set<Guid> mMembers;
        std::set<u32> mPaths;
        bool mHasInvalidMember = false;

        bool IsComplete(RescueArea area) const;
    };

    using LevelRoster = std::map<RescueArea, AreaRoster>;

    void RecordOutcome(const Guid& id, RescueOutcome outcome);

    std::map<EReliveLevelIds, LevelRoster> mRosters;
    RescueProgressSnapshot mSnapshot;
};

} // namespace AO
