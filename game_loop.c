#include "game_loop.h"
#include "sdl_stuff.h"
#include "game.h"
#include "globals.h"
#include <stdbool.h>

void (*screen)() = start;

bool rmb_down = false;
bool key_1_down = false;
bool key_2_down = false;
bool key_3_down = false;
bool key_4_down = false;
bool key_esc_down = false;
int mouse_x = 0;
int mouse_y = 0;

record records[5];

extern unsigned long score;
extern bool inputting_text;

void game_loop() {
	SDL_Event event;

	while ( 1 ) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_QUIT) 
				sdl_exit(EXIT_SUCCESS, "Program exited without issues :)");
			if (event.type == SDL_KEYDOWN) {
				switch (event.key.keysym.sym) {
					case SDLK_1:
						key_1_down = true;
						break;
					case SDLK_2:
						key_2_down = true;
						break;
					case SDLK_3:
						key_3_down = true;
						break;
					case SDLK_4:
						key_4_down = true;
						break;
					case SDLK_ESCAPE:
						key_esc_down = true;
						break;
				}
			}
			if (inputting_text && (event.type == SDL_TEXTINPUT || event.type == SDL_KEYDOWN)) {
				if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_RETURN && strlen(playername) == 3) {
					insert_score(highscore_no, playername, score);
					playername[0] = 0;
					playername[1] = 0;
					playername[2] = 0;
					screen = end_screen;
					SDL_StopTextInput();
					inputting_text = false;
				}
				else if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_BACKSPACE && strlen(playername) > 0)
					playername[strlen(playername) - 1] = 0;
				else if (event.text.text[0] >= 'A' && event.text.text[0] <= 'Z' && !playername[2]) {
					strcat(playername, event.text.text);
				}
				else if (event.text.text[0] >= 'a' && event.text.text[0] <= 'z' && !playername[2]) {
					event.text.text[0] -= 'z' - 'Z';
					strcat(playername, event.text.text);
				}
			}
			if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
				rmb_down = true;
			if (event.type == SDL_MOUSEMOTION) {
				mouse_x = event.motion.x;
				mouse_y = event.motion.y;
			}
		}
		// Set renderer color to black
		SDL_SetRenderDrawColor(renderer, gray.r, gray.g, gray.b, gray.a);
		
		// Clear background
		SDL_RenderClear(renderer);

		// Call appropriate funcrion
		screen();

		// Render
		SDL_RenderPresent(renderer);

		// Reset values
		rmb_down = false;
		key_1_down = false;
		key_2_down = false;
		key_3_down = false;
		key_4_down = false;
		key_esc_down = false;

	}
	return;
}

void start() {
	// Render text
	sdl_render_text("START", font32, silver, 12, 12);
	sdl_render_text("1) Start game", font16, silver, 12, 84);
	sdl_render_text("2) High scores", font16, silver, 12, 112);
	sdl_render_text("3) Settings", font16, silver, 12, 140);
	sdl_render_text("4) Exit", font16, silver, 12, 168);

	// Listen for input
	if (key_1_down) start_game();
	if (key_2_down) screen = high_scores;
	if (key_3_down) screen = settings;
	if (key_4_down || key_esc_down) sdl_exit(EXIT_SUCCESS, "Program exited without issues :)");

	return;
}

void pause() {
	// Render text
	sdl_render_text("GAME PAUSED", font32, silver, 12, 12);
	sdl_render_text("1) Return to game", font16, silver, 12, 84);
	sdl_render_text("2) Return to menu", font16, silver, 12, 112);

	// Listen for input
	if (key_1_down || key_esc_down) screen = game;
	if (key_2_down) {free(bricks); bricks = NULL; screen = start;}

	return;
}

void end_screen() {
	sdl_render_text("GAME OVER", font32, silver, 12, 12);

	// Render winning text
	if (highscore_no == 1) sdl_render_text("NEW HIGH SCORE", font16, yellow, 12, 56);
	else if (highscore_no) sdl_render_text("Placed on leaderboard", font16, silver, 12, 56);

	// Render highscores
	for (int i = 0; i < 5; i++) {
		sdl_render_text(records[i].name, font16, silver, 12, 84 + 28 * i);
		char s_score[22];
		snprintf(s_score, 22, "%ld", records[i].score);
		sdl_render_text(s_score, font16, silver, 72, 84 + 28 * i);
	}

	// Render options
	sdl_render_text("1) Start new game", font16, silver, 12, 234);
	sdl_render_text("2) Return to menu", font16, silver, 12, 262);

	// Listen for input
	if (key_1_down) start_game();
	if (key_2_down || key_esc_down) screen = start;

	return;
}

void high_scores() {
	sdl_render_text("HIGH SCORES", font32, silver, 12, 12);

	// Render the scores as: TXT  11111
	for (int i = 0; i < 5; i++) {
		sdl_render_text(records[i].name, font16, silver, 12, 84 + 28 * i);
		char s_score[22];
		snprintf(s_score, 22, "%ld", records[i].score);
		sdl_render_text(s_score, font16, silver, 72, 84 + 28 * i);
	}

	sdl_render_text("Press ESC to go to menu", font16, silver, 12, 300);

	if (key_esc_down) screen = start;
	
	return;
}

void settings() {
	// Render text
	sdl_render_text("SETTINGS", font32, silver, 12, 12);
	sdl_render_text("Sorry I could't think of", font16, yellow, 12, 84);
	sdl_render_text("anything to put here", font16, yellow, 12, 112);
	sdl_render_text("1) Clear highscores", font16, silver, 12, 140);
	sdl_render_text("2) Return to menu", font16, silver, 12, 168);

	// Listen for input
	if (key_1_down) clear_highscores();
	if (key_2_down) screen = start;

	return;
}

void clear_highscores() {
	for (int i = 0; i < 5; i++) {
		strcpy(records[i].name, "XXX");
		records[i].score = 0;
	}
	printf("Highscores cleared\n");
	return;
}

