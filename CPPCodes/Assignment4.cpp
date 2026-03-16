#include <iostream>
#include <vector>
#include <cmath>
#include <bitset>

// Circular linked list node
struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

// 1️⃣ Recursive Method
int solveJosephus(int n) {
    if (n == 1) return 1;
    if (n % 2 == 0)
        return 2 * solveJosephus(n / 2) - 1;
    else
        return 2 * solveJosephus(n / 2) + 1;
}

// 2️⃣ Binary / MSB Trick
int solveJosephusUsingBinary(int n) {
    int msb = 1;
    while (msb <= n) msb <<= 1;
    msb >>= 1; // highest one bit
    int l = n - msb;
    return 2 * l + 1;
}

// 3️⃣ Array Simulation
int solveUsingArray(int n) {
    std::vector<bool> alive(n, true);
    int remaining = n;
    int index = 0;

    while (remaining > 1) {
        if (alive[index]) {
            int next = (index + 1) % n;
            while (!alive[next])
                next = (next + 1) % n;
            alive[next] = false;
            remaining--;
        }
        index = (index + 1) % n;
    }

    for (int i = 0; i < n; i++)
        if (alive[i])
            return i + 1;

    return -1;
}

// 4️⃣ Circular Linked List Simulation
int solveUsingCircularLinkedList(int n) {
    Node* head = new Node(1);
    Node* prev = head;

    for (int i = 2; i <= n; i++) {
        Node* temp = new Node(i);
        prev->next = temp;
        prev = temp;
    }

    prev->next = head; // make circular

    Node* curr = head;
    while (curr->next != curr) {
        Node* temp = curr->next;
        curr->next = curr->next->next;
        delete temp; // free memory
        curr = curr->next;
    }

    int ans = curr->data;
    delete curr;
    return ans;
}

int main() {
    int n = 5;

    int ansRec = solveJosephus(n);
    int ansBin = solveJosephusUsingBinary(n);
    int ansArr = solveUsingArray(n);
    int ansLL = solveUsingCircularLinkedList(n);

    std::cout << "Recursive: " << ansRec << "\n";
    std::cout << "Binary: " << ansBin << "\n";
    std::cout << "Array: " << ansArr << "\n";
    std::cout << "Circular Linked List: " << ansLL << "\n";

    return 0;
}