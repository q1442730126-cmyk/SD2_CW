#include "FineControl.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <map>
#include <vector>

FineControl::FineControl(const std::string& finesFile)
    : finesFile_(finesFile) {}

// ───────────────────────────────────────────────
// 添加一条罚款记录
// ───────────────────────────────────────────────
void FineControl::addFine(const std::string& userId,
                          const std::string& bookId,
                          int daysLate)
{
    double fineAmount = daysLate * 0.20;  // 20p / day
    std::ofstream out(finesFile_, std::ios::app);
    out << userId << ',' << bookId << ','
        << std::fixed << std::setprecision(2) << fineAmount << '\n';
}

// ───────────────────────────────────────────────
// 查看指定用户的罚款
// ───────────────────────────────────────────────
void FineControl::listFines(const std::string& userId) const
{
    std::ifstream in(finesFile_);
    if (!in.is_open()) {
        std::cerr << "Cannot open fines file.\n";
        return;
    }

    std::string line;
    double total = 0.0;
    bool found  = false;

    std::cout << "\nFines for user " << userId << ":\n";

    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string uid, bid, amtStr;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        std::getline(ss, amtStr, ',');

        if (uid == userId) {
            found = true;
            double amt = std::stod(amtStr);
            std::cout << "- Book " << bid
                      << " : " << std::fixed << std::setprecision(2) << amt
                      << '\n';
            total += amt;
        }
    }

    if (!found) {
        std::cout << "No fines found.\n";
    }
    std::cout << "Total: " << std::fixed << std::setprecision(2) << total << "\n";
}

// ───────────────────────────────────────────────
// 查看所有学生的罚款（管理员使用）
// ───────────────────────────────────────────────
void FineControl::listAllFines() const
{
    std::ifstream in(finesFile_);
    if (!in.is_open()) {
        std::cerr << "Cannot open fines file.\n";
        return;
    }

    // uid -> vector<pair<bookId, amount>>
    std::map<std::string, std::vector<std::pair<std::string, double>>> finesMap;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string uid, bid, amtStr;
        std::getline(ss, uid, ',');
        std::getline(ss, bid, ',');
        std::getline(ss, amtStr, ',');

        try {
            double amt = std::stod(amtStr);
            finesMap[uid].push_back({bid, amt});
        } catch (...) {
            std::cerr << "Invalid fine amount in line: " << line << '\n';
        }
    }

    if (finesMap.empty()) {
        std::cout << "\nNo fines recorded.\n";
        return;
    }

    std::cout << "\n==== All Student Fines ====\n";
    for (const auto& [uid, vec] : finesMap) {
        double total = 0.0;
        std::cout << "User " << uid << ":\n";
        for (const auto& [bid, amt] : vec) {
            std::cout << "  - Book " << bid
                      << " : " << std::fixed << std::setprecision(2) << amt
                      << '\n';
            total += amt;
        }
        std::cout << "  Total: " << std::fixed << std::setprecision(2)
                  << total << "\n\n";
    }
}

// ───────────────────────────────────────────────
// 导出全部罚款到 CSV   all_fines_export.csv
// ───────────────────────────────────────────────
void FineControl::exportAll() const
{
    const std::string outName = "all_fines_export.csv";
    std::ifstream  src(finesFile_, std::ios::binary);
    if (!src.is_open()) {
        std::cerr << "Cannot open " << finesFile_ << '\n';
        return;
    }
    std::ofstream dst(outName, std::ios::binary);
    dst << src.rdbuf();
    std::cout << "All fines exported to " << outName << '\n';
}
