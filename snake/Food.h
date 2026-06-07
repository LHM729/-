#ifndef FOOD_H
#define FOOD_H

#include "Point.h"
#include <vector>

/**
 * Food 类
 * 功能：管理食物的位置和生成
 * 知识点：类的封装、随机数生成、静态成员
 */
class Food {
private:
    Point position;  // 食物位置

public:
    Food();
    ~Food();

    // 在随机位置生成食物（确保不在蛇身上）
    void spawn(int maxX, int maxY, const std::vector<Point>& snakeBody);

    // 获取食物位置
    Point getPosition() const;
};

#endif
