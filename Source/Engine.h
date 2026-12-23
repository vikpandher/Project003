#pragma once

// ============================================================================
//                            ENGINE EXECUTION
// ============================================================================
// 
//                         P03_Engine_Initialize()
//                                   |
//                                   v
//                             P03_Engine_Run()
//                                   |
//                    +--------------+--------------+
//                    |                             |
//                <Windows>                   <WebAssembly>
//                    |                             |
//              Native Loop              Request Animation Frame
//                    |                             |
//                    +--------------+--------------+
//                                   |
//                                   v
//                           P03_Engine_Iterate()
//                                   |
//                                   v
//                        Calculate Elapsed Time
//                          Clamp Elapsed Time
//                        Increment Frame Count
//                                   |
//                                   v
//                            BeforeFrameFunc()
//                                   |
//                                   v
//                        Accumulate Elapsed Time
//                                   |
//              +------------------->+
//              |                    |
//              |                    v
//              |         Enough Time Accumulated?
//              |                    |
//              |             +------+------+
//              |             |             |
//              |            Yes            No
//              |             |             |
//              |             v             |
//              |     Subtract Update       |
//              |         Duration          |
//              |             |             |
//              |             v             |
//              |     Increment Update      |
//              |          Count            |
//              |             |             |
//              |             v             |
//              |     BeforeUpdateFunc()    |
//              |             |             |
//              |             v             |
//              |      AfterUpdateFunc()    |
//              |             |             |
//              +-------------+             |
//                                          |
//                                          v
//                                   AfterFrameFunc()
//                                          |
//                                          v
//                                    Still Running?
//                                          |
//                             +------------+------------+
//                             |                         |
//                            Yes                        No
//                             |                         |
//                             v                         v
//                    Schedule Next Frame       P03_Engine_Shutdown()
//                             |                         |
//                  +----------+----------+              v
//                  |                     |      ShutdownCleanupFunc()
//              <Windows>          <WebAssembly>
//                  |                     |
//           Frame Rate Limit      Return to Browser
//                  |                     |
//                  +----------+----------+
//                             |
//                             v
//                    P03_Engine_Iterate()
// 
// ============================================================================
//                           TIMING BEHAVIOR
// ============================================================================
// 
//  A frame represents one iteration of the engine.
//  An update represents one fixed-duration simulation step.
// 
//  Each frame may contain zero, one, or multiple updates depending on
//  the elapsed time and the configured update rate.
// 
//  Example: 60 updates per second, 30 frames per second
// 
//      Frame 1           Frame 2           Frame 3
//  +-----------------+-----------------+-----------------+
//  | Update | Update | Update | Update | Update | Update |
//  +-----------------+-----------------+-----------------+
// 
//  Example: 30 updates per second, 60 frames per second
// 
//    Frame 1   Frame 2   Frame 3   Frame 4   Frame 5   Frame 6
//  +---------+---------+---------+---------+---------+---------+
//  |         | Update  |         | Update  |         | Update  |
//  +---------+---------+---------+---------+---------+---------+
// 
// ============================================================================
//                             CALLBACKS
// ============================================================================
// 
//  BeforeFrameFunc       Called once at the beginning of each frame.
//  BeforeUpdateFunc      Called at the beginning of each fixed update.
//  AfterUpdateFunc       Called at the end of each fixed update.
//  AfterFrameFunc        Called once at the end of each frame.
//  ShutdownCleanupFunc   Called during engine shutdown.
// 
//  All callbacks are optional.
// 
//  P03_Engine_Stop may be called from any callback to request shutdown.
//  The engine skips remaining frame activity when a stop is detected.
// 
//  On Windows, the engine controls frame scheduling and rate limiting.
//  On WebAssembly, the browser controls frame scheduling.

#include <stdbool.h>
#include <stdint.h>

typedef struct P03_Engine P03_Engine;

typedef struct P03_EngineCallbacks
{
    void (*BeforeFrameFunc)(P03_Engine* enginePtr);
    void (*BeforeUpdateFunc)(P03_Engine* enginePtr);
    void (*AfterUpdateFunc)(P03_Engine* enginePtr);
    void (*AfterFrameFunc)(P03_Engine* enginePtr);
    void (*ShutdownCleanupFunc)(P03_Engine* enginePtr);
} P03_EngineCallbacks;

typedef struct P03_EngineSettings
{
    unsigned int updateRate_Hz;
    unsigned int frameRate_fps;  // Windows only. Zero disables the limit.
    double maxElapsedTime_s;     // Seconds per frame.
} P03_EngineSettings;

struct P03_Engine
{
    P03_EngineSettings settings;
    P03_EngineCallbacks callbacks;
    void* sharedDataPtr;

    uint64_t frameCount;
    uint64_t updateCount;
    uint64_t lastFrame_ns;

    double updateDuration_s;
    double accumulatedTime_s;

    bool running;
};

bool P03_Engine_Initialize(P03_Engine* enginePtr,
                           const P03_EngineSettings* settingsPtr);

// Run handles shutdown. On the web, engine and shared data must outlive main.
void P03_Engine_Run(P03_Engine* enginePtr);

// Manual callers control frame pacing and call Shutdown when finished.
bool P03_Engine_Iterate(P03_Engine* enginePtr);

void P03_Engine_Stop(P03_Engine* enginePtr);
void P03_Engine_Shutdown(P03_Engine* enginePtr);
