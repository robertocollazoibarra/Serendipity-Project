
#include <iostream>
#include <iomanip>
#include "bookinfo.h"

using namespace std;

void displayBookInfo(const bookType& b) {
    cout << "\n================ BOOK INFO ================\n";
    cout << "Title:    " << b.getTitle() << "\n";
    cout << "ISBN:     " << b.getISBN() << "\n";
    cout << "Author:   " << b.getAuthor() << "\n";
    cout << "Pub:      " << b.getPub() << "\n";
    cout << "Date:     " << b.getDateAdded() << "\n";
    cout << "Qty:      " << b.getQtyOnHand() << "\n";
    cout << fixed << setprecision(2);
    cout << "Whole:    $" << b.getWholesale() << "\n";
    cout << "Retail:   $" << b.getRetail() << "\n";
    cout << "===========================================\n";
}
