#pragma once
#include "message_contracts.h"

#define LYRA_INTERFACE_LISTENING_CHART 45u
// Frame-thread presentation only. The daily values remain owned by the host.
// MEASURE returns a height in pixels; CELLS returns panel-relative rectangles.
enum { LYRA_LISTENING_CHART_MEASURE = 1, LYRA_LISTENING_CHART_CELLS };
enum { LYRA_LISTENING_CHART_INPUT = 1, LYRA_LISTENING_CHART_OUTPUT };
typedef struct LyraListeningChartInputV3 {
    uint32_t size, count, weekday;
    float width, density, padding_dp, bottom_dp;
    const int64_t *milliseconds;
} LyraListeningChartInputV3;
typedef struct LyraListeningChartCellV3 {
    float x, y, side;
    uint32_t rgb;
} LyraListeningChartCellV3;
typedef struct LyraListeningChartV3 {
    uint32_t size, version;
    void *user;
    int (*request)(void *, const LyraMessageV3 *, LyraReplyV3 *);
} LyraListeningChartV3;
