#include "scoring.h"

int chainPoints(int len) {
    if (len == 4)
        return 100;
    else if (len == 5)
        return 150;
    else if (len >= 6)
        return 200;
    else
        return 0;
}

int scoreMove(char board[ROWS][COLS], int row, int col) {

    int dr[4] = {0, 1, 1, 1};
    int dc[4] = {1, 0, 1, -1};

    char piece = board[row][col];
    int total = 0;

    if (piece == ' ')
        return 0;

    for (int d = 0; d < 4; d++) {

        int len = 1;

        for (int sign = -1; sign <= 1; sign += 2) {

            int r = row + sign * dr[d];
            int c = col + sign * dc[d];

            while (r >= 0 && r < ROWS &&
                   c >= 0 && c < COLS &&
                   board[r][c] == piece) {

                len++;

                r += sign * dr[d];
                c += sign * dc[d];
            }
        }

        total += chainPoints(len);
    }

    return total;
}
