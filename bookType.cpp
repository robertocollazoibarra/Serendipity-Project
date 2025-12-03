#include "bookType.h"

int bookType::bookCount = 0;

bookType::bookType() : qty(0), wholesale(0), retail(0) {
    bookCount++;
}

bookType::bookType(const std::string& i, const std::string& t,
                   const std::string& a, const std::string& p,
                   const std::string& d, int q, float w, float r)
    : isbn(i), title(t), author(a), pub(p), dateAdded(d),
      qty(q), wholesale(w), retail(r)
{
    bookCount++;
}

bookType::~bookType() {
    bookCount--;
}

void bookType::setISBN(const std::string& v) { isbn = v; }
void bookType::setTitle(const std::string& v) { title = v; }
void bookType::setAuthor(const std::string& v) { author = v; }
void bookType::setPub(const std::string& v) { pub = v; }
void bookType::setDateAdded(const std::string& v) { dateAdded = v; }
void bookType::setQtyOnHand(int v) { qty = v; }
void bookType::setWholesale(float v) { wholesale = v; }
void bookType::setRetail(float v) { retail = v; }

std::string bookType::getISBN() const { return isbn; }
std::string bookType::getTitle() const { return title; }
std::string bookType::getAuthor() const { return author; }
std::string bookType::getPub() const { return pub; }
std::string bookType::getDateAdded() const { return dateAdded; }
int bookType::getQtyOnHand() const { return qty; }
float bookType::getWholesale() const { return wholesale; }
float bookType::getRetail() const { return retail; }

int bookType::getBookCount() { return bookCount; }

