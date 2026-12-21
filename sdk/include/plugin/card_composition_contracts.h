#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_CARD_COMPOSITION 41u

// PAUSE updates the current card. BEGIN and END scope a child card.
// Host-provided. BEGIN and END delimit a card in the current scene.
// BOUNDS is five F32 values (x, y, w, h, radius). COVER_KEY is I64.
// FROST and LYRIC_FOG are pairs of F32 values (blur and feather).
// PAUSE_POSE is three F32 values (normalized x, y, strength).
enum { LYRA_CARD_COMPOSITION_BEGIN = 1, LYRA_CARD_COMPOSITION_END, LYRA_CARD_COMPOSITION_PAUSE };
enum { LYRA_CARD_COMPOSITION_BOUNDS = 1, LYRA_CARD_COMPOSITION_COVER_KEY,
       LYRA_CARD_COMPOSITION_FROST, LYRA_CARD_COMPOSITION_LYRIC_FOG,
       LYRA_CARD_COMPOSITION_PAUSE_POSE, LYRA_CARD_COMPOSITION_FROST_REGION };
// Optional PAUSE fields. FROST_REGION is F32 panel x/y/w/h, title y/h,
// opacity, maximum luminance, signed horizontal feather, and wash RGBA.
// FROST supplies blur and vertical feather in screen pixels.
typedef struct LyraCardCompositionV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraCardCompositionV3;
