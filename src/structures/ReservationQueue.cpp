#include "structures/ReservationQueue.h"
#include "services/Validation.h"
#include <iostream>
#include <iomanip>

ReservationQueue::ReservationQueue() {}

ReservationQueue::~ReservationQueue() {
    ReservationNode* current = front;
    while (current != nullptr) {
        ReservationNode* temp = current;
        current = current->next;
        delete temp;
    }
    front = nullptr;
    rear = nullptr;
    count = 0;
}

bool ReservationQueue::enqueue(const std::string& studentId, const std::string& timestamp) {
    if (isBlank(studentId) || contains(studentId)) return false;
    ReservationNode* node = new ReservationNode;
    node->studentId = studentId;
    node->requestTimestamp = timestamp;
    if (rear == nullptr) {
        front = rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
    count++;
    return true;
}

bool ReservationQueue::dequeue(std::string& studentId) {
    if (front == nullptr) return false;
    ReservationNode* node = front;
    studentId = node->studentId;
    front = front->next;
    if (front == nullptr) rear = nullptr;
    delete node;
    count--;
    return true;
}

bool ReservationQueue::isEmpty() const {
    return front == nullptr;
}

int ReservationQueue::size() const {
    return count;
}

// Returns 1-based queue position, or 0 if not in queue
int ReservationQueue::positionOf(const std::string& studentId) const {
    int position = 1;
    for (ReservationNode* cur = front; cur != nullptr; cur = cur->next, position++)
        if (cur->studentId == studentId) return position;
    return 0;
}

void ReservationQueue::display() const {
    if (front == nullptr) { std::cout << "(no students waiting)" << std::endl; return; }
    std::cout << std::left << std::setw(10) << "Position" << std::setw(14) << "Student ID"
              << "Requested at" << std::endl;
    std::cout << std::string(44, '-') << std::endl;
    int position = 1;
    for (ReservationNode* cur = front; cur != nullptr; cur = cur->next, position++)
        std::cout << std::left << std::setw(10) << position << std::setw(14) << cur->studentId
                  << cur->requestTimestamp << std::endl;
}
