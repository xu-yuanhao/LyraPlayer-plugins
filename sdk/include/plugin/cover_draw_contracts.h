#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_COVER_DRAW 36u

// Submit one cover on the frame thread. KEY is I64. BOUNDS is four floats
// (x, y, width, height). EFFECT is four floats (fade start, fade axis,
// opacity, reflection feather). An axis of -1 or +1 uses horizontal fade;
// zero uses vertical fade. Positive feather requests a reflected cover.
enum { LYRA_COVER_DRAW_SUBMIT = 1 };
enum { LYRA_COVER_DRAW_KEY = 1, LYRA_COVER_DRAW_BOUNDS = 2, LYRA_COVER_DRAW_EFFECT = 3 };
typedef struct LyraCoverDrawV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraCoverDrawV3;
// Optional CLIP is five floats (x, y, width, height, radius).
enum { LYRA_COVER_DRAW_CLIP = 4, LYRA_COVER_DRAW_MOTION_KEY = 5 };
// Optional I64 canonical player cover key when KEY is a retained static alias.
