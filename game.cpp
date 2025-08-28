#include "gameFunctions.hpp"
#include <cstdlib>
#include <ctime>

// Player constructor
Player::Player() {
    healthCap = 100;
    health = 100;
    baseAttackDamage = 25;
    leveledDamage = 0;
    attackDamage = baseAttackDamage + leveledDamage;

    playerHitChance = 75;
    critMultiplier = 2; // Damage multiplier to successful critical attacks
    critProbability = 25; // Chance for a critical attack (higher # = higher chacne)
    fleeChance = 30; // Chance for a successful flee attempt (higher # = higher chacne)
    armorRating = 0; // Higher armor rating means less likelyhood of getting hit
    healthPotions = 2;

    do {
        cout << "Enter your character's name: ";
        getline(cin, playerName);
        // Check if player name is empty
        if(playerName.empty()) {
            cout << "Name cannot be empty! Please try again.\n";
        }
    } while(playerName.empty());

    // Trim whitespace off player name
    playerName.erase(0, playerName.find_first_not_of(" \t\n\r\f\v")); // Left trim
    playerName.erase(playerName.find_last_not_of(" \t\n\r\f\v") + 1); // Right trim
}

Player::~Player() {
    // Any necessary cleanup for Player class can be done here
}

// Troll implementation
Troll::Troll() {
    health = 200;
    attackDamage = 50;
    speed = -10;
    hitChance = 50;
    EntityName = "Troll";
}

Troll::~Troll() {
    // Any necessary cleanup for Troll class can be done here
}

// Bat implementation
Bat::Bat() {
    health = 50;
    attackDamage = 10;
    EntityName = "Bat";
}

Bat::~Bat() {
    // Any necessary cleanup for Bat class can be done here
}

// Goblin implementation
Goblin::Goblin() {
    health = 100;
    attackDamage = 25;
    hitChance = 70;
    EntityName = "Goblin";
}

Goblin::~Goblin() {
    // Any necessary cleanup for Goblin class can be done here
}

// Wolf implementation
Wolf::Wolf() {
    health = 75;
    attackDamage = 20;
    speed = 10;
    EntityName = "Wolf";
}

Wolf::~Wolf() {
    // Any necessary cleanup for Wolf class can be done here
}

Sword::Sword() { // More damage
    lootName = "sword";
    damageValue = 25;
    hitChanceValue = 75;
    critMultiplierValue = 2;
    critChanceValue = 25;
}

Sword::~Sword() {
    // Any necessary cleanup for Sword class can be done here
}

Warhammer::Warhammer() { // More damage, less critical hit chance
    lootName = "warhammer";
    damageValue = 45;
    hitChanceValue = 65;
    critMultiplierValue = 2;
    critChanceValue = 15;
}

Warhammer::~Warhammer() {
    // Any necessary cleanup for Sword class can be done here
}

Dagger::Dagger() { // Less damage, more critical hit chance and crit multiplier
    lootName = "dagger";
    damageValue = 15;
    hitChanceValue = 80;
    critMultiplierValue = 3;
    critChanceValue = 40;
}

Dagger::~Dagger() {
    // Any necessary cleanup for Sword class can be done here
}

Armor::Armor() {
    lootName = "armor piece";
    armorValue = 10;
    fleeValue = -10;
}

void Armor::applyEffect(Player& player) {
    if(player.armorRating <= 30) {  // Max armor rating of 40
        player.armorRating += armorValue;
        player.fleeChance = max(10, player.fleeChance + fleeValue); // flee chance should never be less than 10
    } 
    else {
        cout << "But you can't wear more armor! Max armor rating of 40 reached." << endl;
    }
}

Armor::~Armor() {
    // Any necessary cleanup for Sword class can be done here
}

Cloak::Cloak() {
    lootName = "invisibility cloak piece";
    armorValue = -10;
    fleeValue = 10;
}

void Cloak::applyEffect(Player& player) {
    if(player.fleeChance <= 60) { // max flee chance of 70%
        // Apply armor reduction (but don't go below 0)
        player.armorRating = max(0, player.armorRating + armorValue);
        player.fleeChance += fleeValue;
    }
    else {
        cout << "But you can't wear more invisibility cloak pieces! Max base flee chance of 70% reached." << endl;
    }
}

Cloak::~Cloak() {
    // Any necessary cleanup for Sword class can be done here
}

void printIntroduction() {
    cout << "-------------------" << endl;
    cout << "WELCOME TO THE GAME" << endl;
    cout << "-------------------" << endl;
    cout << "    Directions:    " << endl;
    cout << "You are to explore " << endl;
    cout << "  the dungeon and  " << endl;
    cout << " find the escape.  " << endl;
    cout << " You can move once " << endl;
    cout << " in any direction  " << endl;
    cout << "North, South, East," << endl;
    cout << " or West each turn." << endl;
    cout << "  Note that on the " << endl;
    cout << "map, O is where you" << endl;
    cout << "are and X is where " << endl;
    cout << "   you have been.  " << endl;
    cout << "   Do your best!   " << endl;
    cout << "-------------------" << endl;
    cout << endl;
}

// Create a 3x3 map for user to traverse (current start is 5)
// An alternate way to create a map is to have each cell tied to indices 1-9. (move up = x - 3; move down = x + 3; move left = x - 1; move right = x + 1)
Node* createMap() {
    Node* one = new Node;
    one->num = 1;

    Node* two = new Node;
    two->num = 2;

    Node* three = new Node;
    three->num = 3;

    Node* four = new Node;
    four->num = 4;

    Node* five = new Node;
    five->num = 5;

    Node* six = new Node;
    six->num = 6;

    Node* seven = new Node;
    seven->num = 7;

    Node* eight = new Node;
    eight->num = 8;

    Node* nine = new Node;
    nine->num = 9;

    one->north = nullptr;
    one->south = four;
    one->east = two;
    one->west = nullptr;

    two->north = nullptr;
    two->south = five;
    two->east = three;
    two->west = one;

    three->north = nullptr;
    three->south = six;
    three->east = nullptr;
    three->west = two;

    four->north = one;
    four->south = seven;
    four->east = five;
    four->west = nullptr;

    five->north = two;
    five->south = eight;
    five->east = six;
    five->west = four;

    six->north = three;
    six->south = nine;
    six->east = nullptr;
    six->west = five;

    seven->north = four;
    seven->south = nullptr;
    seven->east = eight;
    seven->west = nullptr;

    eight->north = five;
    eight->south = nullptr;
    eight->east = nine;
    eight->west = seven;

    nine->north = six;
    nine->south = nullptr;
    nine->east = nullptr;
    nine->west = eight;

    five->visited = true;
    return five;
}

Node* moveDirection(Node* cur, Node* start, int& nodeCount, Player& player1, Node* Node::*direction, const string& dirName) {
    if(cur->*direction == nullptr) {
        cout << "\nYou cannot go " << dirName << ".\n";
        return cur;
    }
    cur = cur->*direction;
    
    if(cur->visited) {
        printMap(cur, start);
        return cur;
    }
    
    int random = rand() % 10;
    if(!cur->visited) {
        if(random == 1 || random == 2) {
            printMap(cur, start);
            return nullptr;
        }
        nodeCount++;
    }
    
    cur->visited = true;
    printMap(cur, start);
    NodeEncounters(player1, cur, start);
    return cur;
}

Node* goNorth(Node* cur, Node* start, int& nodeCount, Player& player1) {
    return moveDirection(cur, start, nodeCount, player1, &Node::north, "North");
}

Node* goSouth(Node* cur, Node* start, int& nodeCount, Player& player1) {
    return moveDirection(cur, start, nodeCount, player1, &Node::south, "South");
}

Node* goEast(Node* cur, Node* start, int& nodeCount, Player& player1) {
    return moveDirection(cur, start, nodeCount, player1, &Node::east, "East");
}

Node* goWest(Node* cur, Node* start, int& nodeCount, Player& player1) {
    return moveDirection(cur, start, nodeCount, player1, &Node::west, "West");
}

// Helper function for printMap; checks status of a point and prints that point
void PrintPoint(Node* cur, Node* start) {
    // Player position
    if(start == cur) {
        cout << "|O|";
    }
    // Empty node
    else if(start->visited == false) {
        cout << "| |";
    }
    // Explored node
    else if(start->visited == true) {
        cout << "|X|";
    }
}

void printMap(Node* cur, Node* start) {
    // Find top-left corner
    while(start->north != nullptr) start = start->north;
    while(start->west != nullptr) start = start->west;
    
    // Print row by row
    for(int row = 0; row < 3; row++) {
        Node* current = start;
        for(int col = 0; col < 3; col++) {
            PrintPoint(cur, current);
            current = current->east;
        }
        cout << endl;
        start = start->south;
    }
}

void deleteMap(Node* start) {
    // Find the top-left corner (node 1)
    while(start->north != nullptr) start = start->north;
    while(start->west != nullptr) start = start->west;
    
    // Delete row by row
    Node* rowStart = start;
    while(rowStart != nullptr) {
        Node* current = rowStart;
        Node* nextRowStart = rowStart->south;
        
        while(current != nullptr) {
            Node* next = current->east;
            delete current;
            current = next;
        }
        
        rowStart = nextRowStart;
    }
}

bool probabilityFunction(int chance) {
    if (chance <= 0) return false;
    if (chance >= 100) return true;
    int a = rand() % 100;
    return (a < chance);
}

// Generates a random encounter in a node
void NodeEncounters(Player& player1, Node* cur, Node* start) {
    int random = rand() % 10;

    // Random encounter possibilities
    if(random == 1 || random == 2 || random == 5) {
        cout << endl;
        cout << "You have encountered nothing in this area." << endl;
        return;
    }
    if(random == 3 || random == 4) {
        cout << endl;
        cout << "You have stumbled upon some loot!" << endl;
        lootFunction(player1);
        return;
    }
    if(random == 6 || random == 7) {
        cout << endl;
        cout << "You have encountered a bat!" << endl;
        combatFunction(player1, 'b', cur, start);
        return;
    }
    if(random == 8) {
        cout << endl;
        cout << "You have encountered a goblin!" << endl;
        combatFunction(player1, 'g', cur, start);
        return;
    }
    if(random == 9) {
        cout << endl;
        cout << "You have encountered a wolf!" << endl;
        combatFunction(player1, 'w', cur, start);
        return;
    }
    if(random == 0) {
        cout << endl;
        cout << "You have encountered a troll!!!" << endl;
        combatFunction(player1, 't', cur, start);
        return;
    }
}

void displayStats(Player& player1) {
    cout << "\n=========================" << endl;
    cout << "          Stats          " << endl;
    cout << "=========================" << endl;
    cout << " Name: " << player1.playerName << endl;
    cout << " Max Health: " << player1.healthCap << endl;
    cout << " Current Health: " << player1.health << endl;
    cout << " Health Potions: " << player1.healthPotions << endl;
    cout << " Current Weapon: ";
        if(player1.baseAttackDamage == 25) cout << "Sword" << endl;
        else if(player1.baseAttackDamage == 45) cout << "Warhammer" << endl;
        else if(player1.baseAttackDamage == 15) cout << "Dagger" << endl;
    cout << " Base Damage: " << player1.baseAttackDamage << endl;
    cout << " Attack Damage: " << player1.attackDamage << endl;
    cout << " Successful Attack Chance: " << player1.playerHitChance << "%" << endl;
    cout << " Crit Hit Chance: " << player1.critProbability << "%" << endl;
    cout << " Crit Damage Multiplier: " << player1.critMultiplier << endl;
    cout << " Flee Chance: " << player1.fleeChance << "%" << endl;
    cout << " Armor Rating: " << player1.armorRating << endl;
    cout << "=========================" << endl;
}

void displayBestiary() {
    cout << "\n============================================================================" << endl;
    cout << "                                 Bestiary                                     " << endl;
    cout << "============================================================================" << endl;
    cout << "Bats:\n\tBats are low health, low damage, and annoyances. \n\tYour best option when faced with one is to quickly kill it." << endl;
    cout << "Wolves:\n\Wolves are fairly dangerous, but nothing you can't handle. \n\tThey are very fast, so you shouldn't try to flee from them." << endl;
    cout << "Goblins:\n\tGoblins are dangerous and articulate; they rarely miss their attacks. \n\tDeal with them quickly." << endl;
    cout << "Trolls:\n\tTrolls are extremely dangerous. They are slow and clumsy, \n\tbut they do massive damage. You should flee if faced with one." << endl;
    cout << "============================================================================" << endl;
}

void combatFunction(Player& player1, char enemyType, Node* cur, Node* start) {

    Entities* enemy = nullptr;
    
    // Create enemy encountered
    switch(enemyType) {
        case 'b': enemy = new Bat(); break;
        case 'g': enemy = new Goblin(); break;
        case 'w': enemy = new Wolf(); break;
        case 't': enemy = new Troll(); break;
        default: return;
    }
    
    // Combat loop
    while(player1.health > 0 && enemy->health > 0) {

        // Current health status and action prompt
        cout << "\n=========================" << endl;
        cout << player1.playerName << " (HP: " << player1.health << ") vs " 
         << enemy->EntityName << " (HP: " << enemy->health << ")" << endl;
        cout << "=========================" << endl;
        cout << "Choose action: attack, flee, or heal (A, F, or H): ";
        cout << endl;
        
        string choice;
        cin >> choice;
        
        // Combat "attack" action
        if(choice == "A" || choice == "a") {
            cout << endl;

            // Calculate instakill chance
            if(player1.armorRating == 40 && player1.baseAttackDamage == 45) { // must be using warhammer
                bool crush = probabilityFunction(5); // player with max armor pieces have a small chance to instakill an enemy
                if(crush == true) {
                    cout << "You using your armored frame and massive hammer, you pulverize the " << enemy->EntityName << "!" << endl;
                    enemy->health -= 1000;
                    break;
                }
            }
            if(player1.fleeChance == 70 && player1.baseAttackDamage == 15 && player1.baseAttackDamage == 25) { // must be using sword or dagger
                bool assassinate = probabilityFunction(5); // player with max invisibility cloack pieces have a small chance to instakill an enemy
                if(assassinate == true) {
                    cout << "You manage to sneak up on the " << enemy->EntityName << " and assassinate it!" << endl;
                    enemy->health -= 1000;
                    break;
                }
            }

            // Calculate player hit chance
            bool playerHit = probabilityFunction(player1.playerHitChance);

            // Successful player hit
            if(playerHit == true) {
                // Calculate player citical hit chance
                bool critChance = probabilityFunction(player1.critProbability);
                int playerDamage = player1.attackDamage;
                
                // Player attacks
                if(critChance == true) {
                    playerDamage = playerDamage * player1.critMultiplier;
                    cout << "CITICAL HIT! ";
                }

                enemy->health -= playerDamage;
                cout << "You hit the " << enemy->EntityName << " for " << playerDamage << " damage!" << endl;
            }
            else {
                cout << "You missed your attack on the " << enemy->EntityName << "." << endl;
            }

            // Calculate enemy hit chance
            bool enemyHit = probabilityFunction(enemy->hitChance - player1.armorRating);

            // Enemy attempts to attack if still alive
            if(enemy->health > 0) {
                // Successful enemy hit
                if(enemyHit == true) {
                    player1.health -= enemy->attackDamage;
                    cout << "The " << enemy->EntityName << " hits you for " << enemy->attackDamage << " damage!" << endl;
                }
                // Failed enemy hit
                else {
                    if(player1.armorRating < 20) { // Player has low armor
                        cout << enemy->EntityName << " attempts to hit you, but misses." << endl;
                    }
                    else { // Player has high armor
                        cout << enemy->EntityName << " attempts to hit you, but their attack deflects off your armor." << endl;
                    }
                }
            }
        }

        // Flee action
        else if(choice == "F" || choice == "f") {

            bool fleeChance = probabilityFunction(player1.fleeChance - enemy->speed);

            // Successfully Fled
            if(fleeChance == true) {
                cout << endl;
                cout << "◇ You fled the " << enemy->EntityName << "!" << endl;
                break;
            }
            // Faled to flee
            else {
                cout << endl;
                cout << "◇ You failed to flee from " << enemy->EntityName << "!" << endl;
                player1.health -= enemy->attackDamage;
                cout << "The " << enemy->EntityName << " attacks you as you try to flee for " << enemy->attackDamage << " damage!" << endl;
            }
        }

        // Heal action
        else if(choice == "H" || choice == "h") {
            // If player has healing potions, heal
            if(player1.healthPotions > 0) {
                player1.health = min(player1.healthCap, player1.health + 50);
                player1.healthPotions--;
                cout << endl;
                cout << "You used a health potion! (+50 HP)" << endl;
            } 
            else {
                cout << endl;
                cout << "You don't have any health potions left!" << endl;
            }
        }

        // Prompt to enter the correct promt
        else {
            cout << endl;
            cout << "Please enter either 'A' or 'F'." << endl;
        }
    }
    
    // Defeat prompts
    // You defeated the enemy
    if(enemy->health <= 0) {
        bool lootChance = probabilityFunction(50);
        if(lootChance == true) {
            cout << "◇ You defeated the " << enemy->EntityName << "! And found loot on its body!" << endl;
            lootFunction(player1);
            delete enemy;
            return;
        }
        else {
            cout << "◇ You defeated the " << enemy->EntityName << "!" << endl;
            delete enemy;
            return;
        }
    }
    // You were defeated by the enemy
    else if(player1.health <= 0) {
        cout << endl;
        cout << "◇ You were defeated by the " << enemy->EntityName << "!" << endl;
        delete enemy;
        exit(0); // Game over
    }
    
    delete enemy;

    cout << endl;
    printMap(cur, start);
}

void lootFunction(Player& player1) {

    int loot = rand() % 10;
    Loot* foundLoot = nullptr;

    // Determine loot found
    if(loot == 0 || loot == 1 || loot == 7) {
        cout << endl;
        cout << "You found a health potion!" << endl;
        player1.healthPotions += 1;
        cout << "You now have " << player1.healthPotions << " health potions." << endl;
        return;
    }
    if(loot == 2) {
        foundLoot = new Sword();
        lootHelperFunction(player1, foundLoot);
        delete foundLoot;
        return;
    }
    if(loot == 3) {
        foundLoot = new Warhammer();
        lootHelperFunction(player1, foundLoot);
        delete foundLoot;
        return;
    }
    if(loot == 4) {
        foundLoot = new Dagger();
        lootHelperFunction(player1, foundLoot);
        delete foundLoot;
        return;
    }
    if(loot == 5) {
        foundLoot = new Armor();
        lootHelperFunction(player1, foundLoot);
        delete foundLoot;
        return;
    }
    if(loot == 6) {
        foundLoot = new Cloak();
        lootHelperFunction(player1, foundLoot);
        delete foundLoot;
        return;
    }
    else {
        cout << endl;
        cout << "You found some junk." << endl;
        return;
    }
}

void lootHelperFunction(Player& player1, Loot* foundLoot) {

    string response;
    cout << endl;
    if(foundLoot->lootName == "armor piece" || foundLoot->lootName == "invisibility cloak piece") {
        cout << "You Found a " << foundLoot->lootName << "! With it equipped, you will recieve: " << endl;
        cout << "(Armor Rating + (" << foundLoot->armorValue << ")), (Flee Chance + (" << foundLoot->fleeValue << "%))" << endl;
        cout << "Do you want to equip the " << foundLoot->lootName << "? (Yes or No)" << endl;
    }
    else {
        cout << "You Found a " << foundLoot->lootName << "! With it equipped, you will recieve: " << endl;
        cout << foundLoot->getDescription() << endl;
        cout << "Do you want to equip the " << foundLoot->lootName << "? (Yes or No)" << endl;
    }

    while(1) {
        cin >> response;
        if(response == "y" || response == "Y" || response == "yes" || response == "Yes" || response == "YES") {
            cout << endl;
            cout << "◇ You equipped the " << foundLoot->lootName << "." << endl;
            foundLoot->applyEffect(player1);
            break;
        }
        else if(response == "n" || response == "N" || response == "no" || response == "No" || response == "NO") {
            cout << endl;
            cout << "You left the " << foundLoot->lootName << " behind." << endl;
            break;
        }
        else {
            cout << endl;
            cout << "Please enter either 'Yes' or 'No'." << endl;
        }
    }
    return;
}

int main() {

    // Set random values to be true random
    srand(time(NULL));

    printIntroduction();

    Player player1;
    cout << endl;

    int levelCount = 1;

    while(1) {

        // Initialize all the map data
        Node* cur = createMap();
        Node* startPoint = cur;
        Node* ogStartPoint = startPoint;
        startPoint = startPoint->north->west;
        string choice;
        int nodeCount = 1;

        cout << "You are on level " << levelCount << ". Here is your current position on the map:" << endl;
        printMap(cur, startPoint);
        cout << endl;

        cout << "Please enter the direction you would like to go (N, S, E, W), 'STATS' for your stats, 'B' for bestiary, or 'Q' to quit." << endl;

        // Movement through the map
        while(cin >> choice) {

            if(choice == "N" || choice == "n" || choice == "north" || choice == "North" || choice == "NORTH") {
                cur = goNorth(cur, startPoint, nodeCount, player1);
            }
            else if(choice == "S" || choice == "s" || choice == "south" || choice == "South" || choice == "SOUTH") {
                cur = goSouth(cur, startPoint, nodeCount, player1);
            }
            else if(choice == "E" || choice == "e" || choice == "east" || choice == "East" || choice == "EAST") {
                cur = goEast(cur, startPoint, nodeCount, player1);
            }
            else if(choice == "W" || choice == "w" || choice == "west" || choice == "West" || choice == "WEST") {
                cur = goWest(cur, startPoint, nodeCount, player1);
            }
            else if(choice == "Q" || choice == "q" || choice == "quit" || choice == "Quit" || choice == "QUIT") {
                cout << endl;
                cout << "Thank you for playing!" << endl;
                return 0;
            }
            else if(choice == "B" || choice == "b" || choice == "bestiary" || choice == "Bestiary" || choice == "BESTIARY") {
                displayBestiary();
            }
            else if(choice == "STATISTICS" || choice == "statistics" || choice == "stats" || choice == "Stats" || choice == "STATS" || choice == "stat") {
                displayStats(player1);
            }
            else {
                cout << endl;
                cout << "Please enter one of the specified commands: (N, S, E, W, Q, B, or STATS)" << endl;
                continue;
            }
            cout << endl;

            // You found the exit
            if(nodeCount == 9 || cur == nullptr) {
                cout << "You found the exit, Congradulations!" << endl;
                cout << endl;
                // Delete current map data
                deleteMap(startPoint);
                break;
            }
            cout << "Please enter the direction you would like to go (N, S, E, W), 'STATS' for your stats, 'B' for bestiary, or 'Q' to quit." << endl;
        }

        // Reinitialize nodeCount back to 1
        levelCount++;

        // Game over once you reach level 50
        if(levelCount == 50) {
            cout << "\n=========================" << endl;
            cout << "     Congradulations!!!    " << endl;
            cout << "    You Escaped the Maze   " << endl;
            cout << "=========================" << endl;
            exit(0);
        }

        // Every 5th level, you level up
        if(levelCount % 5 == 0) {
            cout << "=========================" << endl;
            cout << "    You have leveled up   " << endl;
            cout << "      Max Health + 10     " << endl;
            cout << "         Damage + 5       " << endl;
            cout << "=========================" << endl;
            cout << endl;
            player1.leveledDamage += 5;
            player1.healthCap += 10;
            player1.attackDamage = player1.baseAttackDamage + player1.leveledDamage;
        }
    }

    return 0;
}
