#ifndef FINE_CONTROL_H
#define FINE_CONTROL_H

#include <string>

class FineControl {
public:
    explicit FineControl(const std::string& finesFile);

    // 针对单个用户
    void addFine(const std::string& userId,
                 const std::string& bookId,
                 int daysLate);

    void listFines(const std::string& userId) const;

    // 新增：查看所有用户罚款（管理员视角）
    void listAllFines() const;

    // 导出全部罚款 CSV
    void exportAll() const;

private:
    std::string finesFile_;
};

#endif
