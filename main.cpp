#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <algorithm>
#include <random>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
using namespace std;
const int CONSOLE_WIDTH = 70;
const int TEXT_SPEED_FAST = 10;
const int TEXT_SPEED_NORMAL = 30;

class Utils
{
public:
    static void sleepMs(int ms)
    {
#ifdef _WIN32
        Sleep(ms);
#else
        usleep(ms * 1000);
#endif
    }

    static void clearScreen()
    {
#ifdef _WIN32
        system("cls");
#else
        cout << "\033[2J\033[1;1H";
#endif
    }

    static void printCenter(const string &text)
    {
        int pad = (CONSOLE_WIDTH - text.length()) / 2;
        if (pad < 0)
            pad = 0;
        cout << string(pad, ' ') << text << endl;
    }

    static void printDivider()
    {
        cout << string(CONSOLE_WIDTH, '=') << endl;
    }

    static void typeWrite(const string &text, int speed = TEXT_SPEED_NORMAL)
    {
        for (char c : text)
        {
            cout << c;
            sleepMs(speed);
        }
        cout << endl;
    }

    static int randomInt(int min, int max)
    {
        static std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
        std::uniform_int_distribution<int> dist(min, max);
        return dist(rng);
    }

    static int getIntInput()
    {
        int choice;
        while (true)
        {
            cout << "\n>> ";
            if (cin >> choice)
            {
                return choice;
            }
            else
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter a number." << endl;
            }
        }
    }

    static void pressEnterToContinue()
    {
        cout << "\n[Press Enter to Continue]";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        clearScreen();
    }
};
enum class ItemType
{
    CONSUMABLE,
    WEAPON,
    KEY,
    TREASURE
};

struct Item
{
    string name;
    string description;
    ItemType type;
    int value;
};
class Creature
{
protected:
    string name;
    int hp;
    int maxHp;
    int attack;
    int defense;
    int level;

public:
    Creature(string n, int h, int atk, int def)
        : name(n), maxHp(h), hp(h), attack(atk), defense(def), level(1) {}

    virtual ~Creature() {}

    bool isAlive() const { return hp > 0; }
    string getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getAttack() const { return attack; }

    void takeDamage(int amount)
    {
        int actualDamage = max(1, amount - (defense / 2));
        hp -= actualDamage;
        if (hp < 0)
            hp = 0;
        cout << "   " << name << " takes " << actualDamage << " damage!" << endl;
    }

    void heal(int amount)
    {
        hp += amount;
        if (hp > maxHp)
            hp = maxHp;
        cout << "   " << name << " heals for " << amount << " HP." << endl;
    }
};

class Player : public Creature
{
private:
    string className;
    int xp;
    int xpToNextLevel;
    vector<Item> inventory;

public:
    Player(string n) : Creature(n, 100, 10, 5), xp(0), xpToNextLevel(100) {}

    void setClass(int choice)
    {
        if (choice == 1)
        {
            className = "Warrior";
            maxHp = 140;
            hp = 140;
            attack = 12;
            defense = 8;
        }
        else if (choice == 2)
        {
            className = "Mage";
            maxHp = 80;
            hp = 80;
            attack = 20;
            defense = 2;
        }
        else
        {
            className = "Rogue";
            maxHp = 100;
            hp = 100;
            attack = 15;
            defense = 4;
        }
        inventory.push_back({"Health Potion", "Restores 50 HP", ItemType::CONSUMABLE, 50});
        inventory.push_back({"Health Potion", "Restores 50 HP", ItemType::CONSUMABLE, 50});
    }

    void addItem(const Item &item)
    {
        inventory.push_back(item);
        cout << "   [OBTAINED]: " << item.name << endl;
    }

    bool hasItem(const string &itemName)
    {
        for (const auto &item : inventory)
        {
            if (item.name == itemName)
                return true;
        }
        return false;
    }

    void gainXp(int amount)
    {
        xp += amount;
        cout << "   [XP GAIN]: +" << amount << " XP" << endl;
        if (xp >= xpToNextLevel)
        {
            levelUp();
        }
    }

    void levelUp()
    {
        level++;
        xp -= xpToNextLevel;
        xpToNextLevel = static_cast<int>(xpToNextLevel * 1.5);

        maxHp += 20;
        hp = maxHp;
        attack += 3;
        defense += 1;

        Utils::printDivider();
        cout << "   *** LEVEL UP! You are now Level " << level << " ***" << endl;
        cout << "   Stats Increased! HP: " << maxHp << " | ATK: " << attack << endl;
        Utils::printDivider();
        Utils::sleepMs(1500);
    }

    void showHud()
    {
        Utils::clearScreen();
        Utils::printDivider();
        cout << " " << name << " (" << className << ") | Lvl: " << level << endl;
        cout << " HP: " << hp << "/" << maxHp << " | XP: " << xp << "/" << xpToNextLevel << endl;
        Utils::printDivider();
    }

    void openInventory()
    {
        if (inventory.empty())
        {
            cout << "   Inventory is empty." << endl;
            return;
        }

        cout << "\n   --- INVENTORY ---" << endl;
        for (size_t i = 0; i < inventory.size(); ++i)
        {
            cout << "   " << (i + 1) << ". " << inventory[i].name << " (" << inventory[i].description << ")" << endl;
        }
        cout << "   " << (inventory.size() + 1) << ". Exit" << endl;

        cout << "   Use item? ";
        int choice;
        cin >> choice;

        if (choice > 0 && choice <= static_cast<int>(inventory.size()))
        {
            useItem(choice - 1);
        }
    }

    void useItem(int index)
    {
        Item item = inventory[index];

        if (item.type == ItemType::CONSUMABLE)
        {
            heal(item.value);
            inventory.erase(inventory.begin() + index);
        }
        else if (item.type == ItemType::KEY)
        {
            cout << "   You cannot use this here." << endl;
        }
        else
        {
            cout << "   Nothing happens." << endl;
        }
        Utils::pressEnterToContinue();
    }
};

class Enemy : public Creature
{
private:
    int xpReward;

public:
    Enemy(string n, int h, int a, int d, int xp)
        : Creature(n, h, a, d), xpReward(xp) {}

    int getXpReward() const { return xpReward; }
};
enum class GameState
{
    START,
    EXPLORE,
    COMBAT,
    END
};

class GameEngine
{
private:
    Player *player;
    GameState state;
    bool running;
    bool gateOpen;
    bool bossDefeated;

public:
    GameEngine() : player(nullptr), state(GameState::START), running(true), gateOpen(false), bossDefeated(false) {}

    void run()
    {
        while (running)
        {
            switch (state)
            {
            case GameState::START:
                handleStart();
                break;
            case GameState::EXPLORE:
                handleExplore();
                break;
            case GameState::COMBAT:
                break;
            case GameState::END:
                handleEnd();
                break;
            }
        }
    }

    void handleStart()
    {
        Utils::clearScreen();
        Utils::printDivider();
        Utils::printCenter("THE FORT OF SHADOWS");
        Utils::printDivider();
        Utils::sleepMs(1000);

        string name;
        cout << "\n   Enter your Hero's name: ";
        getline(cin, name);

        player = new Player(name);

        cout << "\n   Select Class:\n";
        cout << "   1. Warrior (High Health, Defense)\n";
        cout << "   2. Mage    (High Damage, Low Defense)\n";
        cout << "   3. Rogue   (Balanced, Critical Hits)\n";

        int choice = Utils::getIntInput();
        player->setClass(choice);

        Utils::typeWrite("\n   You stand before the looming Fort of Shadows.");
        Utils::typeWrite("   Legends say a Cursed Knight guards an artifact within...");
        Utils::pressEnterToContinue();

        state = GameState::EXPLORE;
    }

    void handleExplore()
    {
        player->showHud();
        Utils::printCenter("LOCATION: MAIN COURTYARD");
        cout << "\n   What will you do?" << endl;
        cout << "   1. Inspect the Main Gate" << endl;
        cout << "   2. Search the Dark Bushes" << endl;
        cout << "   3. Enter the Dungeon (Combat)" << endl;
        if (gateOpen)
            cout << "   4. Enter Throne Room (BOSS)" << endl;
        cout << "   0. Open Inventory" << endl;

        int choice = Utils::getIntInput();

        switch (choice)
        {
        case 0:
            player->openInventory();
            break;
        case 1:
            if (gateOpen)
            {
                Utils::typeWrite("   The gate stands open, revealing the Throne Room.");
            }
            else if (player->hasItem("Iron Key"))
            {
                Utils::typeWrite("   You use the Iron Key. The mechanism clanks loudly...");
                Utils::sleepMs(800);
                Utils::typeWrite("   The gate creaks open!");
                gateOpen = true;
            }
            else
            {
                Utils::typeWrite("   It's locked tight. You need a key.");
            }
            Utils::pressEnterToContinue();
            break;
        case 2:
            if (!player->hasItem("Iron Key"))
            {
                Utils::typeWrite("   You rummage through the thorns...");
                Utils::sleepMs(500);
                player->addItem({"Iron Key", "Opens the main gate", ItemType::KEY, 0});
            }
            else
            {
                Utils::typeWrite("   There is nothing left here.");
            }
            Utils::pressEnterToContinue();
            break;
        case 3:
            startCombat(new Enemy("Skeleton Guard", 60, 8, 2, 50));
            break;
        case 4:
            if (gateOpen)
            {
                Utils::typeWrite("   You step into the cold darkness of the Throne Room...");
                Utils::sleepMs(1000);
                startCombat(new Enemy("Cursed Knight", 150, 15, 5, 500));
                if (player->isAlive())
                    bossDefeated = true;
            }
            break;
        default:
            cout << "   Invalid choice." << endl;
        }

        if (bossDefeated)
            state = GameState::END;
        if (!player->isAlive())
            state = GameState::END;
    }

    void startCombat(Enemy *enemy)
    {
        Utils::clearScreen();
        Utils::printDivider();
        Utils::printCenter("COMBAT STARTED!");
        Utils::printCenter(player->getName() + " vs " + enemy->getName());
        Utils::printDivider();
        Utils::sleepMs(1000);

        while (player->isAlive() && enemy->isAlive())
        {
            cout << "\n   " << enemy->getName() << " HP: " << enemy->getHp() << "/" << enemy->getMaxHp() << endl;
            cout << "   " << player->getName() << " HP: " << player->getHp() << "/" << player->getMaxHp() << endl;
            cout << "   1. Attack" << endl;
            cout << "   2. Inventory/Heal" << endl;
            cout << "   3. Analyze Enemy" << endl;

            int action = Utils::getIntInput();

            if (action == 1)
            {
                int damage = player->getAttack();
                bool crit = (Utils::randomInt(1, 100) <= 10);

                if (crit)
                {
                    damage *= 2;
                    cout << "   >>> CRITICAL HIT! <<<" << endl;
                }
                int variance = static_cast<int>(damage * 0.2);
                damage += Utils::randomInt(-variance, variance);

                Utils::typeWrite("   You attack the " + enemy->getName() + "...", TEXT_SPEED_FAST);
                enemy->takeDamage(damage);
            }
            else if (action == 2)
            {
                player->openInventory();
            }
            else if (action == 3)
            {
                cout << "   Enemy Analysis: " << enemy->getName() << endl;
                cout << "   Attack Power: " << enemy->getAttack() << endl;
                continue;
            }

            if (enemy->isAlive())
            {
                Utils::sleepMs(500);
                if (Utils::randomInt(1, 100) > 15)
                {
                    Utils::typeWrite("   " + enemy->getName() + " attacks you!", TEXT_SPEED_FAST);
                    player->takeDamage(enemy->getAttack());
                }
                else
                {
                    cout << "   " << enemy->getName() << " attacks but MISSES!" << endl;
                }
            }
        }

        if (player->isAlive())
        {
            cout << "\n   VICTORY!" << endl;
            player->gainXp(enemy->getXpReward());
            delete enemy;
            Utils::pressEnterToContinue();
        }
        else
        {
            cout << "\n   DEFEAT..." << endl;
            delete enemy;
            Utils::pressEnterToContinue();
        }
    }

    void handleEnd()
    {
        Utils::clearScreen();
        Utils::printDivider();
        if (player->isAlive() && bossDefeated)
        {
            Utils::printCenter("CONGRATULATIONS!");
            Utils::typeWrite("   You have defeated the Cursed Knight and reclaimed the Fort.");
            Utils::typeWrite("   Your legend will be sung for ages.");
        }
        else
        {
            Utils::printCenter("GAME OVER");
            Utils::typeWrite("   The Fort of Shadows claims another soul...");
        }
        Utils::printDivider();
        cout << "\n   Play again? (1: Yes, 0: No): ";
        int choice = Utils::getIntInput();
        if (choice == 1)
        {
            delete player;
            state = GameState::START;
            gateOpen = false;
            bossDefeated = false;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else
        {
            running = false;
            delete player;
        }
    }
};
int main()
{
    ios_base::sync_with_stdio(false);

    GameEngine game;
    game.run();

    return 0;
}