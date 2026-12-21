#pragma once
#include "lyra_plugin.h"
// Additional LyraTextLayerV3 flags. With NATURAL_SIZE, text_size is the fixed
// raster em and h is the displayed em in screen pixels. The texture retains
// its intrinsic aspect ratio. CLIP defines the available lane. MARQUEE loops
// only overflowing text. TAIL uses the host's truncation fog at its right edge.
// ALIGN_END aligns the natural right edge to the lane when the text fits.
enum { LYRA_LAYER_NATURAL_SIZE = LYRA_LAYER_FADE << 1, LYRA_LAYER_BOLD = LYRA_LAYER_NATURAL_SIZE << 1,
       LYRA_LAYER_MARQUEE = LYRA_LAYER_BOLD << 1, LYRA_LAYER_TAIL = LYRA_LAYER_MARQUEE << 1, LYRA_LAYER_ALIGN_END = LYRA_LAYER_TAIL << 1 };
