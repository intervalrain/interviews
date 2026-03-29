#include <iostream>
#include <vector>

using namespace std;

struct GoogleTree {
    GoogleTree* parent;
    GoogleTree* left;
    GoogleTree* right;
    int val;
    bool isLocked;
    bool active;

    GoogleTree(int v, GoogleTree* p, GoogleTree* l, GoogleTree* r): isLocked(false), val(v), parent(p), left(l), right(r), active(true) {}
    GoogleTree(int v, GoogleTree* l, GoogleTree* r): isLocked(false), val(v), parent(nullptr), left(l), right(r), active(true) {}
    GoogleTree(int v): isLocked(false), val(v), parent(nullptr), left(nullptr), right(nullptr), active(true) {}
    GoogleTree(): isLocked(false), val(-1), parent(nullptr), left(nullptr), right(nullptr), active(true) {}

    bool is_locked() {
        return isLocked;
    }

    void propagate(GoogleTree* root, bool locked) {
        if (!root) return;
        root->active = !locked;
        propagate(root->left, locked);
        propagate(root->right, locked);
    }

    bool lock() {
        if (!active || isLocked) return false;
        isLocked = true;
        GoogleTree* curr = parent;
        while (curr) {
            curr->active = false;
            curr = curr->parent;
        }
        propagate(left, true);
        propagate(right, true);
        return true;
    }
    bool unlock() {
        if (!active || !isLocked) return false;
        isLocked = false;
        GoogleTree* curr = parent;
        while (curr && !curr->isLocked) {
            curr->active = true;
            curr = curr->parent;
        }
        propagate(left, false);
        propagate(right, false);
        return true;
    }

    void addLeft(int val) {
        GoogleTree* node = new GoogleTree(val, this, nullptr, nullptr);
        left = node;
    }
    void addRight(int val) {
        GoogleTree* node = new GoogleTree(val, this, nullptr, nullptr);
        right = node;
    }
};

void printResult(string msg, bool result, bool expected) {
    cout << msg << " => " << (result ? "true" : "false")
         << " (expected: " << (expected ? "true" : "false") << ")"
         << (result == expected ? " ✅" : " ❌") << endl;
}

int main() {
    /*
            1
          /   \
         2     3
        / \
       4   5
    */

    GoogleTree* root = new GoogleTree(1);

    // 建樹（新版 API）
    root->addLeft(2);
    root->addRight(3);

    root->left->addLeft(4);
    root->left->addRight(5);

    cout << "=== Basic Lock Test ===" << endl;
    printResult("Lock node 4", root->left->left->lock(), true);
    printResult("Node 4 is_locked", root->left->left->is_locked(), true);

    cout << "\n=== Descendant Constraint ===" << endl;
    printResult("Lock node 2 (should fail due to child 4 locked)", root->left->lock(), false);

    cout << "\n=== Ancestor Constraint ===" << endl;
    printResult("Lock root (should fail due to node 4 locked)", root->lock(), false);

    cout << "\n=== Unlock and Retry ===" << endl;
    printResult("Unlock node 4", root->left->left->unlock(), true);
    printResult("Lock node 2 (should succeed now)", root->left->lock(), true);

    cout << "\n=== Ancestor Lock Blocking ===" << endl;
    printResult("Lock node 5 (should fail due to parent 2 locked)", root->left->right->lock(), false);

    cout << "\n=== Root Lock Scenario ===" << endl;
    printResult("Unlock node 2", root->left->unlock(), true);
    printResult("Lock root (should succeed)", root->lock(), true);

    cout << "\n=== Descendant blocked by root ===" << endl;
    printResult("Lock node 3 (should fail due to root locked)", root->right->lock(), false);

    cout << "\n=== Re-unlock root ===" << endl;
    printResult("Unlock root", root->unlock(), true);
    printResult("Lock node 3 (should succeed)", root->right->lock(), true);

    cout << "\n=== Edge Cases ===" << endl;
    printResult("Unlock node 3", root->right->unlock(), true);
    printResult("Unlock node 3 again (should fail)", root->right->unlock(), false);

    return 0;
}

