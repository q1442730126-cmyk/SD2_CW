
#ifndef ADMIN_PORTAL_H
#define ADMIN_PORTAL_H
#include <string>
#include "../logic6/BookCatalog.h"
#include "../logic6/BorrowService.h"
#include "../logic6/ReturnService.h"
#include "../logic6/FineControl.h"
#include "../logic6/FeedbackSystem.h"

class AdminPortal {
public:
    AdminPortal(BookCatalog& catalog, BorrowService& borrowSvc,
                ReturnService& returnSvc, FineControl& fineCtrl, FeedbackSystem& fb);
    void menu(const std::string& adminId);
private:
    BookCatalog& catalog_;
    BorrowService& borrowSvc_;
    ReturnService& returnSvc_;
    FineControl& fineCtrl_;
    FeedbackSystem& fb_;
};

#endif
