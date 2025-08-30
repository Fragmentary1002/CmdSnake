#include "class.h"

void File_new(info New) {
  fstream fsFile;
  fsFile.open("log.txt", ios::in);
  string str_getFile;
  info info_temp;
  if (fsFile) {  //条件成立，则说明文件打开成功
    vector<info> nums;
    nums.clear();
    nums.push_back(New);
    //以string来读取log文件，
    //如果是奇数就是name，偶数就是score
    //读入内存（nums数组）
    for (int i = 1; getline(fsFile, str_getFile); i++) {
      if (i % 2) {
        info_temp.name = str_getFile;
      } else {
        info_temp.score = atoi(str_getFile.c_str());
        nums.push_back(info_temp);
      }
    }
    fsFile.close();
    //利用冒泡排序来排score
    bubble_sort(nums);
    //写入操作
    fsFile.open("log.txt", ios::out);
    //只存储前十名
    for (int i = 0; i < nums.size() && i < 10; i++) {
      fsFile << nums[i].name << endl;
      fsFile << nums[i].score << endl;
    }
    nums.clear();
    fsFile.close();
  } else {
    //如果没有文件的话创建一个log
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
  //以string来读取log文件，
  //如果是奇数就是name，偶数就是score
  //读入内存（nums数组）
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
  //读取皮肤文件代码image
  fsFile.open("skin.txt", ios::in);
  char c;
  string image;
  image.clear();
  if (fsFile) {
    getline(fsFile, image);
    fsFile.close();
  } else {
    //不存在折创建skin
    system("cd.>skin.txt");
    SkinFile_in();
  }
  return image;
}

void SkinFile_out(string temp_image) {
  fstream fsFile;
  //写入皮肤文件代码image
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
