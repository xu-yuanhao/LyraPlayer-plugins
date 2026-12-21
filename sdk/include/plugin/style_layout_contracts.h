#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_STYLE_LAYOUT 37u

// Pure frame-thread measurement for a style owned by this module. STYLE_ID is
// UTF8 without a terminator; VIEW is five native floats (x, y, w, h, density).
// Reply BOXES is the array of x/y/w/h quads in the order below, in screen pixels.
// The view and reply data are borrowed for one synchronous measurement.
enum { LYRA_STYLE_LAYOUT_MEASURE = 1 };
enum { LYRA_STYLE_LAYOUT_ID = 1, LYRA_STYLE_LAYOUT_VIEW = 2, LYRA_STYLE_LAYOUT_BOXES = 3 };
// Optional I64 reply SHARED_LYRICS = 1 requests the host lyrics component.
enum { LYRA_STYLE_LAYOUT_SHARED_LYRICS = 4 };
enum {
    LYRA_STYLE_LAYOUT_COVER, LYRA_STYLE_LAYOUT_TITLE, LYRA_STYLE_LAYOUT_ARTIST,
    LYRA_STYLE_LAYOUT_LYRICS, LYRA_STYLE_LAYOUT_PROGRESS, LYRA_STYLE_LAYOUT_BOX_COUNT
};
typedef struct LyraStyleLayoutV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraStyleLayoutV3;

// Optional measurement inputs. ENVIRONMENT is F32 insets (left, top, right,
// bottom), then font scale, card radius, search progress, queue progress,
// lyrics expansion. ROTATION and PREVIEW are I64. METRICS is three F32 glyph
// heights (title, artist, time). HIT_BOXES is an optional reply of five F32
// rectangles in box order.
enum { LYRA_STYLE_LAYOUT_ENVIRONMENT = 5, LYRA_STYLE_LAYOUT_ROTATION,
       LYRA_STYLE_LAYOUT_PREVIEW, LYRA_STYLE_LAYOUT_METRICS, LYRA_STYLE_LAYOUT_HIT_BOXES };

// VIEWPORT input is three F32 values (untransformed page width, height,
// host card scale). CONTENT_CARD reply is the final x/y/w/h of the content
// after the style's own card animation. Shared lyrics follow this transform.
// The paint callback always receives the original VIEW.
enum { LYRA_STYLE_LAYOUT_VIEWPORT = LYRA_STYLE_LAYOUT_HIT_BOXES + 1, LYRA_STYLE_LAYOUT_CONTENT_CARD };
