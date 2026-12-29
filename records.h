#ifndef RECORDS_H
#define RECORDS_H

#include "common.h"

#define PROFILE_FILE "players.txt"
#define HISTORY_FILE "match_history.txt"

typedef struct {
    char name[MAX_FULL_NAME];
    int  age;
    int  matches;
    int  wins;
    int  losses;
    int  draws;
    int  highScore;
} Profile;

typedef struct {
    int       id;
    char      timestamp[24];          
    char      mode[4];               
    char      p1[MAX_FULL_NAME];
    int       score1;
    char      p2[MAX_FULL_NAME];
    int       score2;
    char      outcome[20];
    long long key;                     
    int       seq;                     
} MatchRecord;

int loadProfiles(Profile **out, int *count);
int loadMatches(MatchRecord **out, int *count);

int recordFinishedMatch(const GameState *g);

// 1 if this Game ID appears in match_history.txt (match is finished).
int isGameFinished(int id);

#endif
