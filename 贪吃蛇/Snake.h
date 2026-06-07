#ifndef SNAKE_H
#define SNAKE_H

#include "Point.h"
#include <vector>
#include <windows.h>   // COLORREF

// 方向枚举
enum Direction {
    DIR_NONE = 0,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
};

/**
 * Snake 类
 * 功能：控制蛇的行为，包括移动、转向、成长、碰撞检测等
 * 知识点：类的封装、vector 容器、枚举类型
 */
class Snake {
private:
    std::vector<Point> body;       // 蛇的身体
    Direction direction;           // 当前移动方向
    bool needGrow;                 // 是否需要增长

    COLORREF headColor;            // 蛇头颜色
    COLORREF bodyColor;            // 蛇身颜色

    // 四种颜色方案循环
    static const int COLOR_COUNT = 4;
    static const COLORREF HEAD_COLORS[COLOR_COUNT];
    static const COLORREF BODY_COLORS[COLOR_COUNT];
    int colorIndex;                // 当前颜色方案索引

public:
    Snake(int startX, int startY);
    ~Snake();

    // 设置方向（带防反转检测，立即生效）
    bool setDirection(Direction newDir);

    // 获取蛇头下一个位置
    Point getNextHead() const;

    // 移动一步
    void move();

    // 标记需要增长
    void markGrow();

    // 检查蛇头是否与身体相撞
    bool checkSelfCollision() const;

    // 检查某个点是否在蛇身上
    bool isOnSnake(const Point& p) const;

    // 获取蛇的头部位置
    Point getHead() const;

    // 获取蛇的全部身体
    const std::vector<Point>& getBody() const;

    // 切换蛇的颜色
    void switchColor();

    // 指定颜色方案（0=绿 1=蓝 2=紫 3=橙）
    void setColorByIndex(int index);

    // 获取蛇头/蛇身颜色
    COLORREF getHeadColor() const;
    COLORREF getBodyColor() const;

    // 获取当前方向
    Direction getDirection() const;
};

#endif
