#pragma once

struct PendingAction {
    int r1, c1;
    int r2, c2;
    float timer;
};

class ActionQueue {
private:
    PendingAction arr[20];
    int frontIndex;
    int rearIndex;
    int count;

public:
    ActionQueue();
    bool isEmpty();
    bool isFull();
    void enqueue(int r1, int c1, int r2, int c2, float delay);
    PendingAction dequeue();
    PendingAction* front();
    void clear();
};