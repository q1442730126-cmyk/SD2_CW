
#ifndef FEEDBACK_SYSTEM_H
#define FEEDBACK_SYSTEM_H
#include <string>

class FeedbackSystem {
public:
    explicit FeedbackSystem(const std::string& feedbackFile);
    void addFeedback(const std::string& userId, const std::string& bookId);
    void viewBookFeedback(const std::string& bookId) const;
private:
    std::string feedbackFile_;
};

#endif
