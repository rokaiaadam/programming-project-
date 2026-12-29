#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "queries.h"
#include "records.h"
#include "input.h"
#include "player.h"

//helpers 

static int isComputerName(const char *name) {
    return strcmp(name, "Computer") == 0;
}

static int containsIgnoreCase(const char *hay, const char *needle) {
    size_t hl = strlen(hay), nl = strlen(needle);
    if (nl == 0 || nl > hl) return 0;
    for (size_t i = 0; i + nl <= hl; i++) {
        size_t j = 0;
        while (j < nl && tolower((unsigned char)hay[i + j]) == tolower((unsigned char)needle[j])) j++;
        if (j == nl) return 1;
    }
    return 0;
}

// Sorting
static void sortProfilesByScore(Profile *a, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int swap = 0;
            if (a[j].highScore < a[j + 1].highScore) swap = 1;
            else if (a[j].highScore == a[j + 1].highScore && a[j].wins < a[j + 1].wins) swap = 1;
            if (swap) { Profile t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; }
        }
    }
}

// newest first when newestFirst = 1, otherwise oldest first 
static void sortMatchesByTime(MatchRecord *a, int n, int newestFirst) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            int aLater = (a[j].key > a[j + 1].key) ||
                         (a[j].key == a[j + 1].key && a[j].seq > a[j + 1].seq);
            int swap = newestFirst ? !aLater : aLater;
            if (swap) { MatchRecord t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; }
        }
    }
}

static void printMatchRow(const MatchRecord *m) {
    printf("  #%-5d %s  %s  %s %d vs %s %d  -> %s\n", m->id, m->timestamp, m->mode,
           m->p1, m->score1, m->p2, m->score2, m->outcome);
}

static int daysInMonth(int month, int year) {
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) return 29;
    return days[month - 1];
}

// Strict DD/MM/YYYY check including real calendar dates. 
static int isValidDate(const char *s) {
    if (strlen(s) != 10 || s[2] != '/' || s[5] != '/') return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    int d = (s[0] - '0') * 10 + (s[1] - '0');
    int m = (s[3] - '0') * 10 + (s[4] - '0');
    int y = (s[6] - '0') * 1000 + (s[7] - '0') * 100 + (s[8] - '0') * 10 + (s[9] - '0');
    if (y < 1900 || y > 2100 || m < 1 || m > 12) return 0;
    return d >= 1 && d <= daysInMonth(m, y);
}

// queries

void printLeaderboard(void) {
    Profile *p;
    int n;
    if (!loadProfiles(&p, &n)) { printf("Error: out of memory.\n"); return; }
    if (n == 0) { printf("\nNo players registered yet.\n"); return; }

    sortProfilesByScore(p, n);
    printf("\n%s========== TOP PLAYERS LEADERBOARD ==========%s\n\n", COLOR_YELLOW, COLOR_RESET);
    printf("%-5s %-28s %-14s %-10s %s\n", "Rank", "Player Name", "Highest Score", "W - L - D", "Matches");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        char wld[24];
        snprintf(wld, sizeof wld, "%d - %d - %d", p[i].wins, p[i].losses, p[i].draws);
        printf("%-5d %-28s %-14d %-10s %d\n", i + 1, p[i].name, p[i].highScore, wld, p[i].matches);
    }
    free(p);
}

void printPlayerSearch(void) {
    char name[128];
    printf("\nEnter player name (full or part of it): ");
    if (!readLine(name, sizeof name)) { printf("Error: input is too long.\n"); return; }
    trimSpaces(name);
    if (name[0] == '\0') { printf("Error: name cannot be empty.\n"); return; }

    Profile *p;
    int pn;
    if (!loadProfiles(&p, &pn)) { printf("Error: out of memory.\n"); return; }
    MatchRecord *m;
    int mn;
    if (!loadMatches(&m, &mn)) { free(p); printf("Error: out of memory.\n"); return; }
    sortMatchesByTime(m, mn, 0);

    int found = 0;
    for (int i = 0; i < pn; i++) {
        if (!containsIgnoreCase(p[i].name, name)) continue;
        found++;
        printf("\n%s--- Player Profile ---%s\n", COLOR_BLUE, COLOR_RESET);
        printf("Name          : %s\n", p[i].name);
        printf("Age           : %d\n", p[i].age);
        printf("Highest Score : %d\n", p[i].highScore);
        printf("Matches Played: %d\n", p[i].matches);
        printf("Wins/Losses/Draws: %d / %d / %d\n", p[i].wins, p[i].losses, p[i].draws);

        printf("\nMatch history (oldest first):\n");
        int any = 0;
        for (int j = 0; j < mn; j++) {
            int isP1 = strcmp(m[j].p1, p[i].name) == 0;
            int isP2 = strcmp(m[j].p2, p[i].name) == 0;
            if (!isP1 && !isP2) continue;
            any = 1;
            int mine = isP1 ? m[j].score1 : m[j].score2;
            int theirs = isP1 ? m[j].score2 : m[j].score1;
            printf("  #%-5d %s  %s  vs %-20s  %d - %d  %s\n", m[j].id, m[j].timestamp,
                   m[j].mode, isP1 ? m[j].p2 : m[j].p1, mine, theirs,
                   mine > theirs ? "Win" : mine < theirs ? "Loss" : "Draw");
        }
        if (!any) printf("  (no matches found)\n");
    }
    if (!found) printf("\nNo player found matching \"%s\".\n", name);
    free(p);
    free(m);
}

void printHighestScore(void) {
    MatchRecord *m;
    int n;
    if (!loadMatches(&m, &n)) { printf("Error: out of memory.\n"); return; }

    int best = -1;
    for (int i = 0; i < n; i++) {
        if (!isComputerName(m[i].p1) && m[i].score1 > best) best = m[i].score1;
        if (!isComputerName(m[i].p2) && m[i].score2 > best) best = m[i].score2;
    }
    if (best < 0) { printf("\nNo matches recorded yet.\n"); free(m); return; }

    printf("\n%s=========== HIGHEST SCORE RECORD ===========%s\n\n", COLOR_YELLOW, COLOR_RESET);
    printf("Highest single-match score: %d\n\n", best);
    for (int i = 0; i < n; i++) {
        if (!isComputerName(m[i].p1) && m[i].score1 == best)
            printf("  %s | Game #%d | vs %s | %s\n", m[i].p1, m[i].id, m[i].p2, m[i].timestamp);
        if (!isComputerName(m[i].p2) && m[i].score2 == best)
            printf("  %s | Game #%d | vs %s | %s\n", m[i].p2, m[i].id, m[i].p1, m[i].timestamp);
    }
    free(m);
}

void printRecentMatches(void) {
    MatchRecord *m;
    int n;
    if (!loadMatches(&m, &n)) { printf("Error: out of memory.\n"); return; }
    if (n == 0) { printf("\nNo matches recorded yet.\n"); free(m); return; }

    sortMatchesByTime(m, n, 1);
    printf("\n%s=========== LAST 5 MATCHES (newest first) ===========%s\n\n", COLOR_YELLOW, COLOR_RESET);
    for (int i = 0; i < n && i < 5; i++) printMatchRow(&m[i]);
    free(m);
}

void printMatchesByDate(void) {
    char date[64];
    while (1) {
        printf("\nEnter date (DD/MM/YYYY): ");
        if (!readLine(date, sizeof date)) { printf("Error: input is too long.\n"); continue; }
        trimSpaces(date);
        if (isValidDate(date)) break;
        printf("Error: invalid date. Use the format DD/MM/YYYY (for example 26/12/2026).\n");
    }

    MatchRecord *m;
    int n;
    if (!loadMatches(&m, &n)) { printf("Error: out of memory.\n"); return; }
    sortMatchesByTime(m, n, 1);

    printf("\n%s=========== MATCHES ON %s ===========%s\n\n", COLOR_YELLOW, date, COLOR_RESET);
    int any = 0;
    for (int i = 0; i < n; i++) {
        if (strncmp(m[i].timestamp, date, 10) == 0) {
            printMatchRow(&m[i]);
            any = 1;
        }
    }
    if (!any) printf("  No matches were played on this date.\n");
    free(m);
}

void queryMenu(void) {
    while (1) {
        printf("\n%s======= LEADERBOARD & MATCH HISTORY =======%s\n\n", COLOR_YELLOW, COLOR_RESET);
        printf("  [1] Top Players Leaderboard\n");
        printf("  [2] Search by Player Name\n");
        printf("  [3] Highest Score Record\n");
        printf("  [4] Recent Matches (last 5)\n");
        printf("  [5] Filter Matches by Date\n");
        printf("  [6] Back to Main Menu\n\n");

        int choice = readInt("Select an option [1-6]: ", 1, 6);
        if (choice == 6) return;
        if (choice == 1) printLeaderboard();
        else if (choice == 2) printPlayerSearch();
        else if (choice == 3) printHighestScore();
        else if (choice == 4) printRecentMatches();
        else printMatchesByDate();
        pressEnterToContinue();
    }
}
