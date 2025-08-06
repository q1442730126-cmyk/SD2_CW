#include "ReturnService.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <ctime>
#include <iomanip>

ReturnService::ReturnService(const std::string& borrowFile, BookCatalog& catalog, FineControl& fineCtrl)
    : borrowFile_(borrowFile), catalog_(catalog), fineCtrl_(fineCtrl) {}

int calculateDaysLate(const std::string& borrowDate) {
    std::tm tm = {};
    std::istringstream ss(borrowDate);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    if (ss.fail()) return 0;
    time_t borrow_time = mktime(&tm);
    time_t now = time(nullptr);
    int days = static_cast<int>((now - borrow_time) / 86400);
    return days;
}

void ReturnService::returnBook(const std::string& userId, const std::string& bookId) {
    std::ifstream in(borrowFile_);
    std::vector<std::string> lines;
    std::string line;
    bool found = false;
    std::string borrowDate;

    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string uid, bid, date;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        std::getline(ss, date, ',');
        if (uid == userId && bid == bookId) {
            found = true;
            borrowDate = date;
            continue; // skip line to remove it
        }
        lines.push_back(line);
    }
    in.close();

    if (!found) {
        std::cout << "\033[1;31mRecord not found.\033[0m\n";
        return;
    }

    int days = calculateDaysLate(borrowDate);
    if (days > 14) {
        fineCtrl_.addFine(userId, bookId, days - 14);
        std::cout << "Book returned late by " << (days - 14) << " days. Fine added.\n";
    } else {
        std::cout << "Book returned on time.\n";
    }

    Book* book = catalog_.findBook(bookId);
    if (book) { book->quantity++; catalog_.save(); }

    std::ofstream out(borrowFile_);
    for (const std::string& l : lines) out << l << "\n";
}
