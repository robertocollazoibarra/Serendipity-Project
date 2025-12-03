#include <iostream>
#include <limits>
#include "mainmenu.h"
#include "invmenu.h"
#include "cashier.h"
#include "reports.h"

using namespace std;

static void clearScreen() { cout << "\033[H\033[2J"; }
static void pause() { cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get(); }

static int getChoice(int low, int high) {
    int c;
    while (true) {
        cout << "Choice (" << low << "-" << high << "): ";
        if (cin >> c && c >= low && c <= high) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return c;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void mainMenu(vector<bookType>& books) {
    while (true) {
        clearScreen();
        cout << "\033[32m";
        cout << "=============================================\n";
        cout << "           SERENDIPITY BOOKSELLERS\n";
        cout << "=============================================\n\n";
        cout << "1. Cashier Module\n";
        cout << "2. Inventory Module\n";
        cout << "3. Reports Module\n";
        cout << "0. Exit\n\n";
        cout << "=============================================\n";
        cout << "\033[0m";

        int c = getChoice(0, 3);
        switch (c) {
            case 1: cashier(); break;
            case 2: invMenu(books); break;
            case 3: reports(); break;
            case 0: return;
        }
    }
}
