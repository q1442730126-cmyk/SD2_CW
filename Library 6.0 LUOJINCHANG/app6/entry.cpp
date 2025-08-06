
#include <iostream>
#include "../logic6/AuthManager.h"
#include "../logic6/BookCatalog.h"
#include "../logic6/BorrowService.h"
#include "../logic6/ReturnService.h"
#include "../logic6/FineControl.h"
#include "../logic6/FeedbackSystem.h"
#include "../ui6/StudentPortal.h"
#include "../ui6/AdminPortal.h"

int main() {
    AuthManager auth("data6/users.csv");
    BookCatalog catalog("data6/books.csv");
    FineControl fineCtrl("data6/fines.csv");
    BorrowService borrowSvc("data6/borrow.csv", catalog);
    ReturnService returnSvc("data6/borrow.csv", catalog, fineCtrl);
    FeedbackSystem fb("data6/feedback.csv");

    std::cout << "\033[1;35mWelcome to Library \033[0m\n";
    while (true) {
        std::cout << "\n1. Login\n2. Register Student\n3. Exit\n>>> Choice: ";
        int choice; std::cin >> choice;
        if (choice == 1) {
            std::string idOrName, pwd;
            std::cout << "ID or Name: "; std::cin >> idOrName;
            std::cout << "Password: "; std::cin >> pwd;
            UserInfo* user = auth.login(idOrName, pwd);
            if (!user) { std::cout << "\033[1;31mLogin failed!\033[0m\n"; continue; }
            if (user->role == "student") {
                StudentPortal portal(catalog, borrowSvc, returnSvc, fineCtrl, fb);
                portal.menu(user->id);
            } else if (user->role == "admin") {
                AdminPortal portal(catalog, borrowSvc, returnSvc, fineCtrl, fb);
                portal.menu(user->id);
            }
        } else if (choice == 2) {
            auth.registerStudent();
        } else {
            break;
        }
    }
    return 0;
}
