# <h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Shasa Olivia Rose - 109082500207</p>

## Dasar Teori
Linked list adalah kumpulan elemen data bertipe sama yang saling terhubung lewat pointer, yaitu alamat elemen lain di memori [2]. Berbeda dari array yang ukurannya tetap, linked list mengalokasikan memori secara dinamis saat program berjalan, sehingga lebih fleksibel untuk menambah, mencari, dan menghapus data [1]. Pada modul ini saya memakai dua bentuk lanjutan dari linked list, yaitu multi linked list dan circular linked list. Keduanya saya kerjakan sebagai Abstract Data Type (ADT): deklarasi ditaruh di file header (.h), isi fungsi di file .cpp, dan pemanggilannya di file main.

### A. Multi Linked List<br/>
Menurut modul, multi linked list adalah sekumpulan list yang berbeda tetapi saling berhubungan. Biasanya ada list induk dan list anak, dan setiap elemen induk punya list anaknya sendiri.
#### 1. Struktur Induk dan Anak
Contoh pada modul memakai list pegawai sebagai induk dan list anak sebagai anaknya. Setiap elemen induk menyimpan info, pointer next dan prev, serta satu list anak (dengan pointer first dan last). Jadi satu elemen induk menunjuk ke satu list anak miliknya. Pada Guided, induknya adalah kategori makanan dan anaknya adalah menu makanan. Pada Unguided 1, induk dan anak sama-sama berisi bilangan bulat.
#### 2. Operasi Insert
Insert induk sama dengan insert pada singly, doubly, dan circular linked list. Insert anak berbeda: induknya harus ditemukan dulu, baru elemen anak disisipkan ke list anak milik induk tersebut. Contoh di modul adalah insert last, yaitu anak baru diletakkan di posisi terakhir list anak dari induk yang dipilih. Selain last, ada juga insert first dan insert after.
#### 3. Operasi Delete
Delete anak juga memerlukan induk yang sudah diketahui terlebih dahulu. Delete induk lebih berat karena seluruh anak dari induk itu ikut dihapus. Karena itu, pada Unguided 1 setiap delete induk saya mulai dengan mengosongkan list anaknya.

### B. Circular Linked List<br/>
Circular linked list adalah linked list yang node terakhirnya menunjuk ke node pertama, bukan ke NULL, sehingga list membentuk lingkaran [2][3].
#### 1. Struktur Node dan List
Pada Unguided 2, node bernama ElmList berisi info mahasiswa (nama, nim, jenis kelamin, dan ipk) serta satu pointer next, jadi bentuknya circular singly linked list. Tipe List hanya menyimpan pointer First. Node dengan struktur data dan satu pointer next juga dipakai sebagai contoh circular linked list di [3].
#### 2. Operasi Insert
Karena List hanya menyimpan First, untuk sampai ke node terakhir saya berjalan dari First sampai bertemu node yang next-nya kembali ke First. Pada insert first, node baru menjadi First dan node terakhir diarahkan ke node baru itu. Pada insert last, node baru dipasang setelah node terakhir dan next-nya diarahkan ke First. Insert after cukup mengubah dua pointer, tanpa menggeser elemen lain seperti pada array [2]. Kalau list masih kosong, node pertama menunjuk ke dirinya sendiri.
#### 3. Operasi Delete dan Pencarian
Delete first, delete last, dan delete after harus menjaga agar node terakhir tetap menunjuk ke First. Kalau list hanya berisi satu node, First langsung diisi NULL. Pencarian (findElm) pada Unguided 2 memakai nim. Karena list melingkar, penelusurannya berhenti ketika pointer kembali ke First, bukan ketika bertemu NULL. Untuk mencapai elemen tertentu, penelusuran memang harus dimulai dari awal list [2].

## Guided 

### 1. Header ADT (mll.h)

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

File ini mendefinisikan struktur data multi linked list untuk menu restoran. DataMakanan menyimpan id, nama, dan harga untuk anak, sedangkan KategoriMakanan menyimpan id dan nama kategori untuk induk. nodeChild dan nodeParent sama-sama punya pointer next dan prev, dan nodeParent punya L_Anak bertipe listAnak sebagai list anaknya. Sisanya adalah deklarasi fungsi: cek kosong, buat list, alokasi dan dealokasi, insert, delete, cari, dan update untuk induk dan anak, cetak, serta hapus list.

### 2. Implementasi ADT (mll.cpp)

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

File ini berisi isi dari semua fungsi yang dideklarasikan di mll.h. Insert dan delete memakai pola doubly linked list dengan pengecekan list kosong dan list satu elemen. Saat sebuah parent dihapus, hapusListAnak dipanggil lebih dulu supaya semua anaknya ikut terhapus sebelum node parent dilepas dari memori. Pencarian dan update child dilakukan dengan menelusuri tiap parent lalu list anaknya. Fungsi print menampilkan struktur lengkap, daftar induk saja, atau list anak dari satu induk.

### 3. Program Utama (main.cpp)

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
// ambatron was here
```

main membuat list induk, lalu mengisi tiga kategori (Makanan Berat, Minuman, Dessert) dengan insert first, insert after, dan insert last. Menu makanan dimasukkan ke tiap kategori lewat pointer parent-nya (misalnya Kat1->L_Anak). Setelah itu main menguji pencarian, update, dan delete, dan menampilkan struktur menu sebelum dan sesudah perubahan.

## Unguided 

### 1. Perhatikan program multilist.h pada modul. Buat multilist.cpp untuk mengimplementasikan semua fungsi pada multilist.h, lalu buat main.cpp untuk memanggil fungsi-fungsi tersebut.

**multilist.h**

```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>

using namespace std;

#define Nil NULL

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak
{
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak
{
    address_anak first;
    address_anak last;
};

struct elemen_list_induk
{
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk
{
    address first;
    address last;
};

bool ListEmpty(listinduk L);
bool ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
bool fFindElm(listinduk L, address P);
bool fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif
```

**multilist.cpp**

```C++
#include "multilist.h"

bool ListEmpty(listinduk L)
{
    if (L.first == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ListEmptyAnak(listanak L)
{
    if (L.first == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void CreateList(listinduk &L)
{
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L)
{
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P)
{
    address Q = new elemen_list_induk;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    CreateListAnak(Q->lanak);
    return Q;
}

address_anak alokasiAnak(infotypeanak P)
{
    address_anak Q = new elemen_list_anak;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

void dealokasi(address P)
{
    if (P != Nil)
    {
        delete P;
    }
}

void dealokasiAnak(address_anak P)
{
    if (P != Nil)
    {
        delete P;
    }
}

address findElm(listinduk L, infotypeinduk X)
{
    address P = L.first;
    while (P != Nil && P->info != X)
    {
        P = P->next;
    }
    return P;
}

address_anak findElm(listanak Lanak, infotypeanak X)
{
    address_anak P = Lanak.first;
    while (P != Nil && P->info != X)
    {
        P = P->next;
    }
    return P;
}

bool fFindElm(listinduk L, address P)
{
    address Q = L.first;
    while (Q != Nil)
    {
        if (Q == P)
        {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

bool fFindElmanak(listanak Lanak, address_anak P)
{
    address_anak Q = Lanak.first;
    while (Q != Nil)
    {
        if (Q == P)
        {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P)
{
    if (fFindElm(L, P) == true)
    {
        return P->prev;
    }
    else
    {
        return Nil;
    }
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P)
{
    if (fFindElmanak(Lanak, P) == true && P->info == X)
    {
        return P->prev;
    }
    else
    {
        return Nil;
    }
}

void insertFirst(listinduk &L, address P)
{
    if (ListEmpty(L) == true)
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec)
{
    if (Prec != Nil)
    {
        if (Prec == L.last)
        {
            insertLast(L, P);
        }
        else
        {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLast(listinduk &L, address P)
{
    if (ListEmpty(L) == true)
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P)
{
    if (ListEmptyAnak(L) == true)
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec)
{
    if (Prec != Nil)
    {
        if (Prec == L.last)
        {
            insertLastAnak(L, P);
        }
        else
        {
            P->next = Prec->next;
            P->prev = Prec;
            Prec->next->prev = P;
            Prec->next = P;
        }
    }
}

void insertLastAnak(listanak &L, address_anak P)
{
    if (ListEmptyAnak(L) == true)
    {
        L.first = P;
        L.last = P;
    }
    else
    {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P)
{
    P = Nil;
    if (ListEmpty(L) == false)
    {
        P = L.first;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
        address_anak Q;
        while (ListEmptyAnak(P->lanak) == false)
        {
            delFirstAnak(P->lanak, Q);
            dealokasiAnak(Q);
        }
    }
}

void delLast(listinduk &L, address &P)
{
    P = Nil;
    if (ListEmpty(L) == false)
    {
        P = L.last;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
        address_anak Q;
        while (ListEmptyAnak(P->lanak) == false)
        {
            delFirstAnak(P->lanak, Q);
            dealokasiAnak(Q);
        }
    }
}

void delAfter(listinduk &L, address &P, address Prec)
{
    P = Nil;
    if (Prec != Nil && Prec->next != Nil)
    {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil)
        {
            P->next->prev = Prec;
        }
        else
        {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
        address_anak Q;
        while (ListEmptyAnak(P->lanak) == false)
        {
            delFirstAnak(P->lanak, Q);
            dealokasiAnak(Q);
        }
    }
}

void delP(listinduk &L, infotypeinduk X)
{
    address P = findElm(L, X);
    address hapus;
    if (P != Nil)
    {
        if (P == L.first)
        {
            delFirst(L, hapus);
        }
        else if (P == L.last)
        {
            delLast(L, hapus);
        }
        else
        {
            delAfter(L, hapus, P->prev);
        }
        dealokasi(hapus);
    }
}

void delFirstAnak(listanak &L, address_anak &P)
{
    P = Nil;
    if (ListEmptyAnak(L) == false)
    {
        P = L.first;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.first = P->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    }
}

void delLastAnak(listanak &L, address_anak &P)
{
    P = Nil;
    if (ListEmptyAnak(L) == false)
    {
        P = L.last;
        if (L.first == L.last)
        {
            L.first = Nil;
            L.last = Nil;
        }
        else
        {
            L.last = P->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec)
{
    P = Nil;
    if (Prec != Nil && Prec->next != Nil)
    {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil)
        {
            P->next->prev = Prec;
        }
        else
        {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X)
{
    address_anak P = findElm(L, X);
    address_anak hapus;
    if (P != Nil)
    {
        if (P == L.first)
        {
            delFirstAnak(L, hapus);
        }
        else if (P == L.last)
        {
            delLastAnak(L, hapus);
        }
        else
        {
            delAfterAnak(L, hapus, P->prev);
        }
        dealokasiAnak(hapus);
    }
}

void printInfo(listinduk L)
{
    if (ListEmpty(L) == true)
    {
        cout << "List induk kosong" << endl;
    }
    else
    {
        address P = L.first;
        while (P != Nil)
        {
            cout << "Induk : " << P->info << endl;
            printInfoAnak(P->lanak);
            P = P->next;
        }
    }
}

int nbList(listinduk L)
{
    int jumlah = 0;
    address P = L.first;
    while (P != Nil)
    {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak)
{
    if (ListEmptyAnak(Lanak) == true)
    {
        cout << "    (tidak ada anak)" << endl;
    }
    else
    {
        address_anak P = Lanak.first;
        while (P != Nil)
        {
            cout << "    Anak : " << P->info << endl;
            P = P->next;
        }
    }
}

int nbListAnak(listanak Lanak)
{
    int jumlah = 0;
    address_anak P = Lanak.first;
    while (P != Nil)
    {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(listinduk &L)
{
    address P;
    while (ListEmpty(L) == false)
    {
        delFirst(L, P);
        dealokasi(P);
    }
}
```

**main.cpp**

```C++
#include "multilist.h"

int main()
{
    listinduk L;
    address P;
    address Q;
    address_anak A;
    address_anak B;

    CreateList(L);
    cout << "=== CEK LIST INDUK ===" << endl;
    if (ListEmpty(L) == true)
    {
        cout << "List induk masih kosong" << endl;
    }
    cout << endl;

    cout << "=== INSERT INDUK ===" << endl;
    insertFirst(L, alokasi(20));
    insertLast(L, alokasi(30));
    insertFirst(L, alokasi(10));
    P = findElm(L, 20);
    insertAfter(L, alokasi(25), P);
    insertLast(L, alokasi(40));
    printInfo(L);
    cout << endl;

    cout << "=== INSERT ANAK ===" << endl;
    P = findElm(L, 10);
    insertFirstAnak(P->lanak, alokasiAnak(101));
    insertLastAnak(P->lanak, alokasiAnak(103));
    A = findElm(P->lanak, 101);
    insertAfterAnak(P->lanak, alokasiAnak(102), A);
    P = findElm(L, 20);
    insertLastAnak(P->lanak, alokasiAnak(201));
    insertLastAnak(P->lanak, alokasiAnak(202));
    insertLastAnak(P->lanak, alokasiAnak(203));
    P = findElm(L, 30);
    insertFirstAnak(P->lanak, alokasiAnak(301));
    printInfo(L);
    cout << endl;

    cout << "=== HITUNG DAN CETAK LIST ANAK ===" << endl;
    cout << "Jumlah induk : " << nbList(L) << endl;
    P = findElm(L, 20);
    cout << "Jumlah anak dari induk 20 : " << nbListAnak(P->lanak) << endl;
    cout << "Isi list anak induk 20 :" << endl;
    printInfoAnak(P->lanak);
    cout << endl;

    cout << "=== PENCARIAN ===" << endl;
    P = findElm(L, 25);
    if (P != Nil)
    {
        cout << "Induk 25 ditemukan" << endl;
    }
    P = findElm(L, 99);
    if (P == Nil)
    {
        cout << "Induk 99 tidak ditemukan" << endl;
    }
    P = findElm(L, 10);
    A = findElm(P->lanak, 102);
    if (A != Nil)
    {
        cout << "Anak 102 ditemukan di induk 10" << endl;
    }
    A = findElm(P->lanak, 999);
    if (A == Nil)
    {
        cout << "Anak 999 tidak ditemukan di induk 10" << endl;
    }
    Q = findElm(L, 20);
    if (fFindElm(L, Q) == true)
    {
        cout << "Alamat induk 20 ada di list induk" << endl;
    }
    Q = alokasi(50);
    if (fFindElm(L, Q) == false)
    {
        cout << "Alamat induk 50 belum ada di list induk" << endl;
    }
    dealokasi(Q);
    A = findElm(P->lanak, 103);
    if (fFindElmanak(P->lanak, A) == true)
    {
        cout << "Alamat anak 103 ada di list anak induk 10" << endl;
    }
    Q = findElm(L, 20);
    Q = findBefore(L, Q);
    cout << "Induk sebelum induk 20 : " << Q->info << endl;
    Q = findBefore(L, L.first);
    if (Q == Nil)
    {
        cout << "Induk 10 ada di awal list, tidak ada induk sebelumnya" << endl;
    }
    B = findBeforeAnak(P->lanak, 103, A);
    cout << "Anak sebelum anak 103 : " << B->info << endl;
    cout << endl;

    cout << "=== DELETE ANAK ===" << endl;
    P = findElm(L, 10);
    delFirstAnak(P->lanak, A);
    cout << "Anak yang dihapus dengan delFirstAnak : " << A->info << endl;
    dealokasiAnak(A);
    delAfterAnak(P->lanak, A, P->lanak.first);
    cout << "Anak yang dihapus dengan delAfterAnak : " << A->info << endl;
    dealokasiAnak(A);
    Q = findElm(L, 20);
    delLastAnak(Q->lanak, A);
    cout << "Anak yang dihapus dengan delLastAnak : " << A->info << endl;
    dealokasiAnak(A);
    delPAnak(Q->lanak, 202);
    cout << "Anak 202 dihapus dengan delPAnak" << endl;
    printInfo(L);
    cout << endl;

    cout << "=== DELETE INDUK ===" << endl;
    delFirst(L, P);
    cout << "Induk yang dihapus dengan delFirst : " << P->info << endl;
    dealokasi(P);
    delLast(L, P);
    cout << "Induk yang dihapus dengan delLast : " << P->info << endl;
    dealokasi(P);
    Q = findElm(L, 20);
    delAfter(L, P, Q);
    cout << "Induk yang dihapus dengan delAfter : " << P->info << endl;
    dealokasi(P);
    delP(L, 30);
    cout << "Induk 30 dihapus dengan delP" << endl;
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;
    cout << endl;

    cout << "=== DELETE ALL ===" << endl;
    delAll(L);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl;

    return 0;
}
```

### Output Unguided 1 :

##### Output 1
![Output 1 Unguided 1](../../assets/output-1-unguided-1.webp)

##### Output 2
![Output 2 Unguided 1](../../assets/output-2-unguided-1.webp)


Header saya ikuti dari modul dengan tiga penyesuaian supaya bisa dikompilasi di C++: tipe boolean saya ganti menjadi bool, tipe list pada printInfo dan nbList saya ganti menjadi listinduk, dan info pada elemen induk saya tulis sebagai infotypeinduk. Induk dan anak sama-sama berupa doubly linked list dengan pointer first dan last. Karena list anak dimiliki oleh induk, fungsi untuk anak menerima P->lanak dari induk yang sudah dicari dengan findElm. Fungsi delete induk (delFirst, delLast, delAfter) mengosongkan list anak lebih dulu, sesuai modul yang menyebut anak ikut dihapus. Fungsi delP mencari elemen berdasarkan info lalu memakai salah satu dari ketiganya. printInfo mencetak tiap induk beserta anak-anaknya. main memanggil semua fungsi di header dan dibagi menjadi beberapa bagian: insert induk, insert anak, hitung dan cetak, pencarian, delete anak, delete induk, dan delAll.

### 2. Buatlah ADT Multi Linked list di dalam file circularlist.h dengan ketentuan berikut: infotype adalah mahasiswa (nama: string, nim: string, jenis_kelamin: char, ipk: float), address adalah pointer ke ElmList, ElmList berisi info dan next, dan List berisi First. Terdapat 11 fungsi/prosedur: CreateList, alokasi, dealokasi, insertFirst, insertAfter, insertLast, deleteFirst, deleteAfter, deleteLast, findElm (mencari berdasarkan nim, mengembalikan NIL jika tidak ditemukan), dan printInfo. Buat implementasinya di circularlist.cpp, tambahkan fungsi createData pada main.cpp, lalu coba hasil implementasi ADT dengan main.cpp dari modul.

**circularlist.h**

```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

#define Nil NULL

struct mahasiswa
{
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList
{
    infotype info;
    address next;
};

struct List
{
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

**circularlist.cpp**

```C++
#include "circularlist.h"

void createList(List &L)
{
    L.First = Nil;
}

address alokasi(infotype x)
{
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P)
{
    if (P != Nil)
    {
        delete P;
        P = Nil;
    }
}

void insertFirst(List &L, address P)
{
    if (L.First == Nil)
    {
        L.First = P;
        P->next = P;
    }
    else
    {
        address last = L.First;
        while (last->next != L.First)
        {
            last = last->next;
        }
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P)
{
    if (L.First != Nil && Prec != Nil)
    {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P)
{
    if (L.First == Nil)
    {
        L.First = P;
        P->next = P;
    }
    else
    {
        address last = L.First;
        while (last->next != L.First)
        {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P)
{
    P = Nil;
    if (L.First != Nil)
    {
        P = L.First;
        if (P->next == P)
        {
            L.First = Nil;
        }
        else
        {
            address last = L.First;
            while (last->next != L.First)
            {
                last = last->next;
            }
            L.First = P->next;
            last->next = L.First;
        }
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P)
{
    P = Nil;
    if (L.First != Nil && Prec != Nil && Prec->next != Prec)
    {
        P = Prec->next;
        if (P == L.First)
        {
            L.First = P->next;
        }
        Prec->next = P->next;
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P)
{
    P = Nil;
    if (L.First != Nil)
    {
        if (L.First->next == L.First)
        {
            P = L.First;
            L.First = Nil;
        }
        else
        {
            address sebelum = L.First;
            while (sebelum->next->next != L.First)
            {
                sebelum = sebelum->next;
            }
            P = sebelum->next;
            sebelum->next = L.First;
        }
        P->next = Nil;
    }
}

address findElm(List L, infotype x)
{
    address P = L.First;
    if (P != Nil)
    {
        do
        {
            if (P->info.nim == x.nim)
            {
                return P;
            }
            P = P->next;
        } while (P != L.First);
    }
    return Nil;
}

void printInfo(List L)
{
    if (L.First == Nil)
    {
        cout << "List kosong" << endl;
    }
    else
    {
        address P = L.First;
        do
        {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM  : " << P->info.nim << endl;
            cout << "L/P  : " << P->info.jenis_kelamin << endl;
            cout << "IPK  : " << P->info.ipk << endl;
            cout << endl;
            P = P->next;
        } while (P != L.First);
    }
}
```

**main.cpp**

```C++
#include "circularlist.h"

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);
    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    printInfo(L);

    cout << "coba find" << endl;
    x.nim = "05";
    P1 = findElm(L, x);
    if (P1 != Nil)
    {
        cout << "NIM 05 ditemukan atas nama " << P1->info.nama << endl;
    }
    x.nim = "99";
    P1 = findElm(L, x);
    if (P1 == Nil)
    {
        cout << "NIM 99 tidak ditemukan" << endl;
    }
    cout << endl;

    cout << "coba delete first, last, dan after" << endl;
    deleteFirst(L, P1);
    cout << "Data yang dihapus dengan deleteFirst : " << P1->info.nama << endl;
    dealokasi(P1);
    deleteLast(L, P1);
    cout << "Data yang dihapus dengan deleteLast : " << P1->info.nama << endl;
    dealokasi(P1);
    x.nim = "04";
    P1 = findElm(L, x);
    deleteAfter(L, P1, P2);
    cout << "Data yang dihapus dengan deleteAfter : " << P2->info.nama << endl;
    dealokasi(P2);
    cout << endl;
    printInfo(L);

    cout << "coba hapus semua data" << endl;
    while (L.First != Nil)
    {
        deleteFirst(L, P1);
        dealokasi(P1);
    }
    printInfo(L);

    return 0;
}
```

### Output Unguided 2 :

##### Output 1
![Output 1 Unguided 2](../../assets/output-1-unguided-2.webp)

##### Output 2
![Output 2 Unguided 2](../../assets/output-2-unguided-2.png)


List yang saya buat adalah circular singly linked list: tiap node hanya punya next, dan next node terakhir menunjuk ke First. Nama fungsi pertama saya tulis createList (huruf c kecil) karena main dari modul memanggilnya dengan nama itu. Untuk menemukan node terakhir, fungsi insert dan delete berjalan dari First sampai bertemu node yang next-nya adalah First. Kasus list kosong dan list satu node saya tangani terpisah. Fungsi findElm dan printInfo memakai perulangan do-while yang berhenti saat pointer kembali ke First. main berisi kode dari modul (createData serta insert first, last, dan after), lalu saya tambah pengujian findElm, deleteFirst, deleteLast, deleteAfter, dan penghapusan semua data supaya seluruh fungsi tampil di output.

## Kesimpulan
Dari modul ini saya belajar bahwa multi linked list terdiri dari dua tingkat list: setiap elemen induk membawa list anaknya sendiri. Karena itu insert dan delete anak selalu dimulai dengan mencari induknya, dan menghapus induk berarti menghapus anak-anaknya juga. Pada soal pertama, bagian yang paling perlu ketelitian adalah delete induk, karena anak harus dibebaskan lebih dulu supaya memorinya tidak tertinggal.

Pada soal kedua, saya melihat bahwa circular linked list tidak punya ujung NULL, jadi setiap penelusuran harus berhenti saat pointer kembali ke First. Setiap insert dan delete juga harus menjaga node terakhir tetap menunjuk ke node pertama, termasuk saat list hanya berisi satu node. Kedua soal dikerjakan dengan ADT (file .h, file .cpp, dan main), sehingga deklarasi, isi fungsi, dan pemakaiannya terpisah dengan jelas.

## Referensi
[1] Fitra, M. R. A., Effendi, A. A. S., & Ramadhani, F. (2025). "Implementasi Python dalam Pengolahan Data Pribadi Mahasiswa Ilmu Komputer Angkatan 23 pada Universitas Negeri Medan Menggunakan Struktur Data Linked List". JATI (Jurnal Mahasiswa Teknik Informatika), 9(1), 51-58. Diakses pada 8 Desember 2026 melalui https://ejournal.itn.ac.id/jati/article/view/12164.
<br>[2] Setiyawan, R. D., Hermawan, D., Abdillah, A. F., Mujayanah, A., & Vindua, R. (2024). "Penggunaan Struktur Data Stack dalam Pemrograman C++ dengan Pendekatan Array dan Linked List". JUTECH, 5(2), 484-498. Diakses pada 8 Desember 2026 melalui https://jurnal.stkippersada.ac.id/jurnal/index.php/jutech/article/view/4263.
<br>[3] Programiz. "Circular Linked List". Diakses pada 8 Desember 2026 melalui https://www.programiz.com/dsa/circular-linked-list.
