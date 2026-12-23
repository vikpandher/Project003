#define SDL_MAIN_USE_CALLBACKS 1
#include "Application.h"
#include <SDL3/SDL_main.h>

// Called once when the application starts.
SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv)
{
    (void)argc;
    (void)argv;

    // SDL callbacks share this object until SDL_AppQuit frees it.
    P03_Application* appPtr = SDL_calloc(1, sizeof(*appPtr));
    if (appPtr == NULL)
    {
        SDL_Log("P03_Application allocation failed");
        return SDL_APP_FAILURE;
    }

    *appstate = appPtr;

    SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("Project003", 480, 360,
                                    SDL_WINDOW_RESIZABLE,
                                    &appPtr->window, &appPtr->renderer))
    {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_SetRenderVSync(appPtr->renderer, 1))
    {
        SDL_Log("VSync failed: %s", SDL_GetError());
    }
    appPtr->lastIteration = SDL_GetTicksNS();
    return SDL_APP_CONTINUE;
}

// Called whenever SDL receives an event (keyboard, mouse, window resize, etc.).
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
    if (event->type == SDL_EVENT_QUIT)
    {
        return SDL_APP_SUCCESS;
    }

    P03_Application* appPtr = appstate;
    P03_App_RecordInputEvent(&appPtr->input, event);
    return SDL_APP_CONTINUE;
}

// Called repeatedly by SDL while the application is running.
SDL_AppResult SDL_AppIterate(void* appstate)
{
    const double GAMEPLAY_TICK_DURATION = 1.0 / 60.0;
    const double MENU_TICK_DURATION = 1.0 / 60.0;
    const double MAX_ELAPSED_TIME = 0.25;

    P03_Application* appPtr = appstate;

    const uint64_t now = SDL_GetTicksNS();
    double elapsedTime = (now - appPtr->lastIteration) / 1.0e9;
    appPtr->lastIteration = now;

    // Avoid a huge catch-up loop when returning to a backgrounded tab.
    if (elapsedTime > MAX_ELAPSED_TIME)
    {
        elapsedTime = MAX_ELAPSED_TIME;
    }

    // Pause controls must work even when both simulations are paused.
    const bool wasGameplayPaused = appPtr->gameplayPaused;
    const bool wasMenuPaused = appPtr->menuPaused;
    P03_App_UpdateMenuInput(appPtr);

    // Discard paused time, including the iteration that resumes each loop.
    if (appPtr->menuPaused || wasMenuPaused)
    {
        appPtr->menuAccumulatedTime = 0.0;
    }
    else
    {
        appPtr->menuAccumulatedTime += elapsedTime;

        while (appPtr->menuAccumulatedTime >= MENU_TICK_DURATION)
        {
            P03_App_UpdateMenu(&appPtr->menu, MENU_TICK_DURATION);
            P03_App_UpdateMenuPhysics(&appPtr->menu, MENU_TICK_DURATION);
            appPtr->menu.tick += 1;

            appPtr->menuAccumulatedTime -= MENU_TICK_DURATION;
        }
    }

    if (appPtr->gameplayPaused || wasGameplayPaused)
    {
        appPtr->gameplayAccumulatedTime = 0.0;
    }
    else
    {
        appPtr->gameplayAccumulatedTime += elapsedTime;

        // Zero ticks if early; multiple ticks if the simulation is behind.
        while (appPtr->gameplayAccumulatedTime >= GAMEPLAY_TICK_DURATION)
        {
            P03_App_UpdateGameplay(&appPtr->gameplay);
            P03_App_UpdatePhysics(&appPtr->gameplay);
            appPtr->gameplay.tick += 1;
            P03_App_SaveGameplaySnapshot(&appPtr->gameplay);

            appPtr->gameplayAccumulatedTime -= GAMEPLAY_TICK_DURATION;
        }
    }

    appPtr->menuRender =
        P03_App_MakeMenuRenderSnapshot(&appPtr->menu,
                                               appPtr->gameplayPaused);
    P03_App_Render(appPtr->renderer, &appPtr->menuRender);

    return SDL_APP_CONTINUE;
}

// Called once when the application is shutting down.
void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
    (void)result;

    P03_Application* appPtr = appstate;
    if (appPtr != NULL)
    {
        if (appPtr->renderer != NULL)
        {
            SDL_DestroyRenderer(appPtr->renderer);
            appPtr->renderer = NULL;
        }

        if (appPtr->window != NULL)
        {
            SDL_DestroyWindow(appPtr->window);
            appPtr->window = NULL;
        }

        SDL_free(appPtr);
    }
}
