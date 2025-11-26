#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sdl_stuff.h"
#include "game_loop.h"
#include "globals.h"

SDL_Window * window = NULL;
SDL_Renderer * renderer = NULL;

TTF_Font * font16 = NULL;
TTF_Font * font32 = NULL;

SDL_Texture * ball = NULL;
SDL_Texture * block[9] = { NULL };
SDL_Texture * paddle = NULL;

extern unsigned char * bricks;

void sdl_start(char * title, int width, int height) {
	//
	//	Initialize SDL
	//
	printf("Initializing SDL...");
	if (SDL_Init(SDL_INIT_VIDEO)) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not intialize SDL");
	}
	printf("\e[32mOK\e[0m\n");

	//
	//	Initialize SDL_ttf
	//
	printf("Initializing SDL_ttf...");
	if (TTF_Init()) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not initialize SDL_ttf");
	}
	printf("\e[32mOK\e[0m\n");

	//
	//	Initailize SDL_image
	//
	printf("Initializing SDL_image...");
	if (IMG_Init(0)) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not initialize SDL_image");
	}
	printf("\e[32mOK\e[0m\n");

	//
	//	Create window
	//
	printf("Creating window %s with width of %dpx and height of %dpx...", title, width, height);
	window = SDL_CreateWindow(
			title,
			SDL_WINDOWPOS_UNDEFINED,
			SDL_WINDOWPOS_UNDEFINED,
			width,
			height,
			SDL_WINDOW_SHOWN
			);

	if (!window) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not create window");
	}
	printf("\e[32mOK\e[0m\n");


	//
	//	Create renderer
	//
	printf("Creating renderer...");
	renderer = SDL_CreateRenderer(
			window,
			-1,
			SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
			);

	if (!renderer) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not create renderer");
	}
	printf("\e[32mOK\e[0m\n");

	//
	//	Load font
	//
	printf("Loading font %s...", font_path);
	font16 = TTF_OpenFont(font_path, 16);
	font32 = TTF_OpenFont(font_path, 32);
	if (!font16 && !font32) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not load font");
	}
	printf("\e[32mOK\e[0m\n");

	//
	//	Load textures
	//
	printf("Loading textures...\n");
	SDL_Surface * surface;

	// Ball

	printf("res/texture/ball.tga...");
	surface = IMG_Load("res/texture/ball.tga");
	ball = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	if (!ball) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not load image res/texture/ball.tga");
	}
	printf("\e[32mOK\e[0m\n");

	// Bricks

	for (int i = 1; i < 10; i++) {
		char img_path[50] = { 0 };
		snprintf(img_path, 50, "res/texture/block%d.tga", i);
		printf("%s...", img_path);
		surface = IMG_Load(img_path);
		block[i - 1] = SDL_CreateTextureFromSurface(renderer, surface);
		SDL_FreeSurface(surface);
		if (!block[i - 1]) {
			printf("\e[31mERROR\e[0m\n");
			char error_string[50] = "Could not load image ";
			strcat(error_string, img_path);
			sdl_exit(EXIT_FAILURE, error_string);
		}
		printf("\e[32mOK\e[0m\n");
	}

	// Paddle

	printf("res/texture/paddle.tga...");
	surface = IMG_Load("res/texture/paddle.tga");
	paddle = SDL_CreateTextureFromSurface(renderer, surface);
	SDL_FreeSurface(surface);
	if (!paddle) {
		printf("\e[31mERROR\e[0m\n");
		sdl_exit(EXIT_FAILURE, "Could not load image res/texture/paddle.tga");
	}
	printf("\e[32mOK\e[0m\n");
	printf("All textures loaded successfully\n");

	//
	//	Load highscores
	//
	char path[15] = "res/.highscore";
	FILE * input = NULL;
	char line[50] = { 0 };

	input = fopen(path, "r");
	if (!input) sdl_exit(EXIT_FAILURE, "Could not find res/.highscores");

	int i = 0;

	while(fgets(line, 50, input)) {
		strcpy(records[i].name, strtok(line, " \n"));
		records[i].score = atoi(strtok(NULL, " \n"));
		i++;
	}

	fclose(input);

	printf("Initalization complete\n");

	return;
}

void sdl_render_text(char * string, TTF_Font * font, SDL_Color color, int x, int y) {
	SDL_Surface * text;

	// Render text onto surface
	text = TTF_RenderText_Solid(font, string, color);
	if (!text) {
		char err_text[100] = "Failed to render text ";
		strcat(err_text, string);
		sdl_exit(EXIT_FAILURE, err_text);
	}

	SDL_Texture * texture;
	SDL_Rect dest = {x, y, text->w, text->h};

	// Project surface with text onto screen
	texture = SDL_CreateTextureFromSurface(renderer, text);
	SDL_RenderCopy(renderer, texture, NULL, &dest);

	// Free memory
	SDL_DestroyTexture(texture);
	SDL_FreeSurface(text);

	return;
}

void sdl_render_image(SDL_Texture * texture, int x, int y, int w, int h) {
	// Load destination
	SDL_Rect dest = {x, y, w, h};

	// Project surface with text onto screen
	SDL_RenderCopy(renderer, texture, NULL, &dest);

	return;
}

void sdl_exit(int errorcode, char * text) {
	// Free basic sdl stuff
	if (renderer) SDL_DestroyRenderer(renderer);
	if (window) SDL_DestroyWindow(window);

	// Free font
	if (font16) TTF_CloseFont(font16);
	if (font32) TTF_CloseFont(font32);

	// Free textures
	if (ball) SDL_DestroyTexture(ball);
	for (int i = 0; i < 8; i++) if (block[i]) SDL_DestroyTexture(block[i]);
	if (paddle) SDL_DestroyTexture(paddle);

	// Free loaded level layout
	if (bricks) free(bricks);

	// Save highscores
	if (!errorcode) {
		char s_num[22];
		FILE * path = fopen("res/.highscore", "w");
		for (int i = 0; i < 5; i++) {
			fputs(records[i].name, path);
			fputs(" ", path);
			snprintf(s_num, 22, "%ld", records[i].score);
			fputs(s_num, path);
			fputs("\n", path);
		}
		fclose(path);
	}

	// Print message (if errorcode =/= 0 than print message in red)
	printf(errorcode ? "\n\e[31m%s\e[0m\n" : "\n%s\n", text);

	// If errorcode =/= 0 print SDL error
	if (errorcode) fprintf(stderr, "SDL Error: %s\n\n", SDL_GetError());

	TTF_Quit();
	SDL_Quit();
	IMG_Quit();

	exit(errorcode);
	return;
}
