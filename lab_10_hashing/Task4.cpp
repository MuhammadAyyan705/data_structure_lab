#include <iostream>
#include <string>
using namespace std;

class Registration {
public:
    int id;
    string name;
    string detail;
    bool occupied;

    Registration() {
        occupied = false;
    }
};

class HashTable {
private:
    Registration table[10];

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
        cout << "Index  Registration ID  Student Name  Course Code" << endl;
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
    hashTable.insert(401, "Usman", "CS101");
    hashTable.insert(411, "Fatima", "AI201");
    hashTable.insert(421, "Hamza", "SE301");
    hashTable.insert(406, "Zain", "CS102");
    hashTable.insert(416, "Maryam", "AI202");
    hashTable.insert(426, "Hassan", "SE302");
    hashTable.insert(408, "Ayesha", "CS103");
    hashTable.display();
    return 0;
}
