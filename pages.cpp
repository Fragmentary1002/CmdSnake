#include "class.h"

// pages
void menu() {
  system("CLS");
  //主菜单页面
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
  //临时打开光标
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
  //光标结束
  SkinFile_out(temp_image);
  My_Output();
  My_Output("Press any key to save");
  My_Output('-');
  char c;
  c = getch();
  //重新打印set页面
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
  //临时打开光标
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
