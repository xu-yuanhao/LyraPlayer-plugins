#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_STYLE_MATERIAL 35u

// Request with STYLE_ID. Reply with a GLSL body defining styleMaterial(vec2).
// The body uses the public flow uniforms and source() helper. The renderer
// owns the entry point, clock, texture bindings and postprocessing.
enum { LYRA_STYLE_MATERIAL_DESCRIBE = 1 };
enum { LYRA_STYLE_MATERIAL_ID = 1, LYRA_STYLE_MATERIAL_GLSL = 2 };
typedef struct LyraStyleMaterialV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraStyleMaterialV3;
