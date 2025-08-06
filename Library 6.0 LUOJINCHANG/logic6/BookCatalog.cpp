
#include "BookCatalog.h"
#include <fstream>
#include <sstream>
#include <iostream>

BookCatalog::BookCatalog(const std::string& filename) : filename_(filename) {
    std::ifstream in(filename_);
    std::string line;
    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string id, title, author, qtyStr;
        std::getline(ss, id, ',');
        std::getline(ss, title, ',');
        std::getline(ss, author, ',');
        std::getline(ss, qtyStr, ',');
        if (!id.empty()) {
            books_.push_back({id, title, author, std::stoi(qtyStr)});
        }
    }
}

void BookCatalog::listBooks() const {
    std::cout << "\nAvailable Books:\n";
    for (const auto& b : books_) {
        std::cout << b.id << " - " << b.title << " by " << b.author << " (Qty: " << b.quantity << ")\n";
    }
}

bool BookCatalog::addBook() {
    std::string id, title, author;
    int qty;
    std::cout << "\033[1;36m>>> New Book ID: \033[0m"; std::cin >> id;
    std::cout << "\033[1;36m>>> Title: \033[0m"; std::cin.ignore(); std::getline(std::cin, title);
    std::cout << "\033[1;36m>>> Author: \033[0m"; std::getline(std::cin, author);
    std::cout << "\033[1;36m>>> Quantity: \033[0m"; std::cin >> qty;
    books_.push_back({id, title, author, qty});
    save();
    std::cout << "Book added!\n";
    return true;
}

Book* BookCatalog::findBook(const std::string& bookId) {
    for (auto& b : books_) if (b.id == bookId) return &b;
    return nullptr;
}

void BookCatalog::save() {
    std::ofstream out(filename_);
    for (auto& b : books_) {
        out << b.id << "," << b.title << "," << b.author << "," << b.quantity << "\n";
    }
}
