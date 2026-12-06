# <h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama)</h1>
<p align="center">Shasa Olivia Rose - 109082500207</p>

## Dasar Teori
Modul ini membahas dua hal yang saling nyambung, yaitu fungsi rekursif dan struktur data tree, khususnya Binary Search Tree (BST). Hampir semua operasi pada tree ditulis dengan cara rekursif, jadi wajar kalau dua materi ini dipelajari berbarengan.

### A. Rekursif<br/>
Rekursif adalah cara kerja sebuah fungsi yang memanggil dirinya sendiri untuk menyelesaikan masalah yang sama dengan ukuran yang makin kecil. Materi ini masuk dalam pembahasan fungsi dan prosedur pada pemrograman C++, termasuk cara menerjemahkan algoritma rekursif ke dalam kode [1].
#### 1. Pengertian dan Syarat Rekursif
Sebuah fungsi rekursif minimal punya dua bagian. Pertama kondisi berhenti (base case), yaitu keadaan di mana fungsi tidak memanggil dirinya lagi. Kedua pemanggilan diri sendiri (recursive case) yang dijalankan selama kondisi berhenti belum terpenuhi [5]. Kalau kondisi berhenti tidak ada, fungsi akan terus memanggil dirinya sampai memori habis. Contoh paling gampang adalah pangkat 2: nilai `2^0` adalah 1 (base case), sedangkan `2^x` sama dengan `2 * 2^(x-1)` (recursive case). Jadi untuk x = 4 hitungannya menjadi 2 * 2 * 2 * 2 * 1 = 16.
#### 2. Kelebihan dan Kekurangan Rekursif
Kelebihan utamanya ada di penulisan kode yang lebih singkat dan lebih mudah dibaca. Penelitian yang membandingkan rekursif dan iteratif pada traversal binary tree juga menyimpulkan hal yang sama, yaitu rekursif lebih gampang diimplementasikan, tapi jadi kurang efisien kalau datanya besar karena terbentur batas stack, sementara versi iteratif lebih stabil walaupun penulisannya lebih rumit [2]. Dari sisi memori, tiap pemanggilan fungsi butuh tempat untuk menyimpan activation record dan variabel lokal, sehingga memori dan waktu yang dipakai jadi lebih banyak [5]. Modul menyarankan rekursif dipakai kalau masalahnya sulit diselesaikan secara iteratif atau kalau kejelasan logika lebih penting daripada efisiensi [5].
#### 3. Rekursif pada Tree
Tree punya sifat yang cocok dengan rekursif, karena setiap subtree bentuknya sama dengan tree induknya. Itu sebabnya proses seperti traversal, pencarian, insert, sampai menghitung jumlah node lebih natural kalau ditulis dengan fungsi yang memanggil dirinya untuk anak kiri dan anak kanan [2].

### B. Tree dan Binary Search Tree<br/>
Berbeda dengan list, stack, dan queue yang datanya tersusun lurus, tree termasuk struktur data non-linear yang datanya bercabang [5].
#### 1. Pengertian dan Istilah dalam Tree
Tree digambarkan sebagai graph tak berarah yang terhubung dan tidak punya sirkuit. Dalam satu tree hanya ada satu node yang tidak punya pendahulu, disebut root (akar), sedangkan node lainnya punya tepat satu pendahulu (parent) [5]. Beberapa istilah yang sering muncul: child (anak), sibling (saudara satu parent), leaf (node tanpa anak), internal node (node yang punya anak), degree (jumlah anak), dan height (jumlah node terbanyak pada satu cabang) [5]. Khusus binary tree, setiap node hanya boleh punya maksimal dua anak [3][5].
#### 2. Binary Search Tree dan Operasinya
BST adalah binary tree yang datanya terurut: anak kiri harus lebih kecil dari parent-nya dan anak kanan harus lebih besar [3][5]. Aturan ini membuat BST banyak dipakai untuk mempercepat pencarian data [4]. Operasi dasarnya ada beberapa.
- **Insert**: bandingkan data baru dengan node yang sedang ditunjuk, kalau lebih kecil pindah ke kiri, kalau lebih besar pindah ke kanan, sampai ketemu tempat kosong [5].
- **Search**: caranya mirip insert, pointer bergerak ke kiri atau ke kanan dan berhenti saat nilainya ketemu atau pointer menunjuk Nil [5].
- **Delete**: ada tiga kasus. Node daun langsung dihapus, node dengan satu anak digantikan oleh anaknya, dan node dengan dua anak digantikan oleh nilai terbesar dari subtree kiri atau nilai terkecil dari subtree kanan [5].
- **Most-left dan most-right**: most-left adalah node paling kiri yang nilainya paling kecil, most-right adalah node paling kanan yang nilainya paling besar [5].

Satu hal yang perlu diingat, BST biasa tidak punya mekanisme penyeimbang, sehingga tingginya bisa terus bertambah seiring banyaknya data [3]. Untuk mengatasinya ada AVL tree, yaitu BST yang selisih tinggi subtree kiri dan kanannya dijaga maksimal 1 [5].
#### 3. Traversal pada Binary Tree
Traversal adalah cara mengunjungi semua node dalam tree. Ada tiga urutan yang umum [5]:
- **Pre-order**: root, subtree kiri, subtree kanan.
- **In-order**: subtree kiri, root, subtree kanan.
- **Post-order**: subtree kiri, subtree kanan, root.

Pada BST, hasil in-order selalu keluar terurut dari kecil ke besar. Ketiganya biasanya ditulis dengan rekursif karena langkahnya terus berulang untuk setiap subtree [2].

## Guided 

### 1. Rekursif Menghitung Pangkat 2

#### [Header - rekursif.h]

```C++
#ifndef REKURSIF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```
File header ini isinya cuma prototype fungsi `pangkat_2` yang menerima satu angka `x` dan mengembalikan hasil 2 pangkat `x`. Ada `#ifndef`, `#define`, dan `#endif` di dalamnya supaya file ini tidak ke-include dua kali kalau dipanggil dari beberapa file sekaligus.

#### [Implementasi - rekursif.cpp]

```C++
#include "rekursif.h"

// Implementasi fungsi rekursif pangkat 2.
int pangkat_2(int x) {
    // Kondisi khusus (base case).
    if (x == 0) {
        return 1;
    }
    // Pemanggilan fungsi itu sendiri (recursive case).
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```
Di sini isi fungsinya. Kalau `x` sudah 0, fungsi langsung mengembalikan 1, ini yang jadi kondisi berhenti karena 2 pangkat 0 memang 1. Kalau belum 0, fungsi mengalikan 2 dengan hasil `pangkat_2(x - 1)`. Misalnya x = 3, jalannya jadi `2 * pangkat_2(2)`, lalu `2 * (2 * pangkat_2(1))`, terus begitu sampai ketemu `pangkat_2(0)` yang bernilai 1. Baru setelah itu semua perkaliannya dihitung dari belakang: 2 * 2 * 2 * 1 = 8.

#### [Main - main.cpp]

```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```
Program meminta user mengisi nilai `x`. Sebelum fungsi dipanggil, nilainya dicek dulu: kalau negatif, program menolaknya, karena `x` tidak akan pernah menyentuh 0 dan fungsinya bakal memanggil dirinya terus tanpa berhenti. Kalau nilainya valid, `pangkat_2(x)` dipanggil dan hasilnya langsung dicetak. Waktu dicoba dengan x = 4, hasilnya `2^4 = 16`.

### 2. Binary Search Tree (BST)

#### [Header - bst.h]

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```
Header ini mendefinisikan bentuk node-nya. Struct `BST` menyimpan satu angka dan dua pointer, `left` dan `right`, yang menunjuk ke anak kiri dan anak kanan. Lewat `typedef`, pointer ke struct itu dinamai `node`, lalu `BinTree` dipakai sebagai nama lain untuk node yang berperan sebagai root. `Nil` didefinisikan sebagai `NULL` supaya penulisan di file lain lebih enak dibaca. Sisanya adalah deklarasi fungsi, mulai dari yang dasar (`isEmpty`, `createTree`, `alokasi`, `dealokasi`), operasi insert dan search, tiga traversal, sampai fungsi delete, `mostRight`, `mostLeft`, `size`, dan `height`.

#### [Implementasi - bst.cpp]

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}

// jro
```
Bagian awal file ini isinya fungsi-fungsi dasar. `isEmpty` mengecek apakah tree kosong (root-nya `Nil`), `createTree` membuat tree kosong dengan mengisi root memakai `Nil`, `alokasi` membuat node baru lewat `new` dengan kedua anaknya diisi `Nil`, dan `dealokasi` membuang node dengan `delete`.

`insertNode` jalannya rekursif. Kalau tempat yang dituju kosong, node baru langsung ditaruh di situ. Kalau tidak, angkanya dibandingkan dulu: lebih kecil ke kiri, lebih besar ke kanan. Angka yang sama dengan node yang sudah ada tidak punya kondisi sendiri, jadi tidak akan masuk, artinya BST ini tidak menerima data kembar.

`searchByData` memakai perulangan `while`, bukan rekursif. Pointer `nodeBantu` turun dari root ke kiri atau ke kanan sambil mencatat `parent`-nya di tiap langkah. Kalau datanya ketemu, program menampilkan angkanya, parent, sibling (diambil dari anak parent yang satunya), dan kedua child-nya. Kalau tidak ketemu, yang tercetak "Data tidak ditemukan".

Tiga fungsi traversal (`preOrder`, `inOrder`, `postOrder`) bentuknya hampir sama, bedanya cuma posisi `cout`. Pre-order mencetak node-nya dulu baru anak kiri dan kanan, in-order mencetak di tengah, dan post-order mencetak paling akhir. Hasil in-order selalu urut dari kecil ke besar.

`deleteNode` paling panjang karena ada empat kasus. Node daun tinggal dihapus. Kalau hanya punya satu anak (kanan saja atau kiri saja), anaknya naik menggantikan posisi node itu. Kalau punya dua anak, dicari `mostLeft` dari subtree kanan (nilai terkecil di sisi kanan), nilainya disalin ke node yang mau dihapus, lalu node penerus tadi dihapus dari subtree kanan. Parameter `tree` dikirim pakai reference supaya perubahan pointer-nya ikut tersimpan.

`mostRight` dan `mostLeft` tinggal jalan terus ke kanan atau ke kiri sampai tidak ada anak lagi, jadi hasilnya nilai terbesar dan terkecil. `deleteTree` menghapus semua node secara post-order, anak-anaknya dulu baru induknya, supaya induknya tidak hilang sebelum anaknya terhapus. `size` menghitung jumlah node (1 + size kiri + size kanan), sedangkan `height` mengembalikan tinggi tree dengan hitungan jumlah sisi, jadi tree kosong bernilai -1 dan tree dengan satu node bernilai 0.

#### [Main - main.cpp]

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Program utamanya berupa menu yang berulang memakai `do-while` sampai user memilih 0. Di awal, tree dibuat kosong dulu dengan `createTree`. Tiap pilihan di `switch` memanggil fungsi yang sesuai. Sebelum dipanggil, kebanyakan pilihan mengecek `isEmpty` terlebih dahulu supaya tidak mengakses tree yang kosong, terutama untuk `mostLeft` dan `mostRight` yang bisa error kalau root-nya `Nil`. Pada insert, angka dari user dibungkus dulu lewat `alokasi` lalu dikirim ke `insertNode`. Pada delete, nilai balik `deleteNode` yang bertipe `bool` dipakai untuk menentukan pesan yang muncul, berhasil dihapus atau tidak ditemukan.

## Unguided 

### 1. Membuat ADT Binary Search Tree dengan linked list pada file bstree.h dan bstree.cpp, lalu mencobanya di main.cpp

#### [Header - bstree.h]

```C++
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
```
Header ini mengikuti ADT yang diminta soal: `infotype` untuk integer, `address` sebagai pointer ke `Node`, dan `Node` yang isinya `info` serta pointer `left` dan `right`. Ada empat fungsi yang dideklarasikan, yaitu `alokasi`, `insertNode`, `findNode`, dan `printInorder`. Parameter `root` pada `insertNode` dikirim pakai reference (`address &root`) karena di soal ditandai input/output, sebab root bisa berubah, misalnya ketika tree masih kosong dan node pertama yang masuk langsung jadi root.

#### [Implementasi - bstree.cpp]

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        // tempat kosong ketemu, node baru ditaruh di sini
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
    // kalau x == root->info tidak ngapa-ngapain (data kembar diabaikan)
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```
`alokasi` membuat node baru dengan `new`, mengisi `info`-nya, dan membuat kedua anaknya `Nil`. `insertNode` bekerja rekursif: kalau posisinya kosong, node dibuat di situ, kalau tidak, data dibandingkan dengan `info` node saat ini lalu lanjut ke kiri (lebih kecil) atau ke kanan (lebih besar). Kalau datanya sama, tidak ada yang dilakukan, jadi data kembar otomatis diabaikan. `findNode` juga rekursif dengan pola yang sama, hanya saja ia mengembalikan alamat node kalau datanya ketemu dan `Nil` kalau sampai ujung tree datanya tidak ada. `printInorder` mengunjungi anak kiri, mencetak node, lalu anak kanan, sehingga data tampil urut naik.

#### [Main - main.cpp]

```C++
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
```
Urutan insert di `main.cpp` mengikuti contoh di modul (1, 2, 6, 4, 5, 3, 6, 7). Ada dua penyesuaian. Di soal fungsi cetaknya dipanggil dengan nama `InOrder(root)`, padahal di ADT namanya `printInorder`, jadi yang dipakai di sini `printInorder`. Lalu ditambahkan juga uji coba `findNode` untuk angka 5 (ada di tree) dan 10 (tidak ada) supaya fungsi pencariannya ikut teruji.

### Output Unguided 1 :

##### Output 1
![Screenshot Output Unguided 1_1](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/Pertemuan10_Modul10/Output-Unguided1-1.png)

Hasilnya, angka 1 sampai 7 tampil berurutan dari kecil ke besar. Angka 6 yang dimasukkan dua kali hanya muncul satu kali, artinya pengecekan data kembar di `insertNode` berjalan. `findNode(5)` menemukan node-nya, sedangkan `findNode(10)` mengembalikan `Nil` sehingga yang tampil pesan tidak ditemukan.

### 2. Membuat fungsi untuk menghitung jumlah node, total info, dan kedalaman tree

#### [Header - bstree.h]

```C++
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
```
Isinya sama dengan Unguided 1, ditambah tiga deklarasi baru: `hitungJumlahNode` untuk menghitung banyak node, `hitungTotalInfo` untuk menjumlahkan semua `info`, dan `hitungKedalaman` untuk mencari kedalaman maksimal tree. Dua fungsi terakhir punya parameter `start` sesuai bentuk yang diminta soal.

#### [Implementasi - bstree.cpp]

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    } else {
        // 1 buat node ini sendiri + jumlah node kiri + jumlah node kanan
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        int total = start + root->info;
        total = hitungTotalInfo(root->left, total);
        total = hitungTotalInfo(root->right, total);
        return total;
    }
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan) {
            return kiri;
        } else {
            return kanan;
        }
    }
}
```
Empat fungsi pertama (`alokasi`, `insertNode`, `findNode`, `printInorder`) tidak berubah dari Unguided 1. Yang baru ada di tiga fungsi paling bawah. `hitungJumlahNode` menghitung 1 untuk node yang sedang dikunjungi, lalu ditambah jumlah node di sisi kiri dan sisi kanan, dan tree kosong dianggap 0. `hitungTotalInfo` bekerja dengan cara mengumpulkan hasil: `start` dipakai sebagai nilai awal penjumlahan, ditambah `info` node saat ini, lalu totalnya diteruskan ke anak kiri dan kemudian ke anak kanan. Pada `hitungKedalaman`, `start` menandai level saat ini. Tiap turun ke anak, nilainya ditambah 1, dan ketika sampai `Nil` fungsi mengembalikan nilai level itu. Dari hasil kiri dan kanan, diambil yang lebih besar. Dengan `start` = 0, node tunggal akan bernilai 1, jadi kedalaman yang dihitung di sini berupa jumlah node pada jalur terpanjang.

#### [Main - main.cpp]

```C++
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
    insertNode(root, 6);
    insertNode(root, 7);

    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;

    return 0;
}
```
Data yang di-insert sama dengan soal sebelumnya. Setelah itu tree dicetak secara inorder, lalu hasil ketiga fungsi baru ditampilkan. Nama fungsi yang dipanggil disesuaikan dengan yang ada di ADT (`hitungJumlahNode` dan `hitungTotalInfo`), karena di gambar contoh soal namanya sedikit berbeda.

### Output Unguided 2 :

##### Output 1
![Screenshot Output Unguided 2_1](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/Pertemuan10_Modul10/Output-Unguided2-1.png)

Hasilnya sama dengan contoh di modul: kedalaman 5, jumlah node 7, dan total 28. Angka 28 didapat dari 1 + 2 + 3 + 4 + 5 + 6 + 7. Kedalaman 5 muncul karena data masuk dengan urutan yang cenderung naik, sehingga tree-nya agak miring ke kanan dan jalur terpanjangnya melewati lima node, yaitu 1, 2, 6, 4, lalu 3 atau 5.

### 3. Print tree secara pre-order dan post-order

#### [Header - bstree.h]

```C++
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

// root - kiri - kanan
void printPreorder(address root);

// kiri - kanan - root
void printPostorder(address root);

#endif
```
Header ini sama dengan Unguided 1 dengan tambahan dua fungsi cetak baru, `printPreorder` dan `printPostorder`. Fungsi hitung node dari Unguided 2 tidak dimasukkan karena soal ini tidak membutuhkannya.

#### [Implementasi - bstree.cpp]

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";   // root dulu
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";   // root paling akhir
    }
}
```
Dua fungsi baru ini bentuknya mirip `printInorder`, perbedaannya hanya di posisi `cout`. Pada `printPreorder`, node dicetak lebih dulu baru lanjut ke anak kiri dan anak kanan. Pada `printPostorder`, kedua anaknya diselesaikan dulu, dan node yang sedang dikunjungi dicetak paling akhir.

#### [Main - main.cpp]

```C++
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
```
Supaya bentuk tree-nya sama dengan Gambar 10-18, urutan insert-nya diatur: 6 dulu sebagai root, lalu 4 dan 7, kemudian 2 dan 5 di bawah 4, dan terakhir 1 dan 3 di bawah 2. Setelah tree jadi, program mencetak hasil inorder (buat pengecekan), pre-order, dan post-order.

### Output Unguided 3 :

##### Output 1
![Screenshot Output Unguided 3_1](https://github.com/(username github kalian)/(nama repository github kalian)/blob/main/Pertemuan10_Modul10/Output-Unguided3-1.png)

Hasil pre-order adalah 6 - 4 - 2 - 1 - 3 - 5 - 7 dan post-order adalah 1 - 3 - 2 - 5 - 4 - 7 - 6. Kalau dicek manual dengan gambar, pre-order dimulai dari root 6, lalu masuk subtree kiri (4, kemudian 2 dengan anaknya 1 dan 3, lalu 5), baru ke kanan yaitu 7. Sebaliknya post-order menyelesaikan 1 dan 3 dulu, naik ke 2, lalu 5, kemudian 4, disusul 7, dan root 6 jadi yang terakhir. Hasil inorder-nya tetap 1 sampai 7 berurutan, yang menandakan tree-nya memang sudah memenuhi aturan BST.

## Kesimpulan
Dari praktikum ini bisa dilihat bahwa rekursif dan tree memang cocok dipasangkan. Fungsi insert, search, traversal, sampai penghitungan jumlah node, total info, dan kedalaman semuanya bisa ditulis singkat dengan memanfaatkan sifat tree yang tersusun dari subtree-subtree. Kuncinya ada di kondisi berhenti, yaitu saat pointer sudah menunjuk `Nil`, karena kalau bagian ini terlewat, fungsi akan memanggil dirinya terus. Pada BST, aturan kiri lebih kecil dan kanan lebih besar membuat data selalu tersimpan terurut, sehingga hasil inorder selalu naik. Dari soal unguided juga terlihat bahwa urutan memasukkan data mempengaruhi bentuk tree: data yang masuk dari kecil ke besar membuat tree miring dan kedalamannya bertambah, sedangkan urutan yang lebih acak menghasilkan tree yang lebih seimbang. Lewat pengerjaan guided dan unguided, pembagian program ke tiga file (`.h`, `.cpp`, dan `main.cpp`) juga membantu supaya kode lebih rapi dan mudah dicari kalau ada yang perlu diperbaiki.

## Referensi
[1] Indahyanti, U., & Rahmawati, Y. (2020). Buku Ajar Algoritma dan Pemrograman dalam Bahasa C++. Sidoarjo: Umsida Press. Diakses pada 6 Desember 2026 melalui https://doi.org/10.21070/2020/978-623-6833-67-4.
<br>[2] Febriansyah, M. F., Gunawan, Rhamadani, M., & Sutabri, T. (2025). Perbandingan Pemanfaatan Algoritma Rekursif dan Iteratif dalam Penyelesaian Struktur Data Pohon. Jurnal Manajemen Informatika & Teknologi (MIFORTEKH), 5(1), 46-56. Diakses pada 6 Desember 2026 melalui https://doi.org/10.51903/2mxmmg85.
<br>[3] Zamili, S. H., Namira, A., Margolang, K. H., Soleha, A., & Perdana, A. (2026). Analisis Perbandingan Kinerja Binary Search Tree dan AVL Tree dalam Sistem Pencarian Data Mahasiswa. BINER: Jurnal Ilmu Komputer, Teknik dan Multimedia, 3(6), 652-660. Diakses pada 6 Desember 2026 melalui https://journal.mediapublikasi.id/index.php/Biner/article/view/6086.
<br>[4] Malau, E., & Sirait, H. P. (2021). Implementasi Teknik Binary Search Tree pada Pencarian Data Penduduk. KAKIFIKOM (Kumpulan Artikel Karya Ilmiah Fakultas Ilmu Komputer), 3(2), 87-94. Diakses pada 6 Desember 2026 melalui https://doi.org/10.54367/kakifikom.v3i2.1794.
<br>[5] Informatics Lab, Fakultas Informatika, Telkom University. Modul 10 Tree (Bagian Pertama). Modul Praktikum Struktur Data.
