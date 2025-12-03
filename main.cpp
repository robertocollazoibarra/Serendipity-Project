#include <iostream>
#include <vector>
#include "mainmenu.h"
#include "bookType.h"

using namespace std;

	int main() {
    cout << "\033[32m";

    vector<bookType> inventory;
    mainMenu(inventory);

 cout << "\033[0m";
    return 0;
}
