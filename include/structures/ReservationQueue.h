#pragma once

#include <string>

struct ReservationNode {
    std::string studentId;
    std::string requestTimestamp;
    ReservationNode* next = nullptr;
};

class ReservationQueue {
private:
    ReservationNode* front = nullptr;
    ReservationNode* rear = nullptr;
    int count = 0;

public:
    ReservationQueue();
    ~ReservationQueue();

    bool contains(const std::string& studentId) const {
        for (ReservationNode* cur = front; cur != nullptr; cur = cur->next) {
            if (cur->studentId == studentId)
                return true;
        }
        return false;
    }

    bool enqueue(const std::string& studentId, const std::string& timestamp);
    bool dequeue(std::string& studentId);
    bool isEmpty() const;
    int size() const;
    const ReservationNode* getFront() const { return front; }
    int positionOf(const std::string& studentId) const;
    void display() const;
};
