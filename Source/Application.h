#pragma once

#include <SDL3/SDL.h>

#include <chrono>
#include <cstdint>

namespace P003
{

struct InputState
{
    bool pausePressed = false;
};

struct GameplayInputFrame
{
};

struct GameplayState
{
    std::uint64_t tick = 0;
};

struct MenuState
{
    std::uint64_t tick = 0;
};

struct GameplayRenderSnapshot
{
};

struct MenuRenderSnapshot
{
    bool gameplayPaused = false;
};

struct Application
{
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    InputState input;
    GameplayState gameplay;
    MenuState menu;

    GameplayRenderSnapshot gameplayRender;
    MenuRenderSnapshot menuRender;

    std::chrono::steady_clock::time_point lastIteration =
        std::chrono::steady_clock::now();

    bool gameplayPaused = false;
    std::chrono::duration<double> gameplayAccumulatedTime{0.0};

    bool menuPaused = false;
    std::chrono::duration<double> menuAccumulatedTime{0.0};
};

// Input and menu systems.
void RecordInputEvent(InputState& input, const SDL_Event& event);
void UpdateMenuInput(Application& app);
void UpdateMenu(MenuState& menu, std::chrono::duration<double> elapsedTime);
void UpdateMenuPhysics(MenuState& menu,
                       std::chrono::duration<double> elapsedTime);

// Fixed-timestep gameplay systems.
GameplayInputFrame UpdateGameplayInput(InputState& input);
void UpdateGameplay(GameplayState& gameplay, const GameplayInputFrame& input);
void UpdatePhysics(GameplayState& gameplay);
void SaveGameplaySnapshot(const GameplayState& gameplay,
                          const GameplayInputFrame& input);

// Rendering based on snapshots rather than live simulation state.
GameplayRenderSnapshot MakeGameplayRenderSnapshot(
    const GameplayState& gameplay);
MenuRenderSnapshot MakeMenuRenderSnapshot(const MenuState& menu,
                                          bool gameplayPaused);
void Render(SDL_Renderer* renderer,
            const GameplayRenderSnapshot& gameplaySnapshot,
            const MenuRenderSnapshot& menuSnapshot);
}
