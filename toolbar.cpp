#include "class.h"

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
