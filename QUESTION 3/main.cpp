#include <iostream>
#include "avl_tree.h"
using namespace std;

int main() {
    AVLTree t;
    cout << "Empty tree: height " << t.height() << ", search 5 -> " << t.search(5) << "\n\n";

    int test[] = {40, 20, 10, 25, 30, 22, 50};
    for (int k : test) {
        t.insert(k);
        cout << "Insert " << k << " -> height " << t.height()
             << ", valid = " << t.isValid() << "\n";
    }

    cout << "\nIn-order : ";  for (int k : t.inorder())  cout << k << " ";
    cout << "\nPre-order: ";  for (int k : t.preorder()) cout << k << " ";   // 25 20 10 22 40 30 50
    cout << "\nSearch 22 -> " << t.search(22) << ", search 23 -> " << t.search(23);
    cout << "\nRange 20..30: "; for (int k : t.range(20, 30)) cout << k << " ";

    // The four rotation cases
    int seq[4][3] = { {30,20,10}, {10,20,30}, {30,10,20}, {10,30,20} };
    const char* names[4] = { "LL", "RR", "LR", "RL" };
    cout << "\n\nRotation cases (pre-order should be 20 10 30):\n";
    for (int i = 0; i < 4; i++) {
        AVLTree s;
        for (int k : seq[i]) s.insert(k);
        cout << "  " << names[i] << ": ";
        for (int k : s.preorder()) cout << k << " ";
        cout << " valid = " << s.isValid() << "\n";
    }

    AVLTree big;                                    // members issued in increasing order
    for (int i = 1; i <= 100000; i++) big.insert(i);
    cout << "\n100000 members in order -> height " << big.height()   // about 17
         << ", valid = " << big.isValid() << "\n";
    return 0;
}
