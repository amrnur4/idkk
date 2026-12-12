#include "header.h"

// =========================================================================
// A. OPERASI PRIMITIF SINGLY LINKED LIST (INVENTORY)
// =========================================================================

void createListInventory(ListInventory &L_Inv) {
    L_Inv.first = NULL;
}

adrItem alokasiItem(int id, string nama, string tipe, int at, int df, int mg) {
    adrItem P = new ElmSLL;
    P->info.idItem = id;
    P->info.namaItem = nama;
    P->info.tipe = tipe;
    P->info.bonusAT = at;
    P->info.bonusDF = df;
    P->info.bonusMagic = mg;
    P->info.isEquipped = false;
    P->next = NULL;
    return P;
}

void insertLastItem(ListInventory &L_Inv, adrItem P) {
    if (L_Inv.first == NULL) {
        L_Inv.first = P;
    } else {
        adrItem Q = L_Inv.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrItem findItemByID(ListInventory L_Inv, int id) {
    adrItem P = L_Inv.first;
    while (P != NULL) {
        if (P->info.idItem == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void deleteItemByID(ListInventory &L_Inv, int id) {
    if (L_Inv.first == NULL) return;

    adrItem P = L_Inv.first;
    adrItem prev = NULL;

    while (P != NULL && P->info.idItem != id) {
        prev = P;
        P = P->next;
    }

    if (P != NULL) {
        if (prev == NULL) {
            L_Inv.first = P->next;
        } else {
            prev->next = P->next;
        }
        delete P;
    }
}

