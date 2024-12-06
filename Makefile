MAX_X ?= 4
MAX_Y ?= 3
NUM_RESOURCES ?= 5
BOURGADE_FLAGS = -DMAX_X=$(MAX_X) -DMAX_Y=$(MAX_Y) -DNUM_RESOURCES=$(NUM_RESOURCES)
CFLAGS = -Wall -Wextra -std=c99 -g3 $(BOURGADE_FLAGS) -I src
CC = gcc
EXECUTABLES = project test_project color resource position building worker player board placement anas

all: project

%.o: src/%.c
	$(CC) -c $(CFLAGS) $< -o $@

project:
	$(CC) -c src/project.c
	$(CC) -c src/color.c
	$(CC) -c src/placement.c
	$(CC) -c src/player.c
	$(CC) -c src/board.c
	$(CC) -c src/worker.c
	$(CC) -c src/position.c
	$(CC) -c src/building.c
	$(CC) -c src/resource.c
	$(CC) -o project project.o color.o placement.o player.o board.o worker.o building.o position.o resource.o

test:
	$(CC) $(CFLAGS) test_project.o -o test_project

clean:
	@rm -f $(EXECUTABLES) *.o *~ src/*~ test/*~ src/*.o

project.o: src/project.c

.PHONY: all clean test

color:
	$(CC) -c src/color.c
	$(CC) -c test/test_color.c -Isrc
	$(CC) -o color color.o test_color.o

resource:
	$(CC) -c src/resource.c
	$(CC) -c test/test_resource.c -Isrc
	$(CC) -o resource resource.o test_resource.o

position:
	$(CC) -c src/position.c
	$(CC) -c test/test_position.c -Isrc
	$(CC) -o position position.o test_position.o

building:
	$(CC) -c src/building.c
	$(CC) -c src/resource.c
	$(CC) -c src/position.c
	$(CC) -c test/test_building.c -Isrc
	$(CC) -o building building.o resource.o test_building.o position.o

worker:
	$(CC) -c src/resource.c
	$(CC) -c src/position.c
	$(CC) -c src/worker.c
	$(CC) -c test/test_worker.c -Isrc
	$(CC) -o worker resource.o worker.o test_worker.o position.o

player:
	$(CC) -c src/player.c
	$(CC) -c src/worker.c
	$(CC) -c src/building.c
	$(CC) -c src/resource.c
	$(CC) -c src/position.c
	$(CC) -c test/test_player.c -Isrc
	$(CC) -o player player.o test_player.o resource.o building.o worker.o position.o

board:
	$(CC) -c src/board.c
	$(CC) -c src/position.c
	$(CC) -c src/worker.c
	$(CC) -c src/building.c
	$(CC) -c src/player.c
	$(CC) -c src/resource.c
	$(CC) -c src/placement.c
	$(CC) -c test/test_board.c -Isrc
	$(CC) -o board board.o test_board.o position.o worker.o building.o player.o resource.o 

placement:
	$(CC) -c src/placement.c
	$(CC) -c test/test_placement.c -Isrc
	$(CC) -c src/board.c
	$(CC) -c src/worker.c
	$(CC) -c src/position.c
	$(CC) -c src/building.c
	$(CC) -c src/resource.c
	$(CC) -o placement placement.o test_placement.o board.o worker.o building.o position.o resource.o

project_soufiane:
	$(CC) -c src/project_soufiane.c
	$(CC) -c src/color.c
	$(CC) -c src/player.c
	$(CC) -c src/board.c
	$(CC) -c src/worker.c
	$(CC) -c src/position.c
	$(CC) -c src/building.c
	$(CC) -c src/resource.c
	$(CC) -o soufiane project_soufiane.o color.o player.o board.o worker.o building.o position.o resource.o
anas :
	$(CC) -c src/projet_anas.c
	$(CC) -c src/color.c
	$(CC) -c src/player.c
	$(CC) -c src/board.c
	$(CC) -c src/worker.c
	$(CC) -c src/position.c
	$(CC) -c src/building.c
	$(CC) -c src/resource.c
	$(CC) -o anas projet_anas.o color.o  player.o board.o worker.o building.o position.o resource.o
