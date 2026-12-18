#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_video.h>

#include <stdbool.h>
#include <stdio.h>

const int SCREEN_WIDTH = 1250;
const int SCREEN_HEIGHT = 720;

// la ventana que vamos a renderizar
SDL_Window *gWindow = NULL;

// La superficie que esta contenida por la ventana
SDL_Surface *gScreenSurface = NULL;

// La imagen que vamos a cargar y mostrar en la pantalla
SDL_Surface *gXOut = NULL;

//**************************************************************************************
// inicializa SDL y crea la ventana
bool init() {

  // Bandera de inicializacion
  bool success = true;

  // Inicializar SDL
  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    printf("SDL no se pudo inicializar! SDL_Error: %s\n", SDL_GetError());
    success = false;
  } else {
    // crear la ventana
    gWindow = SDL_CreateWindow("SDL tutorial", SDL_WINDOWPOS_UNDEFINED,
                               SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH,
                               SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (gWindow == NULL) {
      printf("la ventana no se pudo crear! SDL_Error: %s\n", SDL_GetError());
      success = false;
    } else {
      // obtener la superficie de la ventana
      gScreenSurface = SDL_GetWindowSurface(gWindow);
    }
  }

  return success;
}
//*********************************************************************************************

// Carga la informacion
bool loadMedia() {

  // bandera de carga con exito
  bool success = true;

  // cargar imagen splash
  gXOut = SDL_LoadBMP("03_event_driven_programming/x.bmp");
  if (gXOut == NULL) {
    printf("Unable to load image %s\n! SDL_Error: %s\n",
           "03_event_driven_programming/x.bmp", SDL_GetError());
    success = false;
  }

  return success;
}
//**********************************************************************************************

// Libera la informacion y apaga SDL
void cerrar() {

  // Desasignar la superficie
  SDL_FreeSurface(gXOut);
  gXOut = NULL;

  // Destruir ventana
  SDL_DestroyWindow(gWindow);
  gWindow = NULL;

  // quitar los subsistemas de SDL
  SDL_Quit();
}

int main(int C, char *V[]) {

  // iniciamos SDL y creamos la ventana
  if (!init()) {
    printf("Falla en inicializar!\n");
  } else {
    // Cargar la informacion
    if (!loadMedia()) {
      printf("Falla al cargar la informacion!\n");
    } else {
      // Bandera de Loop principal
      bool quit = false;

      // Manejador de eventos
      SDL_Event e;

      // while principal, mientras la aplicacion esta corriendo
      while (!quit) {

        // manejar eventos en la cola
        while (SDL_PollEvent(&e) != 0) {

          // el usuario requiere salir
          if (e.type == SDL_QUIT) {
            quit = true;
          }
        }

        // Aplicar la imagen
        SDL_BlitSurface(gXOut, NULL, gScreenSurface, NULL);

        // Actualizar la superficie
        SDL_UpdateWindowSurface(gWindow);
        SDL_Delay(16);
      }
    }
  }

  // Liberar los recursos y cerrar SDL
  cerrar();
  return 0;
}
