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

// ==================== STRUKTUR DATA MLL (PARTY & EQUIPPED GEAR) ====================
// Child: Equipment yang terpasang pada karakter
typedef struct ElmEquip* adrEquip;

struct ElmEquip {
    Item infoEquip;
    adrEquip next;
};

// Parent: Karakter Party
struct Karakter {
    string namaKarakter;
    int baseAT, baseDF, baseMagic;
    int totalAT, totalDF, totalMagic;
    string activeRole;
};

typedef struct ElmKarakter* adrKarakter;

struct ElmKarakter {
    Karakter info;
    adrKarakter next;
    adrEquip firstEquip;
};

struct ListParty {
    adrKarakter first;
};

// ==================== PROTOTIPE PRIMITIF SLL ====================
void createListInventory(ListInventory &L_Inv);
adrItem alokasiItem(int id, string nama, string tipe, int at, int df, int mg);
void insertLastItem(ListInventory &L_Inv, adrItem P);
adrItem findItemByID(ListInventory L_Inv, int id);
void deleteItemByID(ListInventory &L_Inv, int id);

// ==================== PROTOTIPE PRIMITIF MLL ====================
void createListParty(ListParty &L_Party);
adrKarakter alokasiKarakter(string nama, int at, int df, int mg);
adrEquip alokasiEquip(Item dataItem);
void insertLastKarakter(ListParty &L_Party, adrKarakter P);
void insertLastEquip(adrKarakter P, adrEquip Q);
void deleteEquipByID(adrKarakter P, int idItem);
adrKarakter findKarakter(ListParty L_Party, string nama);

// ==================== PROTOTIPE SUBPROGRAM UTAMA MEKANIK ====================
void tambahItemKeInventory(ListInventory &L_Inv, int id, string nama, string tipe, int at, int df, int mg);
void hapusItemDariInventory(ListInventory &L_Inv, int id);
void updateStatDanRole(adrKarakter P);
void equipItemKeKarakter(ListInventory &L_Inv, ListParty &L_Party, int idItem, string namaKarakter);
void unequipItemDariKarakter(ListInventory &L_Inv, ListParty &L_Party, int idItem, string namaKarakter);
void upgradeStatItem(ListInventory &L_Inv, ListParty &L_Party, int idItem, int addAT, int addDF, int addMagic);
void tampilkanInventory(ListInventory L_Inv);
void tampilkanStatusParty(ListParty L_Party);

#endif // HEADER_H_INCLUDED
