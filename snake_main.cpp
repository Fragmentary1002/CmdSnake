#include "class.h"

int dirs[4][2] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};  //方向数组wasd

// game

void SnakeGame::get_image() {
  image = SkinFile_in();
  // mode = atoi(image.c_str());
  // k = true;
  return;
}

void SnakeGame::input_map(char c) {
  point point_temp;
  cout << setw(CLOS) << setfill(c) << c;  //上
  for (int i = 1; i < LINES - 3; i++) {   //左
    /* i代表char深度 */
    cout << c << endl;
  }
  cout << setw(CLOS) << setfill(c) << c;  //下
  point_temp.x = CLOS;                    //右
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
      //初始化队最前的位置（蛇尾）
      init_x = CLOS / 2;
      init_y = LINES / 2;
    } else {
      //其他的body按照dir【3】来打印
      init_x += dirs[3][0];
      init_y += dirs[3][1];
    }
    //初始化小蛇入队
    point_temp.x = init_x;
    point_temp.y = init_y;
    snakeBody.push_back(point_temp);
    gotoXY(point_temp);
    //转到打印函数（2：head，3：body）
    if (i == init_snakeLen - 1) {
      Check_mode(2);
    } else
      Check_mode(3);
  }
}

void SnakeGame::printSnake(point head, point tail, point head_old) {
  //清除尾巴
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
  //边界条件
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
  //用户控制与dirs方向数组的映射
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
    case ' ':  //停止操作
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
  get_image();               //文件提取皮肤模块image
  input_map(image[1]);       //初始化地图
  init_snake();              //初始化snake
  srand((unsigned)time(0));  // 产生随机种子  把0换成NULL也行
  point head;
  point tail;
  point head_old;
  char contro_char;
  int dir_key = 3, dir_temp = 3;
  getch();
  while (1) {
    //取蛇头(临时)，蛇尾
    head_old = snakeBody.back();
    tail = snakeBody.front();
    //如果有输入则
    if (_kbhit()) {
      contro_char = _getch();
      dir_temp = dir_key;
      dir_key = Contro(contro_char);
      // 相反方向或者不为控制的char则恢复原来状态
      if (abs(dir_key - dir_temp) == 2 || dir_key == -100) {
        /* code */
        dir_key = dir_temp;
      } else if (dir_key == -1) {  //提前出循环结束游戏
        return;
      }
    }
    //迭代操作
    head.x = head_old.x + dirs[dir_key][0];
    head.y = head_old.y + dirs[dir_key][1];
    snakeBody.push_back(head);
    snakeBody.pop_front();
    //食物模块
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
    //打印操作
    printSnake(head, tail, head_old);
    //出口检测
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
  start_cmd();  //窗口设置
  do {
    menu();  //菜单
    system("cls");
    SnakeGame game;         //开始游戏
  } while (getch() != 27);  // esc退出

  return 0;
}