#pragma once
#include "Board.h"
#include "LevelManager.h"
#include "GameHistory.h"
#include "MoveStack.h"
#include "ActionQueue.h"

class Game {
public:
    Board board;
    LevelManager levelManager;
    GameHistory history;
    MoveStack moveStack;
    ActionQueue actionQueue;
    
    int matches;
    int flipsUsed;
    int lastScore;
    bool gameOver;
    bool gameWon;

    int selectedR1, selectedC1;
    int selectedR2, selectedC2;
    int flippedCount;

    Game();
    void startLevel(int level);
    void resetLevel();
    void selectCard(int r, int c);
    void update();
    int calculateScore();
};