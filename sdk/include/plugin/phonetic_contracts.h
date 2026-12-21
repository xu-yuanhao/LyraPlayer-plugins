#pragma once
#include "message_contracts.h"
#define LYRA_INTERFACE_PHONETIC 49u
enum { LYRA_PHONETIC_TABLE = 1 };
enum { LYRA_PHONETIC_READINGS = 1 };
/* One NUL-terminated record per codepoint from U+3400 through U+9FFF.
 * Each record contains ASCII syllables separated by |, primary first. */
typedef struct LyraPhoneticV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraPhoneticV3;
