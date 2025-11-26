#include "sdl_stuff.h"
#include "game_loop.h"
#include "globals.h"

int main() {
	sdl_start(window_title, WINDOW_WIDTH, WINDOW_HEIGHT);

	game_loop();

	sdl_exit(EXIT_FAILURE, "The code should not reach this point");
	return 0;
}
