
#include "BorrowService.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <ctime>

BorrowService::BorrowService(const std::string& borrowFile, BookCatalog& catalog)
    : borrowFile_(borrowFile), catalog_(catalog) {}

void BorrowService::borrowBook(const std::string& userId, const std::string& bookId) {
    Book* book = catalog_.findBook(bookId);
    if (!book || book->quantity <= 0) {
        std::cout << "\033[1;31mBook not available.\033[0m\n";
        return;
    }
    // decrement quantity
    book->quantity--;
    catalog_.save();

    // current date
    time_t t = time(nullptr);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", localtime(&t));

    std::ofstream out(borrowFile_, std::ios::app);
    out << userId << "," << bookId << "," << buf << "\n";
    std::cout << "Borrowed successfully!\n";
}

void BorrowService::listUserBorrowed(const std::string& userId) {
    std::ifstream in(borrowFile_);
    std::string line;
    std::cout << "\nYour borrowed books:\n";
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string uid, bid, date;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        std::getline(ss, date, ',');
        if (uid == userId) {
            std::cout << "- Book ID: " << bid << " (Borrowed: " << date << ")\n";
        }
    }
}
