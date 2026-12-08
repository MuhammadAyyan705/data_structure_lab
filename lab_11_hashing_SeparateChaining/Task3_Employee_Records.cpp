#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id;
    string name;
    double salary;
    Node* next;

    Node(int employeeID, string employeeName, double employeeSalary) {
        id = employeeID;
        name = employeeName;
        salary = employeeSalary;
        next = NULL;
    }
};

class EmployeeHashTable {
private:
    static const int SIZE = 10;
    Node* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    EmployeeHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string name, double salary) {
        int index = hashFunction(id);
        Node* newNode = new Node(id, name, salary);
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted employee " << id << " at index " << index << ".\n";
    }

    Node* search(int id) {
        Node* current = table[hashFunction(id)];
        while (current != NULL) {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return NULL;
    }

    void update(int id, string newName, double newSalary) {
        Node* employee = search(id);
        if (employee != NULL) {
            employee->name = newName;
            employee->salary = newSalary;
            cout << "Employee " << id << " updated successfully.\n";
        } else {
            cout << "Employee " << id << " was not found.\n";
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
            cout << "Employee " << id << " was not found.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Employee " << id << " deleted successfully.\n";
    }

    void display() {
        cout << "\nHASH TABLE (Employee ID % 10)\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Node* current = table[i];
            while (current != NULL) {
                cout << "[" << current->id << ", " << current->name
                     << ", Salary: " << current->salary << "] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }

    ~EmployeeHashTable() {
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
    EmployeeHashTable employees;

    cout << "EMPLOYEE RECORD MANAGEMENT SYSTEM\n";
    cout << "Initial records:\n";
    employees.insert(301, "Ali", 50000);
    employees.insert(311, "Sara", 55000);
    employees.insert(321, "Ahmed", 60000);
    employees.insert(302, "Ayesha", 52000);
    employees.insert(312, "Usman", 58000);
    employees.insert(322, "Hina", 62000);
    employees.display();

    cout << "\nSEARCH: Employee ID 311\n";
    if (employees.search(311) != NULL)
        cout << "Employee 311 found.\n";
    else
        cout << "Employee not found.\n";

    cout << "\nUPDATE: Employee ID 321\n";
    employees.update(321, "Ahmed Khan", 65000);
    employees.display();

    cout << "\nDELETE: Employee ID 302\n";
    employees.remove(302);
    employees.display();

    cout << "\nINSERT: New employee 332\n";
    employees.insert(332, "Zara", 57000);
    employees.display();

    return 0;
}
