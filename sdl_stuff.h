#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>

extern SDL_Window * window;
extern SDL_Renderer * renderer;

extern TTF_Font * font16;
extern TTF_Font * font32;

extern SDL_Texture * ball;
extern SDL_Texture * block[9];
extern SDL_Texture * paddle;

void sdl_start(char * title, int width, int height);

void sdl_render_text(char * text, TTF_Font * font, SDL_Color color, int x, int y);

void sdl_render_image(SDL_Texture * texture, int x, int y, int w, int h);

void sdl_exit(int errorcode, char * text);

