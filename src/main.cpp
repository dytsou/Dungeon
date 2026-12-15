#include "Object.h"
#include "Dungeon.h"
#include "Home.h"
#include "Console.h"
#include <iostream>
#include <string>
#ifdef __EMSCRIPTEN__
#include "web/WebIO.h"
#endif
using namespace std;

int main()
{
    Dungeon p;
    bool resumed = false;
#ifdef __EMSCRIPTEN__
    webInstall();
    webSetBeforeInputHook([&p]{
        if(p.isReady() && !p.checkGameLogic()) webStoreSave(p.saveState());
    });
    std::string saved;
    if(webLoadSave(saved)){
        cout << "Found your last game. Continue? [Y/n] ";
        char ans;
        cin >> ans;
        if(ans == 'Y' || ans == 'y') resumed = p.loadState(saved);
        if(!resumed) webClearSave();
    }
#endif
    if(!resumed){
        p.startGame();
        pauseScreen();
    }
    while(true){
        p.runDungeon();
        if(p.checkGameLogic()) break;
    }
    clearScreen();
    if(p.isAlive()){
        cout << "Congradulations!!" <<endl;
        cout << "You spent " << p.getRound() << " rounds to get out of Dungeon." << endl;
    }
    else cout << "You lose!" << endl;
#ifdef __EMSCRIPTEN__
    webClearSave();
#endif
    return 0;
}
