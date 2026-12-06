#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;

    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6); // sengaja dobel, harusnya tidak masuk
    insertNode(root, 7);

    printInorder(root);
    cout << endl;

    // coba findNode
    address hasil = findNode(5, root);
    if (hasil != Nil) {
        cout << "Node " << hasil->info << " ditemukan" << endl;
    } else {
        cout << "Node 5 tidak ditemukan" << endl;
    }

    hasil = findNode(10, root);
    if (hasil != Nil) {
        cout << "Node " << hasil->info << " ditemukan" << endl;
    } else {
        cout << "Node 10 tidak ditemukan" << endl;
    }

    return 0;
}