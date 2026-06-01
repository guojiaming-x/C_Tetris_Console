#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED

/* 游戏逻辑模块 */

#include <stdio.h>
#include <time.h>

// 定义方块结构体， 一个结构体代表有这样的一个方块
typedef struct{
    int x;
    int y;
    int shape;
    int status;
    int color;
}Block;

// 产生第一个方块
extern void startBlock();

// 随机产生下一个方块
extern void randBlock();

// 拷贝方块
extern void copyBlock();

// 碰撞检测
extern int crush(int x, int y, int shape, int status);


// 绘制游戏边框
extern void printWindow(int x, int y);

// 初始化游戏
extern void initGame();

// 绘制界面提示信息等内容
extern void printInterface();

// 打印分数和等级
extern void printGL(int num);

// 打印方块
extern void printBlock(int x, int y, int shape, int status, int color);

// 清除方块
extern void deleteBlock(int x, int y, int shape, int status);

// 方块左移
extern void blockLeft();

// 方块右移
extern void blockRight();

// 方块下落
extern int blockDown();

// 方块变形
extern void blockChange();

// 方块直接下落
extern void blockBottom();

// 游戏暂停
extern void pause();

// 保存方块
extern void saveBlock();

// 刷新游戏区域
extern void updateGame();

// 消行检测
extern void lineClear();

// 消行下移
extern void lineDown(int line);

// 游戏结束动画
extern void printOver();

// 重新开始提示
extern void printFinish();

// 重新开始
extern void againGame();

// 打印开始界面
extern void printStart(int x, int y);

// 清除开始动画
extern void clearStart(int x, int y);

// 动画
extern void printAnimation();

#endif // GAME_H_INCLUDED
