#include "game.h"
#include "mywindows.h"
#include "data.h"
#include <conio.h>
#include <time.h>
#pragma warning(disable:4996)
int level = 1;
int grade = 1;

// 定义当前方块和下一个方块
Block block_cur;
Block block_next;

// 产生第一个方块
void startBlock()
{
    srand((unsigned)time(NULL));  // 设置随机种子（时间）
    block_cur.x = 22;
    block_cur.y = 1;
    // rand()是一个随机数， 形状一共七种， 对7取余，结果为0|1|2|3|4|5|6,
    block_cur.shape = rand()%7;    // 生成随机形状  10 / 7 = 1 .... 3
    block_cur.status = rand()%4;  // 生成随机形态
    block_cur.color = rand()%0x10;  // 16进制的16 随机生成颜色
    if(block_cur.color == 0x00){  // 如果生成的随机颜色是黑色，设置成 0x0f颜色
        block_cur.color = 0x0f;
    }
    printBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status, block_cur.color);
}

// 随机产生下一个方块
void randBlock()
{
    // 清除上一个生成的方块
    deleteBlock(block_next.x, block_next.y, block_next.shape, block_next.status);
    block_next.x = 34;
    block_next.y = 2;
    // rand()是一个随机数， 形状一共七种， 对7取余，结果为0|1|2|3|4|5|6,
    block_next.shape = rand()%7;    // 生成随机形状  10 / 7 = 1 .... 3
    block_next.status = rand()%4;  // 生成随机形态
    block_next.color = rand()%0x10;  // 16进制的16 随机生成颜色
    if(block_next.color == 0x00){  // 如果生成的随机颜色是黑色，设置成 0x0f颜色
        block_next.color = 0x0f;
    }
    printBlock(block_next.x, block_next.y, block_next.shape, block_next.status, block_next.color);
}

// 拷贝方块  当前方块 = 下一个方块  下一个方块=产生的下一个方块randBlock
void copyBlock()
{
    // 清除上一个生成的方块
    deleteBlock(block_next.x, block_next.y, block_next.shape, block_next.status);
    // 当前方块等于下一个方块
    block_cur = block_next;
    block_cur.x = 22;
    block_cur.y = 1;
    printBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status, block_cur.color);
    // 随机生成下一个方块
    randBlock(34, 2);
}

// 碰撞检测  基于下一个位置的检测
int crush(int x, int y, int shape, int status)
{
    int i, j;
    for(i=0; i<4; i++){
        for(j=0;j<4;j++){
            // 找到方块
            if(blockShape[shape][status][i][j] == 1){
                // 找到边框
                if(windowShape[i+y][j+x-15] == 1){
                    // 发生碰撞 方块一产生就发生碰撞
                    // 22 ， 1  生成方块的初始位置
                    if(block_cur.x == 22 && block_cur.y == 1){
                        return -2;  // 方块一产生就发生了碰撞
                    }
                    // 方块一产生没有发生碰撞，后续发生碰撞
                    return -1;
                }
            }
        }
    }
    return 0;
}

// 绘制游戏边框  x 列  y 行
void printWindow(int x, int y)
{
    int i,j; // i 行  j列
    for(i=0;i<25;i++){
        for(j=0;j<26;j++){
            if(windowShape[i][j]==1){
                setColor(0xc0);
                setPos(j+x,i+y);
                printf("%2s", "");
            }
        }
    }
}

// 绘制界面提示信息等内容
void printInterface()
{
    setColor(0x0a);

    // 打印操作说明
    setColor(0x0f);
    setPos(31, 9);
    printf("操作规则：");
    setColor(0x0b);
    setPos(32, 11);
    printf("按 a 或 A 左移");
    setPos(32, 12);
    printf("按 d 或 D 右移");
    setPos(32, 13);
    printf("按 s 或 S 下移");
    setPos(32, 14);
    printf("按 w 或 W 变形");
    setPos(32, 15);
    printf("按 空格 暂停");
    setPos(32, 16);
    printf("按 回车 直接");
}

// 打印分数和等级
void printGL(int num)
{
    switch(num){
    case 0:
        break;
    case 1:
        grade += 10; break;
    case 2:
        grade += 20; break;
    case 3:
        grade += 50; break;
    case 4:
        grade += 80; break;
    }

    setColor(0x09);
    setPos(3, 6);
    printf("分数：%d ", grade);

    setColor(0x09);
    setPos(3, 7);
    printf("等级：%d ", level);
}

void printBlock(int x, int y, int shape, int status, int color)
{
    int i, j;
    setColor(color);
    for(i=0;i<4;i++){
        for(j=0;j<4;j++){
            if(blockShape[shape][status][i][j] == 1){
                setPos(x+j,y+i);
                printf("■");
            }
        }
    }
}


void deleteBlock(int x, int y, int shape, int status)
{
    int i, j;
    for(i=0;i<4;i++){
        for(j=0;j<4;j++){
            if(blockShape[shape][status][i][j] == 1){
                setPos(x+j,y+i);
                printf("  ");  // 两个空格
            }
        }
    }
}

// 方块左移
void blockLeft()
{
    // 判断移动是否碰撞
    if(crush(block_cur.x-1, block_cur.y, block_cur.shape, block_cur.status) == -1){
        // 移动发生碰撞
        return;
    }
    // 没碰撞
    // 删除方块
    deleteBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status);
    // 改变坐标
    block_cur.x -= 1;  // block_cur = block_cur - 1
    // 重新打印
    printBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status, block_cur.color);
}

// 方块右移
void blockRight()
{
    // 判断移动是否碰撞
    if(crush(block_cur.x+1, block_cur.y, block_cur.shape, block_cur.status) == -1){
        // 移动发生碰撞
        return;
    }
    // 没碰撞
    // 删除方块
    deleteBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status);
    // 改变坐标
    block_cur.x += 1;  // block_cur = block_cur + 1
    // 重新打印
    printBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status, block_cur.color);
}

// 方块下落
int blockDown()
{
    if(crush(block_cur.x, block_cur.y+1, block_cur.shape, block_cur.status) == -1){
        // 移动发生碰撞
        // 重新产生下一个方块
        saveBlock();
        lineClear();
        copyBlock();
        updateGame();
        return -1;
    }else if(crush(block_cur.x, block_cur.y+1, block_cur.shape, block_cur.status) == -2){
        // 游戏结束，游戏结束动画/继续游戏-结束游戏提示
        return -2;
    }
    // 删除方块
    deleteBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status);
    // 改变坐标
    block_cur.y += 1;
    // 重新打印
    printBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status, block_cur.color);
}

// 方块变形
void blockChange()
{
    // 判断移动是否碰撞
    if(crush(block_cur.x, block_cur.y, block_cur.shape, block_cur.status+1)){
        return;
    }
    else{
        // 没碰撞
        // 删除方块
        deleteBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status);
        // 改变坐标
        // 形状共4种，索引为0123  当block_cur.status+1 > 4,对(block_cur.status+1)%4
        // 当(block_cur.status+1)=5  5%4 = 1.....1   取余数  余数值一般为0-3
        block_cur.status = (block_cur.status+1)%4;
        // 重新打印
        printBlock(block_cur.x, block_cur.y, block_cur.shape, block_cur.status, block_cur.color);
    }
}

// 方块直接下落
void blockBottom()
{
    while(1){
        if(crush(block_cur.x, block_cur.y+1, block_cur.shape, block_cur.status) == -1){
            // 移动发生碰撞
            // 重新产生下一个方块
            saveBlock();
            lineClear();
            copyBlock();
            updateGame();
            randBlock(32,3);
            return;
        }else if(crush(block_cur.x, block_cur.y+1, block_cur.shape, block_cur.status) == -2){
            // 游戏结束，游戏结束动画/继续游戏-结束游戏提示
            return;
        }
        else{
            ++block_cur.y;
        }
    }
}

// 游戏暂停
void pause()
{
    while(1){
        if(getch() == 32){  // Visual Studio  _getch
            // 如果按下空格键
            break;
        }
    }
}

// 保存方块
void saveBlock()
{
    int i, j;
    for(i=0;i<4;i++){
        for(j=0;j<4;j++){
            // 找到方块
            if(blockShape[block_cur.shape][block_cur.status][i][j] == 1){
                // 保存
                windowShape[i+block_cur.y][j+block_cur.x-15] = 1;
            }
        }
    }
}


// 刷新游戏区域
void updateGame(){
    int i, j;
    for(i=1;i<24;i++){
        for(j=1;j<15;j++){
            if(windowShape[i][j] == 1){
                setColor(0x0e);
                setPos(j+15, i);
                printf("■");
            }else{
                setColor(0x00);  // 如果你的背景为白色，设置为0xff
                setPos(j+15, i);
                printf("%2s", "");
            }
        }
    }
}

// 消行检测
void lineClear()
{
    int i, j;
    int number = 0;
    for(i=23;i>1;i--){
        int total = 0;
        for(j=1;j<15;j++){
            total += windowShape[i][j];
        }
        if(total == 14){
            lineDown(i);
            i+=1;
            number += 1;
        }
    }
    printGL(number);  // 积分函数
}

// 消行下移
void lineDown(int line)
{
    int i, j;
    for(i=line;i>1;i--){
        for(j=1; j<15; j++){
            windowShape[i][j] = windowShape[i-1][j];
        }
    }
}

// 游戏结束动画
void printOver()
{
    int i, j;
    for(i=23;i>0;i--){
        for(j=14;j>0;j--){
            setColor(0x76);
            setPos(j+15,i);
            printf("★");
            Sleep(5);
        }
    }
}

// 重新开始提示
void printFinish()
{
    setColor(0x0d);
    setPos(21,8);
    printf("游戏结束！");
    setPos(16,9);
    printf("按Y重新开始！");
    setPos(23,9);
    printf("按N游戏结束！");

    switch(getch()){  // vs  _getch
    case 'y':
    case 'Y':
        againGame();break;
    case 'n':
    case 'N':
        break;
    case 13:
        printFinish();break;
    default:
        printFinish();break;
    }
}

// 重新开始
void againGame()
{
    setColor(0x00);
    system("cls");  // 清屏
    // 初始化游戏池
    int i,j;
    for(i=1;i<24;i++){
        for(j=1;j<15;j++){
            windowShape[i][j] = 0;
        }
    }
    initGame();
}

// 打印开始界面
void printStart(int x, int y)
{
    int color =  rand()%0x10;
    if(color == 0x00){
        color = 0x0f;
    }
    setColor(color);
    setPos(x,y);
    printf("■■■■■  ■■■■■  ■■■■■  ■■■■   ■■■    ■■■■");
    setPos(x,y+1);
    printf("  ■    ■        ■    ■   ■   ■    ■");
    setPos(x,y+2);
    printf("  ■    ■■■■     ■    ■■■■    ■      ■■");
    setPos(x,y+3);
    printf("  ■    ■        ■    ■   ■   ■         ■");
    setPos(x,y+4);
    printf("  ■    ■■■■■    ■    ■    ■ ■■■    ■■■■");

    setPos(20, 15);
    printf("按任意键开始游戏!");
}

// 清除开始动画
void clearStart(int x, int y)
{
    int i, j;
    for(i=y;i<=y+4;i++){
        for(j=x; j<=x+33;j++){
            setPos(j, i);
            printf("  ");  // 两个空格
        }
    }
}

// 动画
void printAnimation()
{
    clock_t time1,time2;
    time1 = clock();
    int x = 5;
    printStart(x, 5);

    while(1){
        time2 = clock();
        if(time2 - time1 > 300){
            time1 = time2;
            clearStart(x, 5);
            printStart(++x,5);
            if(x == 25){
                clearStart(x, 5);
                x = 0;
            }
        }
        if(kbhit()){   // vs _kbhit
            break;
        }
    }
    system("cls");
}

// 初始化游戏
void initGame()
{
    initHandle();

    printAnimation();

    setTitle("ljy_Teries");
    setCursorVisible(0);
    printWindow(15, 0);
    printInterface();
    printGL(0);

    // 生成方块测试
    startBlock();
    randBlock();

    // 添加开始/结束时间
    clock_t startTime = clock();
    clock_t stopTime;

    while(1){
        if(kbhit()){    // 如果用的Visual Studio _kbhit()
            switch(getch()){  // 如果用的Visual Studio _getch()
            case 'w':
            case 'W':
            case 72:
                blockChange();break;
            case 'a':
            case 'A':
            case 75:
                blockLeft();break;
            case 'd':
            case 'D':
            case 77:
                blockRight();break;
            case 's':
            case 'S':
            case 80:
                blockDown();break;
            case 32:
                pause();break;
            case 13:
                blockBottom();break;
            }
        }
        stopTime = clock();
        // 方块每0.45s下落一次，两个时间做差值  CLOCKS_PER_SEC每秒
        if(stopTime - startTime > 0.45*CLOCKS_PER_SEC){
            if(blockDown() == -2){
                break;
            }
            startTime = stopTime;
        }
    }
    printOver();
    printFinish();
}
