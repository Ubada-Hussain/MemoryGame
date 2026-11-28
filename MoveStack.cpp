#include "MoveStack.h"

MoveStack::MoveStack() {
    topIndex = -1;
}

bool MoveStack::isEmpty() {
    return topIndex == -1;
}

bool MoveStack::isFull() {
    return topIndex >= 99;
}

void MoveStack::push(int r, int c, int val) {
    if (!isFull()) {
        topIndex++;
        arr[topIndex].row = r;
        arr[topIndex].col = c;
        arr[topIndex].value = val;
    }
}

MoveNode MoveStack::pop() {
    MoveNode emptyNode = { -1, -1, 0 };
    if (!isEmpty()) {
        return arr[topIndex--];
    }
    return emptyNode;
}

MoveNode MoveStack::peek() {
    MoveNode emptyNode = { -1, -1, 0 };
    if (!isEmpty()) {
        return arr[topIndex];
    }
    return emptyNode;
}

int MoveStack::size() {
    return topIndex + 1;
}

void MoveStack::clear() {
    topIndex = -1;
}