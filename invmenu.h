#ifndef INVMENU_H
#define INVMENU_H

#include <vector>
#include "bookType.h"
using Inventory = std::vector<bookType>;

void invMenu(Inventory& books);
void lookUpBook(Inventory& books);
void addBook(Inventory& books);
void editBook(Inventory& books);
void deleteBook(Inventory& books);
#endif
