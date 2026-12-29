#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "records.h"
#include "player.h"

static void stripNewline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
}

/* Splits line at '|'. Returns the number of fields, or -1 if
   there are more than maxFields. */
static int splitFields(char *line, char *fields[], int maxFields) {
    int n = 0;
    char *p = line;
    fields[n++] = p;
    while (*p) {
        if (*p == '|') {
            *p = '\0';
            if (n >= maxFields) return -1;
            fields[n++] = p + 1;
        }
        p++;
    }
    return n;
}

static int toInt(const char *s, int *out) {
    char *end;
    long v = strtol(s, &end, 10);
    if (*s == '\0' || *end != '\0' || v < 0 || v > 1000000) return 0;
    *out = (int)v;
    return 1;
}

// profiles

int loadProfiles(Profile **out, int *count) {
    *out = NULL;
    *count = 0;

    FILE *f = fopen(PROFILE_FILE, "r");
    if (f == NULL) return 1;

    int cap = 0;
    char line[512];
    while (fgets(line, sizeof line, f) != NULL) {
        char *fields[8];
        Profile p;
        stripNewline(line);
        if (splitFields(line, fields, 8) != 7) continue;
        if (fields[0][0] == '\0' || strlen(fields[0]) >= MAX_FULL_NAME) continue;
        strcpy(p.name, fields[0]);
        if (!toInt(fields[1], &p.age) || !toInt(fields[2], &p.matches) ||
            !toInt(fields[3], &p.wins) || !toInt(fields[4], &p.losses) ||
            !toInt(fields[5], &p.draws) || !toInt(fields[6], &p.highScore)) continue;

        if (*count == cap) {
            cap = cap ? cap * 2 : 16;
            Profile *tmp = realloc(*out, (size_t)cap * sizeof(Profile));
            if (tmp == NULL) {
                free(*out);
                *out = NULL;
                *count = 0;
                fclose(f);
                return 0;
            }
            *out = tmp;
        }
        (*out)[(*count)++] = p;
    }
    fclose(f);
    return 1;
}

static int saveProfiles(Profile *arr, int count) {
    FILE *f = fopen(PROFILE_FILE, "w");
    if (f == NULL) return 0;
    for (int i = 0; i < count; i++) {
        fprintf(f, "%s|%d|%d|%d|%d|%d|%d\n", arr[i].name, arr[i].age, arr[i].matches,
                arr[i].wins, arr[i].losses, arr[i].draws, arr[i].highScore);
    }
    return fclose(f) == 0;
}

// result: 1 = win, 0 = draw, -1 = loss. Returns 0 if memory ran out. 
static int updateProfile(Profile **arr, int *count, const Player *p, int score, int result) {
    int idx = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp((*arr)[i].name, p->fullName) == 0) { idx = i; break; }
    }
    if (idx == -1) {
        Profile *tmp = realloc(*arr, (size_t)(*count + 1) * sizeof(Profile));
        if (tmp == NULL) return 0;
        *arr = tmp;
        idx = (*count)++;
        memset(&(*arr)[idx], 0, sizeof(Profile));
        strcpy((*arr)[idx].name, p->fullName);
    }
    Profile *pr = &(*arr)[idx];
    pr->age = p->age;
    pr->matches++;
    if (result > 0) pr->wins++;
    else if (result < 0) pr->losses++;
    else pr->draws++;
    if (score > pr->highScore) pr->highScore = score;
    return 1;
}

// match history

int loadMatches(MatchRecord **out, int *count) {
    *out = NULL;
    *count = 0;

    FILE *f = fopen(HISTORY_FILE, "r");
    if (f == NULL) return 1;

    int cap = 0, seq = 0;
    char line[512];
    while (fgets(line, sizeof line, f) != NULL) {
        char *fields[9];
        MatchRecord m;
        int d, mo, y, h, mi, s;
        stripNewline(line);
        if (splitFields(line, fields, 9) != 8) continue;
        if (!toInt(fields[0], &m.id)) continue;
        if (strlen(fields[1]) != 19 ||
            sscanf(fields[1], "%2d/%2d/%4d %2d:%2d:%2d", &d, &mo, &y, &h, &mi, &s) != 6) continue;
        if (strlen(fields[2]) > 3 || strlen(fields[3]) >= MAX_FULL_NAME ||
            strlen(fields[5]) >= MAX_FULL_NAME || strlen(fields[7]) >= 20) continue;
        strcpy(m.timestamp, fields[1]);
        strcpy(m.mode, fields[2]);
        strcpy(m.p1, fields[3]);
        strcpy(m.p2, fields[5]);
        strcpy(m.outcome, fields[7]);
        if (!toInt(fields[4], &m.score1) || !toInt(fields[6], &m.score2)) continue;
        m.key = ((((((long long)y * 100 + mo) * 100 + d) * 100 + h) * 100 + mi) * 100 + s);
        m.seq = seq++;

        if (*count == cap) {
            cap = cap ? cap * 2 : 32;
            MatchRecord *tmp = realloc(*out, (size_t)cap * sizeof(MatchRecord));
            if (tmp == NULL) {
                free(*out);
                *out = NULL;
                *count = 0;
                fclose(f);
                return 0;
            }
            *out = tmp;
        }
        (*out)[(*count)++] = m;
    }
    fclose(f);
    return 1;
}

int isGameFinished(int id) {
    MatchRecord *m;
    int n, found = 0;
    if (!loadMatches(&m, &n)) return 0;
    for (int i = 0; i < n; i++)
        if (m[i].id == id) { found = 1; break; }
    free(m);
    return found;
}

//finishing a match
int recordFinishedMatch(const GameState *g) {
    char ts[24];
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    if (t == NULL || strftime(ts, sizeof ts, "%d/%m/%Y %H:%M:%S", t) == 0)
        snprintf(ts, sizeof ts, "01/01/2000 00:00:00");

    const char *outcome = g->score1 > g->score2 ? "Player 1 Win"
                        : g->score2 > g->score1 ? "Player 2 Win" : "Draw";

    FILE *f = fopen(HISTORY_FILE, "a");
    if (f == NULL) {
        printf("Error: could not write %s.\n", HISTORY_FILE);
        return 0;
    }
    fprintf(f, "%d|%s|%s|%s|%d|%s|%d|%s\n", g->gameID, ts,
            g->mode == MODE_PVP ? "PvP" : "PvC",
            g->players[0].fullName, g->score1, g->players[1].fullName, g->score2, outcome);
    if (fclose(f) != 0) {
        printf("Error: could not write %s.\n", HISTORY_FILE);
        return 0;
    }

    Profile *profiles;
    int n;
    if (!loadProfiles(&profiles, &n)) {
        printf("Error: out of memory while updating player profiles.\n");
        return 0;
    }

    int r1 = g->score1 > g->score2 ? 1 : g->score1 < g->score2 ? -1 : 0;
    int ok = 1;
    if (!isComputerPlayer(&g->players[0]))
        ok = ok && updateProfile(&profiles, &n, &g->players[0], g->score1, r1);
    if (!isComputerPlayer(&g->players[1]))
        ok = ok && updateProfile(&profiles, &n, &g->players[1], g->score2, -r1);

    if (!ok || !saveProfiles(profiles, n)) {
        printf("Error: could not update %s.\n", PROFILE_FILE);
        free(profiles);
        return 0;
    }
    free(profiles);
    return 1;
}
