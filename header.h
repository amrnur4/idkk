#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// ==================== STRUKTUR DATA SLL (SHARED INVENTORY) ====================
struct Item {
    int idItem;
    string namaItem;
    string tipe;        // "Weapon" atau "Armor"
    int bonusAT;
    int bonusDF;
    int bonusMagic;
    bool isEquipped;
};

typedef struct ElmSLL* adrItem;

struct ElmSLL {
    Item info;
    adrItem next;
};

struct ListInventory {
    adrItem first;
};
