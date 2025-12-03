#ifndef BOOKTYPE_H
#define BOOKTYPE_H

#include <string>

class bookType {
private:
    std::string isbn;
    std::string title;
    std::string author;
    std::string pub;
    std::string dateAdded;
    int qty;
    float wholesale;
    float retail;

    static int bookCount;

public:
    bookType();
    bookType(const std::string&, const std::string&, const std::string&, const std::string&,
             const std::string&, int, float, float);
    ~bookType();

    void setISBN(const std::string&);
    void setTitle(const std::string&);
    void setAuthor(const std::string&);
    void setPub(const std::string&);
    void setDateAdded(const std::string&);
    void setQtyOnHand(int);
    void setWholesale(float);
    void setRetail(float);

    std::string getISBN() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getPub() const;
    std::string getDateAdded() const;
    int getQtyOnHand() const;
    float getWholesale() const;
    float getRetail() const;

    static int getBookCount();
};

#endif

