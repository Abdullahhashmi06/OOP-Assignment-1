#include <iostream>
using namespace std;

class ClanResources {
private:
    int gold;
    int elixir;
    int gems;

public:
    ClanResources() {
        gold = 0;
        elixir = 0;
        gems = 0;
    }

    ClanResources(int g, int e, int gem) {
        gold = g;
        elixir = e;
        gems = gem;
    }

    ClanResources operator+(const ClanResources& obj){     // addition operator
        return ClanResources(
            gold + obj.gold,
            elixir + obj.elixir,
            gems + obj.gems
        );
    }

    ClanResources operator-(const ClanResources& obj) {  // Subtraction operator
        int newGold = gold - obj.gold;
        int newElixir = elixir - obj.elixir;
        int newGems = gems - obj.gems;

        if(newGold < 0) newGold = 0;
        if(newElixir < 0) newElixir = 0;
        if(newGems < 0) newGems = 0;

        return ClanResources(newGold, newElixir, newGems);
    }
   
    ClanResources& operator+=(int value) {  // += operator
        gold += value;
        elixir += value;
        gems += value;
        return *this;
    }

    bool operator==(const ClanResources& obj){  // Equality operator
        return (gold == obj.gold && elixir == obj.elixir && gems == obj.gems);
    }

    
    bool operator>(const ClanResources& obj){ // Greater than operator
        return (gold > obj.gold && elixir > obj.elixir && gems > obj.gems);
    }

    friend ostream& operator<<(ostream& out, const ClanResources& obj){ // Output operator
        out << "[Gold: " << obj.gold << " | Elixir: " << obj.elixir << " | Gems: " << obj.gems << "]";
        return out;
    }

    friend istream& operator>>(istream& in, ClanResources& obj) {
        in >> obj.gold >> obj.elixir >> obj.gems;
        return in;
    }
};

int main() {
    ClanResources baseStorage(1000, 500, 10);
    ClanResources raidLoot(400, 200, 5);
    ClanResources upgradeCost(1200, 600, 0);

    ClanResources totalAfterRaid = baseStorage + raidLoot; // Addition
    cout << "After Raid: " << totalAfterRaid << endl;

    ClanResources afterUpgrade = totalAfterRaid - upgradeCost;     // Subtraction
    cout << "After Upgrade: " << afterUpgrade << endl;

    
    afterUpgrade += 100;
    cout << "After Bonus: " << afterUpgrade << endl; // +=
 
    if(totalAfterRaid > baseStorage){ // Comparison
        cout << "The player got richer!" << endl; 
    }

    return 0;
}