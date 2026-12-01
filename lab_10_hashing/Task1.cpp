#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;
    string name;
    string detail;
    bool occupied;

    Patient() {
        occupied = false;
    }
};

class HashTable {
private:
    Patient table[10];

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
        cout << "Index  Patient ID  Patient Name  Disease" << endl;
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
    hashTable.insert(201, "Ahmed", "Fever");
    hashTable.insert(211, "Sara", "Flu");
    hashTable.insert(221, "Ali", "Diabetes");
    hashTable.insert(205, "Hassan", "Allergy");
    hashTable.insert(215, "Ayesha", "Asthma");
    hashTable.insert(208, "Bilal", "Fever");
    hashTable.display();
    return 0;
}
