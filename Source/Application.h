#pragma once

#include <SDL3/SDL.h>

#include <stdbool.h>
#include <stdint.h>

typedef struct P03_InputState
{
    bool pausePressed;
} P03_InputState;

typedef struct P03_GameplayState
{
    uint64_t tick;
} P03_GameplayState;

typedef struct P03_MenuState
{
    uint64_t tick;
} P03_MenuState;

typedef struct P03_MenuRenderSnapshot
{
    bool gameplayPaused;
} P03_MenuRenderSnapshot;

typedef struct P03_Application
{
    SDL_Window* window;
    SDL_Renderer* renderer;

    P03_InputState input;
    P03_GameplayState gameplay;
    P03_MenuState menu;

    P03_MenuRenderSnapshot menuRender;

    uint64_t lastIteration;  // Nanoseconds. Accumulators use seconds.

    bool gameplayPaused;
    double gameplayAccumulatedTime;

    bool menuPaused;
    double menuAccumulatedTime;
} P03_Application;

// Input and menu systems.
void P03_App_RecordInputEvent(
    P03_InputState* inputPtr,
    const SDL_Event* eventPtr);
void P03_App_UpdateMenuInput(P03_Application* appPtr);
void P03_App_UpdateMenu(P03_MenuState* menuPtr, double elapsedTime);
void P03_App_UpdateMenuPhysics(
    P03_MenuState* menuPtr,
    double elapsedTime);

// Fixed-timestep gameplay systems.
void P03_App_UpdateGameplay(P03_GameplayState* gameplayPtr);
void P03_App_UpdatePhysics(P03_GameplayState* gameplayPtr);
void P03_App_SaveGameplaySnapshot(const P03_GameplayState* gameplayPtr);

// Rendering based on snapshots rather than live simulation state.
P03_MenuRenderSnapshot P03_App_MakeMenuRenderSnapshot(
    const P03_MenuState* menuPtr,
    bool gameplayPaused);
void P03_App_Render(
    SDL_Renderer* rendererPtr,
    const P03_MenuRenderSnapshot* menuSnapshotPtr);
