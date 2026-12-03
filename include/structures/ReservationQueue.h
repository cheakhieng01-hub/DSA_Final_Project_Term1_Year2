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

    // TODO(KHEANG, W5): add student at rear; return false if already in queue
    bool enqueue(const std::string& studentId, const std::string& timestamp);

    // TODO(KHEANG, W5): remove first student into studentId; false if empty
    bool dequeue(std::string& studentId);

    // TODO(KHEANG, W5)
    bool isEmpty() const;
    int size() const;

    // TODO(KHEANG, W5): 1 = first in line, 0 = not in queue
    int positionOf(const std::string& studentId) const;

    // TODO(KHEANG, W5): print waiting students for librarian view
    void display() const;
};
