#include "mywindows.h"

HANDLE handle;  // 句柄

// 初始化句柄
void initHandle()
{
    handle = GetStdHandle(STD_OUTPUT_HANDLE);
}

// 设置颜色
void setColor(int color)
{
    SetConsoleTextAttribute(handle, color);
}

// 设置光标是否可见
void setCursorVisible(int flag)
{
    CONSOLE_CURSOR_INFO info;  // 光标信息
    info.bVisible = flag;   // 光标是否可见
    info.dwSize = 100;   // 光标宽度 1-100
    SetConsoleCursorInfo(handle, &info);
}

// 设置位置
void setPos(int x, int y)
{
    COORD coord = {x*2, y};
    SetConsoleCursorPosition(handle, coord);
}

// 设置窗口大小
void setWindowSize(int w, int h)
{
    // 设置控制台屏幕缓冲区大小
    COORD coord = {w, h};
    SetConsoleScreenBufferSize(handle, coord);
    // 设置控制台窗口的显示区域大小  0,0左上角坐标  w-1,h-1右下角坐标
    SMALL_RECT rect = {0, 0, w-1, h-1};
    // 设置控制台窗口的显示区域  1  指示是否启用显示区域的更新
    SetConsoleWindowInfo(handle, 1, &rect);
}

// 设置标题
void setTitle(char title[40])
{
    SetConsoleTitle(title);
}

// 关闭句柄
void closeHandle()
{
    closeHandle();
}

// ctrl + c  复制
// ctrl + v  粘贴
// ctrl + s  保存
// ctrl + a  全选
// ctrl + d  代码复制到下一行




