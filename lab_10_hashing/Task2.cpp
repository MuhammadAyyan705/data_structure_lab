#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string name;
    string detail;
    bool occupied;

    Book() {
        occupied = false;
    }
};

class HashTable {
private:
    Book table[10];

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
        cout << "Index  Book ID  Book Title  Author Name" << endl;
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
    hashTable.insert(301, "Data Structures", "Mark Allen");
    hashTable.insert(311, "C++ Programming", "Bjarne");
    hashTable.insert(321, "Database Systems", "Elmasri");
    hashTable.insert(305, "Computer Networks", "Tanenbaum");
    hashTable.insert(315, "Operating Systems", "Galvin");
    hashTable.insert(308, "Artificial Intelligence", "Russell");
    hashTable.display();
    return 0;
}
