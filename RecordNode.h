#pragma once

struct RecordNode {
    int score;
    int flips;
    int level;
    RecordNode* next;

    RecordNode(int s, int f, int l) {
        score = s;
        flips = f;
        level = l;
        next = nullptr;
    }
};