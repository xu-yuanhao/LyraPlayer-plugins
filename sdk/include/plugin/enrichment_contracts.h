#pragma once
#include "message_contracts.h"


// Host-provided endpoint. Call on the host frame thread; copy CURRENT's
// occurrence before dispatching background work. APPLY only accepts results
// for the current occurrence. Copying result fields is the host's responsibility.
// A provider may expose this interface with PROVIDER_PUMP. The host calls it
// on the frame thread with ROOT. Providers publish results through the host endpoint.
enum {
    LYRA_ENRICHMENT_CURRENT = 1,
    LYRA_ENRICHMENT_APPLY,
    LYRA_ENRICHMENT_TRANSFORM,
    LYRA_ENRICHMENT_PROVIDER_PUMP,
    LYRA_ENRICHMENT_CACHED_COVER, // TRACK_ID in, COVER_FILE out; frame thread only
    LYRA_ENRICHMENT_CACHED_AVATAR, // TRACK_ID (avatar key) in, AVATAR_FILE out; frame thread only
    LYRA_ENRICHMENT_CACHED_META, // TRACK_ID (+TITLE/ARTIST/ALBUM) in, GENRE/ARTIST/ALBUM out; frame thread only
};
enum {
    LYRA_ENRICHMENT_OCCURRENCE = 1, // HANDLE
    LYRA_ENRICHMENT_LYRICS,    // UTF8, NUL-terminated
    LYRA_ENRICHMENT_WORD_TIMED, // I64, 0 or 1
    LYRA_ENRICHMENT_GENRE,
    LYRA_ENRICHMENT_ALBUM_ARTIST,
    LYRA_ENRICHMENT_ISRC,
    LYRA_ENRICHMENT_RELEASE_DATE,
    LYRA_ENRICHMENT_LABEL,
    LYRA_ENRICHMENT_CATALOG_NUMBER, // Genre through catalog number are UTF8
    LYRA_ENRICHMENT_YEAR,
    LYRA_ENRICHMENT_TRACK_NUMBER,
    LYRA_ENRICHMENT_DISC_NUMBER, // Year through disc number are I64
    LYRA_ENRICHMENT_COVER_FILE,  // UTF8, absolute app-private regular file
    LYRA_ENRICHMENT_AVATAR_NAME, // UTF8, credited performer
    LYRA_ENRICHMENT_AVATAR_FILE, // UTF8, absolute app-private regular file
    LYRA_ENRICHMENT_MOTION_URL,  // UTF8, HTTPS URL
    LYRA_ENRICHMENT_TRANSFORM_KIND, // I64
    LYRA_ENRICHMENT_TRANSFORM_INPUT, // BYTES
    LYRA_ENRICHMENT_TRANSFORM_OUTPUT, // BYTES, borrowed on the calling thread
    LYRA_ENRICHMENT_ROOT, // UTF8, app-private provider cache directory
    LYRA_ENRICHMENT_TRACK_ID, // I64, optional second CURRENT field
    LYRA_ENRICHMENT_ARTIST, // UTF8, enriched performer when local tag is missing/<unknown>
    LYRA_ENRICHMENT_ALBUM,  // UTF8, enriched album when local tag is missing/<unknown>
    LYRA_ENRICHMENT_TITLE,  // UTF8, track title for cached metadata lookup
    LYRA_ENRICHMENT_DURATION_MS, // I64, track duration in ms for cached metadata fingerprint
};
// TRANSFORM also works on an attached plugin worker. Copy the returned
// bytes before another TRANSFORM on the same thread. JSON_READ produces a
// node stream: type byte, big-endian uint32 length + UTF-8 key, then uint32
// length + UTF-8 value. Object and array children end with a zero byte.
// Node types 1–6 are object, array, number, string, boolean and null.
enum {
    LYRA_ENRICHMENT_FOLD = 1,
    LYRA_ENRICHMENT_JSON_READ,
    LYRA_ENRICHMENT_JSON_WRITE,
    LYRA_ENRICHMENT_BASE64_READ,
    LYRA_ENRICHMENT_SIMPLIFY_HAN,
    LYRA_ENRICHMENT_ROMANIZE_HAN,
    LYRA_ENRICHMENT_CHECK_WORD_TIMING,
};
typedef struct LyraEnrichmentV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraEnrichmentV3;

#define LYRA_INTERFACE_ENRICHMENT 42u
