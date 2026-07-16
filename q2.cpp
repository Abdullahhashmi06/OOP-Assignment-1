#include <iostream>
using namespace std;

class CargoHold {
private:
    int titanium;
    int plasma;
    int rations;

public:
    CargoHold() {
        titanium = 0;
        plasma = 0;
        rations = 0;
    }

    CargoHold(int t, int p, int r) {
        titanium = t;
        plasma = p;
        rations = r;
    }

    CargoHold operator+(const CargoHold& obj) { // +
        return CargoHold(
            titanium + obj.titanium,
            plasma + obj.plasma,
            rations + obj.rations
        );
    }
    
    CargoHold operator-(const CargoHold& obj){ // - 
        int t = titanium - obj.titanium;
        int p = plasma - obj.plasma;
        int r = rations - obj.rations;

        if(t < 0) t = 0;
        if(p < 0) p = 0;
        if(r < 0) r = 0;

        return CargoHold(t, p, r);
    }

    CargoHold& operator+=(int value) { // +=
        titanium += value;
        plasma += value;
        rations += value;
        return *this;
    }

    CargoHold operator*(int value){ // *
        return CargoHold( 
            titanium * value,
            plasma * value,
            rations * value
        );
    }

    CargoHold& operator*=(int value){ // *=
        titanium *= value;
        plasma *= value;
        rations *= value;
        return *this;
    }

    bool operator==(const CargoHold& obj) { // ==
        return (titanium == obj.titanium && plasma == obj.plasma && rations == obj.rations);
    }

    bool operator!=(const CargoHold& obj) { // !=
        return !(*this == obj);
    }

    
    bool operator<(const CargoHold& obj) { // <
        return (titanium < obj.titanium && plasma < obj.plasma && rations < obj.rations);
    }

    CargoHold& operator++() { // Prefix ++
        titanium++;
        plasma++;
        rations++;
        return *this;
    }

    int operator[](int index) { // []
        if(index == 0)
            return titanium;
        else if(index == 1)
            return plasma;
        else if(index == 2)
            return rations;
        else
            return -1;
    }

      
    friend ostream& operator<<(ostream& out, const CargoHold& obj) { // <<
        out << "[Titanium: " << obj.titanium << " | Plasma: " << obj.plasma << " | Rations: " << obj.rations << "]";
        return out;
    }

    friend istream& operator>>(istream& in, CargoHold& obj) { // >>
        in >> obj.titanium >> obj.plasma >> obj.rations;
        return in;
    }
};

int main() {
    CargoHold shipAlpha(1000, 500, 2000);
    CargoHold scavengedLoot(200, 100, 50);
    CargoHold soldGoods(500, 600, 0);

    CargoHold totalCargo = shipAlpha + scavengedLoot;
    CargoHold afterTrade = totalCargo - soldGoods;

    cout << "After Trade: " << afterTrade << endl;

    CargoHold clonedCargo = afterTrade * 2;
    cout << "Cloned Cargo: " << clonedCargo << endl;

    clonedCargo *= 2;

    if(shipAlpha != totalCargo) {
        cout << "Manifest mismatch detected!" << endl;
    }

    ++shipAlpha;

    cout << "After minor cache find: " << shipAlpha << endl;

    cout << "Ship Alpha Plasma Level: " << shipAlpha[1] << endl;

    return 0;
}