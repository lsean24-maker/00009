#include "code.h"

int main() {
    cout << "Football Management System\n";
    cout << "Type a command (help, display, add, exit):\n";

    while (true) {
        Error e = processRosterCommands();
        if (e == Error::SUCCESS) continue;
        if (e == Error::INVALID) {
            cout << "Invalid command. Type \"help\" for assistance.\n";
        }
    }

    return 0;
}
