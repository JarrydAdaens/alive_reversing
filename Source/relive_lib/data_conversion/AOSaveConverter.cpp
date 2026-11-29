#include "AOSaveConverter.hpp"
#include "../../AliveLibAO/Path.hpp"
#include "../../AliveLibAO/Map.hpp"
#include "LvlReader.hpp"
#include <algorithm>
#include <cstddef>

static PSX_RECT From(const AO::AOData::PSX_RECT& data)
{
    PSX_RECT d;
    d.x = data.x;
    d.y = data.y;
    d.w = data.w;
    d.h = data.h;
    return d;
}

static PSX_Point From(const AO::AOData::PSX_Point& data)
{
    PSX_Point d;
    d.x = data.x;
    d.y = data.y;
    return d;
}

static eLineTypes From(const AO::AOData::eLineTypes type)
{
    switch (type)
    {
        case AO::AOData::eLineTypes::eNone_m1:
            return ::eLineTypes::eNone_m1;
        case AO::AOData::eLineTypes::eFloor_0:
            return ::eLineTypes::eFloor_0;
        case AO::AOData::eLineTypes::eWallLeft_1:
            return ::eLineTypes::eWallLeft_1;
        case AO::AOData::eLineTypes::eWallRight_2:
            return ::eLineTypes::eWallRight_2;
        case AO::AOData::eLineTypes::eCeiling_3:
            return ::eLineTypes::eCeiling_3;
        case AO::AOData::eLineTypes::eBackgroundFloor_4:
            return ::eLineTypes::eBackgroundFloor_4;
        case AO::AOData::eLineTypes::eBackgroundWallLeft_5:
            return ::eLineTypes::eBackgroundWallLeft_5;
        case AO::AOData::eLineTypes::eBackgroundWallRight_6:
            return ::eLineTypes::eBackgroundWallRight_6;
        case AO::AOData::eLineTypes::eBackgroundCeiling_7:
            return ::eLineTypes::eBackgroundCeiling_7;
        case AO::AOData::eLineTypes::eTrackLine_8:
            return ::eLineTypes::eTrackLine_8;
        case AO::AOData::eLineTypes::eArt_9:
            return ::eLineTypes::eArt_9;
        case AO::AOData::eLineTypes::eBulletWall_10:
            return ::eLineTypes::eBulletWall_10;
        case AO::AOData::eLineTypes::eMineCarFloor_11:
            return ::eLineTypes::eMineCarFloor_11;
        case AO::AOData::eLineTypes::eMineCarWall_12:
            return ::eLineTypes::eMineCarWall_12;
        case AO::AOData::eLineTypes::eMineCarCeiling_13:
            return ::eLineTypes::eMineCarCeiling_13;
        case AO::AOData::eLineTypes::eBackgroundMineCarFloor_14:
            return ::eLineTypes::eBackgroundMineCarFloor_14;
        case AO::AOData::eLineTypes::eBackgroundMineCarWall_15:
            return ::eLineTypes::eBackgroundMineCarWall_15;
        case AO::AOData::eLineTypes::eBackgroundMineCarCeiling_16:
            return ::eLineTypes::eBackgroundMineCarCeiling_16;
        case AO::AOData::eLineTypes::eFlyingObjectWall_17:
            return ::eLineTypes::eFlyingObjectWall_17;
        case AO::AOData::eLineTypes::eBackgroundFlyingObjectWall_18:
            return ::eLineTypes::eBackgroundFlyingObjectWall_18;
        case AO::AOData::eLineTypes::eDynamicCollision_32:
            return ::eLineTypes::eDynamicCollision_32;
        case AO::AOData::eLineTypes::eBackgroundDynamicCollision_36:
            return ::eLineTypes::eBackgroundDynamicCollision_36;
    }
    ALIVE_FATAL("Bad line type value");
}

AO::SaveData AOSaveConverter::Convert(const AO::AOData::SaveData& data)
{
    AO::SaveData d{};

    d.mAbe_ContinuePointZoneNumber = data.mContinuePoint_ZoneNumber;
    d.mAbe_ContinuePointClearFromId = data.mContinuePoint_ClearFromId;
    d.mAbe_ContinuePointClearToId = data.mContinuePoint_ClearToId;
    d.mAbe_ContinuePointTopLeft = From(data.mContinuePoint_TopLeft);
    d.mAbe_ContinuePointBottomRight = From(data.mContinuePoint_BottomRight);
    d.mAbe_ContinuePointLevel = MapWrapper::FromAOSaveData(data.mContinuePoint_Level);
    d.mAbe_ContinuePointPath = data.mContinuePoint_Path;
    d.mAbe_ContinuePoint_Camera = data.mContinuePoint_Camera;
    d.mAbe_ContinuePointSpriteScale = data.mContinuePoint_SpriteScale;
    d.mAbe_SavedRingTimer = data.field_21C_saved_ring_timer;
    d.mAbe_SavedHaveShrykull = data.mActiveHero_SavedHaveShrykull;
    d.mAbe_XPos = data.mActiveHero_XPos;
    d.mAbe_YPos = data.mActiveHero_YPos;
    d.mAbe_Health = data.mActiveHero_Health;
    d.mAbe_SpriteScale = data.mActiveHero_SpriteScale;
    d.mCurrentLevel = MapWrapper::FromAOSaveData(data.mCurrentLevel);
    d.mCurrentPath = data.mCurrentPath;
    d.mCurrentCamera = data.mCurrentCamera;
    d.mAbe_LineType = From(static_cast<AO::AOData::eLineTypes>(data.field_23A_mode_mask)); // TODO: check if this is correct
    d.mAbe_FlipX = data.mActiveHero_FlipX;
    d.mAbe_CurrentMotion = static_cast<AO::eAbeMotions>(data.mActiveHero_CurrentMotion); // TODO: enum conversion
    d.mAbe_CurrentFrame = data.mActiveHero_CurrentFrame;
    d.mAbe_StoneState = data.field_244_stone_state; // TODO: likely needs an enum/conversion
    d.mAbe_GnFrame = data.field_248_gnFrame;
    d.mAbe_Timer = data.field_24C_field_118;
    d.mAbe_ThrowableCount = data.field_250_throwable_count;
    d.mAbe_ParamoniaDone = data.mActiveHero_ParamoniaDone;
    d.mAbe_ScrabaniaDone = data.mActiveHero_ScrabaniaDone;
    d.mAbe_RingPulseTimer = data.field_254_ring_pulse_timer;
    d.mAbe_HaveShrykull = data.mActiveHero_HaveShrykull;
    d.mElumExists = data.mElumExists;
    d.mControllingElum = data.mControllingElum;
    d.mElum_RespawnOnDead = data.mElum_RespawnOnDead;
    d.mElum_CurrentLevel = d.mElumExists ? MapWrapper::FromAOSaveData(data.mElum_CurrentLevel) : EReliveLevelIds::eNone;
    d.mElum_CurrentPath = data.mElum_CurrentPath;
    d.mInfiniteGrenades = data.mInfiniteGrenades;
    d.mElum_XPos = data.mElum_XPos;
    d.mElum_YPos = data.mElum_YPos;
    d.mElum_LineType = d.mElumExists ? From(static_cast<AO::AOData::eLineTypes>(data.mElum_LineType)) : eLineTypes::eNone_m1;
    d.mElum_FlipX = data.mElum_FlipX;
    d.mElum_CurrentMotion = static_cast<AO::eElumMotions>(data.mElum_CurrentMotion); // TODO: enum conversion
    d.mElum_DontFollowAbe = data.mElum_DontFollowAbe;
    d.mElum_BrainIdx = data.mElum_BrainIdx;
    d.mElum_BrainSubState = data.mElum_BrainSubState;
    d.mElum_HoneyXPos = data.mElum_HoneyXPos;
    d.mElum_HoneyCamera = data.mElum_HoneyCamera;
    d.mElum_StrugglingWithBees = data.mElum_StrugglingWithBees;
    d.mElum_StungByBees = data.mElum_StungByBees;
    d.mElum_Falling = data.mElum_Falling;
    d.mElum_FoundHoney = data.mElum_FoundHoney;
    d.mElum_ContinuePointRect = From(data.mElum_ContinueRect);
    d.mElum_PreviousContinueZonePointNumber = data.mElum_PreviousContinueZoneNumber;
    d.mElum_AbeZoneNumber = data.mElum_AbeZoneNumber;
    d.mElum_ContinuePointPath = data.mElum_ContinuePath;
    d.mElum_ContinuePointLevel = d.mElumExists ? MapWrapper::FromAOSaveData(data.mElum_ContinueLevel) : EReliveLevelIds::eNone;
    d.mElum_ContinuePointSpriteScale = data.mElum_ContinueSpriteScale;
    d.mRescuedMudokons = data.mRescuedMudokons;
    d.mKilledMudokons = data.mKilledMudokons;
    d.field_2A4_restartRuptureFarmsSavedMudokons = data.field_2A4_restartRuptureFarmsSavedMudokons;
    d.mRestartRuptureFarmsKilledMuds = data.mRestartRuptureFarmsKilledMuds;
    d.mDeathGasTimer = data.field_2A8_gasTimer;
    d.mCurrentControllerIdx = data.mCurrentControllerIdx;

    // TODO: switch states and bly data
    memcpy(d.field_2B0_pSaveBuffer, data.field_2B0_pSaveBuffer, sizeof(data.field_2B0_pSaveBuffer));

    return d;
}
namespace AO {
namespace {

using RetailSave = AOData::SaveData;
constexpr size_t kChecksumOffset = offsetof(RetailSave, mSaveHashValue);
constexpr size_t kPayloadOffset = offsetof(RetailSave, mContinuePoint_ZoneNumber);
constexpr size_t kBlyOffset = offsetof(RetailSave, field_2B0_pSaveBuffer);
constexpr u8 kCreated = AO::TlvFlags::eBit1_Created;
constexpr u8 kDestroyed = AO::TlvFlags::eBit2_Destroyed;
constexpr u8 kEndOfList = AO::TlvFlags::eBit3_End_TLV_List;
static_assert(kChecksumOffset == 0x200 && kPayloadOffset == 0x204 && kBlyOffset == 0x2B0);

u32 ReadLittleEndian32(const u8* data)
{
    return static_cast<u32>(data[0]) | (static_cast<u32>(data[1]) << 8)
        | (static_cast<u32>(data[2]) << 16) | (static_cast<u32>(data[3]) << 24);
}

u32 RetailChecksum(const RetailSaveBytes& bytes)
{
    // The original PC game sums 1919 little-endian words, with wraparound.
    u32 checksum = 0;
    for (size_t offset = kPayloadOffset; offset < bytes.size(); offset += sizeof(u32))
    {
        checksum += ReadLittleEndian32(bytes.data() + offset);
    }
    return checksum;
}

bool IsRetailLevel(LevelIds level)
{
    return level >= LevelIds::eNone && level <= LevelIds::eDesertEscape_15
        && level != LevelIds::eRemoved_7 && level != LevelIds::eRemoved_11;
}

bool IsRetailCollisionLine(s16 line)
{
    return (line >= -1 && line <= 18) || line == 32 || line == 36;
}

struct StockBlyEntry final
{
    Guid mId;
    u8 mOriginalFlags;
    s8 mOriginalMeaning;
    bool mConverted;
};

bool IsConvertedTlv(TlvTypes type)
{
    // The data converter deliberately omits these three retired TLV types.
    // Their original slots still occupy two bytes in PC saves.
    return type != TlvTypes::ContinueZone_2 && type != TlvTypes::DemoPlaybackStone_96 && type != TlvTypes::Preloader_102;
}

std::optional<std::vector<StockBlyEntry>> ReadStockBly(EReliveLevelIds level, u16 currentPath, s16 currentCamera)
{
    if (level == EReliveLevelIds::eNone || level == EReliveLevelIds::eMenu || level == EReliveLevelIds::eCredits
        || currentPath == 0 || currentCamera < 1 || currentCamera > 99)
    {
        return std::nullopt;
    }

    FileSystem fs;
    const auto name = std::string(Path_Get_Lvl_Name(level)) + ".LVL";
    LvlReader archive(fs, name.c_str());
    const auto file = archive.ReadFile(Path_Get_BndName(level));
    if (!file)
    {
        return std::nullopt;
    }

    const ChunkedLvlFile chunks(*file);
    std::vector<StockBlyEntry> layout;
    bool cameraExists = false;
    for (u16 path = 1; path < Path_Get_Num_Paths(level); ++path)
    {
        const auto& record = *Path_Get_Bly_Record(level, path);
        if (!record.mBlyName)
        {
            continue;
        }
        const auto chunk = chunks.ChunkById(path);
        if (!chunk || chunk->Header().mResourceType != ResourceManagerWrapper::Resource_Path || !record.mPathData)
        {
            return std::nullopt;
        }

        const auto& pathData = *record.mPathData;
        const auto& bytes = chunk->Data();
        const auto width = (pathData.mTop - pathData.mLeft) / pathData.mGridWidth;
        const auto height = (pathData.mBottom - pathData.mRight) / pathData.mGridHeight;
        const auto cameraCount = static_cast<size_t>(width) * height;
        const size_t indices = pathData.mObjectIndexTableOffset;
        if (indices > bytes.size() || (bytes.size() - indices) / sizeof(u32) < cameraCount
            || bytes.size() / sizeof(AO::CameraName) < cameraCount)
        {
            return std::nullopt;
        }

        // The original runtime visits paths by ID, cameras by row-major index,
        // and all of each camera's TLVs in their original byte order.
        for (size_t camera = 0; camera < cameraCount; ++camera)
        {
            const auto* camName = bytes.data() + camera * sizeof(AO::CameraName);
            if (path == currentPath && camName[0]
                && camName[6] == '0' + currentCamera / 10 && camName[7] == '0' + currentCamera % 10)
            {
                cameraExists = true;
            }

            const auto listOffset = ReadLittleEndian32(bytes.data() + indices + camera * sizeof(u32));
            if (listOffset == UINT32_MAX)
            {
                continue;
            }
            auto offset = static_cast<size_t>(pathData.mObjectOffset) + listOffset;
            for (;;)
            {
                if (offset > UINT16_MAX || offset > bytes.size() || bytes.size() - offset < sizeof(AO::Path_TLV))
                {
                    return std::nullopt;
                }
                AO::Path_TLV tlv{};
                std::memcpy(&tlv, bytes.data() + offset, sizeof(tlv));
                if (tlv.mLength < sizeof(AO::Path_TLV) || static_cast<size_t>(tlv.mLength) > bytes.size() - offset)
                {
                    return std::nullopt;
                }
                const auto id = static_cast<u32>(offset) | (static_cast<u32>(MapWrapper::ToAO(level)) << 16)
                    | (static_cast<u32>(path) << 24);
                layout.push_back({Guid::NewGuidFromTlvInfo(id), tlv.mTlvFlags.Raw().all,
                    tlv.mTlvSpecificMeaning, IsConvertedTlv(tlv.mTlvType32.mType)});
                if (tlv.mTlvFlags.Get(AO::TlvFlags::eBit3_End_TLV_List))
                {
                    break;
                }
                offset += tlv.mLength;
            }
        }
    }
    if (!cameraExists || layout.size() > (sizeof(RetailSave::field_2B0_pSaveBuffer) - sizeof(SwitchStates::mData)) / 2)
    {
        return std::nullopt;
    }
    return layout;
}

} // namespace

std::optional<SaveData> DecodeRetailSave(const RetailSaveBytes& bytes)
{
    if (RetailChecksum(bytes) != ReadLittleEndian32(bytes.data() + kChecksumOffset))
    {
        return std::nullopt;
    }

    RetailSave retail{};
    std::memcpy(&retail, bytes.data(), bytes.size());
    if (!IsRetailLevel(retail.mCurrentLevel) || !IsRetailLevel(retail.mContinuePoint_Level)
        || !IsRetailCollisionLine(retail.field_23A_mode_mask))
    {
        return std::nullopt;
    }
    if (retail.mElumExists)
    {
        if (!IsRetailLevel(retail.mElum_CurrentLevel) || !IsRetailLevel(retail.mElum_ContinueLevel)
            || !IsRetailCollisionLine(retail.mElum_LineType))
        {
            return std::nullopt;
        }
    }

    const auto layout = ReadStockBly(MapWrapper::FromAO(retail.mCurrentLevel), retail.mCurrentPath, retail.mCurrentCamera);
    if (!layout)
    {
        return std::nullopt;
    }

    auto save = AOSaveConverter{}.Convert(retail);
    auto& world = save.mNamedSaveWorld.emplace();
    const auto* payload = retail.field_2B0_pSaveBuffer;
    std::memcpy(world.mSwitchStates.mData, payload, sizeof(world.mSwitchStates.mData));
    payload += sizeof(world.mSwitchStates.mData);
    for (const auto& entry : *layout)
    {
        const auto flags = *payload++;
        const auto meaning = static_cast<s8>(*payload++);
        if ((flags & kEndOfList) != (entry.mOriginalFlags & kEndOfList))
        {
            return std::nullopt;
        }
        // Retired TLVs still occupy retail slots. The raw payload retains
        // their bytes; the native world contains only TLVs the engine loads.
        if (entry.mConverted
            && !world.mTlvs.emplace(entry.mId, NamedSaveWorld::TlvState{(flags & (kCreated | kDestroyed)) == kDestroyed, meaning}).second)
        {
            return std::nullopt;
        }
    }
    return save;
}

std::optional<RetailSaveBytes> EncodeRetailSave(const SaveData& save)
{
    if (!save.mNamedSaveWorld)
    {
        return std::nullopt;
    }
    const auto layout = ReadStockBly(save.mCurrentLevel, save.mCurrentPath, save.mCurrentCamera);
    const auto& world = *save.mNamedSaveWorld;
    if (!layout || static_cast<size_t>(std::count_if(layout->begin(), layout->end(),
        [](const auto& entry) { return entry.mConverted; })) != world.mTlvs.size())
    {
        return std::nullopt;
    }

    RetailSave retail{};
    retail.mContinuePoint_ZoneNumber = save.mAbe_ContinuePointZoneNumber;
    retail.mContinuePoint_ClearFromId = save.mAbe_ContinuePointClearFromId;
    retail.mContinuePoint_ClearToId = save.mAbe_ContinuePointClearToId;
    retail.mContinuePoint_TopLeft = {save.mAbe_ContinuePointTopLeft.x, save.mAbe_ContinuePointTopLeft.y};
    retail.mContinuePoint_BottomRight = {save.mAbe_ContinuePointBottomRight.x, save.mAbe_ContinuePointBottomRight.y};
    retail.mContinuePoint_Level = MapWrapper::ToAO(save.mAbe_ContinuePointLevel);
    retail.mContinuePoint_Path = save.mAbe_ContinuePointPath;
    retail.mContinuePoint_Camera = save.mAbe_ContinuePoint_Camera;
    retail.mContinuePoint_SpriteScale = save.mAbe_ContinuePointSpriteScale;
    retail.field_21C_saved_ring_timer = save.mAbe_SavedRingTimer;
    retail.mActiveHero_SavedHaveShrykull = save.mAbe_SavedHaveShrykull;
    retail.mActiveHero_XPos = save.mAbe_XPos;
    retail.mActiveHero_YPos = save.mAbe_YPos;
    retail.mActiveHero_Health = save.mAbe_Health;
    retail.mActiveHero_SpriteScale = save.mAbe_SpriteScale;
    retail.mCurrentLevel = MapWrapper::ToAO(save.mCurrentLevel);
    retail.mCurrentPath = save.mCurrentPath;
    retail.mCurrentCamera = save.mCurrentCamera;
    retail.field_23A_mode_mask = static_cast<s16>(save.mAbe_LineType);
    retail.mActiveHero_FlipX = save.mAbe_FlipX;
    retail.mActiveHero_CurrentMotion = static_cast<s16>(save.mAbe_CurrentMotion);
    retail.mActiveHero_CurrentFrame = save.mAbe_CurrentFrame;
    retail.field_244_stone_state = save.mAbe_StoneState;
    retail.field_248_gnFrame = save.mAbe_GnFrame;
    retail.field_24C_field_118 = save.mAbe_Timer;
    retail.field_250_throwable_count = save.mAbe_ThrowableCount;
    retail.mActiveHero_ParamoniaDone = save.mAbe_ParamoniaDone;
    retail.mActiveHero_ScrabaniaDone = save.mAbe_ScrabaniaDone;
    retail.field_254_ring_pulse_timer = save.mAbe_RingPulseTimer;
    retail.mActiveHero_HaveShrykull = save.mAbe_HaveShrykull;
    retail.mElumExists = save.mElumExists;
    retail.mControllingElum = save.mControllingElum;
    retail.mElum_RespawnOnDead = save.mElum_RespawnOnDead;
    retail.mElum_CurrentLevel = MapWrapper::ToAO(save.mElum_CurrentLevel);
    retail.mElum_CurrentPath = save.mElum_CurrentPath;
    retail.mInfiniteGrenades = save.mInfiniteGrenades;
    retail.mElum_XPos = save.mElum_XPos;
    retail.mElum_YPos = save.mElum_YPos;
    retail.mElum_LineType = static_cast<s16>(save.mElum_LineType);
    retail.mElum_FlipX = save.mElum_FlipX;
    retail.mElum_CurrentMotion = static_cast<s16>(save.mElum_CurrentMotion);
    retail.mElum_DontFollowAbe = save.mElum_DontFollowAbe;
    retail.mElum_BrainIdx = save.mElum_BrainIdx;
    retail.mElum_BrainSubState = save.mElum_BrainSubState;
    retail.mElum_HoneyXPos = save.mElum_HoneyXPos;
    retail.mElum_HoneyCamera = save.mElum_HoneyCamera;
    retail.mElum_StrugglingWithBees = save.mElum_StrugglingWithBees;
    retail.mElum_StungByBees = save.mElum_StungByBees;
    retail.mElum_Falling = save.mElum_Falling;
    retail.mElum_FoundHoney = save.mElum_FoundHoney;
    retail.mElum_ContinueRect = {save.mElum_ContinuePointRect.x, save.mElum_ContinuePointRect.y, save.mElum_ContinuePointRect.w, save.mElum_ContinuePointRect.h};
    retail.mElum_PreviousContinueZoneNumber = save.mElum_PreviousContinueZonePointNumber;
    retail.mElum_AbeZoneNumber = save.mElum_AbeZoneNumber;
    retail.mElum_ContinuePath = save.mElum_ContinuePointPath;
    retail.mElum_ContinueLevel = MapWrapper::ToAO(save.mElum_ContinuePointLevel);
    retail.mElum_ContinueSpriteScale = save.mElum_ContinuePointSpriteScale;
    retail.mRescuedMudokons = save.mRescuedMudokons;
    retail.mKilledMudokons = save.mKilledMudokons;
    retail.field_2A4_restartRuptureFarmsSavedMudokons = save.field_2A4_restartRuptureFarmsSavedMudokons;
    retail.mRestartRuptureFarmsKilledMuds = save.mRestartRuptureFarmsKilledMuds;
    retail.field_2A8_gasTimer = save.mDeathGasTimer;
    retail.mCurrentControllerIdx = save.mCurrentControllerIdx;
    auto* payload = retail.field_2B0_pSaveBuffer;
    std::memcpy(payload, world.mSwitchStates.mData, sizeof(world.mSwitchStates.mData));
    payload += sizeof(world.mSwitchStates.mData);
    for (const auto& entry : *layout)
    {
        auto flags = entry.mOriginalFlags;
        auto meaning = entry.mOriginalMeaning;
        if (entry.mConverted)
        {
            const auto state = world.mTlvs.find(entry.mId);
            if (state == world.mTlvs.end())
            {
                return std::nullopt;
            }
            flags = static_cast<u8>((flags & ~(kCreated | kDestroyed))
                | (state->second.mDestroyed ? kDestroyed : 0));
            meaning = state->second.mMeaning;
        }
        else if (flags & kCreated)
        {
            flags &= ~(kCreated | kDestroyed);
        }
        *payload++ = flags;
        *payload++ = static_cast<u8>(meaning);
    }

    // PC uses only the checksum and gameplay bytes. Leave the unused memory
    // card icon frames empty and populate the header title when available.
    const auto* title = Path_Get_Lvl_Name(save.mCurrentLevel);
    retail.mSavePsxHeader.field_0_frame_1_name[0] = 'S';
    retail.mSavePsxHeader.field_0_frame_1_name[1] = 'C';
    std::memcpy(retail.mSavePsxHeader.field_0_frame_1_name + 4, title, std::strlen(title));
    RetailSaveBytes bytes{};
    std::memcpy(bytes.data(), &retail, kBlyOffset + sizeof(retail.field_2B0_pSaveBuffer));
    const auto checksum = RetailChecksum(bytes);
    for (size_t index = 0; index < sizeof(checksum); ++index)
    {
        bytes[kChecksumOffset + index] = static_cast<u8>(checksum >> (index * 8));
    }
    return bytes;
}

} // namespace AO
