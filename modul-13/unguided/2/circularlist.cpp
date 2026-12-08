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