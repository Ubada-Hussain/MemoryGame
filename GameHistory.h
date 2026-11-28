#pragma once
#include "RecordNode.h"

class GameHistory {
public:
    RecordNode* head;

    GameHistory();
    ~GameHistory();
    void addRecord(int score, int flips, int level);
    int getBestScore();
    void clearHistory();
};