#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_STYLE_INPUT 38u

// Plugin-provided. TICK runs once before layout for the selected style.
// POINTER receives the host-resolved pointer phase and velocity. For a
// begin phase the reply may contain CLAIM (I64, zero or one).
// FRAME_NS and PHASE are I64. POINT and VELOCITY are pairs of F32 values.
enum { LYRA_STYLE_INPUT_TICK = 1, LYRA_STYLE_INPUT_POINTER };
enum { LYRA_STYLE_INPUT_FRAME_NS = 1, LYRA_STYLE_INPUT_PHASE,
       LYRA_STYLE_INPUT_POINT, LYRA_STYLE_INPUT_VELOCITY, LYRA_STYLE_INPUT_CLAIM };
typedef struct LyraStyleInputV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraStyleInputV3;
