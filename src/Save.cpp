#include "Dungeon.h"
#include <sstream>

namespace {

const int kSaveVersion = 1;
const int kRoomCount = 25;

bool expect(std::istream& in, const char* word){
    std::string w;
    return (in >> w) && w == word;
}

bool validRoomCode(int c){
    return c == -1 || c == -2 || (c >= 0 && c < kRoomCount);
}

}

std::string Dungeon::saveState(){
    if(!ready) return "";
    std::ostringstream o;

    o << "dungeon-save " << kSaveVersion << "\n";
    o << "round " << turnRound << " tick " << turnTick << " emptyMsg " << emptyMsgShown << "\n";

    o << "npc " << npc->askCopper << " " << npc->askLadder << " " << npc->askFire << " " << npc->askFireAttack
      << " " << npc->metArcher << " " << npc->metWizard << " " << npc->metWorker << "\n";

    Room* home_ = static_cast<Room*>(home);
    auto code = [&](Room* r) -> int {
        if(r == nullptr) return -1;
        if(r == home_) return -2;
        return r->index;
    };
    o << "player " << player->getName() << " " << player->getLv() << " " << player->getTag() << " "
      << player->getMaxHealth() << " " << player->getHealth() << " "
      << player->getAttack() << " " << player->getDefense() << " "
      << player->attackMiss << " " << player->beAttackMiss << " " << player->escape << " "
      << player->money << " " << player->nCopper << " " << player->nTree << " "
      << player->haveLadder << " " << player->haveOloo << " "
      << code(player->currentRoom) << " " << code(player->previousRoom) << "\n";

    Factory* factories[4] = { home->armorFactory, home->arrowFactory, home->magicTower, home->axeFactory };
    o << "factories";
    for(int i = 0; i < 4; i++){
        o << " " << factories[i]->getLv() << " " << factories[i]->getnCopper() << " " << factories[i]->getnTree();
    }
    o << "\n";

    o << "rooms";
    for(int i = 0; i < kRoomCount; i++){
        o << " " << static_cast<int>(room[i].state) << " " << room[i].visible;
    }
    o << "\n";

    o << "monsters " << monster7->getHealth() << " " << monster13->getHealth() << " "
      << monster16->getHealth() << " " << monster17->getHealth() << " "
      << monster22->getHealth() << " " << boss->getHealth() << "\n";

    return o.str();
}

bool Dungeon::loadState(const std::string& text){
    std::istringstream in(text);

    int version = 0;
    if(!expect(in, "dungeon-save") || !(in >> version) || version != kSaveVersion) return false;

    int savedRound = 0, savedTick = 0, savedEmpty = 0;
    if(!expect(in, "round") || !(in >> savedRound) ||
       !expect(in, "tick") || !(in >> savedTick) ||
       !expect(in, "emptyMsg") || !(in >> savedEmpty)) return false;

    int npcCopper = 0, npcLadder = 0, npcFire = 0, npcFireAttack = 0;
    int npcArcher = 0, npcWizard = 0, npcWorker = 0;
    if(!expect(in, "npc") ||
       !(in >> npcCopper >> npcLadder >> npcFire >> npcFireAttack >> npcArcher >> npcWizard >> npcWorker)) return false;

    std::string name, tag;
    int lv = 0, maxHealth = 0, health = 0, attack = 0, defense = 0;
    int attackMiss = 0, beAttackMiss = 0, escape = 0, money = 0, nCopper = 0, nTree = 0;
    int haveLadder = 0, haveOloo = 0, curCode = -1, prevCode = -1;
    if(!expect(in, "player") ||
       !(in >> name >> lv >> tag >> maxHealth >> health >> attack >> defense) ||
       !(in >> attackMiss >> beAttackMiss >> escape >> money >> nCopper >> nTree) ||
       !(in >> haveLadder >> haveOloo >> curCode >> prevCode)) return false;
    if(!validRoomCode(curCode) || !validRoomCode(prevCode)) return false;

    int facLv[4] = {0, 0, 0, 0}, facCopper[4] = {0, 0, 0, 0}, facTree[4] = {0, 0, 0, 0};
    if(!expect(in, "factories")) return false;
    for(int i = 0; i < 4; i++){
        if(!(in >> facLv[i] >> facCopper[i] >> facTree[i])) return false;
    }

    int roomState[kRoomCount] = {}, roomVisible[kRoomCount] = {};
    if(!expect(in, "rooms")) return false;
    for(int i = 0; i < kRoomCount; i++){
        if(!(in >> roomState[i] >> roomVisible[i])) return false;
    }

    int monHealth[6] = {0, 0, 0, 0, 0, 0};
    if(!expect(in, "monsters")) return false;
    for(int i = 0; i < 6; i++){
        if(!(in >> monHealth[i])) return false;
    }

    // Everything parsed and validated: now rebuild the game objects.
    setMember();
    createMap();

    this->round = savedRound;
    this->turnRound = savedRound;
    this->oloTick = savedTick;
    this->turnTick = savedTick;
    this->emptyMsgShown = (savedEmpty != 0);

    this->npc->askCopper = (npcCopper != 0);
    this->npc->askLadder = (npcLadder != 0);
    this->npc->askFire = (npcFire != 0);
    this->npc->askFireAttack = (npcFireAttack != 0);
    this->npc->metArcher = npcArcher;
    this->npc->metWizard = npcWizard;
    this->npc->metWorker = npcWorker;

    player->setName(name);
    player->setLv(lv);
    player->setTag(tag);
    player->setMaxHealth(maxHealth);
    player->setHealth(health);
    player->setAttack(attack);
    player->setDefense(defense);
    player->setAttackMiss(attackMiss);
    player->setBeAttackMiss(beAttackMiss);
    player->setEscape(escape);
    player->setMoney(money);
    player->setnCopper(nCopper);
    player->setnTree(nTree);
    player->haveLadder = (haveLadder != 0);
    player->haveOloo = (haveOloo != 0);
    auto fromCode = [&](int c) -> Room* {
        if(c == -1) return nullptr;
        if(c == -2) return static_cast<Room*>(home);
        return &room[c];
    };
    player->currentRoom = fromCode(curCode);
    player->previousRoom = fromCode(prevCode);

    Factory* factories[4] = { home->armorFactory, home->arrowFactory, home->magicTower, home->axeFactory };
    for(int i = 0; i < 4; i++){
        factories[i]->setLv(facLv[i]);
        factories[i]->setnCopper(facCopper[i]);
        factories[i]->setnTree(facTree[i]);
    }

    for(int i = 0; i < kRoomCount; i++){
        room[i].state = static_cast<char>(roomState[i]);
        room[i].visible = (roomVisible[i] != 0);
    }

    monster7->setHealth(monHealth[0]);
    monster13->setHealth(monHealth[1]);
    monster16->setHealth(monHealth[2]);
    monster17->setHealth(monHealth[3]);
    monster22->setHealth(monHealth[4]);
    boss->setHealth(monHealth[5]);

    this->ready = true;
    return true;
}
