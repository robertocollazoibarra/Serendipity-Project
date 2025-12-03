#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <cctype>
#include <string>
#include "invmenu.h"
#include "bookinfo.h"

using namespace std;

	static void clearScreen() {

    cout << "\033[H\033[2J";
}

static void pause() {
 cin.ignore(numeric_limits<streamsize>::max(), '\n'); cin.get(); }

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

int readIntInRange(int low, int high)
{
    int value;
    while (true)
    {
        if (cin >> value && value >= low && value <= high)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter " << low << " <= value <= " << high << ": ";
    }
}

int readNonNegativeInt()
{
    int value;
    while (true)
    {
        if (cin >> value && value >= 0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number >= 0: ";
    }
}

double readNonNegativeDouble()
{
    double value;
    while (true)
    {
        if (cin >> value && value >= 0.0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a number >= 0: ";
}

}

void invMenu(Inventory& books) {
    while (true) {
        clearScreen();
        cout << "\033[32m=============================================\n";
        cout << "           INVENTORY MENU\n";
        cout << "=============================================\n";
        cout << "1. Look Up Book\n";
        cout << "2. Add Book\n";
        cout << "3. Edit Book\n";
        cout << "4. Delete Book\n";
        cout << "0. Return\n";
        cout << "=============================================\033[0m\n";

        int c = getChoice(0, 4);
        switch (c) {
            case 1: lookUpBook(books); break;
            case 2: addBook(books); break;
            case 3: editBook(books); break;
            case 4: deleteBook(books); break;
            case 0: return;
        }
    }
}

int searchAndSelect(Inventory& books) {
    if (books.empty()) return -1;

    cout << "Search by:\n1. Title\n2. ISBN\n";
    int mode = getChoice(1, 2);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string key;
    cout << "Enter search text: ";
    getline(cin, key);

    string keyLow = key;
    transform(keyLow.begin(), keyLow.end(), keyLow.begin(), ::tolower);

    vector<int> m;
    for (int i = 0; i < (int)books.size(); i++) {
        string s = (mode == 1 ? books[i].getTitle() : books[i].getISBN());
        string low = s;
        transform(low.begin(), low.end(), low.begin(), ::tolower);
        if (low.find(keyLow) != string::npos) m.push_back(i);
    }

    if (m.empty()) return -1;

    cout << "\nMatches:\n";
    for (int i = 0; i < (int)m.size(); i++)
        cout << i + 1 << ". " << books[m[i]].getTitle() << "\n";

    cout << "Select: ";
    return m[getChoice(1, m.size()) - 1];
}

   void lookUpBook(Inventory& books) {
    clearScreen();
    int i = searchAndSelect(books);
    if (i == -1) { cout << "No matches.\n"; pause(); return; }
    displayBookInfo(books[i]);
    pause();
}

void addBook(Inventory& books) {
    if ((int)books.size() >= 20) { cout << "Full.\n"; pause(); return; }

    string t="", i="", a="", p="", d="";
    int q=0;
    float w=0, r=0;

    while (true) {
        clearScreen();
        cout << "\033[32m=============================================\n";
        cout << "                  ADD BOOK\n";
        cout << "=============================================\033[0m\n";

        cout << "1. Title     > " << (t==""?"--EMPTY":t) << "\n";
        cout << "2. ISBN      > " << (i==""?"--EMPTY":i) << "\n";
        cout << "3. Author    > " << (a==""?"--EMPTY":a) << "\n";
        cout << "4. Pub       > " << (p==""?"--EMPTY":p) << "\n";
        cout << "5. Date      > " << (d==""?"--EMPTY":d) << "\n";
        cout << "6. Qty       > " << q << "\n";
        cout << fixed << setprecision(2);
        cout << "7. Whole     > " << w << "\n";
        cout << "8. Retail    > " << r << "\n";
        cout << "9. Save\n0. Cancel\n\n";
 int c = getChoice(0, 9);

        switch(c) {
            case 1: getline(cin, t); break;
            case 2: getline(cin, i); break;
            case 3: getline(cin, a); break;
            case 4: getline(cin, p); break;
            case 5: getline(cin, d); break;
		      case 6:
					cout << "Enter Quantity on Hand: ";
					q = readNonNegativeInt();
					break;
				case 7:
					cout << "Enter Wholesale Cost: ";
					w = readNonNegativeDouble();
					break;
				case 8:
					cout << "Enter Retail Price: ";
					r = readNonNegativeDouble();
					break;
            case 9:
                if (t=="" || i=="" || a=="" || p=="" || d=="") {
                    cout << "Missing fields.\n"; pause(); break;
                }
                books.emplace_back(i, t, a, p, d, q, w, r);
                cout << "Saved.\n"; pause();
                return;

            case 0: return;
        }
    }
}

void editBook(Inventory& books) {
    clearScreen();
    int idx = searchAndSelect(books);
    if (idx == -1) { cout << "Not found.\n"; pause(); return; }

    bookType& b = books[idx];

    string t=b.getTitle(), i=b.getISBN(), a=b.getAuthor(), p=b.getPub(), d=b.getDateAdded();
    int q=b.getQtyOnHand();
    float w=b.getWholesale(), r=b.getRetail();

    while (true) {
        clearScreen();
        cout << "\033[32m============== EDIT BOOK ==============\033[0m\n";
        cout << "1. Title   > " << t << "\n";
        cout << "2. ISBN    > " << i << "\n";
        cout << "3. Author  > " << a << "\n";
        cout << "4. Pub     > " << p << "\n";
        cout << "5. Date    > " << d << "\n";
        cout << "6. Qty     > " << q << "\n";
        cout << "7. Whole   > " << w << "\n";
        cout << "8. Retail  > " << r << "\n";
        cout << "9. Save\n0. Cancel\n";

        int c = getChoice(0, 9);

        switch(c) {
            case 1: getline(cin, t); break;
            case 2: getline(cin, i); break;
            case 3: getline(cin, a); break;
            case 4: getline(cin, p); break;
            case 5: getline(cin, d); break;
            case 6: cin >> q; cin.ignore(numeric_limits<streamsize>::max(), '\n'); break;
            case 7: cin >> w; cin.ignore(numeric_limits<streamsize>::max(), '\n'); break;
            case 8: cin >> r; cin.ignore(numeric_limits<streamsize>::max(), '\n'); break;

            case 9:
                b.setTitle(t);
                b.setISBN(i);
                b.setAuthor(a);
                b.setPub(p);
                b.setDateAdded(d);
                b.setQtyOnHand(q);
                b.setWholesale(w);
                b.setRetail(r);
                cout << "Updated.\n"; pause();
                return;

            case 0:
                return;
        }
    }
}
void deleteBook(Inventory& books)
{
    if (books.empty()) {
        cout << "\nInventory is empty.\n";
        pause();
        return;
    }

    lookUpBook(books);

    cout << "\nEnter the record number to delete (-1 to cancel): ";
    int idx;
    cin >> idx;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (idx < 0 || idx >= static_cast<int>(books.size())) {
        cout << "\nNo valid book selected.\n";
        pause();
        return;
    }

    cout << "\nAre you sure you want to delete this book? (y/n): ";
    char c;
    cin >> c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (c == 'y' || c == 'Y') {
        books.erase(books.begin() + idx);
        cout << "\nBook deleted.\n";
    } else {
        cout << "\nDelete canceled.\n";
    }

    pause();
}

