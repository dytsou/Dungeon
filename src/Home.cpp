#include "Home.h"
#include "Output.h"
#include "Input.h"
#include "Console.h"

Home::Home() {}

Home::Home(Room *r) {
  this->upRoom = nullptr;
  this->downRoom = nullptr;
  this->leftRoom = nullptr;
  this->rightRoom = r;
  this->index = 0;
  this->state = 'H';
  this->visible = true;
}

char Home::response(Player *player, bool askCopper) {
  char factoryOp;
  armorFactory->response(askCopper);
  arrowFactory->response(askCopper);
  magicTower->response(askCopper);
  axeFactory->response(askCopper);
  if (player->getTag() == "Worker" && player->getLv() >= 3 && player->getnTree() >= 5 &&
      player->getHaveLadder() == false)
    println("Input 0 to use 5 wood to build a ladder.");
  println("Input 1 to go to Armor Factory");
  println("Input 2 to go to Arrow Factory");
  println("Input 3 to go to Magic Tower");
  println("Input 4 to go to Axe Factory");
  println("Input 5 to go to Incinerator to dump your materials");
  println("Input 6 to go on your adventure");
  print("Input:");
  factoryOp = readChar();
  char inFactoryOP;
  clearScreen();
  println("Player: ", player->getName(), "  Career: Lv.", player->getLv(), " ", player->getTag());
  print("Health: ", player->getHealth(), "/", player->getMaxHealth());
  if (player->getTag() != "Villager")
    print("  Money: ", player->getMoney());
  if (askCopper) {
    println();
    print("Copper: ", player->getnCopper());
    print("  Wood: ", player->getnTree());
  }
  println();
  println("----------------------------------------");
  if (factoryOp == '1') {
    // Armor Factory
    armorFactory->response(askCopper);
    // cout << "You are at Armor Factory" << endl;
    if (askCopper && armorFactory->getLv() < armorFactory->getMaxLv()) {
      println("Input 1 to become a Lv.", armorFactory->getLv(), " knight.");
      println("Input 2 to go to upgrade the factory");
      println("Input 3 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();
      if (inFactoryOP == '1')
        return 'k'; //"knight";
      else if (inFactoryOP == '2')
        return 'A'; //"ArmorFactory";
      else
        return 'd';
    } else {
      println("Input 1 to become a Lv.", armorFactory->getLv(), " knight.");
      println("Input 2 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();
      if (inFactoryOP == '1')
        return 'k'; //"knight";
      else
        return 'd';
    }
  } else if (factoryOp == '2') {
    // Arrow Factory
    arrowFactory->response(askCopper);
    if (askCopper && arrowFactory->getLv() < arrowFactory->getMaxLv()) {
      println("Input 1 to become a Lv.", arrowFactory->getLv(), " archer.");
      println("Input 2 to go to upgrade the factory");
      println("Input 3 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();
      if (inFactoryOP == '1')
        return 'a'; //"archer";
      else if (inFactoryOP == '2')
        return 'R'; //"ArrowFactory";
      else
        return 'd';
    } else {
      println("Input 1 to become a Lv.", arrowFactory->getLv(), " archer.");
      println("Input 2 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();
      if (inFactoryOP == '1')
        return 'a'; //"archer";
      else
        return 'd';
    }
  }

  else if (factoryOp == '3') {
    // Magic Tower
    magicTower->response(askCopper);
    if (askCopper && magicTower->getLv() < magicTower->getMaxLv()) {
      println("Input 1 to become a Lv.", magicTower->getLv(), " wizard.");
      println("Input 2 to go to upgrade the factory");
      println("Input 3 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();

      if (inFactoryOP == '1')
        return 'z'; //"wizard";
      else if (inFactoryOP == '2')
        return 'M'; //"MagicTower";
      else
        return 'd';
    } else {
      println("Input 1 to become a Lv.", magicTower->getLv(), " wizard.");
      println("Input 2 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();
      if (inFactoryOP == '1')
        return 'z'; //"wizard";
      else
        return 'd';
    }

  } else if (factoryOp == '4') {
    // Axe Factory
    axeFactory->response(askCopper);
    if (askCopper && axeFactory->getLv() < axeFactory->getMaxLv()) {
      println("Input 1 to become a Lv.", axeFactory->getLv(), " worker.");
      println("Input 2 to go to upgrade the factory");
      println("Input 3 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();
      if (inFactoryOP == '1')
        return 'w'; //"worker";
      else if (inFactoryOP == '2')
        return 'X'; //"AxeFactory";
      else
        return 'd';
    } else {
      println("Input 1 to become a Lv.", axeFactory->getLv(), " worker.");
      println("Input 2 to go on your adventure");
      print("Input:");
      inFactoryOP = readChar();
      if (inFactoryOP == '1')
        return 'w'; //"worker";
      else
        return 'd';
    }

  } else if (factoryOp == '5')
    return 'I'; // Incinerator
  else if (factoryOp == '0' && player->getTag() == "Worker" && player->getLv() == axeFactory->getMaxLv() &&
           player->getnTree() >= 5 && player->getHaveLadder() == false)
    return 'L'; // ladder;
  else
    return 'd'; //"adventure";
}
