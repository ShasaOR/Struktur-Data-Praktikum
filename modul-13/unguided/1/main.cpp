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