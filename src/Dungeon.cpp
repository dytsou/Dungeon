#include "Dungeon.h"
#include "Output.h"
#include "Input.h"
#include "Home.h"
#include "Console.h"

Dungeon::Dungeon() {
  this->player = nullptr;
  this->room = nullptr;
  this->home = nullptr;
  this->npc = nullptr;
  this->monster7 = nullptr;
  this->monster13 = nullptr;
  this->monster16 = nullptr;
  this->monster17 = nullptr;
  this->monster22 = nullptr;
  this->boss = nullptr;
  this->round = 0;
  this->ready = false;
  this->turnRound = 0;
  this->turnTick = 0;
  this->oloTick = 0;
  this->emptyMsgShown = false;
}

bool Dungeon::isReady() const { return ready; }

Room *Dungeon::getRoom(int i) { return &room[i]; }

Room *Dungeon::getHome() { return &room[0]; }

Player *Dungeon::getPlayer() { return this->player; }

void Dungeon::createPlayer() {
  string name;
  print("Insert your name: ");
  name = readWord();
  println("Hello ", name);
  this->player->setName(name);
}

void Dungeon::setMember() {
  this->player = new Player("NoName", 0, "Villager", 20, 20, 2, 50, 2, 0, 0, 0, 3, 1, false);
  // Player::Player(string name, int Lv, string tag, int maxHealth, int health, int attack,
  // int attackMiss, int defense, int beAttackMiss, int escape, int money,int nCopper, int nTree, bool haveLadder):
  this->room = new Room[25];
  for (int i = 0; i < 25; i++)
    this->npc = new NPC(false, false, false, false); // NPC::NPC(bool askCopper, bool askLadder)
  this->home = new Home(&room[1]);
  this->home->armorFactory = new Factory("ArmorFactory", 1, "Factory");
  this->home->arrowFactory = new Factory("ArrowFactory", 1, "Factory");
  this->home->magicTower = new Factory("MagicTower", 1, "Factory");
  this->home->axeFactory = new Factory("AxeFactory", 1, "Factory");
  this->monster7 = new Monster("Lv2", 2, "Monster", 100, 100, 10, 10, 7);
  this->monster13 = new Monster("Lv1", 1, "Monster", 50, 50, 5, 5, 13);
  this->monster16 = new Monster("Lv3", 3, "Monster", 150, 150, 15, 15, 16);
  this->monster17 = new Monster("Lv3", 3, "Monster", 150, 150, 15, 15, 17);
  this->monster22 = new Monster("Lv4", 4, "Monster", 200, 200, 20, 20, 22);
  this->boss = new Monster("Boss", 6, "Boss", 300, 300, 30, 20, 24);
  this->player->currentRoom = &room[0];
  this->player->previousRoom = nullptr;
  this->player->haveOloo = false;
}

void Dungeon::createMap() {
  // static map
  /*
  H-.-W W-$
    | | |
  C-N-M-C $
  | | | | |
  . S .-M-.
  |     |
  W-M M-L-$
    | |
  $-. M-C-B
  */
  FILE *f;
  f = fopen("src/map.txt", "r");
  for (int i = 0; i < 25; i++) {
    int u, d, l, r;
    char state;
    fscanf(f, "%c%d%d%d%d\n", &state, &u, &d, &l, &r);
    // printf("%d %c %d %d %d %d\n", i, state, u, d, l, r);
    room[i].index = i;
    room[i].state = state;
    room[i].visible = false;
    if (u != -1)
      room[i].upRoom = &room[u];
    else
      room[i].upRoom = nullptr;
    if (d != -1)
      room[i].downRoom = &room[d];
    else
      room[i].downRoom = nullptr;
    if (l != -1)
      room[i].leftRoom = &room[l];
    else
      room[i].leftRoom = nullptr;
    if (r != -1)
      room[i].rightRoom = &room[r];
    else
      room[i].rightRoom = nullptr;
  }
  fclose(f);
  // return home;
}

void Dungeon::printTitle() {
  clearScreen();
  print("Player: ", player->getName(), "  Career: Lv.", player->getLv(), " ", player->getTag());
  println("       Round ", round);
  print("Health: ", player->getHealth(), "/", player->getMaxHealth());
  if (this->player->getTag() != "Villager")
    print("  Money: ", this->player->getMoney());
  if (this->npc->askCopper) {
    println();
    print("Copper: ", player->getnCopper());
    print("  Wood: ", player->getnTree());
  }
  println();
  println("--------------------------------------------------");
}

void Dungeon::printMap() {
  println("Map:");
  print("  0 1 2 3 4\n0 ");
  this->room[this->player->currentRoom->index].visible = true;
  for (int i = 0; i < 25; i++) {
    if (i == 5)
      print("\n", i / 5, " ");
    else if (i == 10)
      print("\n", i / 5, " ");
    else if (i == 15)
      print("\n", i / 5, " ");
    else if (i == 20)
      print("\n", i / 5, " ");
    if (this->room[i].visible == false)
      print("? ");
    else {
      char state = this->room[i].state;

      if (state == 'c') {
        if (round % 8 == 0) {
          this->room[i].state = 'W';
          print("W ");
        } else
          print(". ");
      } else if (state == 'w') {
        if (round % 8 == 0) {
          this->room[i].state = 'C';
          print("C ");
        } else
          print(". ");
      } else if (state == 's') {
        if (round % 10 == 0) {
          this->room[i].state = '$';
          print("$ ");
        } else
          print(". ");
      } else if (state == 'm') {
        if (round % 60 == 0) {
          this->room[i].state = 'M';
          print("M ");
        } else
          print(". ");
      } else if (state == 'l')
        print("# ");
      else if (state == 'L' && player->haveLadder == false)
        print(". ");
      else
        print(this->room[i].state, " ");
      // if(this->room[i].rightRoom != nullptr)
      // if(room[i+1] == true) cout << "-";
      // else
    }
  }
  print("\nYour location is (", this->player->currentRoom->index % 5, ",", this->player->currentRoom->index / 5,
        ")\n\n");
}

void Dungeon::printMoveMap() {
  println("Map:");
  print("  0 1 2 3 4\n0 ");
  this->room[this->player->currentRoom->index].visible = true;
  for (int i = 0; i < 25; i++) {
    if (i == 5)
      print(" Input w to go upper room\n", i / 5, " ");
    else if (i == 10)
      print(" Input s to go lower room\n", i / 5, " ");
    else if (i == 15)
      print(" Input a to go left  room\n", i / 5, " ");
    else if (i == 20)
      print(" Input d to go right room\n", i / 5, " ");
    if (this->room[i].visible == false)
      print("? ");
    else {
      char state = this->room[i].state;
      if (state == 'c')
        print(". ");
      else if (state == 'w')
        print(". ");
      else if (state == 's')
        print(". ");
      else if (state == 'm')
        print(". ");
      else if (state == 'l')
        print("# ");
      else if (state == 'L' && player->haveLadder == false)
        print(". ");
      else
        print(this->room[i].state, " ");
      // if(this->room[i].rightRoom != nullptr)
      // if(room[i+1] == true) cout << "-";
      // else
    }
  }
  print("\nYour location is (", this->player->currentRoom->index % 5, ",", this->player->currentRoom->index / 5,
        ")\n\n");
}

char Dungeon::fight(Player *player, Monster *monster) {
  if (monster->getHealth() <= 0) {
    monster->setHealth(monster->getMaxHealth() * 0.8);
  }
  player->response();
  monster->response();
  pauseScreen();
  while (true) {
    println();
    print(player->getTag(), " attack. ");
    if (player->getAttackResult()) {
      int hurt = player->getAttack() - monster->getDefense();
      if (hurt > 0) {
        monster->setHealth(monster->getHealth() - hurt);
        println("Hurt=", hurt, "\n");
      } else
        print("Hurt=0\n\n");
      if (monster->getHealth() <= 0) {
        println("You win!");
        pauseScreen();
        return 'W';
        break;
      }
    } else
      println("Miss!", "\n");
    player->response();
    monster->response();
    pauseScreen();
    println();
    print(monster->getTag(), " attack. ");
    if (player->getBeAttackResult()) {
      int hurt = monster->getAttack() - player->getDefense();
      if (hurt > 0) {
        player->setHealth(player->getHealth() - hurt);
        println("Hurt=", hurt, "\n");
      } else
        print("Hurt=0\n\n");
      if (player->getHealth() <= 0) {
        pauseScreen();
        return 'L';
        break;
      }
    } else
      println("Miss!", "\n");
    player->response();
    monster->response();
    print("\nDo you want to escape? [Y/n] ");
    char ans;
    ans = readYesNo();
    if (ans == 'Y' || ans == 'y') {
      if (player->getEscapeResult()) {
        println("Escape Success");
        pauseScreen();
        return 'E'; // escape
        break;
      } else
        println("Escape Fail");
    }
  }
}

void Dungeon::handleMovement() {
  if (player->currentRoom->state != 'B') {
    char wasd;
    print("Input:");
    wasd = readChar();
    while (!(player->movement(wasd))) {
      println("There is a wall.");
      print("Input:");
      wasd = readChar();
    }
  }
}

void Dungeon::handleEvent() {
  char state = this->player->currentRoom->state;
  /*At home start*/
  if (state == 'H') {
    // update factory, change job, return health
    player->setHealth(player->getMaxHealth());
    println("You are at Home");
    print("Enter your Home? [Y/n] ");
    char ans;
    ans = readYesNo();
    if (ans == 'Y' || ans == 'y') {
      homeEvent();
    }
  }
  /*at home end*/
  /*empty start*/
  else if (state == '.') {
    if (!emptyMsgShown) {
      println("It is an empty space.");
      emptyMsgShown = true;
      pauseScreen();
    }
    // nothing to do.
  }
  /*copper start*/
  else if (state == 'C') {
    // if no ask NPC, you are an idiot
    // else if you are worker you can mine copper
    if (this->npc->askCopper && this->player->getTag() == "Worker") {
      if (this->player->getnCopper() + this->player->getnTree() < (5 + player->getLv() * 4)) {
        this->player->setnCopper(player->getnCopper() + 1);
        if (player->getLv() >= 3 && this->player->getnCopper() + this->player->getnTree() < (5 + player->getLv() * 4)) {
          this->player->setnCopper(player->getnCopper() + 1);
          println("You get 2 Copper");
        } else
          println("You get Copper");
        this->player->currentRoom->state = 'c';
      } else {
        println("Your backpack is full.");
      }
    } else
      println("There is a copper mine.");

    pauseScreen();
  } else if (state == 'c') {
    // nothing to do
  }
  /*copper end*/
  /*tree start*/
  else if (state == 'W') {
    // if no ask NPC, you are an idiot
    // else if you are worker you can cut down tree
    if (this->npc->askCopper && this->player->getTag() == "Worker") {
      if (this->player->getnCopper() + this->player->getnTree() < (5 + player->getLv() * 4)) {
        this->player->setnTree(player->getnTree() + 1);
        if (player->getLv() >= 3 && this->player->getnCopper() + this->player->getnTree() < (5 + player->getLv() * 4)) {
          this->player->setnTree(player->getnTree() + 1);
          println("You get 2 Wood");
        } else
          println("You get Wood");
        this->player->currentRoom->state = 'w';
      } else {
        println("Your backpack is full.");
      }
    } else
      println("There is a tree.");
    pauseScreen();
  } else if (state == 'w') {
    // nothing to do.
  }
  /*tree end*/
  /*$ start*/
  else if (state == '$') {
    // collect money
    this->player->setMoney(this->player->getMoney() + 1);
    println("You get Money");
    this->player->currentRoom->state = 's';
    pauseScreen();
  } else if (state == 's') {
    // nothing to do.
  }
  /*$ end*/
  /*monster start*/
  else if (state == 'M') {
    // fight monster
    println("You enter Monster's room.");
    pauseScreen();
    clearScreen();
    char result = 0;
    switch (player->currentRoom->index) {
    case 7:
      result = fight(player, monster7);
      break;
    case 13:
      result = fight(player, monster13);
      break;
    case 16:
      result = fight(player, monster16);
      break;
    case 17:
      result = fight(player, monster17);
      break;
    case 22:
      result = fight(player, monster22);
    default:
      break;
    }
    print(result);
    if (result == 'E') {
      Room *tmp = player->currentRoom;
      player->currentRoom = player->previousRoom;
      player->previousRoom = tmp;
    } else if (result == 'W') {
      this->player->currentRoom->state = 'm';
    } else if (result == 'L') {
      player->previousRoom = player->currentRoom;
      player->currentRoom = this->home;
    }

  } else if (state == 'm') {
    // nothing to do.
  }
  /*moster end*/
  /*boss start*/
  else if (state == 'B') {
    // fight boss
    println("You enter Boss's room.");
    pauseScreen();
    clearScreen();
    char result = fight(player, boss);
    if (result == 'E') {
      Room *tmp = player->currentRoom;
      player->currentRoom = player->previousRoom;
      player->previousRoom = tmp;
    } else if (result == 'L') {
      player->previousRoom = player->currentRoom;
      player->currentRoom = this->home;
    }
  }
  /*boss end*/
  /*shop start*/
  else if (state == 'S') {
    // buy item
    println("You are at Shop");
    println("You have $", player->getMoney(), "\n");
    println("\"What do you want to buy?\"");
    println("\"Copper $1  Wood $1 \"");
    if (this->npc->askLadder)
      print("\"Ladder $6 Oloo $15\"");
    else
      println("\"Oloo $15\"");
    int copper, wood;
    if (player->getMoney() > 0) {
      print("Copper for (input number)");
      copper = readCount();
      while (this->player->getnCopper() + this->player->getnTree() < (5 + player->getLv() * 4) &&
             player->getMoney() >= 1 && copper) {
        this->player->setnCopper(player->getnCopper() + 1);
        this->player->setMoney(player->getMoney() - 1);
        copper--;
      }
      print("Wood for ");
      wood = readCount();
      while (this->player->getnCopper() + this->player->getnTree() < (5 + player->getLv() * 4) &&
             player->getMoney() >= 1 && wood) {
        this->player->setnTree(this->player->getnTree() + 1);
        this->player->setMoney(player->getMoney() - 1);
        wood--;
      }
      if (npc->askLadder && !player->haveLadder && player->getMoney() >= 6) {
        print("Buy Ladder?(One for each time) [y/N]");
        char ans;
        ans = readYesNo('N');
        if (ans == 'Y' || ans == 'y') {
          this->player->setMoney(player->getMoney() - 6);
          player->haveLadder = true;
        }
      }
      if (!player->haveOloo && player->getMoney() >= 15) {
        print("Buy Oloo?(One for each time) [y/N]");
        char ans;
        ans = readYesNo('N');
        if (ans == 'Y' || ans == 'y') {
          this->player->setMoney(player->getMoney() - 15);
          player->haveOloo = true;
        }
      }
    } else {
      println("You have no money?! GET OUT!!");
      pauseScreen();
    }
  }
  /*shop end*/
  /*ladder start*/
  else if (state == 'L') {
    // if no ask NPC, you are an idiot
    // else if you carry ladder, you can place it
    // if you place ladder, you can enter boss room.
    char ans;
    println();
    if (player->haveLadder) {
      print("Do you want to place your ladder? [Y/n]");
      ans = readYesNo();
      if (ans == 'Y' || ans == 'y') {
        println("You place your ladder");
        this->player->getCurrentRoom()->state = 'l';
        print("Enter boss room? [Y/n] ");
        ans = readYesNo();
        if (ans == 'Y' || ans == 'y') {
          player->previousRoom = player->currentRoom;
          player->currentRoom = &(this->room[24]);
        }
      }
    }
  } else if (state == 'l') {
    println();
    char enter;
    print("Enter boss room? [Y/n] ");
    enter = readYesNo();
    if (enter == 'Y' || enter == 'y') {
      player->previousRoom = player->currentRoom;
      player->currentRoom = &(this->room[24]);
    }
  }
  /*ladder end*/
  /*NPC start*/
  else if (state == 'N') {
    print("You met NPC.\n\nNPC:");
    npc->response(player->getLv(), player->getTag());
    pauseScreen();
  } else if (state == 'F' && player->getTag() == "Archer" && npc->askFireAttack) {
    print("Do you want to light your arrow? [Y/n] ");
    char ans;
    ans = readYesNo();
    if (ans == 'Y' || ans == 'y') {
      player->setTag("FireArcher");
      player->setAttack(12 * player->getLv());
    }
  }
  if (state != 'H' && state != 'N' && state != 'S' && state != 'F' && player->getTag() == "Wizard" &&
      npc->askFire == true) {
    print("Do you want to set fire here? [Y/n] ");
    char ans;
    ans = readYesNo();
    if (ans == 'Y' || ans == 'y')
      player->currentRoom->state = 'F';
  }
}
// HandleEvent end

void Dungeon::startGame() {
  clearScreen();
  println("\"Welcome to Dungeon.\"");
  pauseScreen();
  clearScreen();
  println("\"Welcome to Dungeon.\"");
  println("\"The game goal is to escape from Dungeon.\"");
  pauseScreen();
  clearScreen();
  println("\"Welcome to Dungeon.\"");
  println("\"The game goal is to escape from Dungeon.\"");
  println("\"But how?\"");
  pauseScreen();
  clearScreen();
  println("\"Welcome to Dungeon.\"");
  println("\"The game goal is to escape from Dungeon.\"");
  println("\"But how?\"");
  println("\"I don't want to tell you.\"");
  pauseScreen();
  clearScreen();
  println("\"Welcome to Dungeon.\"");
  println("\"The game goal is to escape from Dungeon.\"");
  println("\"But how?\"");
  println("\"I don't want to tell you.\"");
  println("\"Enjoy your game.\"");
  pauseScreen();
  clearScreen();
  setMember();
  createPlayer();
  createMap();
  resetRound();
  this->ready = true;
}

bool Dungeon::checkGameLogic() {
  /* Check whether the game should end or not */
  if (!(isAlive()))
    return true;
  if (boss->checkisDead())
    return true;
  return false;
}

bool Dungeon::isAlive() {
  if (!(player->checkisDead()))
    return true;
  else
    return false;
}

void Dungeon::runDungeon() {
  this->turnRound = this->round;
  this->turnTick = this->oloTick;
  if (this->player->haveOloo) {
    if (this->oloTick % 2 == 1)
      this->round += 1;
    this->oloTick++;
  } else
    this->round += 1;
  printTitle();
  printMap();
  handleEvent();
  if (!(checkGameLogic()) && player->currentRoom->state != 'B') {
    printTitle();
    printMoveMap();
    handleMovement();
  }
}

void Dungeon::resetRound() { this->round = 0; }

int Dungeon::getRound() { return round; }

void Dungeon::homeEvent() {
  while (true) {
    clearScreen();
    printTitle();
    char homeOp = home->response(player, npc->askCopper);
    clearScreen();
    printTitle();
    // cout << homeOp << endl;
    // change to knight
    if (homeOp == 'k') { // knight
      player->setTag("Knight");
      int lv = home->armorFactory->getLv();
      player->setLv(lv);
      player->setAttack(lv * 15);
      player->setDefense(10 * lv);
      player->setAttackMiss(30 - 10 * lv);
      player->setBeAttackMiss(5 * lv);
      player->setEscape(40 + 15 * lv);
      player->setHealth(70 * lv);
      player->setMaxHealth(70 * lv);
      println("You are a Lv.", lv, " knight.");
      pauseScreen();
    }
    // upgrade ArmorFactory
    else if (homeOp == 'A') { // ArmorFactory:3c,1t
      if (home->armorFactory->getLv() < home->armorFactory->getMaxLv()) {
        if (player->getnCopper()) {
          while (home->armorFactory->pushCopper()) {
            player->setnCopper(player->getnCopper() - 1);
            if (player->getnCopper() <= 0)
              break;
          }
        }
        if (player->getnTree()) {
          while (home->armorFactory->pushTree()) {
            player->setnTree(player->getnTree() - 1);
            if (player->getnTree() <= 0)
              break;
          }
        }
        if (this->home->armorFactory->upgradeFactory()) {
          if (this->home->armorFactory->getLv() == this->home->armorFactory->getMaxLv())
            println("Your Armor Factory has upgraded to Max Lv.", home->armorFactory->getLv(), " !\n");
          else
            println("Your Armor Factory has upgraded to Lv.", home->armorFactory->getLv(), " !\n");
          pauseScreen();
        }
        home->armorFactory->response(npc->askCopper);
      } else if (home->armorFactory->getLv() >= home->armorFactory->getMaxLv())
        println("Your Armor Factory has reached Max Lv.", home->armorFactory->getLv(), " !\n");
      pauseScreen();
    }
    // change to archer
    else if (homeOp == 'a') { // archer
      player->setTag("Archer");
      int lv = home->arrowFactory->getLv();
      player->setLv(lv);
      player->setAttack(lv * 8); // with fire && lv>=3 lv*12
      player->setDefense(4 * lv);
      player->setAttackMiss(30 - 5 * lv);
      if (lv != 5)
        player->setBeAttackMiss(10 + 5 * lv);
      else
        player->setBeAttackMiss(40);
      player->setEscape(40 + 10 * lv);
      player->setHealth(30 + 30 * lv);
      player->setMaxHealth(30 + 30 * lv);
      println("You are a Lv.", lv, " archer.");
      pauseScreen();

    }
    // upgrade ArrowFactory
    else if (homeOp == 'R') { // ArrowFactory:1c,2t
      if (home->arrowFactory->getLv() < home->arrowFactory->getMaxLv()) {
        if (player->getnCopper()) {
          while (home->arrowFactory->pushCopper()) {
            player->setnCopper(player->getnCopper() - 1);
            if (player->getnCopper() <= 0)
              break;
          }
        }
        if (player->getnTree()) {
          while (home->arrowFactory->pushTree()) {
            player->setnTree(player->getnTree() - 1);
            if (player->getnTree() <= 0)
              break;
          }
        }
        if (this->home->arrowFactory->upgradeFactory()) {
          if (this->home->arrowFactory->getLv() == this->home->arrowFactory->getMaxLv())
            println("Your Arrow Factory has upgraded to Max Lv.", home->arrowFactory->getLv(), " !\n");
          else
            println("Your Arrow Factory has upgraded to Lv.", home->arrowFactory->getLv(), " !\n");
          pauseScreen();
        }
        home->arrowFactory->response(npc->askCopper);
      } else if (home->arrowFactory->getLv() >= home->arrowFactory->getMaxLv())
        println("Your Arrow Factory has reached Max Lv.", home->arrowFactory->getLv(), " !\n");
      pauseScreen();
    }
    // change to wizard
    else if (homeOp == 'z') { // wizard:
      player->setTag("Wizard");
      int lv = home->magicTower->getLv();
      player->setLv(lv);
      player->setAttack(2);
      player->setDefense(2);
      player->setAttackMiss(0);
      player->setBeAttackMiss(5 * lv + 20);
      player->setEscape(60 + 10 * lv);
      player->setHealth(20 * lv);
      player->setMaxHealth(20 * lv);
      println("You are a Lv.", lv, " wizard.");
      pauseScreen();
    }
    // upgrade MagicTower
    else if (homeOp == 'M') { // MagicTower:3t
      if (home->magicTower->getLv() < home->magicTower->getMaxLv()) {
        if (player->getnTree()) {
          while (home->magicTower->pushTree()) {
            player->setnTree(player->getnTree() - 1);
            if (player->getnTree() <= 0)
              break;
          }
        }
        if (this->home->magicTower->upgradeFactory()) {
          if (this->home->magicTower->getLv() == this->home->magicTower->getMaxLv())
            println("Your Magic Tower has upgraded to Max Lv.", home->magicTower->getLv(), " !\n");
          else
            println("Your Magic Tower has upgraded to Lv.", home->magicTower->getLv(), " !\n");
          pauseScreen();
        }
        home->magicTower->response(npc->askCopper);
      } else if (home->magicTower->getLv() >= home->magicTower->getMaxLv())
        println("Your Magic Tower has reached Max Lv.", home->magicTower->getLv(), " !\n");
      pauseScreen();
    }
    // change to worker
    else if (homeOp == 'w') { // worker
      player->setTag("Worker");
      int lv = home->axeFactory->getLv();
      player->setLv(lv);
      player->setAttack(2);
      player->setDefense(2);
      player->setAttackMiss(50);
      player->setBeAttackMiss(0);
      player->setEscape(30);
      player->setHealth(60);
      player->setMaxHealth(60);
      println("You are a Lv.", lv, " worker.");
      pauseScreen();
    }
    // upgrade AxeFactory
    else if (homeOp == 'X') { // AxeFactory:2c,2t
      if (home->axeFactory->getLv() < home->axeFactory->getMaxLv()) {
        if (player->getnCopper()) {
          while (home->axeFactory->pushCopper()) {
            player->setnCopper(player->getnCopper() - 1);
            if (player->getnCopper() <= 0)
              break;
          }
        }
        if (player->getnTree()) {
          while (home->axeFactory->pushTree()) {
            player->setnTree(player->getnTree() - 1);
            if (player->getnTree() <= 0)
              break;
          }
        }
        if (this->home->axeFactory->upgradeFactory()) {
          if (this->home->axeFactory->getLv() == this->home->axeFactory->getMaxLv())
            println("Your Axe Factory has upgraded to Max Lv.", home->axeFactory->getLv(), " !\n");
          else
            println("Your Axe Factory has upgraded to Lv.", home->axeFactory->getLv(), " !\n");
          pauseScreen();
        }
        home->axeFactory->response(npc->askCopper);
      } else if (home->axeFactory->getLv() >= home->axeFactory->getMaxLv())
        println("Your Axe Factory has reached Max Lv.", home->axeFactory->getLv(), " !\n");
      pauseScreen();
    } else if (homeOp == 'L') {
      player->setnTree(player->getnTree() - 5);
      player->haveLadder = true;
      println("You get a ladder.");
      pauseScreen();
    } else if (homeOp == 'I') {
      int copper, wood;
      print("Dump Copper for (input number)");
      copper = readCount();
      while (this->player->getnCopper() > 0 && copper) {
        this->player->setnCopper(player->getnCopper() - 1);
        copper--;
      }
      print("Wood for ");
      wood = readCount();
      while (this->player->getnTree() > 0 && wood) {
        this->player->setnTree(this->player->getnTree() - 1);
        wood--;
      }
      pauseScreen();
    }
    // go on adventure
    else if (homeOp == 'd') { // adventure
      // do nothing
      break;
    }
  }
}
