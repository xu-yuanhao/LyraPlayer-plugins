#pragma once
#include "message_contracts.h"

#define LYRA_INTERFACE_LYRIC_EFFECTS 43u

// Provider endpoint, called synchronously on the frame thread. All views are
// borrowed for the duration of the call. Timing positions are in milliseconds.
// The host retains parsing, text shaping, and rendering ownership.
enum { LYRA_LYRIC_EFFECTS_SWEEP = 1, LYRA_LYRIC_EFFECTS_NOTES, LYRA_LYRIC_EFFECTS_LIFT };
enum { LYRA_LYRIC_EFFECTS_INPUT = 1, LYRA_LYRIC_EFFECTS_OUTPUT };
typedef struct LyraLyricEffectWordV3 {
    long long start, end;
    int units, prefix;
} LyraLyricEffectWordV3;
typedef struct LyraLyricEffectSweepV3 {
    uint32_t size;
    int count, monotonic;
    double position_ms;
    const LyraLyricEffectWordV3 *words;
} LyraLyricEffectSweepV3;
typedef struct LyraLyricEffectPhaseV3 {
    int index, started;
    float progress;
} LyraLyricEffectPhaseV3;
// NOTES fills one result per shaped slice in caller-owned storage.
typedef struct LyraLyricEffectNoteV3 {
    double start_ms;
    float duration_ms;
    int kind, timing_count, index, count;
} LyraLyricEffectNoteV3;
typedef struct LyraLyricEffectSampleV3 {
    float scale, glow;
} LyraLyricEffectSampleV3;
typedef struct LyraLyricEffectNotesV3 {
    uint32_t size;
    int count;
    double position_ms;
    float minimum_ms, unit_ms, duration_ratio;
    const LyraLyricEffectNoteV3 *notes;
    LyraLyricEffectSampleV3 *samples;
} LyraLyricEffectNotesV3;
typedef struct LyraLyricEffectLiftWordV3 {
    LyraLyricEffectWordV3 timing;
    int kind, blank, joins, count;
    const int *ends;
} LyraLyricEffectLiftWordV3;
typedef struct LyraLyricEffectLiftCueV3 {
    int from, to, linked;
    float lift, duration_ms;
    double start_ms;
} LyraLyricEffectLiftCueV3;
typedef struct LyraLyricEffectLiftV3 {
    uint32_t size;
    int count, capacity;
    double position_ms;
    float rest, rise, link, gap, lead, peak, step, minimum, maximum, note_minimum, note_unit;
    const LyraLyricEffectLiftWordV3 *words;
    LyraLyricEffectLiftCueV3 *cues;
    int *written;
} LyraLyricEffectLiftV3;
typedef struct LyraLyricEffectsV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraLyricEffectsV3;
