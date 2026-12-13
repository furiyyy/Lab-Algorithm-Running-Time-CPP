// Challenge 4 - Space vs. Speed: Array, Vector and Pointer-Based Linked List
#include <chrono>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace std::chrono;

struct Node {
    int data;
    Node* next;
};

static double us(high_resolution_clock::time_point a, high_resolution_clock::time_point b) {
    return duration_cast<nanoseconds>(b - a).count() / 1000.0;
}

int main() {
    srand(42);
    cout << "Node size: " << sizeof(Node) << " bytes (int " << sizeof(int)
         << " + pointer " << sizeof(Node*) << " + padding)" << endl;
    const int sizes[] = {10000, 100000, 1000000};
    cout << "n,structure,insert_us,search_us,bytes_per_element,total_bytes" << endl;
    for (int n : sizes) {
        int* values = new int[n];
        for (int i = 0; i < n; i++) values[i] = rand();
        int key = values[n - 1];                 // value near (at) the end

        // (a) std::vector
        auto s = high_resolution_clock::now();
        vector<int> v;
        for (int i = 0; i < n; i++) v.push_back(values[i]);
        auto e = high_resolution_clock::now();
        double vIns = us(s, e);
        s = high_resolution_clock::now();
        volatile int vPos = -1;
        for (int i = 0; i < (int)v.size(); i++) if (v[i] == key) { vPos = i; break; }
        e = high_resolution_clock::now();
        double vSea = us(s, e);
        size_t vBytes = v.capacity() * sizeof(int);

        // (b) raw dynamic array
        s = high_resolution_clock::now();
        int* arr = new int[n];
        for (int i = 0; i < n; i++) arr[i] = values[i];
        e = high_resolution_clock::now();
        double aIns = us(s, e);
        s = high_resolution_clock::now();
        volatile int aPos = -1;
        for (int i = 0; i < n; i++) if (arr[i] == key) { aPos = i; break; }
        e = high_resolution_clock::now();
        double aSea = us(s, e);
        size_t aBytes = n * sizeof(int);

        // (c) singly linked list, appended at the tail (keeps the same order)
        s = high_resolution_clock::now();
        Node* head = nullptr;
        Node* tail = nullptr;
        for (int i = 0; i < n; i++) {
            Node* node = new Node{values[i], nullptr};
            if (!head) head = tail = node;
            else { tail->next = node; tail = node; }
        }
        e = high_resolution_clock::now();
        double lIns = us(s, e);
        s = high_resolution_clock::now();
        Node* found = nullptr;
        for (Node* p = head; p; p = p->next) if (p->data == key) { found = p; break; }
        e = high_resolution_clock::now();
        double lSea = us(s, e);
        size_t lBytes = n * sizeof(Node);
        volatile bool ok = (found != nullptr); (void)ok; (void)vPos; (void)aPos;

        cout << n << ",vector," << vIns << "," << vSea << ","
             << (double)vBytes / n << "," << vBytes << endl;
        cout << n << ",array," << aIns << "," << aSea << ","
             << (double)aBytes / n << "," << aBytes << endl;
        cout << n << ",linked_list," << lIns << "," << lSea << ","
             << (double)lBytes / n << "," << lBytes << endl;

        // free everything
        delete[] arr;
        while (head) { Node* nx = head->next; delete head; head = nx; }
        delete[] values;
    }
    return 0;
}
