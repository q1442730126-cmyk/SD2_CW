
#ifndef BOOK_CATALOG_H
#define BOOK_CATALOG_H
#include <string>
#include <vector>

struct Book {
    std::string id;
    std::string title;
    std::string author;
    int quantity;
};

class BookCatalog {
public:
    explicit BookCatalog(const std::string& filename);
    void listBooks() const;
    bool addBook();
    Book* findBook(const std::string& bookId);
    void save();
private:
    std::string filename_;
    std::vector<Book> books_;
};

#endif
