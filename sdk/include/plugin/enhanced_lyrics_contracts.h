#pragma once
#include "message_contracts.h"

#define LYRA_INTERFACE_ENHANCED_LYRICS 46u
// PARSE is provided by an external format plugin. RAW is the original lyric
// bytes; RESULT is a LYPD1 document, borrowed until the next request.
// XML is provided by the host; RESULT is a system XML node stream. Its node
// layout follows the enrichment transform, with element, text, CDATA,
// doctype and attribute types following the six JSON types.
// Calls are synchronous on the frame thread. UNSUPPORTED selects basic LRC.
enum { LYRA_ENHANCED_LYRICS_PARSE = 1, LYRA_ENHANCED_LYRICS_XML };
enum { LYRA_ENHANCED_LYRICS_RAW = 1, LYRA_ENHANCED_LYRICS_RESULT };
typedef struct LyraEnhancedLyricsV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraEnhancedLyricsV3;
