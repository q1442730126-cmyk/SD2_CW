#include "AdminPortal.h"
#include <iostream>

AdminPortal::AdminPortal(BookCatalog& catalog, BorrowService& borrowSvc,
                         ReturnService& returnSvc, FineControl& fineCtrl, FeedbackSystem& fb)
    : catalog_(catalog), borrowSvc_(borrowSvc), returnSvc_(returnSvc),
      fineCtrl_(fineCtrl), fb_(fb) {}

void AdminPortal::menu(const std::string& adminId) {
    while (true) {
        std::cout << "\n\033[1;34m===== Admin Portal =====\033[0m\n";
        std::cout << "1. Register New Book\n";
        std::cout << "2. View All Books\n";
        std::cout << "3. Borrow Book (as admin)\n";
        std::cout << "4. Return Book\n";
        std::cout << "5. View All Fines\n";
        std::cout << "6. Export Fines CSV\n";
        std::cout << "7. View Book Feedback\n";
        std::cout << "8. Exit\n";
        std::cout << ">>> Choice: ";
        int ch; std::cin >> ch;
        switch(ch) {
            case 1: catalog_.addBook(); break;
            case 2: catalog_.listBooks(); break;
            case 3: {
                std::string bookId; std::cout << "Book ID: "; std::cin >> bookId;
                borrowSvc_.borrowBook(adminId, bookId); break;
            }
            case 4: {
                std::string bookId; std::cout << "Book ID: "; std::cin >> bookId;
                returnSvc_.returnBook(adminId, bookId); break;
            }
            case 5: fineCtrl_.listAllFines();break;
            case 6: fineCtrl_.exportAll(); break;
            case 7: {
                std::string bookId;
                std::cout << "Enter Book ID to view feedback: ";
                std::cin >> bookId;
                fb_.viewBookFeedback(bookId);
                break;
            }
            case 8: return;
            default: std::cout << "Invalid.\n";
        }
    }
}