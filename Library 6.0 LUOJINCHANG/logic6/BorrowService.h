
#ifndef BORROW_SERVICE_H
#define BORROW_SERVICE_H
#include <string>
#include "BookCatalog.h"

class BorrowService {
public:
    BorrowService(const std::string& borrowFile, BookCatalog& catalog);
    void borrowBook(const std::string& userId, const std::string& bookId);
    void listUserBorrowed(const std::string& userId);
private:
    std::string borrowFile_;
    BookCatalog& catalog_;
};

#endif
