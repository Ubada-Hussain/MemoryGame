#include "ActionQueue.h"

ActionQueue::ActionQueue() {
    frontIndex = 0;
    rearIndex = -1;
    count = 0;
}

bool ActionQueue::isEmpty() {
    return count == 0;
}

bool ActionQueue::isFull() {
    return count == 20;
}

void ActionQueue::enqueue(int r1, int c1, int r2, int c2, float delay) {
    if (!isFull()) {
        rearIndex = (rearIndex + 1) % 20;
        arr[rearIndex].r1 = r1;
        arr[rearIndex].c1 = c1;
        arr[rearIndex].r2 = r2;
        arr[rearIndex].c2 = c2;
        arr[rearIndex].timer = delay;
        count++;
    }
}

PendingAction ActionQueue::dequeue() {
    PendingAction emptyAction = { -1, -1, -1, -1, 0.0f };
    if (!isEmpty()) {
        PendingAction item = arr[frontIndex];
        frontIndex = (frontIndex + 1) % 20;
        count--;
        return item;
    }
    return emptyAction;
}

PendingAction* ActionQueue::front() {
    if (!isEmpty()) {
        return &arr[frontIndex];
    }
    return nullptr;
}

void ActionQueue::clear() {
    frontIndex = 0;
    rearIndex = -1;
    count = 0;
}