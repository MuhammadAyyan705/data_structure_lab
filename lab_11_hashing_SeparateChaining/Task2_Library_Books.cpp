#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    int id;
    string title;
    string author;
    Node* next;

    Node(int bookID, string bookTitle, string bookAuthor) {
        id = bookID;
        title = bookTitle;
        author = bookAuthor;
        next = NULL;
    }
};

class BookHashTable {
private:
    static const int SIZE = 10;
    Node* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    BookHashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string title, string author) {
        int index = hashFunction(id);
        Node* newNode = new Node(id, title, author);
        newNode->next = table[index];
        table[index] = newNode;
        cout << "Inserted book " << id << " at index " << index << ".\n";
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

    void update(int id, string newTitle, string newAuthor) {
        Node* book = search(id);
        if (book != NULL) {
            book->title = newTitle;
            book->author = newAuthor;
            cout << "Book " << id << " updated successfully.\n";
        } else {
            cout << "Book " << id << " was not found.\n";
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
            cout << "Book " << id << " was not found.\n";
            return;
        }

        if (previous == NULL)
            table[index] = current->next;
        else
            previous->next = current->next;

        delete current;
        cout << "Book " << id << " deleted successfully.\n";
    }

    void display() {
        cout << "\nHASH TABLE (Book ID % 10)\n";
        for (int i = 0; i < SIZE; i++) {
            cout << "Index " << i << ": ";
            Node* current = table[i];
            while (current != NULL) {
                cout << "[" << current->id << ", " << current->title
                     << ", " << current->author << "] -> ";
                current = current->next;
            }
            cout << "NULL\n";
        }
    }

    ~BookHashTable() {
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
    BookHashTable books;

    cout << "LIBRARY BOOK MANAGEMENT SYSTEM\n";
    cout << "Initial records:\n";
    books.insert(201, "C++ Basics", "Bjarne");
    books.insert(211, "Data Structures", "Mark");
    books.insert(221, "Algorithms", "Thomas");
    books.insert(202, "Programming", "John");
    books.insert(212, "Computer Science", "Sara");
    books.insert(222, "Operating Systems", "William");
    books.insert(203, "Database Systems", "Elmasri");
    books.display();

    cout << "\nSEARCH: Book ID 211\n";
    if (books.search(211) != NULL)
        cout << "Book 211 found.\n";
    else
        cout << "Book not found.\n";

    cout << "\nUPDATE: Book ID 221\n";
    books.update(221, "Advanced Algorithms", "Thomas Cormen");
    books.display();

    cout << "\nDELETE: Book ID 202\n";
    books.remove(202);
    books.display();

    cout << "\nINSERT: New book 232\n";
    books.insert(232, "Computer Networks", "Andrew");
    books.display();

    return 0;
}
