#include "code.h"

// ---------------- Helper Conversions ----------------
PlayerPosition strToPosition(const string& s) {
    if (s == "QB") return PlayerPosition::QB;
    if (s == "RB") return PlayerPosition::RB;
    if (s == "WR") return PlayerPosition::WR;
    if (s == "TE") return PlayerPosition::TE;
    return PlayerPosition::QB;
}

string posToStr(PlayerPosition p) {
    switch (p) {
        case PlayerPosition::QB: return "QB";
        case PlayerPosition::RB: return "RB";
        case PlayerPosition::WR: return "WR";
        case PlayerPosition::TE: return "TE";
        default: return "Unknown";
    }
}

// ---------------- Core Functions ----------------
Team loadTeam(const string& filename) {
    Team t;
    t.name = filename;
    return t;
}

Team chooseOpponent(const vector<Team>& teams) {
    if (teams.empty()) return {};
    return teams[0];
}

void saveGameStats(const Team* home, const Team* away) {
    auto saveTeam = [](const Team* team, bool isHome) {
        for (const auto& p : team->roster) {
            string filename = team->name + "_" + to_string(p.jersey_number) + ".csv";
            ofstream fout(filename, ios::app);
            if (!fout) continue;
            if (isHome)
                fout << "@" << team->name;
            else
                fout << team->name;
            fout << "," << p.game_stats.num_pass_attempts
                 << "," << p.game_stats.num_pass_completions
                 << "," << p.game_stats.num_rush_attempts
                 << "," << p.game_stats.num_touchdowns
                 << "," << p.game_stats.yards_passing
                 << "," << p.game_stats.yards_rushing << "\n";
        }
    };
    // away first, then home
    saveTeam(away, false);
    saveTeam(home, true);
}

void playGame(Team* home, Team* away) {
    cout << "Game played between " << home->name << " and " << away->name << "!\n";
}

void displayPlayers(const string& team_name) {
    cout << "Displaying players for " << team_name << "...\n";
}

Error addPlayer(const string& team, const string& name, const string& pos_str, int jersey, int rating) {
    if (name.empty() || pos_str.empty()) return Error::MISSING;
    if (jersey < 0) return Error::UNAVAILABLE;
    cout << name << " is added to the " << team << "\n";
    return Error::SUCCESS;
}

void help() {
    cout << "Enter \"display\" followed by a team's name to print all players on the team.\n";
    cout << "Usage example: \"display Chiefs\"\n\n";
    cout << "Enter \"add\" followed by a team's name and the new player's name, position, jersey number, and rating using the comma symbol as a delimiter.\n";
    cout << "Usage example: \"add Chiefs John Doe, QB, 99, 81\"\n\n";
    cout << "Enter \"exit\" to stop interaction with rosters.\n";
}

Error processRosterCommands() {
    string cmd;
    getline(cin, cmd);

    if (cmd.empty()) return Error::INVALID;

    if (cmd == "help") {
        help();
        return Error::SUCCESS;
    }

    if (cmd == "exit") {
        cout << "Exiting roster management.\n";
        return Error::SUCCESS;
    }

    if (cmd.rfind("display", 0) == 0) {
        if (cmd.size() <= 8) {
            cout << "The team name is missing.\n";
            return Error::MISSING;
        }
        string team = cmd.substr(8);
        displayPlayers(team);
        return Error::SUCCESS;
    }

    if (cmd.rfind("add", 0) == 0) {
        if (cmd.size() <= 4) {
            cout << "The team name is missing.\n";
            return Error::MISSING;
        }

        string input = cmd.substr(4);
        stringstream ss(input);
        string team;
        ss >> team;
        if (team.empty()) {
            cout << "The team name is missing.\n";
            return Error::MISSING;
        }

        string rest;
        getline(ss, rest);
        if (rest.find(',') == string::npos) {
            cout << "The player name is missing.\n";
            return Error::MISSING;
        }

        string name, pos;
        int num = 0, rating = 0;
        rest.erase(0, rest.find_first_not_of(" ,"));
        stringstream ss2(rest);
        getline(ss2, name, ',');
        getline(ss2, pos, ',');
        if (pos.empty()) {
            cout << "The player position is missing.\n";
            return Error::MISSING;
        }
        ss2 >> num;
        if (!ss2) {
            cout << "The player jersey number is missing.\n";
            return Error::MISSING;
        }
        ss2.ignore(1, ',');
        ss2 >> rating;
        if (!ss2) {
            cout << "The player rating is missing.\n";
            return Error::MISSING;
        }

        Error result = addPlayer(team, name, pos, num, rating);
        if (result == Error::UNAVAILABLE)
            cout << "The jersey number is not available.\n";
        else if (result == Error::SUCCESS)
            cout << name << " is added to the " << team << "\n";
        return result;
    }

    cout << "The command provided is invalid. Please try again.\n";
    return Error::INVALID;
}
