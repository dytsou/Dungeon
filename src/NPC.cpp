#include "NPC.h"
#include "Output.h"

NPC::NPC() : Object("NPC", 0, "NPC") {
  this->askCopper = false;
  this->askLadder = false;
  this->askFire = false;
  this->askFireAttack = false;
  this->metArcher = 0;
  this->metWizard = 0;
  this->metWorker = 0;
}

NPC::NPC(bool askCopper, bool askLadder, bool askFire, bool askFireAttack) : Object("NPC", 0, "NPC") {
  this->metArcher = 0;
  this->metWizard = 0;
  this->metWorker = 0;
  this->askCopper = askCopper;
  this->askLadder = askLadder;
  this->askFire = askFire;
  this->askFireAttack = askFireAttack;
}

char NPC::response() { return '0'; }

char NPC::response(int Lv, string playerTag) {
  if (playerTag == "Villager") {
    println("You could dress up in different types of clothing and try to escape the dungeon.");
    println("NPC: Quickly go home and dress up!");
  } else if (playerTag == "Knight")
    println("You could attack monster that will block you and to attack boss to escape.");
  else if (playerTag == "Archer") {
    metArcher++;
    if (Lv < 3 || metArcher % 2 == 1)
      println("You could attack monster that will block you and to attack boss to escape.");
    else {
      println("Fire can enhance attack.");
      askFireAttack = true;
    }
  } else if (playerTag == "Wizard") {
    metWizard++;
    if (metWizard % 3 == 1 && askLadder)
      println("You could freeze dwarf to stop him from breaking ladders.");
    else {
      println("You could set fire.");
      askFire = true;
    }
  } else if (playerTag == "Worker") {
    askCopper = true;
    metWorker++;
    if (metWorker % 3 == 1)
      println("You could cut down tree and mine copper to upgrade factory.");
    else if (metWorker % 3 == 2)
      println("The block where you have mined will grow trees, and where you cut down a tree will grow copper");
    else {
      println("You could build ladder to enter boss room quicker.");
      askLadder = true;
    }
  }
  return '0';
}
