
#include "FeedbackSystem.h"
#include <fstream>
#include <iostream>
#include <sstream>

FeedbackSystem::FeedbackSystem(const std::string& feedbackFile) : feedbackFile_(feedbackFile) {}

void FeedbackSystem::addFeedback(const std::string& userId, const std::string& bookId) {
    int rating;
    std::string comment;
    std::cout << "Enter rating (1-5): "; std::cin >> rating;
    std::cin.ignore();
    std::cout << "Comment: "; std::getline(std::cin, comment);
    std::ofstream out(feedbackFile_, std::ios::app);
    out << bookId << "," << userId << "," << rating << "," << comment << "\n";
    std::cout << "Thank you for your feedback!\n";
}

void FeedbackSystem::viewBookFeedback(const std::string& bookId) const {
    std::ifstream in(feedbackFile_);
    std::string line;
    bool found = false;
    std::cout << "\nFeedback for book " << bookId << ":\n";

    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string uid, bid, rating, comment;
        std::getline(ss, uid, ',');     // 正确顺序：userId
        std::getline(ss, bid, ',');     // 正确顺序：bookId
        std::getline(ss, rating, ',');
        std::getline(ss, comment);      // 留空直到行尾，防止逗号截断

        if (bid == bookId) {
            found = true;
            std::cout << "- " << uid << " rated " << rating << "/5 : " << comment << "\n";
        }
    }

    if (!found) {
        std::cout << "No feedback found for this book.\n";
    }
}
