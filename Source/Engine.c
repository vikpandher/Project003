#include "Engine.h"
#include "Time.h"

#include <stddef.h>

#ifdef __EMSCRIPTEN__
#include <emscripten/html5.h>
#endif

bool P03_Engine_Initialize(P03_Engine* enginePtr,
                           const P03_EngineSettings* settingsPtr)
{
    if (enginePtr == NULL || settingsPtr == NULL ||
        settingsPtr->updateRate_Hz == 0 ||
        !(settingsPtr->maxElapsedTime_s > 0.0))
    {
        return false;
    }

    enginePtr->settings = *settingsPtr;
    enginePtr->callbacks = (P03_EngineCallbacks){0};
    enginePtr->sharedDataPtr = NULL;
    enginePtr->frameCount = 0;
    enginePtr->updateCount = 0;
    enginePtr->lastFrame_ns = P03_Time_GetTime_ns();
    enginePtr->updateDuration_s = 1.0 / settingsPtr->updateRate_Hz;
    enginePtr->accumulatedTime_s = 0.0;
    enginePtr->running = true;

    return true;
}

bool P03_Engine_Iterate(P03_Engine* enginePtr)
{
    if (!enginePtr->running)
    {
        return false;
    }

    const uint64_t now_ns = P03_Time_GetTime_ns();
    double elapsedTime_s =
        (double)(now_ns - enginePtr->lastFrame_ns) / P03_NS_PER_SECOND;
    enginePtr->lastFrame_ns = now_ns;

    // Limit catch-up work after a long stall or a backgrounded browser tab.
    if (elapsedTime_s > enginePtr->settings.maxElapsedTime_s)
    {
        elapsedTime_s = enginePtr->settings.maxElapsedTime_s;
    }

    ++enginePtr->frameCount;

    if (enginePtr->callbacks.BeforeFrameFunc != NULL)
    {
        enginePtr->callbacks.BeforeFrameFunc(enginePtr);
    }

    if (!enginePtr->running)
    {
        return false;
    }

    enginePtr->accumulatedTime_s += elapsedTime_s;

    // A frame may perform zero, one, or multiple simulation updates.
    // The first frame typically performs zero updates because insufficient
    // time has elapsed since the timer was initialized.
    while (enginePtr->accumulatedTime_s >= enginePtr->updateDuration_s)
    {
        enginePtr->accumulatedTime_s -= enginePtr->updateDuration_s;
        ++enginePtr->updateCount;

        if (enginePtr->callbacks.BeforeUpdateFunc != NULL)
        {
            enginePtr->callbacks.BeforeUpdateFunc(enginePtr);
        }

        if (!enginePtr->running)
        {
            return false;
        }

        if (enginePtr->callbacks.AfterUpdateFunc != NULL)
        {
            enginePtr->callbacks.AfterUpdateFunc(enginePtr);
        }

        if (!enginePtr->running)
        {
            return false;
        }
    }

    if (enginePtr->callbacks.AfterFrameFunc != NULL)
    {
        enginePtr->callbacks.AfterFrameFunc(enginePtr);
    }

    return enginePtr->running;
}

#ifdef __EMSCRIPTEN__
static bool WebFrame(double time_ms, void* dataPtr)
{
    (void)time_ms;

    P03_Engine* enginePtr = dataPtr;

    if (!P03_Engine_Iterate(enginePtr))
    {
        P03_Engine_Shutdown(enginePtr);
        return false;
    }

    return true;
}
#endif

void P03_Engine_Run(P03_Engine* enginePtr)
{
    enginePtr->lastFrame_ns = P03_Time_GetTime_ns();

#ifdef __EMSCRIPTEN__
    emscripten_request_animation_frame_loop(WebFrame, enginePtr);
#else
    const unsigned int frameRate_fps = enginePtr->settings.frameRate_fps;
    const uint64_t frameDuration_ns =
        frameRate_fps ? P03_NS_PER_SECOND / frameRate_fps : 0;
    uint64_t nextFrame_ns = enginePtr->lastFrame_ns;

    while (P03_Engine_Iterate(enginePtr))
    {
        if (frameDuration_ns > 0)
        {
            nextFrame_ns += frameDuration_ns;
            const uint64_t now_ns = P03_Time_GetTime_ns();

            if (now_ns < nextFrame_ns)
            {
                P03_Time_Delay_ns(nextFrame_ns - now_ns);
            }
            else
            {
                // Reset the deadline when a frame runs late.
                nextFrame_ns = now_ns;
            }
        }
    }

    P03_Engine_Shutdown(enginePtr);
#endif
}

void P03_Engine_Stop(P03_Engine* enginePtr)
{
    enginePtr->running = false;
}

void P03_Engine_Shutdown(P03_Engine* enginePtr)
{
    P03_Engine_Stop(enginePtr);

    if (enginePtr->callbacks.ShutdownCleanupFunc != NULL)
    {
        enginePtr->callbacks.ShutdownCleanupFunc(enginePtr);
        enginePtr->callbacks.ShutdownCleanupFunc = NULL;
    }
}
