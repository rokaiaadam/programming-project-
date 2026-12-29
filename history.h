#ifndef HISTORY_H
#define HISTORY_H

#include "common.h"

typedef struct {
int row; 
int col;
char piece;
int gain;
} Move;

typedef struct {
    Move undoStack[ROWS * COLS];
    int undoCount;

    Move redoStack[ROWS * COLS];
    int redoCount;
} History;

void clearHistory(History *h);

void pushMove(History *h, int row, int col, char piece, int gain);

int undoMove(GameState *g, History *h);

int redoMove(GameState *g, History *h);

void restartGame(GameState *g, History *h);

#endif
