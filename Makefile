MAX_X ?= 4
MAX_Y ?= 3
NUM_RESOURCES ?= 5
BOURGADE_FLAGS = -DMAX_X=$(MAX_X) -DMAX_Y=$(MAX_Y) -DNUM_RESOURCES=$(NUM_RESOURCES)
CFLAGS = -Wall -Wextra -std=c99 -g3 $(BOURGADE_FLAGS) -I src

all: project

%.o: src/%.c
	$(CC) -c $(CFLAGS) $< -o $@

project: project.o
	$(CC) $(CFLAGS) project.o -o project
        gcc -c src/project.c
        gcc -c src/board.c
	gcc -c src/worker.c
	gcc -c src/position.c
	gcc -c src/building.c
	gcc -c src/resource.c
        gcc -o project project.o board.o worker.o building.o position.o resource.o

test:
	$(CC) $(CFLAGS) test_project.o -o test_project

clean:
	@rm -f project test_project *.o *~ src/*~ test/*~ src/*.o
	@rm -f color resource building position worker player board placement

project.o: src/project.c

.PHONY: all clean test

color:
	gcc -c src/color.c
	gcc -c src/test_color.c
	gcc -o color color.o test_color.o

resource:
	gcc -c src/resource.c
	gcc -c src/test_resource.c
	gcc -o resource resource.o test_resource.o

position:
	gcc -c src/position.c
	gcc -c src/test_position.c
	gcc -o position position.o test_position.o

building:
	gcc -c src/building.c
	gcc -c src/resource.c
	gcc -c src/position.c
	gcc -c src/test_building.c
	gcc -o building building.o resource.o test_building.o position.o

worker:
	gcc -c src/resource.c
	gcc -c src/position.c
	gcc -c src/worker.c
	gcc -c src/test_worker.c
	gcc -o worker resource.o worker.o test_worker.o position.o

player:
	gcc -c src/player.c
	gcc -c src/worker.c
	gcc -c src/building.c
	gcc -c src/resource.c
	gcc -c src/position.c
	gcc -c src/test_player.c
	gcc -o player player.o test_player.o resource.o building.o worker.o position.o

board:
	gcc -c src/board.c
	gcc -c src/position.c
	gcc -c src/worker.c
	gcc -c src/building.c
	gcc -c src/player.c
	gcc -c src/resource.c
	gcc -c src/placement.c
	gcc -c src/position.c
	gcc -c src/test_board.c
	gcc -o board board.o test_board.o position.o worker.o building.o player.o resource.o position.o

placement:
	gcc -c src/placement.c
	gcc -c src/test_placement.c
	gcc -c src/board.c
	gcc -c src/worker.c
	gcc -c src/position.c
	gcc -c src/building.c
	gcc -c src/resource.c
	gcc -o placement placement.o test_placement.o board.o worker.o building.o position.o resource.o


