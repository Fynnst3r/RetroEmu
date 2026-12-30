#include <SDL.h>
#include "MemoryMap.hpp"

// int main()
// {
//     if (SDL_Init(SDL_INIT_VIDEO) < 0)
//     {
//         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
//         return 1;
//     }

//     SDL_Window *window = SDL_CreateWindow(
//         "Test", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1024, 1024, SDL_WINDOW_SHOWN
//     );

//     if (window == nullptr)
//     {
//         SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Window creation failed: %s", SDL_GetError());
//         SDL_Quit();
//         return 1;
//     }

//     while (true)
//     {
//         SDL_Event event;
//         SDL_PollEvent(&event);
//         if (event.type == SDL_QUIT) break;
//     }

//     SDL_DestroyWindow(window);
//     SDL_Quit();

//     return 0;
// }

int main(int ac, char *av[])
{
    if (ac < 2) return 1;

    MemoryMap::create(av[1]);

    MemoryMap::destroy();
}
