#include "Object.h"
#include "Output.h"
#include "Input.h"
#include "Dungeon.h"
#include "Home.h"
#include "Console.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#ifdef __EMSCRIPTEN__
#include "web/WebIO.h"
#endif
using namespace std;

int main() {
  srand(static_cast<unsigned>(time(nullptr)));
  Dungeon p;
  bool resumed = false;
#ifdef __EMSCRIPTEN__
  webInstall();
  webSetBeforeInputHook([&p] {
    if (p.isReady() && !p.checkGameLogic())
      webStoreSave(p.saveState());
  });
  std::string saved;
  if (webLoadSave(saved)) {
    print("Found your last game. Continue? [Y/n] ");
    char ans;
    ans = readYesNo();
    if (ans == 'Y' || ans == 'y')
      resumed = p.loadState(saved);
    if (!resumed)
      webClearSave();
  }
#endif
  if (!resumed) {
    p.startGame();
    pauseScreen();
  }
  while (true) {
    p.runDungeon();
    if (p.checkGameLogic())
      break;
  }
  clearScreen();
  if (p.isAlive()) {
    println("Congratulations!!");
    println("You spent ", p.getRound(), " rounds to get out of Dungeon.");
  } else
    println("You lose!");
#ifdef __EMSCRIPTEN__
  webClearSave();
#endif
  return 0;
}
