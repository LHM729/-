#include "Snake.h"

// 四种颜色方案：绿色、蓝色、紫色、橙色
const COLORREF Snake::HEAD_COLORS[] = {
    RGB(0, 220, 0),   // 绿色
    RGB(0, 120, 255), // 蓝色
    RGB(200, 0, 255), // 紫色
    RGB(255, 150, 0)  // 橙色
};
const COLORREF Snake::BODY_COLORS[] = {
    RGB(0, 150, 0),   // 深绿
    RGB(0, 80, 200),  // 深蓝
    RGB(150, 0, 200), // 深紫
    RGB(200, 120, 0)  // 深橙
};

/**
 * 构造函数：初始化蛇
 * 初始位置在屏幕中央，长度为 3，方向向右
 */
Snake::Snake(int startX, int startY)
    : direction(DIR_RIGHT), needGrow(false), colorIndex(0),
      headColor(HEAD_COLORS[0]), bodyColor(BODY_COLORS[0]) {
    // 初始蛇身：从头部开始，向左延伸 2 节
    body.push_back(Point(startX, startY));       // 头部
    body.push_back(Point(startX - 1, startY));   // 第二节
    body.push_back(Point(startX - 2, startY));   // 第三节
}

Snake::~Snake() {}

/**
 * 设置方向
 * 规则：不能反向（比如正在向右时不能直接向左）
 * 返回 true 表示方向设置成功
 */
bool Snake::setDirection(Direction newDir) {
    // 不能原地掉头
    if ((direction == DIR_UP    && newDir == DIR_DOWN) ||
        (direction == DIR_DOWN  && newDir == DIR_UP)   ||
        (direction == DIR_LEFT  && newDir == DIR_RIGHT) ||
        (direction == DIR_RIGHT && newDir == DIR_LEFT)) {
        return false;
    }
    direction = newDir;
    return true;
}

/**
 * 切换蛇的颜色（按 C 键调用）
 * 在四种颜色方案中循环切换
 */
void Snake::switchColor() {
    colorIndex = (colorIndex + 1) % COLOR_COUNT;
    headColor = HEAD_COLORS[colorIndex];
    bodyColor = BODY_COLORS[colorIndex];
}

/**
 * 指定颜色方案（0=绿 1=蓝 2=紫 3=橙）
 */
void Snake::setColorByIndex(int index) {
    if (index < 0 || index >= COLOR_COUNT) return;
    colorIndex = index;
    headColor = HEAD_COLORS[colorIndex];
    bodyColor = BODY_COLORS[colorIndex];
}

/**
 * 获取蛇头颜色
 */
COLORREF Snake::getHeadColor() const {
    return headColor;
}

/**
 * 获取蛇身颜色
 */
COLORREF Snake::getBodyColor() const {
    return bodyColor;
}

/**
 * 获取蛇头下一个位置的坐标
 * 用于预判蛇头将要移动到的位置（检测碰撞）
 */
Point Snake::getNextHead() const {
    Point head = body[0];
    switch (direction) {
        case DIR_UP:    head.set(head.getX(), head.getY() - 1); break;
        case DIR_DOWN:  head.set(head.getX(), head.getY() + 1); break;
        case DIR_LEFT:  head.set(head.getX() - 1, head.getY()); break;
        case DIR_RIGHT: head.set(head.getX() + 1, head.getY()); break;
        default: break;
    }
    return head;
}

/**
 * 蛇移动一步
 * 核心算法：
 * 0. 从方向队列中取出一个有效方向（如果有）
 * 1. 计算新头部位置
 * 2. 将新头部插入到 body 最前面
 * 3. 如果不需要增长，则移除尾部（保持长度不变）
 * 4. 如果需要增长，保留尾部（长度 +1），并重置增长标记
 */
void Snake::move() {
    // 计算新头部位置
    Point newHead = getNextHead();

    // 在 body 最前面插入新头部
    body.insert(body.begin(), newHead);

    // 如果不需要增长，移除尾部
    if (!needGrow) {
        body.pop_back();
    } else {
        needGrow = false;  // 增长完成，重置标记
    }
}

/**
 * 标记蛇需要增长（吃到食物时调用）
 */
void Snake::markGrow() {
    needGrow = true;
}

/**
 * 检查蛇头是否与身体相撞（从第 2 节开始检查）
 */
bool Snake::checkSelfCollision() const {
    Point head = body[0];
    // 从索引 1 开始（跳过蛇头自身）
    for (size_t i = 1; i < body.size(); ++i) {
        if (head == body[i]) {
            return true;  // 蛇头碰到了身体
        }
    }
    return false;
}

/**
 * 检查某个点是否在蛇身上（用于食物生成时避免生成在蛇身上）
 */
bool Snake::isOnSnake(const Point& p) const {
    for (size_t i = 0; i < body.size(); ++i) {
        if (p == body[i]) {
            return true;
        }
    }
    return false;
}

/**
 * 获取蛇头位置
 */
Point Snake::getHead() const {
    return body[0];
}

/**
 * 获取蛇的全部身体
 */
const std::vector<Point>& Snake::getBody() const {
    return body;
}

/**
 * 获取当前方向
 */
Direction Snake::getDirection() const {
    return direction;
}
