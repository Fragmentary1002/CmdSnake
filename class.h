#ifndef CLASS_H
#define CLASS_H

#include <conio.h>
#include <windows.h>

#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

#define CLOS 70
#define LINES 30
#define SLEEP_UP 30     //最大速度的sleep
#define SLEEP_DOWN 350  //最小速度点sleep
#define INIT_SLEEP 140  //初始化sleep

struct point {
  short x;
  short y;
  /* data */
};

struct info {
  string name;
  int score;
};
class SnakeGame {
 private:
  /* data */

  deque<point> snakeBody;  //蛇身体用队列来存储(蛇头在队尾)
  bool eatfood = false;
  int init_snakeLen = 3;
  string image;  //(0:mode 1:map 2:蛇头 3：蛇身体 4：食物）
  // int mode;      //(待完善)
  bool k;
  int image_cnt;
  int sleep_time = INIT_SLEEP;  // sleep控制速度
  point food;
  bool flag_food = false;  //是否存在食物

 public:
  SnakeGame(/* args */);  //构造函数开始游戏
  ~SnakeGame();           //析构函数结束游戏
  void get_image();       //提取文件中的皮肤string
  void input_map(char);   //打印地图
  void Check_mode(int);  //处理蛇身mode函数(2:蛇头 3：蛇身 4：食物）
  void init_snake();     //初始化蛇的位置
  void printSnake(point, point, point);  //打印蛇身
  void Dynamic_move(int);                //蛇动态的实现
  bool Check_end(point);                 //检测是否撞墙以及咬到自己
  bool Check_Food(point);                //是否吃到食物
  void init_Food(point);                 //是否吃到食物
  int Contro(char);                      //控制台函数
};

// pages
void menu();        //主菜单界面
void set();         //设置界面(读取历史数据);
void Change_set();  //更改皮肤
info GameEnd(int);  //游戏结束以及存档
void history();     //历史信息
void bottom_bar();  //游戏底部信息
// toolbar
void start_cmd();                          //设置cmd属性
void cursor(bool);                         //光标设置
void gotoXY(point);                        //改变坐标函数
point random(int a, int b);                //(a-b)的随机数
void bubble_sort(vector<info>& arr);       //冒泡
void My_Output(string s, char c);          //居中s用c填充
void My_Output(string s, int left_space);  //前空格输出
void My_Output(string, int, bool close);  //用户输入时的输出与是否打开光标
void My_Output(string s);                 //输出居中
void My_Output(char c);                   //输出c填充
void My_Output();                         //回车

// File
void File_new(info);        //文件写入排名
vector<info> GetFile();     //打开排名系统
string SkinFile_in();       //皮肤读取
void SkinFile_out(string);  //皮肤写入

#endif