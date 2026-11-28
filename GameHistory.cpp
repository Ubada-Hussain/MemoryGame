#include "GameHistory.h"

GameHistory::GameHistory() {
    head = nullptr;
}

GameHistory::~GameHistory() {
    clearHistory();
}

void GameHistory::addRecord(int score, int flips, int level) {
    RecordNode* newNode = new RecordNode(score, flips, level);
    newNode->next = head;
    head = newNode;
}

int GameHistory::getBestScore() {
    int best = 0;
    RecordNode* current = head;
    while (current != nullptr) {
        if (current->score > best) {
            best = current->score;
        }
        current = current->next;
    }
    return best;
}

void GameHistory::clearHistory() {
    RecordNode* current = head;
    while (current != nullptr) {
        RecordNode* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
}