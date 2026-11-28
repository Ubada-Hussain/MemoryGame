#include "Game.h"

Game::Game() {
    matches = 0;
    flipsUsed = 0;
    lastScore = 0;
    gameOver = false;
    gameWon = false;
    selectedR1 = -1; selectedC1 = -1;
    selectedR2 = -1; selectedC2 = -1;
    flippedCount = 0;
}

void Game::startLevel(int level) {
    levelManager.currentLevel = level;
    resetLevel();
}

void Game::resetLevel() {
    board.initializeBoard();
    moveStack.clear();
    actionQueue.clear();
    matches = 0;
    flipsUsed = 0;
    lastScore = 0;
    gameOver = false;
    gameWon = false;
    selectedR1 = -1; selectedC1 = -1;
    selectedR2 = -1; selectedC2 = -1;
    flippedCount = 0;
}

int Game::calculateScore() {
    int remainingFlips = levelManager.getMaxFlips() - flipsUsed;
    if (remainingFlips < 0) remainingFlips = 0;
    return (matches * 100) + (remainingFlips * 10);
}

void Game::selectCard(int r, int c) {
    if (gameOver || !actionQueue.isEmpty()) return;
    if (board.cards[r][c].isFlipped || board.cards[r][c].isMatched) return;

    board.cards[r][c].isFlipped = true;
    flipsUsed++;
    moveStack.push(r, c, board.cards[r][c].value);

    if (flippedCount == 0) {
        selectedR1 = r;
        selectedC1 = c;
        flippedCount = 1;
    } else if (flippedCount == 1) {
        selectedR2 = r;
        selectedC2 = c;
        flippedCount = 2;

        if (board.checkMatch(selectedR1, selectedC1, selectedR2, selectedC2)) {
            matches++;
            flippedCount = 0;
            selectedR1 = -1; selectedC1 = -1;
            selectedR2 = -1; selectedC2 = -1;

            if (board.isBoardComplete()) {
                gameOver = true;
                gameWon = true;
                lastScore = calculateScore();
                history.addRecord(lastScore, flipsUsed, levelManager.currentLevel);
                levelManager.unlockNextLevel();
            }
        } else {
            actionQueue.enqueue(selectedR1, selectedC1, selectedR2, selectedC2, 0.8f);
        }
    }

    if (!gameOver && !gameWon && flipsUsed >= levelManager.getMaxFlips() && flippedCount == 0) {
        gameOver = true;
        lastScore = calculateScore();
        history.addRecord(lastScore, flipsUsed, levelManager.currentLevel);
    }
}

void Game::update() {
    if (!actionQueue.isEmpty()) {
        PendingAction* currentAction = actionQueue.front();
        currentAction->timer -= 0.016f;

        if (currentAction->timer <= 0.0f) {
            PendingAction done = actionQueue.dequeue();
            board.cards[done.r1][done.c1].isFlipped = false;
            board.cards[done.r2][done.c2].isFlipped = false;
            flippedCount = 0;
            selectedR1 = -1; selectedC1 = -1;
            selectedR2 = -1; selectedC2 = -1;

            if (!gameOver && flipsUsed >= levelManager.getMaxFlips() && !board.isBoardComplete()) {
                gameOver = true;
                lastScore = calculateScore();
                history.addRecord(lastScore, flipsUsed, levelManager.currentLevel);
            }
        }
    }
}