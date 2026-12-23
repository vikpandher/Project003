#include "Application.h"

// -----------------------------------------------------------------------------
// SDL input collection
// -----------------------------------------------------------------------------

void P03_App_RecordInputEvent(
    P03_InputState* inputPtr,
    const SDL_Event* eventPtr)
{
    if (eventPtr->type == SDL_EVENT_KEY_DOWN && eventPtr->key.key == SDLK_P &&
        !eventPtr->key.repeat)
    {
        inputPtr->pausePressed = true;
    }

    // TODO
}

// -----------------------------------------------------------------------------
// Menu Systems
// -----------------------------------------------------------------------------

void P03_App_UpdateMenuInput(P03_Application* appPtr)
{
    if (appPtr->input.pausePressed)
    {
        appPtr->gameplayPaused = !appPtr->gameplayPaused;
        appPtr->input.pausePressed = false;
    }

    // TODO
}

void P03_App_UpdateMenu(P03_MenuState* menuPtr, double elapsedTime)
{
    (void)menuPtr;
    (void)elapsedTime;

    // TODO
}

void P03_App_UpdateMenuPhysics(
    P03_MenuState* menuPtr,
    double elapsedTime)
{
    (void)menuPtr;
    (void)elapsedTime;

    // TODO
}

// -----------------------------------------------------------------------------
// Gameplay Systems
// -----------------------------------------------------------------------------

void P03_App_UpdateGameplay(P03_GameplayState* gameplayPtr)
{
    (void)gameplayPtr;

    // TODO
}

void P03_App_UpdatePhysics(P03_GameplayState* gameplayPtr)
{
    (void)gameplayPtr;

    // TODO
}

void P03_App_SaveGameplaySnapshot(const P03_GameplayState* gameplayPtr)
{
    (void)gameplayPtr;

    // TODO
}

// -----------------------------------------------------------------------------
// Rendering
// -----------------------------------------------------------------------------

P03_MenuRenderSnapshot P03_App_MakeMenuRenderSnapshot(
    const P03_MenuState* menuPtr,
    bool gameplayPaused)
{
    (void)menuPtr;
    // TODO
    return (P03_MenuRenderSnapshot){gameplayPaused};
}

void P03_App_Render(
    SDL_Renderer* rendererPtr,
    const P03_MenuRenderSnapshot* menuSnapshotPtr)
{
    if (menuSnapshotPtr->gameplayPaused)
    {
        SDL_SetRenderDrawColor(rendererPtr, 95, 45, 35, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(rendererPtr, 25, 35, 55, 255);
    }
    SDL_RenderClear(rendererPtr);

    // TODO

    SDL_RenderPresent(rendererPtr);
}
