#include <iostream>
#include <string>
using namespace std;

// One node stores one student record.
class Node {
public:
    int id;
    string name;
    string department;
    Node* next;

    Node(int studentID, string studentName, string studentDepartment) {
        id = studentID;
        name = studentName;
        department = studentDepartment;
        next = NULL;
    }
};

// Hash table uses linked lists to handle collisions.
class StudentHashTable {
private:
    static const int SIZE = 10;
    Node* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    StudentHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string name, string department) {
        int index = hashFunction(id);
        Node* newNode = new Node(id, name, department);
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted student " << id << " at index " << index << ".\n";
    }

    Node* search(int id) {
        int index = hashFunction(id);
        Node* current = table[index];

        while (current != NULL) {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return NULL;
    }

    void update(int id, string newName, string newDepartment) {
        Node* student = search(id);
        if (student != NULL) {
            student->name = newName;
            student->department = newDepartment;
            cout << "Student " << id << " updated successfully.\n";
        } else {
            cout << "Student " << id << " was not found.\n";
        }
    }

    void remove(int id) {
        int index = hashFunction(id);
        Node* current = table[index];
        Node* previous = NULL;

        while (current != NULL && current->id != id) {
            previous = current;
            current = current->next;
        }

        if (current == NULL) {
            cout << "Student " << id << " was not found.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Student " << id << " deleted successfully.\n";
    }

    void display() {
        cout << "\nHASH TABLE (Student ID % 10)\n";
        int total = 0;
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Node* current = table[i];
            int count = 0;

            while (current != NULL) {
                cout << "[" << current->id << ", " << current->name
                     << ", " << current->department << "] -> ";
                current = current->next;
                count++;
            }
            cout << "NULL | Count: " << count << "\n";
            total += count;
        }
        cout << "Total students: " << total << "\n";
    }

    ~StudentHashTable() {
        for (int i = 0; i < SIZE; i++) {
            Node* current = table[i];
            while (current != NULL) {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

int main() {
    StudentHashTable students;

    cout << "UNIVERSITY STUDENT RECORD MANAGEMENT\n";
    cout << "Initial records:\n";
    students.insert(105, "Ali", "AI");
    students.insert(115, "Sara", "CS");
    students.insert(125, "Ahmed", "SE");
    students.insert(135, "Ayesha", "DS");
    students.insert(106, "Usman", "AI");
    students.insert(116, "Hina", "CS");
    students.insert(126, "Bilal", "SE");

    students.display();

    cout << "\nSEARCH: Student ID 115\n";
    if (students.search(115) != NULL)
        cout << "Student 115 found.\n";
    else
        cout << "Student not found.\n";

    cout << "\nUPDATE: Student ID 125\n";
    students.update(125, "Ahmed Khan", "Data Science");
    students.display();

    cout << "\nDELETE: Student ID 135\n";
    students.remove(135);
    students.display();

    cout << "\nINSERT: New student 145\n";
    students.insert(145, "Zara", "Cyber Security");
    students.display();

    return 0;
}
