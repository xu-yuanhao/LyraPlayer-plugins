#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_STYLE_RESOURCES 40u

// PREPARE, STATUS and HANDOFF are reserved.
// Host-provided. PREPARE queues resources without blocking. STATUS
// reads readiness. HANDOFF associates prepared resources with the newly
// selected occurrence. TRACK is a playlist occurrence handle. COVER_PX,
// LYRICS and READY are I64; READY is a bitmask (cover 1, lyrics 2).
enum { LYRA_STYLE_RESOURCES_PREPARE = 1, LYRA_STYLE_RESOURCES_STATUS,
       LYRA_STYLE_RESOURCES_HANDOFF, LYRA_STYLE_RESOURCES_METADATA, LYRA_STYLE_RESOURCES_DRAW_ARTIST, LYRA_STYLE_RESOURCES_DRAW_TITLE };
enum { LYRA_STYLE_RESOURCES_TRACK = 1, LYRA_STYLE_RESOURCES_COVER_PX,
       LYRA_STYLE_RESOURCES_LYRICS, LYRA_STYLE_RESOURCES_READY };
// METADATA takes UTF8 TITLE and ARTIST (bytes exclude NUL). It returns
// NUL-terminated TITLE, EDITION, ARTIST and a packed array of ready avatar
// cover keys in performer order. Replies are borrowed until the next call.
enum { LYRA_STYLE_RESOURCES_TITLE = 5, LYRA_STYLE_RESOURCES_ARTIST,
       LYRA_STYLE_RESOURCES_EDITION, LYRA_STYLE_RESOURCES_AVATARS, LYRA_STYLE_RESOURCES_ARTIST_LANE, LYRA_STYLE_RESOURCES_MARQUEE };
// DRAW_ARTIST takes ARTIST plus ARTIST_LANE, eight floats: x, y, width,
// display em, raster em, opacity, clip height, and scaled pixels per dp.
// It submits the caption on the frame thread to the current scene.
// DRAW_TITLE uses the same lane and takes TITLE. The host lays out its
// parsed edition label. MARQUEE is optional I64 (0 or 1) for either caption.
typedef struct LyraStyleResourcesV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraStyleResourcesV3;
