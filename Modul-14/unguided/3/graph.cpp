
#include "graph.h"
#include <queue>

using namespace std;

// Membuat graph kosong
void CreateGraph(Graph &G) {
    G.first = NULL;
}

// Menambahkan node baru
void InsertNode(Graph &G, infoGraph X) {
    adrNode P = new ElmNode;

    P->info = X;
    P->visited = 0;
    P->firstEdge = NULL;
    P->Next = NULL;

    if (G.first == NULL) {
        G.first = P;
    } else {
        adrNode Q = G.first;

        while (Q->Next != NULL) {
            Q = Q->Next;
        }

        Q->Next = P;
    }
}

// Mencari node berdasarkan informasi
adrNode FindNode(Graph G, infoGraph X) {
    adrNode P = G.first;

    while (P != NULL) {
        if (P->info == X) {
            return P;
        }

        P = P->Next;
    }

    return NULL;
}

// Menghubungkan dua node
void ConnectNode(adrNode N1, adrNode N2) {
    if (N1 == NULL || N2 == NULL) {
        cout << "Node tidak ditemukan!" << endl;
        return;
    }

    // Edge N1 ke N2
    adrEdge E1 = new ElmEdge;
    E1->Node = N2;
    E1->Next = NULL;

    if (N1->firstEdge == NULL) {
        N1->firstEdge = E1;
    } else {
        adrEdge Q = N1->firstEdge;

        while (Q->Next != NULL) {
            Q = Q->Next;
        }

        Q->Next = E1;
    }

    // Edge N2 ke N1
    adrEdge E2 = new ElmEdge;
    E2->Node = N1;
    E2->Next = NULL;

    if (N2->firstEdge == NULL) {
        N2->firstEdge = E2;
    } else {
        adrEdge Q = N2->firstEdge;

        while (Q->Next != NULL) {
            Q = Q->Next;
        }

        Q->Next = E2;
    }
}

// Menampilkan adjacency list
void PrintInfoGraph(Graph G) {
    adrNode P = G.first;

    while (P != NULL) {
        cout << "Node " << P->info << " -> ";

        adrEdge E = P->firstEdge;

        while (E != NULL) {
            cout << E->Node->info << " ";
            E = E->Next;
        }

        cout << endl;
        P = P->Next;
    }
}

// Mengatur ulang status visited
void ResetVisited(Graph G) {
    adrNode P = G.first;

    while (P != NULL) {
        P->visited = 0;
        P = P->Next;
    }
}

// Menampilkan hasil penelusuran BFS
void PrintBFS(Graph G, adrNode N) {
    if (N == NULL) {
        cout << "Node awal tidak ditemukan!" << endl;
        return;
    }

    ResetVisited(G);

    queue<adrNode> Q;

    // Memasukkan node awal ke queue
    Q.push(N);
    N->visited = 1;

    cout << "BFS : ";

    while (!Q.empty()) {
        adrNode P = Q.front();
        Q.pop();

        cout << P->info << " ";

        // Memeriksa seluruh tetangga node
        adrEdge E = P->firstEdge;

        while (E != NULL) {
            if (E->Node->visited == 0) {
                E->Node->visited = 1;
                Q.push(E->Node);
            }

            E = E->Next;
        }
    }

    cout << endl;
}
