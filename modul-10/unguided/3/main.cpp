#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;

    // urutan insert dibuat supaya bentuk tree-nya sama kayak Gambar 10-18
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Inorder   : ";
    printInorder(root);
    cout << endl;

    cout << "Pre-order : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-order: ";
    printPostorder(root);
    cout << endl;

    return 0;
}