#include "structures/ReservationQueue.h"

ReservationQueue::ReservationQueue() {}

ReservationQueue::~ReservationQueue() {
    // TODO(PHANEA, W9): free all nodes
}

bool ReservationQueue::enqueue(const std::string& studentId, const std::string& timestamp) {
    (void)studentId;
    (void)timestamp;
    return false;
}

bool ReservationQueue::dequeue(std::string& studentId) {
    (void)studentId;
    return false;
}

bool ReservationQueue::isEmpty() const {
    return count == 0;
}

int ReservationQueue::size() const {
    return count;
}

int ReservationQueue::positionOf(const std::string& studentId) const {
    (void)studentId;
    return 0;
}

void ReservationQueue::display() const {}
