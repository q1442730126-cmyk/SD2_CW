
#include "StudentPortal.h"
#include <iostream>

StudentPortal::StudentPortal(BookCatalog& catalog, BorrowService& borrowSvc,
                             ReturnService& returnSvc, FineControl& fineCtrl, FeedbackSystem& fb)
    : catalog_(catalog), borrowSvc_(borrowSvc), returnSvc_(returnSvc),
      fineCtrl_(fineCtrl), fb_(fb) {}

void StudentPortal::menu(const std::string& studentId) {
    while (true) {
        std::cout << "\n\033[1;32m===== Student Portal =====\033[0m\n";
        std::cout << "1. View Books\n";
        std::cout << "2. Borrow Book\n";
        std::cout << "3. Return Book\n";
        std::cout << "4. View Borrowed Books\n";
        std::cout << "5. View Fines\n";
        std::cout << "6. Rate & Comment Book\n";
        std::cout << "7. Exit\n";
        std::cout << ">>> Choice: ";
        int ch; std::cin >> ch;
        switch(ch) {
            case 1: catalog_.listBooks(); break;
            case 2: {
                std::string bookId; std::cout << "Book ID: "; std::cin >> bookId;
                borrowSvc_.borrowBook(studentId, bookId); break;
            }
            case 3: {
                std::string bookId; std::cout << "Book ID: "; std::cin >> bookId;
                returnSvc_.returnBook(studentId, bookId); break;
            }
            case 4: borrowSvc_.listUserBorrowed(studentId); break;
            case 5: fineCtrl_.listFines(studentId); break;
            case 6: {
                std::string bookId; std::cout << "Book ID: "; std::cin >> bookId;
                fb_.addFeedback(studentId, bookId); break;
            }
            case 7: return;
            default: std::cout << "Invalid.\n";
        }
    }
}
