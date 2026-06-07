#ifndef GAME_H
#define GAME_H

#include "Snake.h"
#include "Food.h"
#include <graphics.h>   // EasyX
#include <string>

class Game {
private:
    static const int COLS      = 40;
    static const int ROWS      = 26;
    static const int CELL_SIZE = 30;
    static const int UI_HEIGHT = 45;

    static const int WIN_WIDTH  = COLS * CELL_SIZE;
    static const int WIN_HEIGHT = ROWS * CELL_SIZE + UI_HEIGHT;

    static const COLORREF COL_BG1       = RGB(235, 235, 210);
    static const COLORREF COL_BG2       = RGB(225, 225, 200);
    static const COLORREF COL_WALL      = RGB(80, 80, 80);
    static const COLORREF COL_SNAKE_HEAD = RGB(0, 220, 0);
    static const COLORREF COL_SNAKE_BODY = RGB(0, 150, 0);
    static const COLORREF COL_FOOD      = RGB(220, 50, 50);
    static const COLORREF COL_UI_BG     = RGB(40, 40, 40);
    static const COLORREF COL_WHITE     = RGB(255, 255, 255);

    Snake snake;
    Food  food;
    int   score;
    int   highScore;
    int   speed;
    bool  isGameOver;
    bool  isWin;

    int gameToX(int col) const;
    int gameToY(int row) const;

    // EasyX 绘图函数（配合 BeginBatchDraw / EndBatchDraw 防闪烁）
    void drawBackground() const;
    void drawBorder() const;
    void drawSnake() const;
    void drawFood() const;
    void drawUI() const;

    void handleInput();
    void updateLogic();
    void loadHighScore();
    void saveHighScore();

public:
    Game();
    ~Game();
    void showStartScreen();
    int  selectDifficulty();
    int  selectColor();    // 在开始界面选择蛇的颜色
    void run();
    void showGameOver();
};

#endif
