#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_MEDIA_ACTIONS 27u
// Frame-thread commands over a live MEDIA_CONTEXT collection. Acceptance copies
// the selected item into the session: cancelling the source request, changing
// search, or unloading the provider cannot revoke the queue entry's metadata.
// Resource resolution still requires its provider; unavailable is not local-file
// fallback. COLLECTION and ROW are required I64 fields; neither is a persistent
// media identity. APPEND creates a new occurrence; NEXT schedules one occurrence
// without replacing the current queue or restarting the current decoder.
enum {LYRA_MEDIA_ACTION_NEXT=1,LYRA_MEDIA_ACTION_APPEND=2};
enum {LYRA_MEDIA_ACTION_COLLECTION=1,LYRA_MEDIA_ACTION_ROW=2};
typedef struct LyraMediaActionsV3 {
 uint32_t size,version;
 void *user;
 int (*request)(void *,const LyraMessageV3 *,LyraReplyV3 *);
} LyraMediaActionsV3;
// PREVIEW reads the neighboring occurrence without advancing playback.
// Input: I64 DELTA (-1, 0 for current, or +1). Reply: UTF8 TITLE and ARTIST (including
// terminators) and I64 COVER_KEY.
enum { LYRA_MEDIA_ACTION_PREVIEW = 3 };
enum {
    LYRA_MEDIA_ACTION_DELTA = 3,
    LYRA_MEDIA_ACTION_TITLE = 4,
    LYRA_MEDIA_ACTION_ARTIST = 5,
    LYRA_MEDIA_ACTION_COVER_KEY = 6
};
// Optional I64 PRELOAD_COVER = 1 schedules artwork for this occurrence.
enum { LYRA_MEDIA_ACTION_PRELOAD_COVER = 7 };
// Optional I64 COVER_SIZE requests a side in pixels with PRELOAD_COVER.
// COVER_KEY may identify a cached preview of this occurrence when ready.
enum { LYRA_MEDIA_ACTION_COVER_SIZE = 8 };

// Optional UTF8 reply: cached plain lyrics for the preview occurrence.
enum { LYRA_MEDIA_ACTION_PREVIEW_LYRICS = 9 };
