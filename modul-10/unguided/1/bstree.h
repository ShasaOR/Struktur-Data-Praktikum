#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

// bikin node baru
address alokasi(infotype x);

// masukin data ke BST, kalau datanya sudah ada tidak dimasukin lagi
void insertNode(address &root, infotype x);

// cari node yang isinya x, kalau tidak ada hasilnya Nil
address findNode(infotype x, address root);

// tampilkan isi tree secara inorder
void printInorder(address root);

#endif