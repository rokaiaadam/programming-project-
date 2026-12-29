#include <stdio.h>
#include "history.h"
#include "board.h"

void clearHistory(History *h) {
    h->undoCount = 0;
    h->redoCount = 0;
}

void pushMove(History *h, int row, int col, char piece, int gain) {

    if (h->undoCount < ROWS * COLS) {
        Move m = {row, col, piece, gain};

        h->undoStack[h->undoCount] = m;
        h->undoCount++;
    }

    h->redoCount = 0;
}

static void addScore(GameState *g, char piece, int points) {

    if (piece == 'X')
        g->score1 += points;
    else
        g->score2 += points;
}

int undoMove(GameState *g, History *h) {

    int need = 1;

    if (g->mode == MODE_PVC)
        need = 2;

    if (h->undoCount < need) {
        printf("Error: there is no move to undo.\n");
        return 0;
    }

    for (int i = 0; i < need; i++) {

        Move m = h->undoStack[h->undoCount - 1];
        h->undoCount--;

        g->board[m.row][m.col] = ' ';
        addScore(g, m.piece, -m.gain);

        if (m.piece == 'X')
            g->turn = 1;
        else
            g->turn = 2;

        h->redoStack[h->redoCount] = m;
        h->redoCount++;
    }

    return 1;
}

int redoMove(GameState *g, History *h) {

    int need = 1;

    if (g->mode == MODE_PVC)
        need = 2;

    if (h->redoCount < need) {
        printf("Error: there is no move to redo.\n");
        return 0;
    }

    for (int i = 0; i < need; i++) {

        Move m = h->redoStack[h->redoCount - 1];
        h->redoCount--;

        g->board[m.row][m.col] = m.piece;
        addScore(g, m.piece, m.gain);

        if (m.piece == 'X')
            g->turn = 2;
        else
            g->turn = 1;

        h->undoStack[h->undoCount] = m;
        h->undoCount++;
    }

    return 1;
}

void restartGame(GameState *g, History *h) {

    initializeBoard(g->board);

    clearHistory(h);

    g->score1 = 0;
    g->score2 = 0;
    g->turn = 1;
}
