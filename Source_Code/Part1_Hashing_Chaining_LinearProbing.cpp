#include <iostream>
#include <string>
using namespace std;

const int M = 13;
const int N = 10;

string keys[N] = {
    "Home of Usman Sharif",
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Haripur Main Bazaar",
    "Haripur Railway Station",
    "Sabzi Mandi Haripur",
    "Committee Chowk Haripur",
    "Civil Hospital Haripur",
    "Haripur Bus Stand",
    "Municipal Library Haripur"
};

int hashKey(const string& key) {
    int sum = 0;
    for (char ch : key) sum += static_cast<unsigned char>(ch);
    return (sum + 37) % M;
}

struct Node {
    string key;
    Node* next;
    Node(const string& value) : key(value), next(nullptr) {}
};

class ChainingHashTable {
    Node* table[M];
public:
    ChainingHashTable() {
        for (int i = 0; i < M; ++i) table[i] = nullptr;
    }

    void insert(const string& key) {
        int index = hashKey(key);
        Node* node = new Node(key);
        if (!table[index]) table[index] = node;
        else {
            Node* current = table[index];
            while (current->next) current = current->next;
            current->next = node;
        }
    }

    bool search(const string& key) const {
        int index = hashKey(key);
        Node* current = table[index];
        while (current) {
            if (current->key == key) return true;
            current = current->next;
        }
        return false;
    }

    bool remove(const string& key) {
        int index = hashKey(key);
        Node* current = table[index];
        Node* previous = nullptr;
        while (current) {
            if (current->key == key) {
                if (previous) previous->next = current->next;
                else table[index] = current->next;
                delete current;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    void display() const {
        cout << "\nSeparate Chaining:\n";
        for (int i = 0; i < M; ++i) {
            cout << i << ": ";
            Node* current = table[i];
            if (!current) cout << "EMPTY";
            while (current) {
                cout << current->key;
                if (current->next) cout << " -> ";
                current = current->next;
            }
            cout << '\n';
        }
    }

    ~ChainingHashTable() {
        for (int i = 0; i < M; ++i) {
            while (table[i]) {
                Node* temp = table[i];
                table[i] = table[i]->next;
                delete temp;
            }
        }
    }
};

class LinearProbingHashTable {
    string table[M];
    bool occupied[M];
public:
    LinearProbingHashTable() {
        for (int i = 0; i < M; ++i) occupied[i] = false;
    }

    int insert(const string& key) {
        int index = hashKey(key);
        int collisions = 0;
        for (int step = 0; step < M; ++step) {
            int slot = (index + step) % M;
            if (!occupied[slot]) {
                table[slot] = key;
                occupied[slot] = true;
                return collisions;
            }
            ++collisions;
        }
        cout << "Table is full; could not insert: " << key << '\n';
        return collisions;
    }

    void display() const {
        cout << "\nLinear Probing:\n";
        for (int i = 0; i < M; ++i)
            cout << i << ": " << (occupied[i] ? table[i] : "EMPTY") << '\n';
    }
};

int main() {
    cout << "DSA ASSIGNMENT 4 - PART 1\n";
    cout << "Roll: F24-0637 | Hash table size: " << M << '\n';
    cout << "h(key) = (ASCII sum including spaces + 37) mod 13\n";

    ChainingHashTable chain;
    for (int i = 0; i < N; ++i)
        chain.insert(keys[i]);
    chain.display();

    cout << "\nSearch 'University of Haripur': "
         << (chain.search("University of Haripur") ? "FOUND" : "NOT FOUND") << '\n';
    cout << "Search 'Haripur Airport Test': "
         << (chain.search("Haripur Airport Test") ? "FOUND" : "NOT FOUND") << '\n';

    cout << "\nDelete 'Municipal Library Haripur': "
         << (chain.remove("Municipal Library Haripur") ? "DELETED" : "NOT FOUND") << '\n';
    chain.display();

    LinearProbingHashTable linear;
    int totalCollisions = 0;
    for (int i = 0; i < N; ++i) totalCollisions += linear.insert(keys[i]);
    linear.display();
    cout << "Total linear-probing insertion collisions: " << totalCollisions << '\n';
    return 0;
}
