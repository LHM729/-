#include "Point.h"

// 构造函数
Point::Point(int x, int y) : x(x), y(y) {}

// 拷贝构造函数
Point::Point(const Point& other) : x(other.x), y(other.y) {}

// 析构函数
Point::~Point() {}

// 获取横坐标
int Point::getX() const { return x; }

// 获取纵坐标
int Point::getY() const { return y; }

// 设置横坐标
void Point::setX(int x) { this->x = x; }

// 设置纵坐标
void Point::setY(int y) { this->y = y; }

// 同时设置横纵坐标
void Point::set(int x, int y) {
    this->x = x;
    this->y = y;
}

// 运算符重载：判断两个点是否相等
bool Point::operator==(const Point& other) const {
    return (this->x == other.x) && (this->y == other.y);
}

// 运算符重载：赋值
Point& Point::operator=(const Point& other) {
    if (this != &other) {
        this->x = other.x;
        this->y = other.y;
    }
    return *this;
}
