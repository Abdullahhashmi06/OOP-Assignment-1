#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

template<typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

// Find max template
template<typename T>
T findMax(T array[], int size) {
    T max = array[0];

    for(int i = 1; i < size; i++) {
        if(array[i] > max) {
            max = array[i];
        }
    }

    return max;
}

template<class T>
class QuantumVault {
private:
    T* data;
    int capacity;
    int currentSize;

public:
    QuantumVault(int initialCapacity = 2) {
        capacity = initialCapacity;
        currentSize = 0;
        data = new T[capacity];
    }

    ~QuantumVault() {
        delete[] data;
    }

    QuantumVault(const QuantumVault& obj) {
        capacity = obj.capacity;
        currentSize = obj.currentSize;

        data = new T[capacity];

        for(int i = 0; i < currentSize; i++) {
            data[i] = obj.data[i];
        }
    }

    QuantumVault& operator=(const QuantumVault& obj) { // Assignment Operator
        if(this != &obj) {
            delete[] data;

            capacity = obj.capacity;
            currentSize = obj.currentSize;

            data = new T[capacity];

            for(int i = 0; i < currentSize; i++) {
                data[i] = obj.data[i];
            }
        }

        return *this;
    }

    void add(const T& element) { // Add element
        if(currentSize == capacity) {
            capacity *= 2;

            T* newData = new T[capacity];

            for(int i = 0; i < currentSize; i++) {
                newData[i] = data[i];
            }

            delete[] data;
            data = newData;
        }

        data[currentSize] = element;
        currentSize++;
    }

    T get(int index) { // Get element
        if(index < 0 || index >= currentSize) {
            throw out_of_range("Invalid Index");
        }

        return data[index];
    }

    int getSize() const { // Get size
        return currentSize;
    }

    void display() { // Generic display
        for(int i = 0; i < currentSize; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};

template<>
void QuantumVault<string>::display() {
    for(int i = 0; i < currentSize; i++) {
        cout << "\"" << data[i] << "\" ";
    }
    cout << endl;
}

int main() {
    int a = 5, b = 10;
    swapValues(a, b);

    cout << "Swapped: " << a << ", " << b << endl;

    double arr[] = {3.14, 2.71, 9.81, 1.61};

    cout << "Max Double: " << findMax(arr, 4) << endl;

    // integer
    QuantumVault<int> intVault(2);

    intVault.add(10);
    intVault.add(20);
    intVault.add(30);

    cout << "Int Vault Size: " << intVault.getSize() << endl;

    cout << "Int Elements: ";
    intVault.display();


    // string 
    QuantumVault<string> stringVault;

    stringVault.add("Hyperdrive");
    stringVault.add("Plasma Crystal");

    cout << "String Elements: ";
    stringVault.display();

    return 0;
}

