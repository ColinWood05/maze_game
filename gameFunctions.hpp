#ifndef GAME_HPP
#define GAME_HPP

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cctype>
#include <vector>
#include <list>

using namespace std;

const int MAX_MAP_NODES = 9;

// Node for each point on map
struct Node {
    bool visited = false;
    int num = 0;
    Node* north;
    Node* south;
    Node* east;
    Node* west;
};

// Entity base class
class Entities {
public:
    int health = 0;
    int attackDamage = 0;
    int speed = 0; // Determines effectiveness of fleeing from enemies (if speed is high, it's harder to flee)
    int hitChance = 60; // Determines the chance of an enemy successfully hitting you (higher # = higher chance)
    string EntityName;

    virtual void printEntityName() {
        cout << EntityName << std::flush;
    }

    virtual ~Entities() {
        // Any necessary cleanup for base class can be done here
    }
};

class Player : public Entities {
public:
    string playerName;
    int healthCap;
    int baseAttackDamage; // Base ammount of damage done (excludes leveled damage)
    int leveledDamage; // Amount of damage increased as player levels up
    int playerHitChance;
    int critProbability; // Chance for a critical attack (higher = higher chacne)
    int critMultiplier; // Damage multiplier to successful critical attacks
    int fleeChance; // Chance for a successful flee attempt (higher = higher chacne)
    int armorRating; // Higher armor rating means less likelyhood of getting hit
    int healthPotions;

    // Inventory system, maybe implement later
    // struct Item {
    //     string name;
    //     string description;
    //     int quantity;
    //     int effectValue; // For items that modify stats
    // };

    // Inventory system, maybe implement later
    // vector<Item> inventory;

    Player();
    ~Player() override;
};

class Troll : public Entities {
public:
    Troll();
    ~Troll() override;
};

class Bat : public Entities {
public:
    Bat();
    ~Bat() override;
};

class Goblin : public Entities {
public:
    Goblin();
    ~Goblin() override;
};

class Wolf : public Entities {
public:
    Wolf();
    ~Wolf() override;
};

class Loot {
public:
    string lootName;
    int damageValue = 0;
    int hitChanceValue = 0;
    int critMultiplierValue = 0;
    int critChanceValue = 0;
    int armorValue = 0;
    int fleeValue = 0;
    
    virtual string getDescription() const {
        return "(Base Damage = " + to_string(damageValue) + 
        "), (Crit Chance = " + to_string(critChanceValue) + "%" + 
        "), (Crit Damage Multiplier = " + to_string(critMultiplierValue) + 
        "), (Successful Hit Chance = " + to_string(hitChanceValue) + "%)";
    }

    virtual void applyEffect(Player& player) {
        player.baseAttackDamage = damageValue;
        player.playerHitChance = hitChanceValue;
        player.critMultiplier = critMultiplierValue;
        player.critProbability = critChanceValue;
        player.attackDamage = player.baseAttackDamage + player.leveledDamage;
        player.armorRating += armorValue;
        player.fleeChance += fleeValue;
    }

    virtual ~Loot() = default;
};

class Sword : public Loot {
public:
    Sword();
    ~Sword() override;
};

class Warhammer : public Loot {
public:
    Warhammer();
    ~Warhammer() override;
};

class Dagger : public Loot {
public:
    Dagger();
    ~Dagger() override;
};

class Armor : public Loot {
public:
    Armor();
    void applyEffect(Player& player) override;
    ~Armor() override;
};

class Cloak : public Loot {
public:
    Cloak();
    void applyEffect(Player& player) override;
    ~Cloak() override;
};

// Function declarations
void printIntroduction();
Node* createMap();
Node* goNorth(Node* cur, Node* start, int& nodeCount, Player& player1);
Node* goSouth(Node* cur, Node* start, int& nodeCount, Player& player1);
Node* goEast(Node* cur, Node* start, int& nodeCount, Player& player1);
Node* goWest(Node* cur, Node* start, int& nodeCount, Player& player1);
Node* moveDirection(Node* cur, Node* start, int& nodeCount, Player& player1, Node* Node::*direction, const string& dirName);
void PrintPoint(Node* cur, Node* start);
void printMap(Node* cur, Node* start);
void deleteMap(Node* start);
bool probabilityFunction(int chance);
void NodeEncounters(Player& player1, Node* cur, Node* start);
void displayStats(Player& player1);
void displayBestiary();
void combatFunction(Player& player1, char enemyType, Node* cur, Node* start);
void lootFunction(Player& player1);
void lootHelperFunction(Player& player1, Loot* foundLoot);

#endif // GAME_HPP