
#ifndef RETURN_SERVICE_H
#define RETURN_SERVICE_H
#include <string>
#include "BookCatalog.h"
#include "FineControl.h"

class ReturnService {
public:
    ReturnService(const std::string& borrowFile, BookCatalog& catalog, FineControl& fineCtrl);
    void returnBook(const std::string& userId, const std::string& bookId);
private:
    std::string borrowFile_;
    BookCatalog& catalog_;
    FineControl& fineCtrl_;
};

#endif
