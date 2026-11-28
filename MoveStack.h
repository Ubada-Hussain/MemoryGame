#pragma once

struct MoveNode {
    int row;
    int col;
    int value;
};

class MoveStack {
private:
    MoveNode arr[100];
    int topIndex;

public:
    MoveStack();
    bool isEmpty();
    bool isFull();
    void push(int r, int c, int val);
    MoveNode pop();
    MoveNode peek();
    int size();
    void clear();
};