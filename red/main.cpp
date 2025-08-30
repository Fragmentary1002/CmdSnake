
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
#define SLEEP_UP 30     // 最大速度的sleep
#define SLEEP_DOWN 350  // 最小速度点sleep
#define INIT_SLEEP 140  // 初始化sleep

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

  deque<point> snakeBody;  // 蛇身体用队列来存储(蛇头在队尾)
  bool eatfood = false;
  int init_snakeLen = 3;
  string image;  //(0:mode 1:map 2:蛇头 3：蛇身体 4：食物）
  // int mode;      //(待完善)
  bool k;
  int image_cnt;
  int sleep_time = INIT_SLEEP;  // sleep控制速度
  point food;
  bool flag_food = false;  // 是否存在食物

 public:
  SnakeGame(/* args */);  // 构造函数开始游戏
  ~SnakeGame();           // 析构函数结束游戏
  void get_image();       // 提取文件中的皮肤string
  void input_map(char);   // 打印地图
  void Check_mode(int);  // 处理蛇身mode函数(2:蛇头 3：蛇身 4：食物）
  void init_snake();                     // 初始化蛇的位置
  void printSnake(point, point, point);  // 打印蛇身
  void Dynamic_move(int);                // 蛇动态的实现
  bool Check_end(point);                 // 检测是否撞墙以及咬到自己
  bool Check_Food(point);                // 是否吃到食物
  void init_Food(point);                 // 是否吃到食物
  int Contro(char);                      // 控制台函数
};

// pages
void menu();        // 主菜单界面
void set();         // 设置界面(读取历史数据);
void Change_set();  // 更改皮肤
info GameEnd(int);  // 游戏结束以及存档
void history();     // 历史信息
void bottom_bar();  // 游戏底部信息
// toolbar
void start_cmd();                          // 设置cmd属性
void cursor(bool);                         // 光标设置
void gotoXY(point);                        // 改变坐标函数
point random(int a, int b);                //(a-b)的随机数
void bubble_sort(vector<info>& arr);       // 冒泡
void My_Output(string s, char c);          // 居中s用c填充
void My_Output(string s, int left_space);  // 前空格输出
void My_Output(string, int, bool close);  // 用户输入时的输出与是否打开光标
void My_Output(string s);                 // 输出居中
void My_Output(char c);                   // 输出c填充
void My_Output();                         // 回车

// File
void File_new(info);        // 文件写入排名
vector<info> GetFile();     // 打开排名系统
string SkinFile_in();       // 皮肤读取
void SkinFile_out(string);  // 皮肤写入

// File
void File_new(info New) {
  fstream fsFile;
  fsFile.open("log.txt", ios::in);
  string str_getFile;
  info info_temp;
  if (fsFile) {  // 条件成立，则说明文件打开成功
    vector<info> nums;
    nums.clear();
    nums.push_back(New);
    // 以string来读取log文件，
    // 如果是奇数就是name，偶数就是score
    // 读入内存（nums数组）
    for (int i = 1; getline(fsFile, str_getFile); i++) {
      if (i % 2) {
        info_temp.name = str_getFile;
      } else {
        info_temp.score = atoi(str_getFile.c_str());
        nums.push_back(info_temp);
      }
    }
    fsFile.close();
    // 利用冒泡排序来排score
    bubble_sort(nums);
    // 写入操作
    fsFile.open("log.txt", ios::out);
    // 只存储前十名
    for (int i = 0; i < nums.size() && i < 10; i++) {
      fsFile << nums[i].name << endl;
      fsFile << nums[i].score << endl;
    }
    nums.clear();
    fsFile.close();
  } else {
    // 如果没有文件的话创建一个log
    system("cd.>log.txt");
    File_new(New);
    return;
  }
  return;
}

vector<info> GetFile() {
  fstream fsFile;
  fsFile.open("log.txt", ios::in);
  string str_getFile;
  info info_temp;
  vector<info> nums;
  nums.clear();
  // 以string来读取log文件，
  // 如果是奇数就是name，偶数就是score
  // 读入内存（nums数组）
  if (fsFile) {
    for (int i = 1; getline(fsFile, str_getFile); i++) {
      if (i % 2) {
        info_temp.name = str_getFile;
      } else {
        info_temp.score = atoi(str_getFile.c_str());
        nums.push_back(info_temp);
      }
    }
    fsFile.close();
  }
  return nums;
}

string SkinFile_in() {
  fstream fsFile;
  // 读取皮肤文件代码image
  fsFile.open("skin.txt", ios::in);
  char c;
  string image;
  image.clear();
  if (fsFile) {
    getline(fsFile, image);
    fsFile.close();
  } else {
    // 不存在折创建skin
    system("cd.>skin.txt");
    SkinFile_in();
  }
  return image;
}

void SkinFile_out(string temp_image) {
  fstream fsFile;
  // 写入皮肤文件代码image
  fsFile.open("skin.txt", ios::out);
  if (fsFile) {
    fsFile << 0;  // mode(待完善没加功能)
    fsFile << temp_image;
    fsFile.close();
  } else {
    system("cd.>skin.txt");
  }
  return;
}

// toolbar

void start_cmd() {
  const string STR =
      "mode con cols=" + to_string(CLOS + 10) + "lines=" + to_string(LINES + 5);
  system(STR.c_str());
  SetConsoleTitle((LPCSTR) "snake");
  HWND hWnd = GetConsoleWindow();  // 获得cmd窗口句柄
  RECT rc;
  GetWindowRect(hWnd, &rc);  // 获得cmd窗口对应矩形

  // 改变cmd窗口风格
  SetWindowLongPtr(hWnd, GWL_STYLE,
                   GetWindowLong(hWnd, GWL_STYLE) & ~WS_THICKFRAME &
                       ~WS_MAXIMIZEBOX & ~WS_MINIMIZEBOX);
  // 因为风格涉及到边框改变，必须调用SetWindowPos，否则无效果
  SetWindowPos(hWnd, NULL, rc.left, rc.top, rc.right - rc.left,
               rc.bottom - rc.top, 2);
  cursor(false);

  return;
}

void cursor(bool flag) {
  HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
  CONSOLE_CURSOR_INFO CursorInfo;
  GetConsoleCursorInfo(handle, &CursorInfo);  // 获取控制台光标信息
  CursorInfo.bVisible = flag;                 // 隐藏控制台光标
  SetConsoleCursorInfo(handle, &CursorInfo);  // 设置控制台光标状态
  return;
}

void gotoXY(point a) {
  COORD pos;                                      // 光标位置
  HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);  // 获得cmd窗口句柄
  pos.X = a.x;                                    // 横坐标
  pos.Y = a.y;                                    // 纵坐标
  SetConsoleCursorPosition(hOut, pos);
}

point random(int a, int b) {  // x:a-c随机数 y:b-c随机数
  point temp;
  int c = 5;
  temp.x = rand() % (a - c) + c;
  temp.y = rand() % (b - c) + c;
  return temp;
}

void bubble_sort(vector<info>& arr) {
  int len = arr.size();
  for (int i = 0; i < len - 1; i++)
    for (int j = 0; j < len - 1 - i; j++)
      if (arr[j].score <= arr[j + 1].score) {
        swap(arr[j], arr[j + 1]);
      }
}

void My_Output(string s, char c) {
  int len = s.length();
  int Mylen = CLOS + 10;
  int mid = (Mylen + len) / 2;
  cout << setw(mid) << right << setfill(c) << s;
  cout << setw(Mylen - mid) << left << setfill(c) << "" << endl;
  return;
}

void My_Output(string s, int left_space) {
  int len = s.length();
  int Mylen = CLOS + 10;
  int s_long = left_space + len;
  cout << setw(s_long) << right << s << "\n\n";
  cout << left;
  return;
}

void My_Output(string s, int left_space, bool close) {
  if (close) cursor(true);
  int len = s.length();
  int Mylen = CLOS + 10;
  int s_long = left_space + len;
  cout << setw(s_long) << right << s;
  cout << left;
  return;
}

void My_Output(string s) {
  int len = s.length();
  int Mylen = CLOS + 10;
  int mid = (Mylen + len) / 2;
  cout << setw(mid) << right << setfill(' ') << s;
  cout << left << endl;
  return;
}

void My_Output(char c) {
  int Mylen = CLOS + 10;
  cout << setw(Mylen) << right << setfill(c) << c;
  cout << left << endl;
  return;
}

void My_Output() {
  cout << "\n\n";
  return;
}

// pages

// pages
void menu() {
  system("CLS");
  // 主菜单页面
  My_Output();
  My_Output("Welcome to my snake", '-');
  My_Output();
  My_Output("Press any key to start the game");
  My_Output();
  My_Output("Rule:", 10);
  My_Output("1.Contro and Start:WASD", 10);
  My_Output("2.Speed:up(n)/cut(m)", 10);
  My_Output("3.Pause:space", 10);
  My_Output("4.End : space + \"esc\"", 10);
  My_Output();
  My_Output("Else", 10);
  My_Output("5.Setting : j", 10);
  My_Output("6.Historical information : k", 10);
  My_Output();
  My_Output("Tip: please use Lowercase English input method");
  My_Output('-');
  char c;
  c = getch();
  switch (c) {
    case 'j':
      set();
      break;
    case 'k':
      history();
      break;
    default:
      break;
  }
}

void set() {
  system("CLS");
  My_Output();
  My_Output("Welcome to my snake Set", '-');
  My_Output();
  My_Output("Press the special key to jump");
  My_Output();
  string str_temp;
  string image = SkinFile_in();
  const vector<string> show = {
      "0.mode : ", "1.map : ", "2.head : ", "3.body : ", "4.food : "};
  for (int i = 1; i < show.size(); i++) {
    str_temp = show[i] + image[i];
    My_Output(str_temp, 10);
    str_temp.clear();
  }
  My_Output();
  My_Output("1.Back menu: n  2.Change : m");
  My_Output('-');
  char c;
  do {
    c = getch();
    switch (c) {
      case 'n':
        menu();
        return;
      case 'm':
        Change_set();
        return;
      default:
        // 如果其他的话再读取
        break;
    }
  } while (1);
  return;
}

void Change_set() {
  system("CLS");
  My_Output();
  My_Output("Welcome to my snake Set", '-');
  My_Output();
  My_Output("Only char");
  My_Output();
  string str_temp;
  char str_add;
  const vector<string> show = {
      "0.mode : ", "1.map : ", "2.head : ", "3.body : ", "4.food : "};
  string temp_image;
  // 临时打开光标
  for (int i = 1; i < show.size(); i++) {
    str_temp = show[i];
    My_Output(str_temp, 10, true);
    str_add = getch();
    cout << str_add;
    temp_image += str_add;
    My_Output();
    str_temp.clear();
  }
  cursor(false);
  // 光标结束
  SkinFile_out(temp_image);
  My_Output();
  My_Output("Press any key to save");
  My_Output('-');
  char c;
  c = getch();
  // 重新打印set页面
  set();
  return;
}

info GameEnd(int New_score) {
  info New;
  New.score = New_score;
  system("cls");
  My_Output();
  My_Output("Game End", '-');
  My_Output();
  My_Output("Thank you for your play");
  string str_temp = "Yours score is : " + to_string(New.score);
  My_Output(str_temp);
  My_Output();
  // 临时打开光标
  My_Output("Please input yours name : ", 10, true);
  getline(cin, New.name);
  cursor(false);
  My_Output();
  My_Output("Press any key to again");
  My_Output("Or \"esc\" end");
  My_Output();
  My_Output('-');
  // cout << "debug:" << endl;
  // deque<point>::iterator i = snakeBody.begin();
  // for (; i != snakeBody.end(); i++) {
  //   cout << i->x << "  " << i->y << endl;
  // }
  return New;
}

void history() {
  system("CLS");
  My_Output();
  My_Output("Welcome to my snake historical information", '-');
  My_Output();
  My_Output("Press any key to start the game");
  My_Output();
  vector<info> data = GetFile();
  string str_temp;
  if (!data.empty()) {
    for (int i = 0; i < data.size(); i++) {
      str_temp = "No." + to_string(i + 1) + ": name(" + data[i].name +
                 ") score:[" + to_string(data[i].score) + "]";
      My_Output(str_temp, 10);
    }
  } else {
    My_Output("You have no historical information", 10);
  }
  My_Output();
  My_Output("Back menu: b");
  My_Output('-');
  char c;
  do {
    c = getch();
    switch (c) {
      case 'b':
        menu();
        return;
      default:
        break;
    }
  } while (1);

  return;
}

void bottom_bar() {
  cout << "Welcome to Snake Game:" << endl;
  cout << "1.Contro and Start:WASD 2.Speed:up(n)/cut(m) "
          "3.Pause:space"
       << endl;
}

// snake_main.cpp

int dirs[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};  // 方向数组wasd

// game

void SnakeGame::get_image() {
  image = SkinFile_in();
  // mode = atoi(image.c_str());
  // k = true;
  return;
}

void SnakeGame::input_map(char c) {
  point point_temp;
  cout << setw(CLOS) << setfill(c) << c;  // 上
  for (int i = 1; i < LINES - 3; i++) {   // 左
    /* i代表char深度 */
    cout << c << endl;
  }
  cout << setw(CLOS) << setfill(c) << c;  // 下
  point_temp.x = CLOS;                    // 右
  for (int i = 1; i < LINES - 3; i++) {
    /* code */
    point_temp.y = i;
    gotoXY(point_temp);
    cout << c;
  }
  point_temp.x = 1;
  point_temp.y = LINES - 3;
  gotoXY(point_temp);
  bottom_bar();
  return;
}
// (0:mode 1:map 2:蛇头 3：蛇身体 4：食物）
void SnakeGame ::Check_mode(int is_flag) {
  if (is_flag >= 2 && is_flag <= 4) {
    cout << image[is_flag];
  } else {
    cerr << 'x';
  }
  // if (is_flag == 4) {
  //   cout << '*';
  // } else {
  //   cout << (k ? 'v' : '=');
  //   k ^= 1;
  // }
  return;
}

void SnakeGame ::init_snake() {
  short init_x = 0, init_y = 0;
  point point_temp;
  for (int i = 0; i < init_snakeLen; i++) {
    if (!i) {
      // 初始化队最前的位置（蛇尾）
      init_x = CLOS / 2;
      init_y = LINES / 2;
    } else {
      // 其他的body按照dir【3】来打印
      init_x += dirs[3][0];
      init_y += dirs[3][1];
    }
    // 初始化小蛇入队
    point_temp.x = init_x;
    point_temp.y = init_y;
    snakeBody.push_back(point_temp);
    gotoXY(point_temp);
    // 转到打印函数（2：head，3：body）
    if (i == init_snakeLen - 1) {
      Check_mode(2);
    } else
      Check_mode(3);
  }
}

void SnakeGame::printSnake(point head, point tail, point head_old) {
  // 清除尾巴
  gotoXY(tail);
  cout << ' ';
  // 打印新的头
  gotoXY(head);
  Check_mode(2);
  // 旧的头变为蛇身
  gotoXY(head_old);
  Check_mode(3);
  Sleep(sleep_time);
  return;
}
bool SnakeGame::Check_end(point head) {
  // 边界条件
  if (head.x == CLOS || head.y == LINES - 4 || head.x == 0 || head.y == 0) {
    /* code */
    return true;
  }
  // 咬到自己
  // 用depue迭代器来找是否咬到自己
  if (snakeBody.size() >= 5) {
    deque<point>::iterator i = snakeBody.end() - 2;
    for (; i >= snakeBody.begin(); i--) {
      if (i->x == head.x && i->y == head.y) return true;
    }
  }
  return false;
}

bool SnakeGame::Check_Food(point head) {
  // head and food坐标是否重合
  if (food.x == head.x && food.y == head.y) {
    return true;
  }
  return false;
}
void SnakeGame::init_Food(point head) {
  // 创建新的food
  if (!flag_food) {
    // 生成food坐标
    food = random(CLOS - 1, LINES - 5);
    // 排除在蛇身上生成food的特例
    for (auto i = snakeBody.begin(); i < snakeBody.end(); i++) {
      if (food.x == i->x && food.y == i->y) {
        init_Food(head);
      }
    }
    gotoXY(food);
    Check_mode(4);
    flag_food = true;
    return;
  }
}
int SnakeGame::Contro(char c) {
  int ans = -100;
  // 用户控制与dirs方向数组的映射
  switch (c) {
    case 'w':
      ans = 0;
      break;
    case 'a':
      ans = 1;
      break;
    case 's':
      ans = 2;
      break;
    case 'd':
      ans = 3;
      break;
    case 'n':
      // speed up
      if (sleep_time > SLEEP_UP) sleep_time -= 20;
      break;
    case 'm':
      // speed cut
      if (sleep_time < SLEEP_DOWN) sleep_time += 20;
      break;
    case ' ':  // 停止操作
      point point_temp;
      point_temp.x = 1;
      point_temp.y = LINES;
      gotoXY(point_temp);
      cout << "Stop: Press any key to continue or \"esc\" end";
      char back_char;
      back_char = getch();
      // esc提前退出信号
      if (back_char == 27) {
        ans = -1;
        return ans;
      }
      gotoXY(point_temp);
      cout << setw(CLOS) << setfill(' ') << left << "Continue Game";
      point_temp = snakeBody.back();
      gotoXY(point_temp);
      break;
    default:
      break;
  }
  // point temp;
  // temp.x = 1;
  // temp.y = LINES + 1;
  // gotoXY(temp);
  // cout << ans;
  return ans;
}

SnakeGame::SnakeGame() {
  get_image();               // 文件提取皮肤模块image
  input_map(image[1]);       // 初始化地图
  init_snake();              // 初始化snake
  srand((unsigned)time(0));  // 产生随机种子  把0换成NULL也行
  point head;
  point tail;
  point head_old;
  char contro_char;
  int dir_key = 3, dir_temp = 3;
  getch();
  while (1) {
    // 取蛇头(临时)，蛇尾
    head_old = snakeBody.back();
    tail = snakeBody.front();
    // 如果有输入则
    if (_kbhit()) {
      contro_char = _getch();
      dir_temp = dir_key;
      dir_key = Contro(contro_char);
      // 相反方向或者不为控制的char则恢复原来状态
      if (abs(dir_key - dir_temp) == 2 || dir_key == -100) {
        /* code */
        dir_key = dir_temp;
      } else if (dir_key == -1) {  // 提前出循环结束游戏
        return;
      }
    }
    // 迭代操作
    head.x = head_old.x + dirs[dir_key][0];
    head.y = head_old.y + dirs[dir_key][1];
    snakeBody.push_back(head);
    snakeBody.pop_front();
    // 食物模块
    init_Food(head);
    // 如果吃到食物则把食物来用body代替
    if (Check_Food(head)) {
      head.x += dirs[dir_key][0];
      head.y += dirs[dir_key][1];
      snakeBody.push_back(head);
      gotoXY(food);
      Check_mode(3);
      flag_food = false;
    }
    // 打印操作
    printSnake(head, tail, head_old);
    // 出口检测
    if (Check_end(head)) {
      break;
    }
  }
  // 跳转光标结束游戏
  point point_temp;
  point_temp.x = 0;
  point_temp.y = LINES;
  gotoXY(point_temp);
  My_Output("End: Press any key to continue");
  getch();
}

SnakeGame::~SnakeGame() {
  // 写入新的记录
  info New = GameEnd(snakeBody.size() - init_snakeLen);
  File_new(New);
}

int main() {
  start_cmd();  // 窗口设置
  do {
    menu();  // 菜单
    system("cls");
    SnakeGame game;         // 开始游戏
  } while (getch() != 27);  // esc退出

  return 0;
}