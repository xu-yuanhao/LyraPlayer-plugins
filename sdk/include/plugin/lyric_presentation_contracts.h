#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_LYRIC_PRESENTATION 39u

// Host-provided. DRAW presents lyrics inside BOX (four F32 screen
// coordinates). TRACK is a playlist occurrence handle. POSITION_US and
// INTERACTIVE are I64. EXPANSION is F64 in [0, 1]. The host owns text
// shaping, animation, reading state and hit testing.
enum { LYRA_LYRIC_PRESENTATION_DRAW = 1, LYRA_LYRIC_PRESENTATION_PREPARE };
enum { LYRA_LYRIC_PRESENTATION_TRACK = 1, LYRA_LYRIC_PRESENTATION_BOX,
       LYRA_LYRIC_PRESENTATION_POSITION_US, LYRA_LYRIC_PRESENTATION_EXPANSION,
       LYRA_LYRIC_PRESENTATION_INTERACTIVE, LYRA_LYRIC_PRESENTATION_NEIGHBOR };
// NEIGHBOR is a signed I64 queue offset (-1 or 1). PREPARE warms the
// filtered document and layout. DRAW paints in the current composition card.
typedef struct LyraLyricPresentationV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraLyricPresentationV3;
