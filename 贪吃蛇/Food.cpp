#include "Food.h"
#include <cstdlib>   // rand, srand
#include <ctime>     // time

Food::Food() {
    // 使用当前时间作为随机数种子
    srand(static_cast<unsigned>(time(nullptr)));
}

Food::~Food() {}

/**
 * 在游戏区域内随机生成食物
 * 确保食物不会生成在蛇身上
 * 
 * 参数：
 *   maxX, maxY - 游戏区域边界
 *   snakeBody  - 蛇的身体坐标（避免生成在蛇身上）
 */
void Food::spawn(int maxX, int maxY, const std::vector<Point>& snakeBody) {
    bool validPosition = false;

    while (!validPosition) {
        // 生成 1 ~ maxX-1 范围内的随机坐标（避开边界墙）
        int x = rand() % (maxX - 2) + 1;
        int y = rand() % (maxY - 2) + 1;

        position.set(x, y);
        validPosition = true;

        // 检查是否与蛇身重叠
        for (size_t i = 0; i < snakeBody.size(); ++i) {
            if (position == snakeBody[i]) {
                validPosition = false;
                break;
            }
        }
    }
}

/**
 * 获取食物位置
 */
Point Food::getPosition() const {
    return position;
}
