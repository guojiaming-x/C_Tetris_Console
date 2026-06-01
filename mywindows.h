#ifndef MYWINDOWS_H_INCLUDED
#define MYWINDOWS_H_INCLUDED

/* 系统调用模块 */

#include <windows.h>

// 初始化句柄
extern void initHandle();

// 设置颜色
extern void setColor(int color);

// 设置光标是否可见
extern void setCursorVisible(int flag);

// 设置位置
extern void setPos(int x, int y);

// 设置窗口大小
extern void setWindowSize(int w, int h);

// 设置标题
extern void setTitle(char title[40]);

// 关闭句柄
extern void closeHandle();

#endif // MYWINDOWS_H_INCLUDED
