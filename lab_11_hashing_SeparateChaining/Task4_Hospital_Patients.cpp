#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id;
    string name;
    int age;
    string doctor;
    Node* next;

    Node(int patientID, string patientName, int patientAge, string assignedDoctor) {
        id = patientID;
        name = patientName;
        age = patientAge;
        doctor = assignedDoctor;
        next = NULL;
    }
};

class PatientHashTable {
private:
    static const int SIZE = 10;
    Node* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    PatientHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string name, int age, string doctor) {
        int index = hashFunction(id);
        Node* newNode = new Node(id, name, age, doctor);
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted patient " << id << " at index " << index << ".\n";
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

    void update(int id, string newName, int newAge, string newDoctor) {
        Node* patient = search(id);
        if (patient != NULL) {
            patient->name = newName;
            patient->age = newAge;
            patient->doctor = newDoctor;
            cout << "Patient " << id << " updated successfully.\n";
        } else {
            cout << "Patient " << id << " was not found.\n";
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
            cout << "Patient " << id << " was not found.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Patient " << id << " deleted successfully.\n";
    }

    void display() {
        cout << "\nHASH TABLE (Patient ID % 10)\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Node* current = table[i];
            while (current != NULL) {
                cout << "[" << current->id << ", " << current->name
                     << ", Age: " << current->age << ", Doctor: "
                     << current->doctor << "] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }

    ~PatientHashTable() {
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
    PatientHashTable patients;

    cout << "HOSPITAL PATIENT RECORD MANAGEMENT SYSTEM\n";
    cout << "Initial records:\n";
    patients.insert(401, "Ali", 20, "Dr. Khan");
    patients.insert(411, "Sara", 25, "Dr. Ahmed");
    patients.insert(421, "Usman", 30, "Dr. Ali");
    patients.insert(402, "Ayesha", 22, "Dr. Sara");
    patients.insert(412, "Bilal", 35, "Dr. Khan");
    patients.insert(422, "Hina", 28, "Dr. Ahmed");
    patients.insert(403, "Zain", 40, "Dr. Ali");
    patients.display();

    cout << "\nSEARCH: Patient ID 411\n";
    if (patients.search(411) != NULL)
        cout << "Patient 411 found.\n";
    else
        cout << "Patient not found.\n";

    cout << "\nUPDATE: Patient ID 421\n";
    patients.update(421, "Usman Malik", 31, "Dr. Fatima");
    patients.display();

    cout << "\nDELETE: Patient ID 402\n";
    patients.remove(402);
    patients.display();

    cout << "\nINSERT: New patient 432\n";
    patients.insert(432, "Mariam", 26, "Dr. Noor");
    patients.display();

    return 0;
}
