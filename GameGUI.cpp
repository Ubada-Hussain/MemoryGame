#include "GameGUI.h"
#include <iostream>

GameGUI::GameGUI() {
    screenWidth = 800;
    screenHeight = 600;
    currentState = SCREEN_NAME_ENTRY;
    playerName = "";
}

void GameGUI::drawCustomText(const char* text, int posX, int posY, int fontSize, Color color) {
    DrawTextEx(gameFont, text, { (float)posX, (float)posY }, (float)fontSize, 1.5f, color);
}

void GameGUI::run() {
    InitWindow(screenWidth, screenHeight, "Memory Card Matching Game");
    SetTargetFPS(60);

    gameFont = LoadFontEx("C:/Windows/Fonts/times.ttf", 48, 0, 0);
    SetTextureFilter(gameFont.texture, TEXTURE_FILTER_BILINEAR);

    while (!WindowShouldClose()) {
        game.update();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch (currentState) {
            case SCREEN_NAME_ENTRY:
                drawNameEntry();
                break;
            case SCREEN_MAIN_MENU:
                drawMainMenu();
                break;
            case SCREEN_LEVEL_SELECT:
                drawLevelSelect();
                break;
            case SCREEN_GAMEPLAY:
                drawGameplay();
                break;
            case SCREEN_RESULT:
                drawResult();
                break;
            case SCREEN_LEADERBOARD:
                drawLeaderboard();
                break;
            case SCREEN_HOW_TO_PLAY:
                drawHowToPlay();
                break;
        }

        EndDrawing();
    }

    UnloadFont(gameFont);
    CloseWindow();
}

void GameGUI::drawNameEntry() {
    drawCustomText("ENTER YOUR NAME", 275, 150, 28, DARKBLUE);

    Rectangle textBox = { 250, 220, 300, 40 };
    DrawRectangleRec(textBox, LIGHTGRAY);
    DrawRectangleLines((int)textBox.x, (int)textBox.y, (int)textBox.width, (int)textBox.height, BLUE);

    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= 32) && (key <= 125) && (playerName.length() < 15)) {
            playerName += (char)key;
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !playerName.empty()) {
        playerName.pop_back();
    }

    drawCustomText(playerName.c_str(), (int)textBox.x + 10, (int)textBox.y + 8, 24, BLACK);

    Rectangle btnContinue = { 320, 300, 160, 40 };
    DrawRectangleRec(btnContinue, DARKBLUE);
    drawCustomText("CONTINUE", 342, 309, 22, WHITE);

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouse, btnContinue) && !playerName.empty()) {
            currentState = SCREEN_MAIN_MENU;
        }
    }
}

void GameGUI::drawMainMenu() {
    drawCustomText("MEMORY CARD MATCHING GAME", 165, 80, 30, DARKBLUE);
    std::string welcomeStr = "Welcome, " + playerName + "!";
    drawCustomText(welcomeStr.c_str(), 305, 130, 24, DARKGRAY);

    Rectangle btnStart = { 300, 180, 200, 45 };
    Rectangle btnLeaderboard = { 300, 245, 200, 45 };
    Rectangle btnHowToPlay = { 300, 310, 200, 45 };
    Rectangle btnChangeName = { 300, 375, 200, 45 };
    Rectangle btnExit = { 300, 440, 200, 45 };

    DrawRectangleRec(btnStart, BLUE);
    drawCustomText("START GAME", 332, 191, 22, WHITE);

    DrawRectangleRec(btnLeaderboard, BLUE);
    drawCustomText("LEADERBOARD", 322, 256, 22, WHITE);

    DrawRectangleRec(btnHowToPlay, BLUE);
    drawCustomText("HOW TO PLAY", 325, 321, 22, WHITE);

    DrawRectangleRec(btnChangeName, BLUE);
    drawCustomText("CHANGE NAME", 320, 386, 22, WHITE);

    DrawRectangleRec(btnExit, DARKGRAY);
    drawCustomText("EXIT", 372, 451, 22, WHITE);

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouse, btnStart)) {
            currentState = SCREEN_LEVEL_SELECT;
        } else if (CheckCollisionPointRec(mouse, btnLeaderboard)) {
            currentState = SCREEN_LEADERBOARD;
        } else if (CheckCollisionPointRec(mouse, btnHowToPlay)) {
            currentState = SCREEN_HOW_TO_PLAY;
        } else if (CheckCollisionPointRec(mouse, btnChangeName)) {
            currentState = SCREEN_NAME_ENTRY;
        } else if (CheckCollisionPointRec(mouse, btnExit)) {
            CloseWindow();
        }
    }
}

void GameGUI::drawLevelSelect() {
    drawCustomText("SELECT DIFFICULTY", 255, 80, 30, DARKBLUE);

    Rectangle btnEasy = { 300, 180, 200, 50 };
    Rectangle btnMedium = { 300, 260, 200, 50 };
    Rectangle btnHard = { 300, 340, 200, 50 };
    Rectangle btnBack = { 300, 440, 200, 40 };

    DrawRectangleRec(btnEasy, GREEN);
    drawCustomText("EASY (30 Flips)", 328, 194, 21, WHITE);

    if (game.levelManager.canPlayLevel(2)) {
        DrawRectangleRec(btnMedium, ORANGE);
        drawCustomText("MEDIUM (24 Flips)", 315, 274, 21, WHITE);
    } else {
        DrawRectangleRec(btnMedium, LIGHTGRAY);
        drawCustomText("MEDIUM (LOCKED)", 312, 274, 20, DARKGRAY);
    }

    if (game.levelManager.canPlayLevel(3)) {
        DrawRectangleRec(btnHard, RED);
        drawCustomText("HARD (20 Flips)", 328, 354, 21, WHITE);
    } else {
        DrawRectangleRec(btnHard, LIGHTGRAY);
        drawCustomText("HARD (LOCKED)", 325, 354, 20, DARKGRAY);
    }

    DrawRectangleRec(btnBack, DARKGRAY);
    drawCustomText("BACK TO MENU", 322, 449, 20, WHITE);

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouse, btnEasy)) {
            game.startLevel(1);
            currentState = SCREEN_GAMEPLAY;
        } else if (CheckCollisionPointRec(mouse, btnMedium) && game.levelManager.canPlayLevel(2)) {
            game.startLevel(2);
            currentState = SCREEN_GAMEPLAY;
        } else if (CheckCollisionPointRec(mouse, btnHard) && game.levelManager.canPlayLevel(3)) {
            game.startLevel(3);
            currentState = SCREEN_GAMEPLAY;
        } else if (CheckCollisionPointRec(mouse, btnBack)) {
            currentState = SCREEN_MAIN_MENU;
        }
    }
}

void GameGUI::drawGameplay() {
    std::string levelStr = "Level: " + std::to_string(game.levelManager.currentLevel);
    std::string matchStr = "Matches: " + std::to_string(game.matches) + " / 8";
    std::string flipsStr = "Flips Left: " + std::to_string(game.levelManager.getMaxFlips() - game.flipsUsed);

    drawCustomText(levelStr.c_str(), 40, 20, 24, DARKBLUE);
    drawCustomText(matchStr.c_str(), 200, 20, 24, DARKBLUE);
    drawCustomText(flipsStr.c_str(), 410, 20, 24, RED);

    Rectangle btnRestart = { 615, 12, 85, 32 };
    DrawRectangleRec(btnRestart, ORANGE);
    drawCustomText("RESTART", 622, 19, 17, WHITE);

    Rectangle btnMenu = { 710, 12, 70, 32 };
    DrawRectangleRec(btnMenu, DARKGRAY);
    drawCustomText("MENU", 721, 19, 17, WHITE);

    int startX = 180;
    int startY = 80;
    int cardSize = 100;
    int gap = 15;

    Vector2 mouse = GetMousePosition();

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            Rectangle cardRect = { (float)(startX + c * (cardSize + gap)), (float)(startY + r * (cardSize + gap)), (float)cardSize, (float)cardSize };

            if (game.board.cards[r][c].isMatched) {
                DrawRectangleRec(cardRect, GREEN);
                drawCustomText(std::to_string(game.board.cards[r][c].value).c_str(), (int)cardRect.x + 38, (int)cardRect.y + 26, 48, WHITE);
            } else if (game.board.cards[r][c].isFlipped) {
                DrawRectangleRec(cardRect, RAYWHITE);
                DrawRectangleLines((int)cardRect.x, (int)cardRect.y, (int)cardRect.width, (int)cardRect.height, BLUE);
                drawCustomText(std::to_string(game.board.cards[r][c].value).c_str(), (int)cardRect.x + 38, (int)cardRect.y + 26, 48, BLUE);
            } else {
                DrawRectangleRec(cardRect, BLUE);
                DrawRectangleLines((int)cardRect.x, (int)cardRect.y, (int)cardRect.width, (int)cardRect.height, DARKBLUE);
            }

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, cardRect)) {
                game.selectCard(r, c);
            }
        }
    }

    if (!game.moveStack.isEmpty()) {
        MoveNode lastMove = game.moveStack.peek();
        std::string stackStr = "Last Move (Stack Top): Row " + std::to_string(lastMove.row + 1) + ", Col " + std::to_string(lastMove.col + 1) + " [Val: " + std::to_string(lastMove.value) + "]";
        drawCustomText(stackStr.c_str(), 180, 555, 20, DARKGRAY);
    } else {
        drawCustomText("Last Move (Stack Top): None", 180, 555, 20, GRAY);
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouse, btnRestart)) {
            game.resetLevel();
        } else if (CheckCollisionPointRec(mouse, btnMenu)) {
            currentState = SCREEN_MAIN_MENU;
        }
    }

    if (game.gameOver) {
        currentState = SCREEN_RESULT;
    }
}

void GameGUI::drawResult() {
    if (game.gameWon) {
        drawCustomText("LEVEL COMPLETE!", 265, 120, 34, GREEN);
    } else {
        drawCustomText("LEVEL FAILED!", 290, 120, 34, RED);
    }

    std::string matchStr = "Matches Found: " + std::to_string(game.matches) + " / 8";
    std::string flipsStr = "Flips Used: " + std::to_string(game.flipsUsed);
    std::string scoreStr = "Score Earned: " + std::to_string(game.lastScore);

    drawCustomText(matchStr.c_str(), 300, 190, 24, DARKGRAY);
    drawCustomText(flipsStr.c_str(), 320, 225, 24, DARKGRAY);
    drawCustomText(scoreStr.c_str(), 305, 260, 26, DARKBLUE);

    Rectangle btnRetry = { 220, 340, 160, 45 };
    Rectangle btnMenu = { 420, 340, 160, 45 };
    Rectangle btnNext = { 320, 410, 160, 45 };

    DrawRectangleRec(btnRetry, ORANGE);
    drawCustomText("RETRY", 268, 351, 22, WHITE);

    DrawRectangleRec(btnMenu, BLUE);
    drawCustomText("MAIN MENU", 436, 351, 22, WHITE);

    if (game.gameWon && game.levelManager.currentLevel < 3) {
        DrawRectangleRec(btnNext, GREEN);
        drawCustomText("NEXT LEVEL", 334, 421, 22, WHITE);
    }

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mouse, btnRetry)) {
            game.resetLevel();
            currentState = SCREEN_GAMEPLAY;
        } else if (CheckCollisionPointRec(mouse, btnMenu)) {
            currentState = SCREEN_MAIN_MENU;
        } else if (game.gameWon && game.levelManager.currentLevel < 3 && CheckCollisionPointRec(mouse, btnNext)) {
            game.startLevel(game.levelManager.currentLevel + 1);
            currentState = SCREEN_GAMEPLAY;
        }
    }
}

void GameGUI::drawLeaderboard() {
    drawCustomText("LEADERBOARD (LINKED LIST RECORDS)", 165, 60, 26, DARKBLUE);

    std::string bestStr = "Best Score: " + std::to_string(game.history.getBestScore());
    drawCustomText(bestStr.c_str(), 325, 105, 24, GREEN);

    if (game.history.head == nullptr) {
        drawCustomText("No games played yet in this session.", 230, 220, 22, GRAY);
    } else {
        int yPos = 160;
        int count = 1;
        RecordNode* current = game.history.head;
        while (current != nullptr && count <= 6) {
            std::string rowStr = "#" + std::to_string(count) + " | Player: " + playerName +
                                 " | Level: " + std::to_string(current->level) +
                                 " | Flips: " + std::to_string(current->flips) +
                                 " | Score: " + std::to_string(current->score);
            drawCustomText(rowStr.c_str(), 120, yPos, 21, BLACK);
            yPos += 35;
            count++;
            current = current->next;
        }
    }

    Rectangle btnBack = { 320, 450, 160, 40 };
    DrawRectangleRec(btnBack, DARKGRAY);
    drawCustomText("BACK", 372, 459, 22, WHITE);

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, btnBack)) {
        currentState = SCREEN_MAIN_MENU;
    }
}

void GameGUI::drawHowToPlay() {
    drawCustomText("HOW TO PLAY", 305, 80, 30, DARKBLUE);

    drawCustomText("1. Click two face-down cards to reveal them.", 170, 160, 22, BLACK);
    drawCustomText("2. If the numbers match, they remain revealed.", 170, 200, 22, BLACK);
    drawCustomText("3. If they don't match, they flip back down.", 170, 240, 22, BLACK);
    drawCustomText("4. Find all 8 matching pairs before flips run out.", 170, 280, 22, BLACK);
    drawCustomText("5. Complete Easy to unlock Medium, and Medium for Hard.", 170, 320, 22, BLACK);

    Rectangle btnBack = { 320, 420, 160, 40 };
    DrawRectangleRec(btnBack, DARKGRAY);
    drawCustomText("BACK", 372, 429, 22, WHITE);

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, btnBack)) {
        currentState = SCREEN_MAIN_MENU;
    }
}