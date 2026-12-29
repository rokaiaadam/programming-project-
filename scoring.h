#ifndef SCORING_H
#define SCORING_H

#include "common.h"

int chainPoints(int len);

int scoreMove(char board[ROWS][COLS], int row, int col);

#endif
