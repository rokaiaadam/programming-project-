#include <stdio.h>
#include "common.h"
#include "menu.h"
#include "game.h"
#include "saveload.h"
#include "queries.h"
#include "input.h"
#ifdef _WIN32
#include <windows.h>
static void enableColors(void) {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | 0x0004);
}
#else
static void enableColors(void) { }
#endif
int main(void) {
    GameState g;
    enableColors();
    while (1) {
        clearScreen();
        int choice = getMainMenuChoice();
        if (choice == 1) {
            if (setupNewGame(&g, MODE_PVP)) playGame(&g);
            else pressEnterToContinue();
        } else if (choice == 2) {
            if (setupNewGame(&g, MODE_PVC)) playGame(&g);
            else pressEnterToContinue();
        } else if (choice == 3) {
            if (loadGameFromMenu(&g)) { pressEnterToContinue(); playGame(&g); }
            else pressEnterToContinue();
        } else if (choice == 4) {
            queryMenu();
        } else if (choice == 5) {
            showHowToPlay();
        } else {
            printf("\nThanks for playing. Goodbye!\n");
            return 0;
        }
    }
}
