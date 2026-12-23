#include "../Time.h"

#include <SDL3/SDL_timer.h>

uint64_t P03_Time_GetTime_ns(void)
{
    return SDL_GetTicksNS();
}

void P03_Time_Delay_ns(uint64_t duration_ns)
{
    SDL_DelayPrecise(duration_ns);
}
