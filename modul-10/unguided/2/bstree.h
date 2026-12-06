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

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

// menghitung banyak node di dalam tree
int hitungJumlahNode(address root);

// menjumlahkan semua info di dalam tree, start itu nilai awal penjumlahannya
int hitungTotalInfo(address root, int start);

// menghitung kedalaman maksimal tree, start itu level awalnya
int hitungKedalaman(address root, int start);

#endif