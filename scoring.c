#include "scoring.h"

static int inside(int r, int c) {
    return r >= 0 && r < ROWS && c >= 0 && c < COLS;
}

int chainPoints(int len) {
    if (len == 4) return 100;
    if (len == 5) return 150;
    if (len >= 6) return 200;
    return 0;
}

int scoreMove(char board[ROWS][COLS], int row, int col) {
   
    static const int dr[4] = {0, 1, 1, 1};
    static const int dc[4] = {1, 0, 1, -1};

    char piece = board[row][col];
    int total = 0;

    if (piece == ' ') return 0;

    for (int d = 0; d < 4; d++) {
        int len = 1;                         

        int r = row + dr[d], c = col + dc[d];
        while (inside(r, c) && board[r][c] == piece) {
            len++;
            r += dr[d];
            c += dc[d];
        }

        r = row - dr[d];
        c = col - dc[d];
        while (inside(r, c) && board[r][c] == piece) {
            len++;
            r -= dr[d];
            c -= dc[d];
        }

        total += chainPoints(len);
    }
    return total;
}
