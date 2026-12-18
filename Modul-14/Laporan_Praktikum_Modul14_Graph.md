# <h1 align="center">Laporan Praktikum Modul 14 - Graph</h1>
<p align="center">Shasa Olivia Rose - 109082500207</p>

## Dasar Teori

Graph adalah struktur data non-linear yang tersusun dari himpunan tidak kosong *node* (*vertex*) dan *edge* (garis penghubung antar node)[1]. Secara matematis graph ditulis sebagai G = (V, E), dengan V adalah himpunan node dan E adalah himpunan edge. Dalam kehidupan nyata, graph dipakai untuk memodelkan hubungan antar objek, misalnya peta jalan, jaringan komputer, dan sistem informasi geografis, sehingga kecepatan serta ketepatan penelusurannya sangat memengaruhi kualitas keputusan sebuah sistem[2].

### A. Jenis-Jenis Graph<br/>
Berdasarkan ada tidaknya arah pada edge, graph dibedakan menjadi dua jenis.
#### 1. Graph Berarah (*Directed Graph*)
Pada graph berarah, setiap edge memiliki arah yang menunjukkan ke node mana sebuah node dihubungkan. Jika node A terhubung ke node B, belum tentu node B terhubung ke node A[1]. Salah satu penerapannya adalah *topological sort*, yaitu mengurutkan elemen yang memiliki keterurutan parsial (misalnya mata kuliah dengan *prerequisite*) menjadi urutan linear[1].
#### 2. Graph Tidak Berarah (*Undirected Graph*)
Pada graph tidak berarah, edge tidak memiliki arah. Bila node A terhubung dengan node B, otomatis B juga terhubung dengan A, sehingga terbentuk hubungan dua arah[1]. Dua node dikatakan bertetangga jika keduanya dihubungkan langsung oleh sebuah edge[1]. Edge juga dapat diberi bobot, misalnya untuk menyatakan jarak atau biaya transportasi[1].
#### 3. Istilah Penting
*Node/vertex* adalah simpul yang menyimpan informasi, *edge* adalah sisi penghubung antar simpul, dan *adjacency* (ketetanggaan) adalah keterhubungan langsung antar dua simpul. Informasi ketetanggaan inilah yang dipakai dalam berbagai proses seperti pencarian lintasan terpendek dan penelusuran graph[1].

### B. Representasi Graph<br/>
Graph dapat direpresentasikan dengan matriks ketetanggaan (*adjacency matrix*), yaitu matriks n x n dengan n adalah jumlah node, atau dengan *multi linked list*[1].
#### 1. Array 2 Dimensi (*Adjacency Matrix*)
Setiap sel matriks bernilai 1 jika kedua node bertetangga dan 0 jika tidak[1]. Representasi ini mudah dibuat, tetapi ukurannya tetap n x n sehingga kurang hemat untuk graph dengan sedikit edge.
#### 2. Multi Linked List (*Adjacency List*)
Setiap node induk menyimpan informasi node beserta pointer ke list edge-nya, sedangkan setiap node anak (edge) menyimpan alamat node tujuan[1]. Karena memakai list dan pointer, representasi ini bersifat dinamis sehingga data node dan edge dapat bertambah atau berkurang saat program berjalan[1]. Pada praktikum ini struktur datanya terdiri dari `ElmNode` (info, visited, firstEdge, Next), `ElmEdge` (Node, Next), dan `Graph` (first).
#### 3. Primitif ADT Graph
Primitif yang digunakan antara lain `CreateGraph` (membuat graph kosong), `InsertNode` (menambah node), `FindNode` (mencari node), `ConnectNode` (menghubungkan dua node), `DisconnectNode` (memutus hubungan), `DeleteNode` (menghapus node), dan `PrintInfoGraph` (menampilkan graph).

### C. Penelusuran Graph (*Graph Traversal*)<br/>
Penelusuran graph adalah proses mengunjungi setiap node dalam graph secara sistematis. Agar sebuah node tidak dikunjungi berulang kali, setiap node diberi penanda `visited`[1].
#### 1. Breadth First Search (BFS)
BFS mengunjungi node awal (depth 0), kemudian seluruh node pada depth 1, depth 2, dan seterusnya, level demi level dari kiri ke kanan[1]. Algoritma ini memakai struktur data *queue* (FIFO) untuk mengatur urutan kunjungan[3]. BFS menjamin lintasan dengan jumlah langkah paling sedikit pada graph tidak berbobot[2][3], dengan kompleksitas waktu O(V+E) pada representasi adjacency list[2].
#### 2. Depth First Search (DFS)
DFS mengunjungi node awal lalu menelusuri satu jalur sedalam mungkin, kemudian kembali (*backtrack*) untuk menelusuri jalur lain[1]. DFS dapat diimplementasikan dengan *stack* atau secara rekursif[1]. Dibandingkan BFS, DFS tidak perlu menyimpan seluruh node pada satu level sekaligus sehingga kebutuhan memorinya cenderung lebih ringan pada graph yang lebar[4].

## Guided 

Program guided membangun graph **tidak berarah** dengan 6 node (A–F) dan 8 edge menggunakan multi linked list. Kode dibagi menjadi tiga file: `graph.h`, `graph.cpp`, dan `main.cpp`.

### 1. Header ADT Graph (graph.h)

```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode First;
};

void CreateGraph(Graph &G);
adrNode AlokasiNode(infoGraph data);
adrEdge AlokasiEdge(adrNode nodeTujuan);
void InsertNode(Graph &G, infoGraph data);
adrNode FindNode(Graph G, infoGraph data);
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2);
void DisconnectNode(adrNode Node1, adrNode Node2);
void DeleteNode(Graph &G, infoGraph X);
void PrintInfoGraph(Graph G);
void ResetVisited(Graph &G);
void PrintBFS(Graph G, infoGraph StartInfo);
void PrintDFS(Graph G, infoGraph StartInfo);

#endif
```
File ini berisi deklarasi tipe data dan primitif ADT Graph. `infoGraph` bertipe `char`, `ElmNode` menyimpan `info`, penanda `visited`, pointer `firstEdge` ke list edge, dan pointer `Next` ke node berikutnya. `ElmEdge` menyimpan alamat node tujuan (`Node`) dan pointer `Next` ke edge berikutnya, sedangkan `Graph` hanya menyimpan alamat node pertama (`First`). Selain primitif dasar, terdapat `DisconnectNode`, `DeleteNode`, `ResetVisited`, serta `PrintBFS` dan `PrintDFS` untuk penelusuran graph.

### 2. Implementasi ADT Graph (graph.cpp)

```C++
#include "graph.h"
#include <iostream>
#include <queue> //library queue untuk BFS
#include <stack> //library stack untuk DFS

using namespace std;

// prosedur untuk mengeset first dari graph sebagai NULL
void CreateGraph(Graph &G)
{
    G.First = NULL;
}

// alokasi Node baru
adrNode AlokasiNode(infoGraph data)
{
    adrNode nodeBaru = new ElmNode;
    nodeBaru->info = data;
    nodeBaru->visited = 0; // isinya 0/1
    nodeBaru->firstEdge = NULL;
    nodeBaru->Next = NULL;
    return nodeBaru;
}

// alokasi Edge baru
adrEdge AlokasiEdge(adrNode nodeTujuan)
{
    adrEdge edgeBaru = new ElmEdge;
    edgeBaru->Node = nodeTujuan;
    edgeBaru->Next = NULL;
    return edgeBaru;
}

// Menambahkan Node ke dalam Graph
void InsertNode(Graph &G, infoGraph data)
{
    adrNode nodeBaru = AlokasiNode(data);
    if (G.First == NULL)
    {
        G.First = nodeBaru;
    }
    else
    {
        // konsepnya insert last
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != NULL)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeBaru;
    }
}

// function untuk mencari alamat Node berdasarkan infonya
adrNode FindNode(Graph G, infoGraph data)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        if (nodeBantu->info == data)
        {
            return nodeBantu;
        }
        nodeBantu = nodeBantu->Next;
    }
    return NULL;
}

// prosedur untuk menghubungkan dua Node (Undirected Graph)
void ConnectNode(Graph &G, infoGraph info1, infoGraph info2)
{
    adrNode node1 = FindNode(G, info1);
    adrNode node2 = FindNode(G, info2);

    if (node1 != NULL && node2 != NULL)
    {
        // Hubungkan node1 ke node2
        adrEdge Edge1 = AlokasiEdge(node2);
        Edge1->Next = node1->firstEdge; // Insert First pada list edge
        node1->firstEdge = Edge1;

        // Hubungkan node2 ke node1 (Karena Undirected/Bolak-balik)
        adrEdge Edge2 = AlokasiEdge(node1);
        Edge2->Next = node2->firstEdge;
        node2->firstEdge = Edge2;
    }
    else
    {
        cout << "Node tidak ditemukan!" << endl;
    }
}

// prosedur untuk memutuskan hubungan dua node
void DisconnectNode(adrNode node1, adrNode node2)
{
    if (node1 != NULL && node2 != NULL)
    {
        adrEdge edgeBantu = node1->firstEdge;
        adrEdge PrevE = NULL;

        // Cari edge yang mengarah ke node2 di dalam list milik node1
        while (edgeBantu != NULL && edgeBantu->Node != node2)
        {
            PrevE = edgeBantu;
            edgeBantu = edgeBantu->Next;
        }

        if (edgeBantu != NULL)
        { // jika Edge ditemukan
            if (PrevE == NULL)
            {
                // Hapus edge pertama
                node1->firstEdge = edgeBantu->Next;
            }
            else
            {
                // Hapus edge di tengah/akhir
                PrevE->Next = edgeBantu->Next;
            }
            delete edgeBantu;
        }
    }
}

// prosedur untuk menghapus Node X beserta semua edge yang berhubungan dengannya
void DeleteNode(Graph &G, infoGraph X)
{
    // 1. Cari Node yang akan dihapus (nodeHapus)
    adrNode nodeHapus = FindNode(G, X);
    if (nodeHapus == NULL)
    {
        cout << "Node tidak ditemukan." << endl;
        return;
    }

    // 2. Hapus semua Edge yang MENGARAH ke nodeHapus (Incoming Edges)
    // cek setiap node di graph, apakah punya edge ke nodeHapus
    adrNode nodeLainnya = G.First;
    while (nodeLainnya != NULL)
    {
        DisconnectNode(nodeLainnya, nodeHapus); // putus hubungan nodeLainnya ke nodeHapus
        nodeLainnya = nodeLainnya->Next;
    }

    // 3. Hapus semua Edge yang KELUAR dari nodeHapus (Outgoing Edges)
    // Deallokasi list edge milik nodeHapus
    adrEdge edgeBantu = nodeHapus->firstEdge;
    while (edgeBantu != NULL)
    {
        adrEdge tempE = edgeBantu;
        edgeBantu = edgeBantu->Next;
        delete tempE;
    }
    nodeHapus->firstEdge = NULL;

    // 4. Hapus nodeHapus dari List Utama Graph
    if (G.First == nodeHapus)
    {
        // jika nodeHapus di awal
        G.First = nodeHapus->Next;
    }
    else
    {
        // jika nodeHapus di tengah/akhir
        adrNode nodeBantu = G.First;
        while (nodeBantu->Next != nodeHapus)
        {
            nodeBantu = nodeBantu->Next;
        }
        nodeBantu->Next = nodeHapus->Next;
    }

    // 5. delete nodeHapus
    delete nodeHapus;
}

// Menampilkan isi Graph (Adjacency List)
void PrintInfoGraph(Graph G)
{
    adrNode nodeBantu = G.First;
    while (nodeBantu != NULL)
    {
        cout << "Node " << nodeBantu->info << " terhubung ke: ";
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            cout << edgeBantu->Node->info << " "; // Akses info dari node tujuan
            edgeBantu = edgeBantu->Next;
        }
        cout << endl;
        nodeBantu = nodeBantu->Next;
    }
}

// Reset status visited sebelum traversal
void ResetVisited(Graph &G)
{
    adrNode nodeReset = G.First;
    while (nodeReset != NULL)
    {
        nodeReset->visited = 0;
        nodeReset = nodeReset->Next;
    }
}

// traversal Breadth First Search / BFS (Menggunakan Queue)
void PrintBFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    queue<adrNode> Qyu;

    // Enqueue start
    Qyu.push(StartNode);
    StartNode->visited = 1;

    cout << "BFS Traversal: ";
    while (!Qyu.empty())
    {
        adrNode nodeBantu = Qyu.front();
        Qyu.pop();
        cout << nodeBantu->info << " - ";

        // Cek semua tetangga atau edge nya
        adrEdge edgeBantu = nodeBantu->firstEdge;
        while (edgeBantu != NULL)
        {
            if (edgeBantu->Node->visited == 0)
            {
                edgeBantu->Node->visited = 1;
                Qyu.push(edgeBantu->Node);
            }
            edgeBantu = edgeBantu->Next;
        }
    }
    cout << endl;
}

// Traversal Depth First Search / DFS (Menggunakan Stack)
void PrintDFS(Graph G, infoGraph StartInfo)
{
    ResetVisited(G);
    adrNode StartNode = FindNode(G, StartInfo);

    if (StartNode == NULL)
        return;

    stack<adrNode> Stak;

    Stak.push(StartNode);

    cout << "DFS Traversal: ";
    while (!Stak.empty())
    {
        adrNode nodeBantu = Stak.top();
        Stak.pop();

        if (nodeBantu->visited == 0)
        {
            nodeBantu->visited = 1;
            cout << nodeBantu->info << " - ";

            // masukkan tetangga ke stack
            adrEdge edgeBantu = nodeBantu->firstEdge;
            while (edgeBantu != NULL)
            {
                if (edgeBantu->Node->visited == 0)
                {
                    Stak.push(edgeBantu->Node);
                }
                edgeBantu = edgeBantu->Next;
            }
        }
    }
    cout << endl;
}
```
`CreateGraph` mengosongkan graph dengan `First = NULL`, sedangkan `AlokasiNode` dan `AlokasiEdge` membuat elemen baru dengan `new`. `InsertNode` menambah node secara *insert last*, dan `FindNode` mencari alamat node berdasarkan info-nya. `ConnectNode` membuat dua edge sekaligus (node1 ke node2 dan sebaliknya) karena graph tidak berarah, dengan edge disisipkan di awal list (*insert first*). Akibatnya urutan tetangga yang tercetak terbalik dari urutan penghubungannya. `DisconnectNode` menghapus satu edge dari list edge sebuah node, dan `DeleteNode` menghapus semua edge yang menuju dan keluar dari node tersebut sebelum node itu sendiri dilepas dari list utama lalu di-`delete`. `PrintBFS` memakai `queue` dan menandai node sebagai *visited* saat dimasukkan ke antrian, sedangkan `PrintDFS` memakai `stack` dan menandai node saat di-*pop*. Sebelum penelusuran, `ResetVisited` mengembalikan semua penanda ke 0.

### 3. Program Utama (main.cpp)

```C++
#include "graph.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

int main()
{
    Graph G;
    CreateGraph(G);

    InsertNode(G, 'A');
    InsertNode(G, 'B');
    InsertNode(G, 'C');
    InsertNode(G, 'D');
    InsertNode(G, 'E');
    InsertNode(G, 'F');

    // Hubungkan antar node
    ConnectNode(G, 'A', 'B');
    ConnectNode(G, 'A', 'D');
    ConnectNode(G, 'B', 'C');
    ConnectNode(G, 'D', 'C');
    ConnectNode(G, 'B', 'E');
    ConnectNode(G, 'C', 'E');
    ConnectNode(G, 'C', 'F');
    ConnectNode(G, 'E', 'F');

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ==" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    cout << endl;

    cout << "=== HAPUS NODE E ===" << endl;
    DeleteNode(G, 'E');
    if (FindNode(G, 'E') == NULL)
    {
        cout << "Node E berhasil terhapus" << endl;
    }
    else
    {
        cout << "Node E tidak berhasil terhapus" << endl;
    }
    cout << endl;

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);
    cout << endl;

    cout << "=== HASIL TRAVERSAL ===" << endl;
    PrintBFS(G, 'A');
    PrintDFS(G, 'A');
    return 0;
}
```
Program membuat node A–F, menghubungkannya, lalu mencetak adjacency list, hasil BFS dan DFS dari node A, menghapus node E, dan mencetak ulang graph beserta penelusurannya. Hasil eksekusi:

```
=== REPRESENTASI ADJACENCY LIST ===
Node A terhubung ke: D B 
Node B terhubung ke: E C A 
Node C terhubung ke: F E D B 
Node D terhubung ke: C A 
Node E terhubung ke: F C B 
Node F terhubung ke: E C 

=== HASIL TRAVERSAL ==
BFS Traversal: A - D - B - C - E - F - 
DFS Traversal: A - B - C - D - E - F - 

=== HAPUS NODE E ===
Node E berhasil terhapus

=== REPRESENTASI ADJACENCY LIST ===
Node A terhubung ke: D B 
Node B terhubung ke: C A 
Node C terhubung ke: F D B 
Node D terhubung ke: C A 
Node F terhubung ke: C 

=== HASIL TRAVERSAL ===
BFS Traversal: A - D - B - C - F - 
DFS Traversal: A - B - C - D - F - 
```
Karena edge disisipkan di awal list, node A terhubung ke "D B" (D lebih dulu muncul). BFS dari A mengunjungi tetangga A (D, B) lebih dulu, baru C, E, lalu F, sehingga hasilnya A-D-B-C-E-F. Pada DFS, tetangga dimasukkan ke stack sehingga B (yang terakhir dimasukkan) di-*pop* lebih dulu: A, B, C, D, E, F. Setelah node E dihapus, semua edge yang menuju E ikut hilang dari list node lain (B, C, dan F), dan penelusuran hanya melewati node yang tersisa.

## Unguided 

Graph yang digunakan pada soal unguided adalah graph tidak berarah berikut (Gambar 14-14 pada modul):

```mermaid
graph TD
    A --- B
    A --- C
    B --- D
    B --- E
    C --- F
    C --- G
    D --- H
    E --- H
    F --- H
    G --- H
```

### 1. Buatlah ADT Graph tidak berarah file "graph.h" dengan primitif CreateGraph, InsertNode, ConnectNode, dan PrintInfoGraph. Buatlah implementasinya pada file "graph.cpp" dan cobalah hasil implementasi ADT pada file "main.cpp".

**graph.h**
```C++
#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>

using namespace std;

typedef char infoGraph;
typedef struct ElmNode *adrNode;
typedef struct ElmEdge *adrEdge;

struct ElmNode {
    infoGraph info;
    int visited;
    adrEdge firstEdge;
    adrNode Next;
};

struct ElmEdge {
    adrNode Node;
    adrEdge Next;
};

struct Graph {
    adrNode first;
};

void CreateGraph(Graph &G);
void InsertNode(Graph &G, infoGraph X);
void ConnectNode(adrNode N1, adrNode N2);
void PrintInfoGraph(Graph G);

// fungsi bantu
adrNode FindNode(Graph G, infoGraph X);

#endif
```
**graph.cpp**
```C++
#include "graph.h"

// membuat graph kosong
void CreateGraph(Graph &G)
{
    G.first = NULL;
}

// menambah node baru di akhir list node (insert last)
void InsertNode(Graph &G, infoGraph X)
{
    adrNode P = new ElmNode;
    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL)
    {
        G.first = P;
    }
    else
    {
        adrNode Q = G.first;
        while (Q->Next != NULL)
        {
            Q = Q->Next;
        }
        Q->Next = P;
    }
}

// mencari node berdasarkan info
adrNode FindNode(Graph G, infoGraph X)
{
    adrNode P = G.first;
    while (P != NULL)
    {
        if (P->info == X)
        {
            return P;
        }
        P = P->Next;
    }
    return NULL;
}

// menghubungkan dua node (graph tidak berarah -> edge dibuat dua arah)
void ConnectNode(adrNode N1, adrNode N2)
{
    if (N1 == NULL || N2 == NULL)
    {
        cout << "Node tidak ditemukan!" << endl;
        return;
    }

    // edge N1 -> N2 (insert last)
    adrEdge E1 = new ElmEdge;
    E1->Node = N2;
    E1->Next = NULL;
    if (N1->firstEdge == NULL)
    {
        N1->firstEdge = E1;
    }
    else
    {
        adrEdge Q = N1->firstEdge;
        while (Q->Next != NULL)
        {
            Q = Q->Next;
        }
        Q->Next = E1;
    }

    // edge N2 -> N1 (insert last)
    adrEdge E2 = new ElmEdge;
    E2->Node = N1;
    E2->Next = NULL;
    if (N2->firstEdge == NULL)
    {
        N2->firstEdge = E2;
    }
    else
    {
        adrEdge Q = N2->firstEdge;
        while (Q->Next != NULL)
        {
            Q = Q->Next;
        }
        Q->Next = E2;
    }
}

// menampilkan graph dalam bentuk adjacency list
void PrintInfoGraph(Graph G)
{
    adrNode P = G.first;
    while (P != NULL)
    {
        cout << "Node " << P->info << " -> ";
        adrEdge E = P->firstEdge;
        while (E != NULL)
        {
            cout << E->Node->info << " ";
            E = E->Next;
        }
        cout << endl;
        P = P->Next;
    }
}
```
**main.cpp**
```C++
#include "graph.h"

int main()
{
    Graph G;
    CreateGraph(G);

    // membuat node A - H
    for (char c = 'A'; c <= 'H'; c++)
    {
        InsertNode(G, c);
    }

    // menghubungkan node sesuai Gambar 14-14
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'B'));
    ConnectNode(FindNode(G, 'A'), FindNode(G, 'C'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'D'));
    ConnectNode(FindNode(G, 'B'), FindNode(G, 'E'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'F'));
    ConnectNode(FindNode(G, 'C'), FindNode(G, 'G'));
    ConnectNode(FindNode(G, 'D'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'E'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'F'), FindNode(G, 'H'));
    ConnectNode(FindNode(G, 'G'), FindNode(G, 'H'));

    cout << "=== REPRESENTASI ADJACENCY LIST ===" << endl;
    PrintInfoGraph(G);

    return 0;
}
```
### Output Unguided 1 :

##### Output 1
![Output Unguided 1](assets/output-1.png)

Teks output:
```
=== REPRESENTASI ADJACENCY LIST ===
Node A -> B C 
Node B -> A D E 
Node C -> A F G 
Node D -> B H 
Node E -> B H 
Node F -> C H 
Node G -> C H 
Node H -> D E F G 
```
Pada program ini `graph.h` mengikuti spesifikasi soal: `infoGraph` bertipe `char`, `adrNode` dan `adrEdge` berupa pointer, serta struktur `ElmNode`, `ElmEdge`, dan `Graph`. `InsertNode` menambahkan node di akhir list. `ConnectNode(adrNode N1, adrNode N2)` menerima alamat node dan membuat dua edge (N1 ke N2 dan N2 ke N1) yang disisipkan di akhir list edge (*insert last*) agar urutan tetangga sama dengan urutan penghubungan. Fungsi bantu `FindNode` ditambahkan untuk mendapatkan alamat node dari info-nya. Pada `main.cpp` dibuat node A sampai H lalu dihubungkan sesuai 10 edge pada Gambar 14-14, dan `PrintInfoGraph` menampilkan adjacency list-nya. Hasilnya sesuai gambar, misalnya node H bertetangga dengan D, E, F, dan G.

### 2. Buatlah prosedur untuk menampilkan hasil penelusuran DFS: prosedur PrintDFS (Graph G, adrNode N);

Penambahan pada **graph.h**
```C++
void ResetVisited(Graph G);

// penelusuran graph
void PrintDFS(Graph G, adrNode N);
```
Penambahan pada **graph.cpp**
```C++
// mengembalikan semua status visited menjadi 0
void ResetVisited(Graph G)
{
    adrNode P = G.first;
    while (P != NULL)
    {
        P->visited = 0;
        P = P->Next;
    }
}

// fungsi bantu DFS secara rekursif
void DFSRekursif(adrNode N)
{
    N->visited = 1;
    cout << N->info << " ";

    adrEdge E = N->firstEdge;
    while (E != NULL)
    {
        if (E->Node->visited == 0)
        {
            DFSRekursif(E->Node);
        }
        E = E->Next;
    }
}

// menampilkan hasil penelusuran Depth First Search mulai dari node N
void PrintDFS(Graph G, adrNode N)
{
    if (N == NULL)
    {
        cout << "Node awal tidak ditemukan!" << endl;
        return;
    }
    ResetVisited(G);
    cout << "DFS : ";
    DFSRekursif(N);
    cout << endl;
}
```
Penambahan pada **main.cpp**
```C++
    cout << "=== PENELUSURAN DFS (mulai dari A) ===" << endl;
    PrintDFS(G, FindNode(G, 'A'));
```
### Output Unguided 2 :

##### Output 1
![Output Unguided 2](assets/output-2.png)

Teks output:
```
=== PENELUSURAN DFS (mulai dari A) ===
DFS : A B D H E F C G 
```
`PrintDFS` pertama-tama memanggil `ResetVisited` agar semua node berstatus belum dikunjungi, lalu memanggil fungsi rekursif `DFSRekursif` mulai dari node N. Setiap node yang dikunjungi ditandai `visited = 1`, dicetak, lalu semua tetangganya yang belum dikunjungi ditelusuri secara rekursif sehingga penelusuran masuk sedalam mungkin sebelum kembali (*backtrack*). Runtutan kunjungannya: A (tetangga B, C), lanjut ke B, lalu D, lalu H. Dari H dikunjungi E (semua tetangganya sudah dikunjungi, sehingga kembali ke H), lalu F, dan dari F dikunjungi C, kemudian G. Urutan hasilnya **A B D H E F C G** dan sama dengan contoh pada modul.

### 3. Buatlah prosedur untuk menampilkan hasil penelusuran BFS: prosedur PrintBFS (Graph G, adrNode N);

Penambahan pada **graph.h**
```C++
void PrintBFS(Graph G, adrNode N);
```
Penambahan pada **graph.cpp** (ditambah `#include <queue>` di bagian atas)
```C++
// menampilkan hasil penelusuran Breadth First Search mulai dari node N
void PrintBFS(Graph G, adrNode N)
{
    if (N == NULL)
    {
        cout << "Node awal tidak ditemukan!" << endl;
        return;
    }
    ResetVisited(G);

    queue<adrNode> Q;
    Q.push(N);
    N->visited = 1;

    cout << "BFS : ";
    while (!Q.empty())
    {
        adrNode P = Q.front();
        Q.pop();
        cout << P->info << " ";

        adrEdge E = P->firstEdge;
        while (E != NULL)
        {
            if (E->Node->visited == 0)
            {
                E->Node->visited = 1;
                Q.push(E->Node);
            }
            E = E->Next;
        }
    }
    cout << endl;
}
```
Penambahan pada **main.cpp**
```C++
    cout << "=== PENELUSURAN BFS (mulai dari A) ===" << endl;
    PrintBFS(G, FindNode(G, 'A'));
```
### Output Unguided 3 :

##### Output 1
![Output Unguided 3](assets/output-3.png)

Teks output:
```
=== PENELUSURAN BFS (mulai dari A) ===
BFS : A B C D E F G H 
```
`PrintBFS` memakai `queue` dari STL. Node awal dimasukkan ke antrian dan ditandai `visited`. Selama antrian tidak kosong, node paling depan diambil (`pop`), dicetak, dan semua tetangganya yang belum dikunjungi ditandai lalu dimasukkan ke antrian. Runtutannya: A keluar dan B, C masuk; B keluar dan D, E masuk; C keluar dan F, G masuk; D keluar dan H masuk; selanjutnya E, F, G, dan H keluar berurutan. Hasilnya **A B C D E F G H** (per level: depth 1 = A, depth 2 = B C, depth 3 = D E F G, depth 4 = H) dan sama dengan contoh pada modul.

## Kesimpulan
Pada praktikum ini graph berhasil diimplementasikan sebagai ADT dengan multi linked list (adjacency list) menggunakan pointer, sehingga node dan edge dapat ditambah atau dihapus secara dinamis. Untuk graph tidak berarah, setiap penghubungan dua node harus membuat dua edge (bolak-balik). Penelusuran BFS memakai queue dan mengunjungi node level demi level, sedangkan DFS memakai stack atau rekursi dan menelusuri satu jalur sedalam mungkin sebelum kembali. Penanda `visited` dan `ResetVisited` penting agar tidak ada node yang dikunjungi berulang. Urutan hasil penelusuran juga dipengaruhi oleh urutan edge pada list tetangga (*insert first* dan *insert last*), meskipun graph-nya sama. Hasil BFS (A B C D E F G H) dan DFS (A B D H E F C G) pada graph Gambar 14-14 sesuai dengan contoh pada modul.

## Referensi
[1] Fakultas Informatika, Telkom University. (n.d.). Modul 14 Graph. Modul Praktikum Struktur Data, hlm. 102-111.
<br>[2] Hastuty, A., Zulkifli, Syamsiani S., & Bahri, S. (2026). "Visualisasi Interaktif Algoritma BFS untuk Pencarian Rute Terpendek Berbasis Canvas VCL". JAMASTIKA, 5(2), 219-225. Diakses pada 18 Desember 2026 melalui https://jurnal.unw.ac.id/index.php/jamastika/article/download/5366/3314/26816.
<br>[3] Pratama, R. (2017). "Aplikasi Struktur Data Graf, Queue dan Algoritma Breadth First Search (BFS) pada Pencarian Solusi Labirin". Makalah Matematika Diskrit, Sekolah Teknik Elektro dan Informatika, Institut Teknologi Bandung. Diakses pada 18 Desember 2026 melalui https://informatika.stei.itb.ac.id/~rinaldi.munir/Matdis/2017-2018/Makalah-2017/Makalah-Matdis-2017-087.pdf.
<br>[4] Yansen, S. H. (2025). "Use of BFS and DFS Algorithms for Solving the Rescue Plan Puzzle Toy". Makalah IF2211 Strategi Algoritma, Semester II Tahun 2024/2025, Sekolah Teknik Elektro dan Informatika, Institut Teknologi Bandung. Diakses pada 18 Desember 2026 melalui https://informatika.stei.itb.ac.id/~rinaldi.munir/Stmik/2024-2025/Makalah2025/Makalah-IF2211-Strategi-Algoritma-2025%20(178).pdf.
