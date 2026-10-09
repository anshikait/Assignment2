Assignment2/question2.cpp
#include <iostream>
#include <algorithm>
using namespace std;

using ll = long long;
struct Node {
    ll key;
    int degree;
    int minCount;
    Node* parent;
    Node* child;
    Node* sibling;
    Node(ll value) {
        key = value;
        degree = 0;
        minCount = 1;
        parent = nullptr;
        child = nullptr;
        sibling = nullptr;
    }
};

class BinomialHeap {
private:
    Node* head;
    static Node* mergeRootLists(Node* a, Node* b) {
        if (a == nullptr) return b;
        if (b == nullptr) return a;
        Node* result = nullptr;
        Node** tail = &result;
        while (a != nullptr && b != nullptr) {
            if (a->degree <= b->degree) {
                *tail = a;
                a = a->sibling;
            } else {
                *tail = b;
                b = b->sibling;
            }
            tail = &((*tail)->sibling);
        }
        *tail = (a != nullptr) ? a : b;
        return result;
    }

    static void updateMinCount(Node* node) {
        node->minCount = 1;
        Node* c = node->child;
        while (c != nullptr) {
            if (c->key == node->key) {
                node->minCount += c->minCount;
            }
            c = c->sibling;
        }
    }

    static void linkTrees(Node* child, Node* parent) {
        child->parent = parent;
        child->sibling = parent->child;
        parent->child = child;
        parent->degree++;
        updateMinCount(parent);
    }

    void consolidate() {
        if (head == nullptr)
            return;
        Node* prev = nullptr;
        Node* curr = head;
        Node* next = curr->sibling;
        while (next != nullptr) {
            if (curr->degree != next->degree ||
                (next->sibling != nullptr &&
                 next->sibling->degree == curr->degree)) {
                prev = curr;
                curr = next;
            }
            else if (curr->key <= next->key) {
                curr->sibling = next->sibling;
                linkTrees(next, curr);
            }
            else {
                if (prev == nullptr)
                    head = next;
                else
                    prev->sibling = next;
                linkTrees(curr, next);
                curr = next;
            }
            next = curr->sibling;
        }
    }

    static void destroyTree(Node* node) {
        if (node == nullptr)
            return;
        Node* child = node->child;
        while (child != nullptr) {
            Node* next = child->sibling;
            destroyTree(child);
            child = next;
        }
        delete node;
    }

public:
    BinomialHeap() {
        head = nullptr;
    }
    BinomialHeap(const BinomialHeap&) = delete;
    BinomialHeap& operator=(const BinomialHeap&) = delete;
    ~BinomialHeap() {
        while (head != nullptr) {
            Node* next = head->sibling;
            destroyTree(head);
            head = next;
        }
    }

    bool empty() const {
        return head == nullptr;
    }
    void unionWith(BinomialHeap& other) {
        if (this == &other || other.head == nullptr)
            return;
        head = mergeRootLists(head, other.head);
        other.head = nullptr;
        consolidate();
    }
    void insert(ll key) {
        BinomialHeap temp;
        temp.head = new Node(key);
        unionWith(temp);
    }
    ll getMin() const {
        if (head == nullptr)
            throw "Heap is empty";
        ll minimum = head->key;
        for (Node* curr = head;
             curr != nullptr;
             curr = curr->sibling) {
            minimum = min(minimum, curr->key);
        }
        return minimum;
    }

    // Remove and return the minimum key.
    ll extractMin() {
        if (head == nullptr)
            throw "Heap is empty";

        Node* minNode = head;
        Node* minPrev = nullptr;

        Node* prev = nullptr;

        for (Node* curr = head;
             curr != nullptr;
             curr = curr->sibling) {

            if (curr->key < minNode->key) {
                minNode = curr;
                minPrev = prev;
            }

            prev = curr;
        }

        // Remove the minimum root from the root list.
        if (minPrev == nullptr)
            head = minNode->sibling;
        else
            minPrev->sibling = minNode->sibling;

        // Reverse the removed root's child list.
        // This makes the child roots' degrees increase
        // from left to right.
        Node* child = minNode->child;
        Node* reversed = nullptr;

        while (child != nullptr) {
            Node* next = child->sibling;

            child->parent = nullptr;
            child->sibling = reversed;
            reversed = child;

            child = next;
        }

        ll answer = minNode->key;

        minNode->child = nullptr;
        delete minNode;

        // Consolidate the remaining roots and promoted children.
        BinomialHeap temp;
        temp.head = reversed;

        unionWith(temp);

        return answer;
    }

    // Count all occurrences of the heap's minimum key.
    int minFrequency() const {
        if (head == nullptr)
            return 0;

        ll minimum = getMin();
        int frequency = 0;

        for (Node* curr = head;
             curr != nullptr;
             curr = curr->sibling) {

            if (curr->key == minimum)
                frequency += curr->minCount;
        }

        return frequency;
    }
};

int main() {
    BinomialHeap heap;

    int choice;
    ll key;

    while (true) {
        cout << "\n--- Binomial Min-Heap ---\n";
        cout << "1. INSERT\n";
        cout << "2. UNION with another heap\n";
        cout << "3. EXTRACT-MIN\n";
        cout << "4. MIN-FREQUENCY\n";
        cout << "5. GET-MIN\n";
        cout << "0. EXIT\n";
        cout << "Enter choice: ";

        if (!(cin >> choice))
            break;

        try {
            switch (choice) {
                case 1:
                    cout << "Enter key: ";
                    cin >> key;
                    heap.insert(key);
                    cout << "Inserted.\n";
                    break;

                case 2: {
                    BinomialHeap other;
                    int n;

                    cout << "Number of keys in second heap: ";
                    cin >> n;

                    if (n < 0) {
                        cout << "Invalid number of keys.\n";
                        break;
                    }

                    cout << "Enter keys: ";

                    for (int i = 0; i < n; i++) {
                        cin >> key;
                        other.insert(key);
                    }

                    heap.unionWith(other);
                    cout << "Heaps united.\n";
                    break;
                }

                case 3:
                    cout << "Extracted minimum: "
                         << heap.extractMin() << '\n';
                    break;

                case 4:
                    cout << "Minimum frequency: "
                         << heap.minFrequency() << '\n';
                    break;

                case 5:
                    cout << "Minimum key: "
                         << heap.getMin() << '\n';
                    break;

                case 0:
                    return 0;

                default:
                    cout << "Invalid choice.\n";
            }
        }
        catch (const char* message) {
            cout << message << '\n';
        }
    }

    return 0;
}