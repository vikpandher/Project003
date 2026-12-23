#include "Engine.h"

#include <inttypes.h>
#include <stdio.h>

#define NS_PER_SECOND 1000000000ULL

typedef struct PerformanceStats
{
    uint64_t lastReport_ns;
    uint64_t previousFrameCount;
    uint64_t previousUpdateCount;
    uint64_t updatesThisFrame;
    uint64_t minUpdatesPerFrame;
    uint64_t maxUpdatesPerFrame;
} PerformanceStats;

static void BeforeFrame(P03_Engine* enginePtr)
{
    PerformanceStats* statsPtr = enginePtr->sharedDataPtr;
    statsPtr->updatesThisFrame = 0;
}

static void BeforeUpdate(P03_Engine* enginePtr)
{
    PerformanceStats* statsPtr = enginePtr->sharedDataPtr;
    ++statsPtr->updatesThisFrame;
}

static void AfterFrame(P03_Engine* enginePtr)
{
    const uint64_t updateRate_Hz = enginePtr->settings.updateRate_Hz;

    PerformanceStats* statsPtr = enginePtr->sharedDataPtr;

    if (statsPtr->updatesThisFrame < statsPtr->minUpdatesPerFrame)
    {
        statsPtr->minUpdatesPerFrame = statsPtr->updatesThisFrame;
    }

    if (statsPtr->updatesThisFrame > statsPtr->maxUpdatesPerFrame)
    {
        statsPtr->maxUpdatesPerFrame = statsPtr->updatesThisFrame;
    }

    // Measure real time independently of the engine's simulation time clamp.
    const uint64_t now_ns = enginePtr->lastFrame_ns;
    const uint64_t elapsed_ns = now_ns - statsPtr->lastReport_ns;

    if (elapsed_ns >= NS_PER_SECOND)
    {
        const double elapsed_s = (double)elapsed_ns / NS_PER_SECOND;
        const uint64_t frames =
            enginePtr->frameCount - statsPtr->previousFrameCount;
        const uint64_t updates =
            enginePtr->updateCount - statsPtr->previousUpdateCount;

        printf("FPS: %.2f | UPS: %.2f | Updates/Frame: %.3f"
               " | Min: %" PRIu64 " | Max: %" PRIu64 "\n",
               frames / elapsed_s, updates / elapsed_s, (double)updates / frames,
               statsPtr->minUpdatesPerFrame, statsPtr->maxUpdatesPerFrame);
        fflush(stdout);

        statsPtr->lastReport_ns = now_ns;
        statsPtr->previousFrameCount = enginePtr->frameCount;
        statsPtr->previousUpdateCount = enginePtr->updateCount;
        statsPtr->minUpdatesPerFrame = UINT64_MAX;
        statsPtr->maxUpdatesPerFrame = 0;
    }

    if (enginePtr->updateCount >= 10 * updateRate_Hz)
    {
        P03_Engine_Stop(enginePtr);
    }
}

static void ShutdownCleanup(P03_Engine* enginePtr)
{
    printf("Shutdown after %" PRIu64 " frames and %" PRIu64 " updates.\n",
           enginePtr->frameCount, enginePtr->updateCount);
    fflush(stdout);
}

int main(void)
{
    // On WebAssembly, the browser keeps calling the engine after main returns.
    static P03_Engine engine = {0};
    static PerformanceStats stats = {0};

    P03_EngineSettings settings = {0};
    settings.updateRate_Hz = 60;
    settings.frameRate_fps = 60;
    settings.maxElapsedTime_s = 0.25;

    if (!P03_Engine_Initialize(&engine, &settings))
    {
        return 1;
    }

    engine.sharedDataPtr = &stats;
    engine.callbacks.BeforeFrameFunc = BeforeFrame;
    engine.callbacks.BeforeUpdateFunc = BeforeUpdate;
    engine.callbacks.AfterFrameFunc = AfterFrame;
    engine.callbacks.ShutdownCleanupFunc = ShutdownCleanup;

    stats.minUpdatesPerFrame = UINT64_MAX;
    stats.lastReport_ns = engine.lastFrame_ns;
    P03_Engine_Run(&engine);

    return 0;
}
