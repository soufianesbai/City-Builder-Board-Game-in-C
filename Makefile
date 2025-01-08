MAX_X ?= 4
MAX_Y ?= 4
NUM_RESOURCES ?= 5
BOURGADE_FLAGS = -DMAX_X=$(MAX_X) -DMAX_Y=$(MAX_Y) -DNUM_RESOURCES=$(NUM_RESOURCES)
CFLAGS = -Wall -Wextra -std=c99 -g3 $(BOURGADE_FLAGS) -I src
CC = gcc
EXECUTABLES = project color resource position building worker player board test_all

all: project

%.o: src/%.c
	$(CC) -c $(CFLAGS) $< -o $@

project:
	$(CC) $(CFLAGS) -D_POSIX_C_SOURCE=200809L -c src/project.c
	$(CC) $(CFLAGS) -c src/color.c
	$(CC) $(CFLAGS) -c src/position.c
	$(CC) $(CFLAGS) -c src/resource.c
	$(CC) $(CFLAGS) -c src/worker.c
	$(CC) $(CFLAGS) -c src/building.c
	$(CC) $(CFLAGS) -c src/player.c
	$(CC) $(CFLAGS) -c src/board.c
	$(CC) $(CFLAGS) -o project project.o color.o position.o resource.o worker.o building.o player.o board.o

clean:
	@rm -f $(EXECUTABLES) *.o *~ src/*~ test/*~ src/*.o

project.o: src/project.c

.PHONY: all clean test

test:
	$(CC) $(CFLAGS) -c src/color.c
	$(CC) $(CFLAGS) -c src/position.c
	$(CC) $(CFLAGS) -c src/resource.c
	$(CC) $(CFLAGS) -c src/worker.c
	$(CC) $(CFLAGS) -c src/building.c
	$(CC) $(CFLAGS) -c src/player.c
	$(CC) $(CFLAGS) -c src/board.c
	$(CC) $(CFLAGS) -c test/test_worker.c
	$(CC) $(CFLAGS) -c test/test_building.c
	$(CC) $(CFLAGS) -c test/test_player.c
	$(CC) $(CFLAGS) -c test/test_board.c
	$(CC) $(CFLAGS) -c test/test.c -Isrc
	$(CC) $(CFLAGS) -c test/test_achievement1.c -Isrc
	$(CC) $(CFLAGS) -c test/test_achievement2.c -Isrc
	$(CC) $(CFLAGS) -o test_all test.o test_worker.o test_building.o test_player.o test_board.o test_achievement1.o test_achievement2.o color.o position.o resource.o worker.o building.o player.o board.o
