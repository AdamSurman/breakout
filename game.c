#include "game.h"
#include "game_loop.h"
#include "sdl_stuff.h"
#include "globals.h"
#include <stdio.h>
#include <stdlib.h>

// brick layout size = 18 * 6 = 108
#define BRICKS_ON_X 18
#define BRICKS_ON_Y 6
#define LAYOUT_SIZE 108

SDL_Rect separation_line = { 0, 70, 360, 5};

extern void (*screen)();

unsigned long score = 0;
unsigned char level = 0;
unsigned char lives = 0;
unsigned char * bricks = 0;

float ball_x;
float ball_y;
float ball_v_x;
float ball_v_y;
int paddle_x;

int highscore_no = 0;
char playername[4] = "";
bool inputting_text = false;

// +--> x
// |
// V
// 
// y

void start_game() {
	highscore_no = 0;
	score = 0;
	level = 1;
	lives = 3;
	if (bricks) { free(bricks); bricks = NULL; }
	bricks = load_level(level);
	screen = game;
	ball_v_x = 0;
	ball_v_y = 0;
}

void game() {
	//
	//	Render lives, level and score
	//
	sdl_render_text("LIVES", font16, silver, 12, 12);
	sdl_render_text("LEVEL", font16, silver, 92, 12);
	sdl_render_text("SCORE", font16, silver, 172, 12);
	char s_lives[4] = { 0 };
	char s_level[4] = { 0 };
	char s_score[22] = { 0 };
	snprintf(s_lives, 4, "%d", lives);
	snprintf(s_level, 4, "%d", level);
	snprintf(s_score, 22, "%ld", score);
	sdl_render_text(s_lives, font16, silver, 12, 40);
	sdl_render_text(s_level, font16, silver, 92, 40);
	sdl_render_text(s_score, font16, silver, 172, 40);

	//
	//	Render line for separation
	//
	SDL_SetRenderDrawColor(renderer, silver.r, silver.g, silver.b, silver.a);
	SDL_RenderFillRect(renderer, &separation_line);	

	//
	//	Render bricks
	//
	for (int i = 0; i < BRICKS_ON_Y; i++) {
		for (int j = 0; j < BRICKS_ON_X; j++) {
			if (bricks[i * BRICKS_ON_X + j]) {
				sdl_render_image(block[bricks[i * BRICKS_ON_X + j] - 1], 20 * j, 145 + 10 * i, 20, 10);
			}
		}
	}

	//
	//	Render the paddle
	//
	if (mouse_x > 20 && mouse_x < 340) paddle_x = mouse_x;
	else if (mouse_x < 20) paddle_x = 20;
	else if (mouse_x > 340) paddle_x = 340;
	sdl_render_image(paddle, paddle_x - 20 , 325, 40, 5);

	//
	//	THE BALL
	//

	// Movement
	if (ball_v_y == 0) {
		ball_x = paddle_x;
		ball_y = 300;
		if (rmb_down) ball_v_y = 1;
	} else {
		ball_x += ball_v_x;
		ball_y += ball_v_y;

		// Collision
		if (ball_v_y > 0) collision_detect_down();
		if (!bricks) return;
		else collision_detect_up();
		if (ball_v_x > 0) collision_detect_right();
		else collision_detect_left();
	}

	// Render
	sdl_render_image(ball, ball_x - 4, ball_y - 4, 8, 8);

	// Listen for game pause
	if (key_esc_down) screen = pause;
	return;
}

void collision_detect_down() {
	if (ball_y > 350) {lose_life(); return;}

	// Collision for the paddle
	if (ball_y > 321 && ball_y < 325 && ball_x > paddle_x - 24 && ball_x < paddle_x + 24) {
		float direction = (ball_x - paddle_x) / (float)30;
		ball_v_x = 2 * direction;
		if (direction < 0) direction *= -1;
		ball_v_y = 2 * -(1 - direction);
	}

	// Collision for the bricks
	for (int i = 0; i < BRICKS_ON_Y; i++) {
		for (int j = 0; j < BRICKS_ON_X; j++) {
			if (bricks[i * BRICKS_ON_X + j]) {
				if (ball_y > 141 + 10 * i && ball_y < 145 + 10 * i && ball_x > 20 * j - 2 && ball_x < 20 * j + 22) {
					break_brick(i * BRICKS_ON_X + j, 1);
					return;
				}
			}
		}
	}

	return;
}

void collision_detect_up() {
	if (ball_y < 79) ball_v_y *= -1;

	for (int i = 0; i < BRICKS_ON_Y; i++) {
		for (int j = 0; j < BRICKS_ON_X; j++) {
			if (bricks[i * BRICKS_ON_X + j]) {
				if (ball_y < 159 + 10 * i && ball_y > 155 + 10 * i && ball_x > 20 * j - 2 && ball_x < 20 * j + 22) {
					break_brick(i * BRICKS_ON_X + j, 1);
					return;
				}
			}
		}
	}

	return;
}

void collision_detect_right() {
	if (ball_x > 356) ball_v_x *= -1;

	for (int i = 0; i < BRICKS_ON_Y; i++) {
		for (int j = 0; j < BRICKS_ON_X; j++) {
			if (bricks[i * BRICKS_ON_X + j]) {
				if (ball_x > 20 * j - 4 && ball_x < 20 * j && ball_y > 143 + 10 * i && ball_y < 157 + 10 * i) {
					break_brick(i * BRICKS_ON_X + j, 0);
					return;
				}
			}
		}
	}

	return;
}

void collision_detect_left() {
	if (ball_x < 4) ball_v_x *= -1;

	for (int i = 0; i < BRICKS_ON_Y; i++) {
		for (int j = 0; j < BRICKS_ON_X; j++) {
			if (bricks[i * BRICKS_ON_X + j]) {
				if (ball_x < 20 * j + 24 && ball_x > 20 * j + 20 && ball_y > 143 + 10 * i && ball_y < 157 + 10 * i) {
					break_brick(i * BRICKS_ON_X + j, 0);
					return;
				}
			}
		}
	}

	return;
}

void break_brick(int index, char direction) {
	bricks[index]--;
	if (direction) ball_v_y *= -1;
	else ball_v_x *= -1;
	score++;
	for (int i = 0; i < BRICKS_ON_Y; i++) {
		for (int j = 0; j < BRICKS_ON_X; j++) {
			if (bricks[i * BRICKS_ON_X + j]) {
				return;
			}
		}
	}
	next_level();
	return;
}

void next_level() {
	score += 100;
	lives++;
	level++;
	free(bricks);
	bricks = load_level(level);
	ball_v_x = 0;
	ball_v_y = 0;	
}

void lose_life() {
	if (lives < 1) end_game();
	else {
		lives--;
		ball_v_x = 0;
		ball_v_y = 0;
	}
	return;
}

void end_game() {
	// Unload level
	free(bricks);
	bricks = NULL;
	
	// Check highscores
	for (int i = 0; i < 5; i++) if (score > records[i].score) {highscore_no = i + 1; break;}

	if (highscore_no) {
		SDL_StartTextInput();
		inputting_text = true;
		screen = insert_highscore;
		return;
	}

	screen = end_screen;
	return;
}

void insert_highscore() {
	sdl_render_text("WRITE YOUR NAME", font32, silver, 12, 12);
	if (playername[0])sdl_render_text(playername, font16, yellow, 12, 84);
	return;
}

void insert_score(int pos, char * name, unsigned long numbers) {
	char s_temp[4];
	unsigned long n_temp;
	for (int i = pos - 1; i < 5; i++) {
		strcpy(s_temp, records[i].name);
		n_temp = records[i].score;
		strcpy(records[i].name, name);
		records[i].score = numbers;
		strcpy(name, s_temp);
		numbers = n_temp;
	}
	return;
}

unsigned char * load_level(unsigned char lv_no) {
	char path[13] = "res/level/00";
	FILE * input = NULL;
	unsigned char * output = NULL;
	unsigned char * output_p = NULL;
	char line[109] = { 0 };
	int i = 0;
	
	while (!input) {
		snprintf(path + 10, 3, "%x", lv_no);
		input = fopen(path, "r");
		if (!lv_no && input) sdl_exit(EXIT_FAILURE, "Could not load any levels");
		lv_no--;
	}
	
	printf("Loading level %s\n", path);

	output = (unsigned char *)malloc(LAYOUT_SIZE);
	output_p = output;

	while (fgets(line, 109, input)) {
		for (i = 0; line[i] >= '0' && line[i] <= '9'; i++) {
			*output_p = line[i] - '0';
			output_p++;
			if (output_p == output + 109) goto end_load;
		}
	}

end_load:

	fclose(input);

	return output;
}

