#define SDL_MAIN_USE_CALLBACKS 1
#include "Application.h"
#include <SDL3/SDL_main.h>
#include <exception>

// Called once when the application starts.
SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv)
{
    (void)argc;
    (void)argv;

    try
    {
        // SDL callbacks share this object until SDL_AppQuit deletes it.
        P003::Application* app = new P003::Application{};
        *appstate = app;

        SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");

        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            SDL_Log("SDL_Init failed: %s", SDL_GetError());
            return SDL_APP_FAILURE;
        }

        if (!SDL_CreateWindowAndRenderer("Project003", 480, 360,
                                        SDL_WINDOW_RESIZABLE,
                                        &app->window, &app->renderer))
        {
            SDL_Log("Window creation failed: %s", SDL_GetError());
            return SDL_APP_FAILURE;
        }

        if (!SDL_SetRenderVSync(app->renderer, 1))
        {
            SDL_Log("VSync failed: %s", SDL_GetError());
        }
        app->lastIteration = std::chrono::steady_clock::now();
        return SDL_APP_CONTINUE;
    }
    catch (const std::exception& e)
    {
        SDL_Log("SDL_AppInit failed: %s", e.what());
        return SDL_APP_FAILURE;
    }
    catch (...)
    {
        SDL_Log("SDL_AppInit failed: unknown exception");
        return SDL_APP_FAILURE;
    }
}

// Called whenever SDL receives an event (keyboard, mouse, window resize, etc.).
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
    try
    {
        if (event->type == SDL_EVENT_QUIT)
        {
            return SDL_APP_SUCCESS;
        }

        P003::Application* app = static_cast<P003::Application*>(appstate);
        P003::RecordInputEvent(app->input, *event);
        return SDL_APP_CONTINUE;
    }
    catch (const std::exception& e)
    {
        SDL_Log("SDL_AppEvent failed: %s", e.what());
        return SDL_APP_FAILURE;
    }
    catch (...)
    {
        SDL_Log("SDL_AppEvent failed: unknown exception");
        return SDL_APP_FAILURE;
    }
}

// Called repeatedly by SDL while the application is running.
SDL_AppResult SDL_AppIterate(void* appstate)
{
    constexpr std::chrono::duration<double> GAMEPLAY_TICK_DURATION{1.0 / 60.0};
    constexpr std::chrono::duration<double> MENU_TICK_DURATION{1.0 / 60.0};
    constexpr std::chrono::duration<double> MAX_ELAPSED_TIME{0.25};

    try
    {
        P003::Application* app = static_cast<P003::Application*>(appstate);

        const std::chrono::steady_clock::time_point now =
            std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsedTime = now - app->lastIteration;
        app->lastIteration = now;

        // Avoid a huge catch-up loop when returning to a backgrounded tab.
        if (elapsedTime > MAX_ELAPSED_TIME)
        {
            elapsedTime = MAX_ELAPSED_TIME;
        }

        // Pause controls must work even when both simulations are paused.
        const bool wasGameplayPaused = app->gameplayPaused;
        const bool wasMenuPaused = app->menuPaused;
        P003::UpdateMenuInput(*app);

        // Discard paused time, including the iteration that resumes each loop.
        if (app->menuPaused || wasMenuPaused)
        {
            app->menuAccumulatedTime = std::chrono::duration<double>{0.0};
        }
        else
        {
            app->menuAccumulatedTime += elapsedTime;

            while (app->menuAccumulatedTime >= MENU_TICK_DURATION)
            {
                P003::UpdateMenu(app->menu, MENU_TICK_DURATION);
                P003::UpdateMenuPhysics(app->menu, MENU_TICK_DURATION);
                app->menu.tick += 1;

                app->menuAccumulatedTime -= MENU_TICK_DURATION;
            }
        }

        if (app->gameplayPaused || wasGameplayPaused)
        {
            app->gameplayAccumulatedTime = std::chrono::duration<double>{0.0};
        }
        else
        {
            app->gameplayAccumulatedTime += elapsedTime;

            // Zero ticks if early; multiple ticks if the simulation is behind.
            while (app->gameplayAccumulatedTime >= GAMEPLAY_TICK_DURATION)
            {
                const P003::GameplayInputFrame input =
                    P003::UpdateGameplayInput(app->input);
                P003::UpdateGameplay(app->gameplay, input);
                P003::UpdatePhysics(app->gameplay);
                app->gameplay.tick += 1;
                P003::SaveGameplaySnapshot(app->gameplay, input);

                app->gameplayAccumulatedTime -= GAMEPLAY_TICK_DURATION;
            }
        }

        app->gameplayRender = P003::MakeGameplayRenderSnapshot(app->gameplay);
        app->menuRender =
            P003::MakeMenuRenderSnapshot(app->menu, app->gameplayPaused);
        P003::Render(app->renderer, app->gameplayRender, app->menuRender);

        return SDL_APP_CONTINUE;
    }
    catch (const std::exception& e)
    {
        SDL_Log("SDL_AppIterate failed: %s", e.what());
        return SDL_APP_FAILURE;
    }
    catch (...)
    {
        SDL_Log("SDL_AppIterate failed: unknown exception");
        return SDL_APP_FAILURE;
    }
}

// Called once when the application is shutting down.
void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
    (void)result;

    try
    {
        P003::Application* app = static_cast<P003::Application*>(appstate);
        if (app != nullptr)
        {
            if (app->renderer != nullptr)
            {
                SDL_DestroyRenderer(app->renderer);
                app->renderer = nullptr;
            }

            if (app->window != nullptr)
            {
                SDL_DestroyWindow(app->window);
                app->window = nullptr;
            }

            delete app;
        }
    }
    catch (const std::exception& e)
    {
        SDL_Log("SDL_AppQuit failed: %s", e.what());
    }
    catch (...)
    {
        SDL_Log("SDL_AppQuit failed: unknown exception");
    }
}
