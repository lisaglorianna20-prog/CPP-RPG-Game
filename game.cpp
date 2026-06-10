#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ================= ITEM CLASS =================
class Player;

class Item {
private:
    string name;
    string type;
    int effectValue;
    int quantity;

public:
    Item(string n, string t, int e, int q) {
        name = n;
        type = t;
        effectValue = e;
        quantity = q;
    }

    string getName() {
        return name;
    }

    int getEffectValue() {
        return effectValue;
    }

    int getQuantity() {
        return quantity;
    }

    void decreaseQuantity() {
        if (quantity > 0)
            quantity--;
    }

    bool isAvailable() {
        return quantity > 0;
    }

    void showInfo() {
        cout << name
             << " | Type: " << type
             << " | Effect: " << effectValue
             << " | Quantity: " << quantity << endl;
    }
};

// ================= MONSTER CLASS =================
class Monster {
private:
    string name;
    int hp;
    int attackPower;
    int rewardGold;

public:
    Monster(string n, int h, int atk, int gold) {
        name = n;
        hp = h;
        attackPower = atk;
        rewardGold = gold;
    }

    void attack(class Player &p);

    void takeDamage(int damage) {
        hp -= damage;

        if (hp < 0)
            hp = 0;

        cout << name << " receives "
             << damage << " damage!" << endl;
    }

    bool isAlive() {
        return hp > 0;
    }

    void showInfo() {
        cout << "\n===== MONSTER =====" << endl;
        cout << "Name : " << name << endl;
        cout << "HP   : " << hp << endl;
        cout << "ATK  : " << attackPower << endl;
    }

    int getAttackPower() {
        return attackPower;
    }

    string getName() {
        return name;
    }

    int getRewardGold() {
        return rewardGold;
    }

    int getHP() {
        return hp;
    }
};

// ================= SKILL CLASS =================
class Skill {
private:
    string name;
    int damage;
    int mpCost;

public:
    Skill(string n, int d, int mp) {
        name = n;
        damage = d;
        mpCost = mp;
    }

    void use(Monster &m) {
        cout << "\nUsing " << name << "!" << endl;
        m.takeDamage(damage);
    }

    void showInfo() {
        cout << name
             << " | Damage: " << damage
             << " | MP Cost: " << mpCost
             << endl;
    }

    int getDamage() {
        return damage;
    }

    string getName() {
        return name;
    }
};

// ================= PLAYER CLASS =================
class Player {
private:
    string name;
    int hp;
    int attackPower;
    vector<Item> items;
    int gold;

public:
    Player(string n, int h, int atk) {
        name = n;
        hp = h;
        attackPower = atk;
        gold = 0;
    }

    void addItem(Item item) {
        items.push_back(item);
    }

    void attack(Monster &m) {
        cout << "\n" << name
             << " attacks "
             << m.getName() << "!" << endl;

        m.takeDamage(attackPower);
    }

    void takeDamage(int damage) {
        hp -= damage;

        if (hp < 0)
            hp = 0;

        cout << name
             << " receives "
             << damage
             << " damage!" << endl;
    }

    void useItem(int index) {
        if (index < 0 || index >= items.size()) {
            cout << "Invalid item!" << endl;
            return;
        }

        if (!items[index].isAvailable()) {
            cout << "Item out of stock!" << endl;
            return;
        }

        hp += items[index].getEffectValue();

        cout << "\nUsed "
             << items[index].getName()
             << " +" << items[index].getEffectValue()
             << " HP" << endl;

        items[index].decreaseQuantity();
    }

    bool isAlive() {
        return hp > 0;
    }

    void showItems() {
        cout << "\n===== ITEMS =====" << endl;

        for (int i = 0; i < items.size(); i++) {
            cout << i + 1 << ". ";
            items[i].showInfo();
        }
    }

    void showStatus() {
        cout << "\n===== PLAYER =====" << endl;
        cout << "Name : " << name << endl;
        cout << "HP   : " << hp << endl;
        cout << "ATK  : " << attackPower << endl;
        cout << "Gold : " << gold << endl;
    }

    void addGold(int amount) {
        gold += amount;
    }

    int getHP() {
        return hp;
    }
};

// Monster attack implementation
void Monster::attack(Player &p) {
    cout << "\n"
         << name
         << " attacks!" << endl;

    p.takeDamage(attackPower);
}

// ================= MAIN =================
int main() {

    cout << "========================" << endl;
    cout << "      RPG ADVENTURE     " << endl;
    cout << "========================" << endl;

    string playerName;

    cout << "Enter your name: ";
    getline(cin, playerName);

    Player hero(playerName, 120, 20);

    hero.addItem(Item("Potion", "Heal", 30, 3));
    hero.addItem(Item("Super Potion", "Heal", 50, 1));

    Skill fireball("Fireball", 35, 10);
    Skill thunder("Thunder", 50, 20);

    Monster goblin("Goblin King", 150, 15, 100);

    cout << "\nA wild "
         << goblin.getName()
         << " appears!" << endl;

    while (hero.isAlive() && goblin.isAlive()) {

        hero.showStatus();
        goblin.showInfo();

        cout << "\n===== ACTION =====" << endl;
        cout << "1. Attack" << endl;
        cout << "2. Skill" << endl;
        cout << "3. Use Item" << endl;
        cout << "Choose: ";

        int choice;
        cin >> choice;

        switch (choice) {

        case 1:
            hero.attack(goblin);
            break;

        case 2: {
            cout << "\n===== SKILLS =====" << endl;
            cout << "1. Fireball (35 DMG)" << endl;
            cout << "2. Thunder (50 DMG)" << endl;

            int s;
            cout << "Choose skill: ";
            cin >> s;

            if (s == 1)
                fireball.use(goblin);
            else if (s == 2)
                thunder.use(goblin);
            else
                cout << "Invalid skill!" << endl;

            break;
        }

        case 3: {
            hero.showItems();

            int itemChoice;
            cout << "Choose item: ";
            cin >> itemChoice;

            hero.useItem(itemChoice - 1);
            break;
        }

        default:
            cout << "Invalid choice!" << endl;
        }

        if (!goblin.isAlive())
            break;

        goblin.attack(hero);

        cout << "\n---------------------\n";
    }

    cout << "\n========================" << endl;

    if (hero.isAlive()) {
        cout << "YOU WIN!" << endl;

        hero.addGold(goblin.getRewardGold());

        cout << "Reward Gold: "
             << goblin.getRewardGold()
             << endl;
    }
    else {
        cout << "GAME OVER!" << endl;
    }

    cout << "========================" << endl;

    return 0;
}