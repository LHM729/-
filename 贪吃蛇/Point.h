#ifndef POINT_H
#define POINT_H

/**
 * Point 类
 * 功能：表示二维平面上的一个坐标点
 * 作用：蛇的身体、食物等都由 Point 构成
 * 知识点：类的定义、构造函数、运算符重载
 */
class Point {
private:
    int x;  // 横坐标
    int y;  // 纵坐标

public:
    // 构造函数（带默认参数）
    Point(int x = 0, int y = 0);

    // 拷贝构造函数
    Point(const Point& other);

    // 析构函数
    ~Point();

    // getter / setter（封装性的体现）
    int getX() const;
    int getY() const;
    void setX(int x);
    void setY(int y);
    void set(int x, int y);

    // 运算符重载：判断两个点是否相等
    bool operator==(const Point& other) const;

    // 运算符重载：赋值
    Point& operator=(const Point& other);
};

#endif
