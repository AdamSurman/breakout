extern unsigned char * bricks;

extern int highscore_no;
extern char playername[4];

void start_game();

void game();

void collision_detect_down();

void collision_detect_up();

void collision_detect_right();

void collision_detect_left();

void break_brick(int index, char direction);

void next_level();

void lose_life();

void end_game();

void insert_highscore();

void insert_score(int pos, char * name, unsigned long numbers);

unsigned char * load_level(unsigned char lv_no);
