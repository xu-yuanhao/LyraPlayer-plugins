#pragma once
#include "message_contracts.h"

#define LYRA_INTERFACE_LYRIC_POSTPROCESS 44u

// Optional synchronous service for nonstandard display repairs. A plugin may
// return UNSUPPORTED to keep the source document. The host owns the source
// document and validates a replacement before accepting it.
enum {
    LYRA_LYRIC_POSTPROCESS_PREPARE_LRC = 1,
    LYRA_LYRIC_POSTPROCESS_FINISH_LRC,
    LYRA_LYRIC_POSTPROCESS_DISPLAY
};
enum {
    LYRA_LYRIC_POSTPROCESS_DOCUMENT = 1, // BYTES, versioned document
    LYRA_LYRIC_POSTPROCESS_POLICY,       // BYTES, versioned policy
    LYRA_LYRIC_POSTPROCESS_RESULT       // BYTES, borrowed until next call
};
typedef struct LyraLyricPostprocessV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraLyricPostprocessV3;
