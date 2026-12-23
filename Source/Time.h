#pragma once

#include <stdint.h>

#define P03_NS_PER_SECOND 1000000000ULL

// Monotonic timestamp with an unspecified origin. Resolution varies by platform.
uint64_t P03_Time_GetTime_ns(void);

// Block the calling thread for at least the requested duration.
void P03_Time_Delay_ns(uint64_t duration_ns);
