/**
 * 贪吃蛇 —— 面向对象程序设计课程设计
 *
 * 项目简介：
 *   经典贪吃蛇游戏的 C++ 实现，采用面向对象编程思想，
 *   使用 EasyX 图形库实现图形化界面。
 *   包含开始界面、难度选择、得分系统和文件存档功能。
 *
 * 知识点覆盖：
 *   1. 类和对象（封装、类的组合）
 *   2. 构造函数和析构函数
 *   3. this 指针
 *   4. const 成员函数
 *   5. 静态常量成员（static const）
 *   6. 运算符重载（== 和 =）
 *   7. 标准库 vector 容器
 *   8. 枚举类型（Direction）
 *   9. 文件流（ifstream / ofstream）
 *   10. 随机数生成（rand / srand）
 *   11. EasyX 图形库（initgraph、绘图函数、批量绘图）
 *   12. Windows API（GetAsyncKeyState 键盘检测）
 *   13. Lambda 表达式（难度选择菜单）
 *   14. 引用和 const 引用
 */

#include "Game.h"

/**
 * 程序入口
 * 流程：开始画面 → 难度选择 → 游戏运行 → 结束画面
 */
int main() {
    // 创建游戏对象（构造函数中完成初始化）
    Game game;

    // 显示开始画面
    game.showStartScreen();

    // 运行游戏（内部包含难度选择、游戏主循环和结束画面）
    game.run();

    // 程序结束，Game 的析构函数自动保存最高分
    return 0;
}
