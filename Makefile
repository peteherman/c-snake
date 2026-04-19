CC := gcc
snake: snake.c
	$(CC) -lncurses -o snake snake.c
