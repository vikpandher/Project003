#include "Application.h"

namespace P003
{
// -----------------------------------------------------------------------------
// SDL input collection
// -----------------------------------------------------------------------------

void RecordInputEvent(InputState& input, const SDL_Event& event)
{
    if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_P &&
        !event.key.repeat)
    {
        input.pausePressed = true;
    }

    // TODO
}

// -----------------------------------------------------------------------------
// Menu Systems
// -----------------------------------------------------------------------------

void UpdateMenuInput(Application& app)
{
    if (app.input.pausePressed)
    {
        app.gameplayPaused = !app.gameplayPaused;
        app.input.pausePressed = false;
    }

    // TODO
}

void UpdateMenu(MenuState& menu, std::chrono::duration<double> elapsedTime)
{
    (void)menu;
    (void)elapsedTime;

    // TODO
}

void UpdateMenuPhysics(MenuState& menu,
                       std::chrono::duration<double> elapsedTime)
{
    (void)menu;
    (void)elapsedTime;

    // TODO
}

// -----------------------------------------------------------------------------
// Gameplay Systems
// -----------------------------------------------------------------------------

GameplayInputFrame UpdateGameplayInput(InputState& input)
{
    (void)input;

    // TODO
    return {};
}

void UpdateGameplay(GameplayState& gameplay, const GameplayInputFrame& input)
{
    (void)gameplay;
    (void)input;

    // TODO
}

void UpdatePhysics(GameplayState& gameplay)
{
    (void)gameplay;

    // TODO
}

void SaveGameplaySnapshot(const GameplayState& gameplay,
                          const GameplayInputFrame& input)
{
    (void)gameplay;
    (void)input;

    // TODO
}

// -----------------------------------------------------------------------------
// Rendering
// -----------------------------------------------------------------------------

GameplayRenderSnapshot MakeGameplayRenderSnapshot(
    const GameplayState& gameplay)
{
    (void)gameplay;

    // TODO
    return {};
}

MenuRenderSnapshot MakeMenuRenderSnapshot(const MenuState& menu,
                                          bool gameplayPaused)
{
    (void)menu;
    // TODO
    return {gameplayPaused};
}

void Render(SDL_Renderer* renderer,
            const GameplayRenderSnapshot& gameplaySnapshot,
            const MenuRenderSnapshot& menuSnapshot)
{
    (void)gameplaySnapshot;
    if (menuSnapshot.gameplayPaused)
    {
        SDL_SetRenderDrawColor(renderer, 95, 45, 35, 255);
    }
    else
    {
        SDL_SetRenderDrawColor(renderer, 25, 35, 55, 255);
    }
    SDL_RenderClear(renderer);

    // TODO

    SDL_RenderPresent(renderer);
}
}
