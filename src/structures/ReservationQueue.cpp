#include "structures/ReservationQueue.h"
#include "services/Validation.h"
#include <iostream>
#include <iomanip>

ReservationQueue::ReservationQueue() {}

ReservationQueue::~ReservationQueue() {
    // TODO(PHANEA, W9): free all nodes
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

// Add a student at the REAR. False if the ID is blank or already in the queue.
bool ReservationQueue::enqueue(const std::string& studentId, const std::string& timestamp) {
    if (isBlank(studentId) || contains(studentId)) return false;
    ReservationNode* node = new ReservationNode;
    node->studentId = studentId;
    node->requestTimestamp = timestamp;
    if (rear == nullptr) {           // queue was empty
        front = rear = node;
    } else {
        rear->next = node;
        rear = node;
    }
    count++;
    return true;
}

// Remove the student at the FRONT and give back their ID. False if empty.
bool ReservationQueue::dequeue(std::string& studentId) {
    if (front == nullptr) return false;
    ReservationNode* node = front;
    studentId = node->studentId;
    front = front->next;
    if (front == nullptr) rear = nullptr;   // queue became empty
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

// 1 = first in line, 0 = this student is not in the queue.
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
