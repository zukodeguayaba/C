// se usa SDL y standart input output
#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>

// estas son las dimensiones de la ventana, constantes
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

int main(int C, char *V[]) {
  // la ventana que renderizaremos
  SDL_Window *window = NULL;
  // la superficie contenida por la ventana
  SDL_Surface *screenSurface = NULL;

  // inicializar SDL
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    printf("SDL no puede inicializar! SDL_Error: %s\n", SDL_GetError());
  } else {
    // crear la ventana
    window = SDL_CreateWindow("SDL tutorial", SDL_WINDOWPOS_UNDEFINED,
                              SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH,
                              SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
      printf("la ventana no se pudo crear carnal! SDL_Error: %s\n",
             SDL_GetError());
    } else {
      // obtener la superficie de la ventana
      screenSurface = SDL_GetWindowSurface(window);

      // rellenar la superficie con blanco
      SDL_FillRect(screenSurface, NULL,
                   SDL_MapRGB(screenSurface->format, 0x0, 0x0, 0x0));

      // actualizar la superficie
      SDL_UpdateWindowSurface(window);

      // hack para que la ventana se quede por encima
      SDL_Event e;
      bool quit = false;
      while (quit == false) {
        while (SDL_PollEvent(&e)) {
          if (e.type == SDL_QUIT)
            quit = true;
        }
      }
    }
  }
  // destruir la ventana
  SDL_DestroyWindow(window);

  // quitar subsistemas de SDL
  SDL_Quit();

  return 0;
}
