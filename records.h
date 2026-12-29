#ifndef RECORDS_H
#define RECORDS_H

#include "common.h"

#define PROFILE_FILE "players.txt"
#define HISTORY_FILE "match_history.txt"

/* players.txt line:
     Name|Age|Matches|Wins|Losses|Draws|HighestScore */
typedef struct {
    char name[MAX_FULL_NAME];
    int  age;
    int  matches;
    int  wins;
    int  losses;
    int  draws;
    int  highScore;
} Profile;

/* match_history.txt line:
     GameID|DD/MM/YYYY HH:MM:SS|Mode|P1 name|P1 score|P2 name|P2 score|Outcome */
typedef struct {
    int       id;
    char      timestamp[24];          // DD/MM/YYYY HH:MM:SS 
    char      mode[4];                // PvP / PvC 
    char      p1[MAX_FULL_NAME];
    int       score1;
    char      p2[MAX_FULL_NAME];
    int       score2;
    char      outcome[20];
    long long key;                    // YYYYMMDDHHMMSS, for sorting 
    int       seq;                    // line number, breaks ties 
} MatchRecord;

/* Both loaders allocate *out with malloc (caller must free it).
   A missing file is not an error: *count = 0 and *out = NULL.
   They return 0 only if memory ran out. */
int loadProfiles(Profile **out, int *count);
int loadMatches(MatchRecord **out, int *count);

/* Called when a match ends: appends to match_history.txt and updates the
   profile of every human player. Returns 1 on success. */
int recordFinishedMatch(const GameState *g);

// 1 if this Game ID appears in match_history.txt (match is finished).
int isGameFinished(int id);

#endif
