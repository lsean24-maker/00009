#ifndef CODE_H
#define CODE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// ---------------- Enums ----------------
enum class PlayerPosition {
    QB,
    RB,
    WR,
    TE,
    NUM_POSITIONS
};

enum class Error {
    SUCCESS,       // 0
    INVALID,       // 1
    MISSING,       // 2
    UNAVAILABLE,   // 3
    MEMORY_LEAK    // 4 (5 total elements)
};

// ---------------- Structs ----------------
struct GameStats {
    int num_pass_attempts = 0;
    int num_pass_completions = 0;
    int num_rush_attempts = 0;
    int num_touchdowns = 0;
    int yards_passing = 0;
    int yards_rushing = 0;
};

struct Player {
    string name;
    PlayerPosition position;
    int jersey_number = 0;
    int rating = 0;
    GameStats game_stats;
};

struct Team {
    string name;
    vector<Player> roster;
};

// ---------------- Function Prototypes ----------------
Team loadTeam(const string& filename);
Team chooseOpponent(const vector<Team>& teams);
void saveGameStats(const Team* home, const Team* away);
void playGame(Team* home, Team* away);
void displayPlayers(const string& team_name);
Error addPlayer(const string& team, const string& name, const string& pos_str, int jersey, int rating);
Error processRosterCommands();
void help();

#endif
