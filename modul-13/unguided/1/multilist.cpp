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