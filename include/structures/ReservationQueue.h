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

    bool enqueue(const std::string& studentId,
                 const std::string& timestamp);

    // Remove first student
    bool dequeue(std::string& studentId);

    // Check whether queue is empty
    bool isEmpty() const;

    // Return number of students
    int size() const;

    const ReservationNode* getFront() const { return front; }

    // Return student's position
    int positionOf(const std::string& studentId) const;

    // Display waiting students
    void display() const;
};