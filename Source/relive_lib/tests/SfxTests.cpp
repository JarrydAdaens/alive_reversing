// Unit tests for the volume SFX_Play_Pitch plays at.

#include "Sfx.hpp"
#include "Sound/PsxSpuApi.hpp"
#include <gtest/gtest.h>

static const FP kFull = FP_FromInteger(1);
static const FP kHalf = FP_FromDouble(0.5);

TEST(SfxPitchVolume, FullScaleKeepsTheGivenVolume)
{
    EXPECT_EQ(relive::SfxPitchVolume(90, 40, kFull), 40);
}

TEST(SfxPitchVolume, NoVolumeUsesTheDefault)
{
    EXPECT_EQ(relive::SfxPitchVolume(90, 0, kFull), 90);
}

TEST(SfxPitchVolume, HalfScaleScalesTheGivenVolumeNotTheDefault)
{
    // This used to be 2 * 90 / 3 = 60 whatever the volume was
    EXPECT_EQ(relive::SfxPitchVolume(90, 30, kHalf), 20);
    EXPECT_EQ(relive::SfxPitchVolume(90, 115, kHalf), 76);
}

TEST(SfxPitchVolume, HalfScaleWithNoVolumeScalesTheDefault)
{
    EXPECT_EQ(relive::SfxPitchVolume(90, 0, kHalf), 60);
}


namespace AO {
s32 MIDI_ParseMidiMessage(s32 index);
}

TEST(OddyseeMidi, SequenceLoopReturnsToTheNextEventAfterTheLoopMarker)
{
    u8 sequence[] = {
        0xB0, 0x63, 20, 0,  // Select the loop start controller.
        0xB0, 0x06, 1,  1,  // Loop once. The last byte is the first delay in the loop.
        0xC0, 11,      0,  // Change program inside the loop.
        0xB0, 0x63, 30, 0,  // Select the loop end controller.
        0xB0, 0x06, 0,  1,
    };

    auto& vars = *GetSpuApiVars();
    auto& song = vars.sMidiSeqSongs(0);
    const auto previousSong = song;
    const auto previousController = vars.sControllerValue();
    const auto previousTime = vars.sMidiTime();

    song = {};
    vars.sControllerValue() = 0;
    vars.sMidiTime() = 0;
    song.field_0_seq_data = sequence;
    song.field_14_tempo = 1000;
    AO::MIDI_ParseMidiMessage(0);
    const bool savedLoopDelay = song.field_24_loop_start == &sequence[7];
    bool loopResumed = false;
    if (savedLoopDelay)
    {
        vars.sMidiTime() = 1;
        AO::MIDI_ParseMidiMessage(0);
        loopResumed = song.field_0_seq_data == &sequence[8] && song.field_4_time == 2
            && song.field_2C_loop_count == 0 && song.field_32_progVols[0].field_0_program == 11;
    }

    song = previousSong;
    vars.sControllerValue() = previousController;
    vars.sMidiTime() = previousTime;
    EXPECT_TRUE(savedLoopDelay);
    EXPECT_TRUE(loopResumed);
}
