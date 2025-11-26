#include <stdbool.h>

typedef struct {
	char name[4];
	unsigned long score;
} record;

extern bool rmb_down;
extern bool key_1_down;
extern bool key_2_down;
extern bool key_3_down;
extern bool key_4_down;
extern bool key_esc_down;
extern int mouse_x;
extern int mouse_y;

extern record records[5];

void game_loop();

void start();

void pause();

void end_screen();

void high_scores();

void settings();

void clear_highscores();

