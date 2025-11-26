breakout : main.o sdl_stuff.o game_loop.o game.o globals.o
	cc -o breakout main.o sdl_stuff.o game_loop.o game.o globals.o -l SDL2 -l SDL2_ttf -l SDL2_image

main.o : main.c sdl_stuff.h game_loop.h globals.h
	cc -c main.c

sdl_stuff.o : sdl_stuff.c sdl_stuff.h game_loop.h globals.h
	cc -c sdl_stuff.c

game_loop.o : game_loop.c game_loop.h sdl_stuff.h game.h globals.h
	cc -c game_loop.c

globals.o : globals.c globals.h sdl_stuff.h
	cc -c globals.c

game.o : game.c game.h sdl_stuff.h game_loop.h globals.h
	cc -c game.c

clean : 
	rm breakout main.o sdl_stuff.o game_loop.o game.o globals.o
