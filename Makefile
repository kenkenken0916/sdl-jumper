CC=gcc
CFLAGS=`sdl2-config --cflags` -O2 -Wall
LIBS=`sdl2-config --libs` -lSDL2_image

all: sdl-jumper

sdl-jumper: src/hw0307.c
	$(CC) $(CFLAGS) -o sdl-jumper src/hw0307.c $(LIBS)

clean:
	rm -f sdl-jumper
