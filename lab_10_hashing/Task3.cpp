#include <iostream>
#include <string>
using namespace std;

class Order {
public:
    int id;
    string name;
    string detail;
    bool occupied;

    Order() {
        occupied = false;
    }
};

class HashTable {
private:
    Order table[10];

public:
    void insert(int id, string name, string detail) {
        int index = id % 10;

        while (table[index].occupied) {
            index = (index + 1) % 10;
        }

        table[index].id = id;
        table[index].name = name;
        table[index].detail = detail;
        table[index].occupied = true;
    }

    void display() {
        cout << "Index  Order ID  Customer Name  Product Name" << endl;
        for (int i = 0; i < 10; i++) {
            cout << i << "      ";
            if (table[i].occupied) {
                cout << table[i].id << "    "
                     << table[i].name << "  "
                     << table[i].detail;
            } else {
                cout << "Empty";
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable hashTable;
    hashTable.insert(501, "Ali", "Laptop");
    hashTable.insert(511, "Ahmed", "Mobile");
    hashTable.insert(521, "Sara", "Headphones");
    hashTable.insert(506, "Bilal", "Keyboard");
    hashTable.insert(516, "Ayesha", "Mouse");
    hashTable.insert(526, "Hassan", "Monitor");
    hashTable.insert(508, "Fatima", "Printer");
    hashTable.insert(518, "Usman", "Tablet");
    hashTable.display();
    return 0;
}
