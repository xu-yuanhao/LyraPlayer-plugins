#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_AUDIO_BADGES 47u
enum { LYRA_AUDIO_BADGES_DESCRIBE = 1, LYRA_AUDIO_BADGES_CLASSIFY };
enum { LYRA_AUDIO_BADGES_INPUT = 1, LYRA_AUDIO_BADGES_OUTPUT };
enum { LYRA_AUDIO_BADGE_CAPACITY = 5 };
typedef struct LyraAudioBadgeEntryV3 {
    char label[16];
    struct { float r, g, b, a; } rgba;
} LyraAudioBadgeEntryV3;
typedef struct LyraAudioBadgeThemeV3 {
    uint32_t size;
    float height, pad, gap, radius, width_ratio, wash;
    LyraAudioBadgeEntryV3 entries[LYRA_AUDIO_BADGE_CAPACITY];
} LyraAudioBadgeThemeV3;
typedef struct LyraAudioBadgeInputV3 {
    uint32_t size;
    int encoding, rate, bits, atmos;
} LyraAudioBadgeInputV3;
typedef struct LyraAudioBadgesV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraAudioBadgesV3;
