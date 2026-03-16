#include <cstring>
#include <iostream>

#include "i18n.h"
#include "input.h"
#include "scene.h"
#include "system_env.hpp"
#include "utility.inl"

static void printHelp() {
    std::cout << std::endl;
    std::cout << "sudoku - a little game in command line" << std::endl
              << std::endl;
    std::cout << "Usage:" << std::endl;
    std::cout << "\t sudoku [-l <progressFile>]" << std::endl << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "\t -l <path> \t specify path of progress file to load, optional." << std::endl
              << std::endl;
}

int main(int argc, char **argv)
{
  SetSystemEnv();  // 设置系统环境

  CScene scene;  // 创建场景对象

  if (argc == 1) {
    // 无参数，newGame
    InputLanguage();  // 选择语言
    int eraseGridNumber = inputDifficulty();  // 选择难度
    scene.generate();  // 生成数字
    scene.eraseRandomGrids(eraseGridNumber);  // 根据难度擦除指定数量的格子
  } else if (argc == 3 && !strcmp(argv[1], "-l")) {
    // 有参数 -1 加载存档
    if (!scene.load(argv[2])) {
      message(I18n::Instance().Get(I18n::Key::LOAD_PROGRESS_FAIL));
      return 0;
    }
    InputLanguage();  // 加载存档后选择语言
  } else {
    printHelp();  // 参数错误，打印帮助
    return 0;
  }

  scene.setMode(inputKeyMode());   // 设置按键模式

  scene.play();  // 进入游戏主循环

  return 0;
}