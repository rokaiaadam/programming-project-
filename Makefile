CC = gcc
CFLAGS = -Wall -Wextra -std=c99
SRC = main.c board.c game.c scoring.c history.c menu.c player.c input.c saveload.c records.c queries.c
connect4: $(SRC)
	$(CC) $(CFLAGS) -o connect4 $(SRC)
clean:
	rm -f connect4
