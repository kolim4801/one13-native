/* VM smoke test: SDL_VIDEODRIVER=dummy ./sdl_hello */
#include <SDL.h>
#include <stdio.h>
#include <sys/utsname.h>
int main(int argc, char **argv) {
  (void)argc; (void)argv;
  struct utsname u; uname(&u);
  if (SDL_Init(SDL_INIT_VIDEO) != 0) { fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return 1; }
  SDL_Window *w = SDL_CreateWindow("ja2 sdl hello", 0, 0, 640, 480, 0);
  if (!w) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); SDL_Quit(); return 2; }
  SDL_version v; SDL_GetVersion(&v);
  printf("OK arch=%s sizeof(wchar_t)=%zu SDL=%d.%d.%d driver=%s\n", u.machine, sizeof(wchar_t),
         v.major, v.minor, v.patch, SDL_GetCurrentVideoDriver());
  SDL_DestroyWindow(w); SDL_Quit(); return 0;
}
