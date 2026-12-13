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

// =========================================================================
// B. OPERASI PRIMITIF MULTI LINKED LIST (PARTY & EQUIPPED GEAR)
// =========================================================================

void createListParty(ListParty &L_Party) {
    L_Party.first = NULL;
}

adrKarakter alokasiKarakter(string nama, int at, int df, int mg) {
    adrKarakter P = new ElmKarakter;
    P->info.namaKarakter = nama;
    P->info.baseAT = at;
    P->info.baseDF = df;
    P->info.baseMagic = mg;
    P->info.totalAT = at;
    P->info.totalDF = df;
    P->info.totalMagic = mg;
    P->info.activeRole = "Balanced Adventurer";
    P->next = NULL;
    P->firstEquip = NULL;
    return P;
}

adrEquip alokasiEquip(Item dataItem) {
    adrEquip Q = new ElmEquip;
    Q->infoEquip = dataItem;
    Q->next = NULL;
    return Q;
}

void insertLastKarakter(ListParty &L_Party, adrKarakter P) {
    if (L_Party.first == NULL) {
        L_Party.first = P;
    } else {
        adrKarakter Q = L_Party.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertLastEquip(adrKarakter P, adrEquip Q) {
    if (P == NULL) return;
    if (P->firstEquip == NULL) {
        P->firstEquip = Q;
    } else {
        adrEquip R = P->firstEquip;
        while (R->next != NULL) {
            R = R->next;
        }
        R->next = Q;
    }
}

void deleteEquipByID(adrKarakter P, int idItem) {
    if (P == NULL || P->firstEquip == NULL) return;

    adrEquip Q = P->firstEquip;
    adrEquip prev = NULL;

    while (Q != NULL && Q->infoEquip.idItem != idItem) {
        prev = Q;
        Q = Q->next;
    }

    if (Q != NULL) {
        if (prev == NULL) {
            P->firstEquip = Q->next;
        } else {
            prev->next = Q->next;
        }
        delete Q;
    }
}

adrKarakter findKarakter(ListParty L_Party, string nama) {
    adrKarakter P = L_Party.first;
    while (P != NULL) {
        if (P->info.namaKarakter == nama) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

// =========================================================================
// C. SUBPROGRAM UTAMA MEKANIK GAME (SIMPAN, EQUIP, GANTI, UPGRADE, ROLE)
// =========================================================================

// 1. Menyimpan item baru ke SLL Inventory
void tambahItemKeInventory(ListInventory &L_Inv, int id, string nama, string tipe, int at, int df, int mg) {
    if (findItemByID(L_Inv, id) != NULL) {
        cout << "[Gagal] Item dengan ID " << id << " sudah ada di Inventory!" << endl;
        return;
    }
    if (tipe != "Weapon" && tipe != "Armor") {
        cout << "[Gagal] Tipe item harus 'Weapon' atau 'Armor'!" << endl;
        return;
    }
    if (at < 0 || df < 0 || mg < 0) {
    cout << "[Gagal] Bonus stat tidak boleh negatif!" << endl;
    return;
}
    adrItem itemBaru = alokasiItem(id, nama, tipe, at, df, mg);
    insertLastItem(L_Inv, itemBaru);
    cout << "[Sukses] Item '" << nama << "' (" << tipe << ") berhasil disimpan ke Inventory!" << endl;
}

// 2. Menghapus item dari SLL Inventory (hanya jika tidak sedang dipakai)
void hapusItemDariInventory(ListInventory &L_Inv, int id) {
    adrItem target = findItemByID(L_Inv, id);
    if (target == NULL) {
        cout << "[Gagal] Item dengan ID " << id << " tidak ditemukan!" << endl;
        return;
    }
    if (target->info.isEquipped) {
        cout << "[Gagal] Item '" << target->info.namaItem << "' sedang dipakai! Lepas (unequip) dulu sebelum dibuang." << endl;
        return;
    }

    string namaHapus = target->info.namaItem;
    deleteItemByID(L_Inv, id);
    cout << "[Sukses] Item '" << namaHapus << "' telah dibuang dari Inventory." << endl;
}

// 3. Menghitung ulang total stat karakter dari Child MLL dan menentukan Role aktif
void updateStatDanRole(adrKarakter P) {
    if (P == NULL) return;

    P->info.totalAT = P->info.baseAT;
    P->info.totalDF = P->info.baseDF;
    P->info.totalMagic = P->info.baseMagic;

    adrEquip Q = P->firstEquip;
    while (Q != NULL) {
        P->info.totalAT += Q->infoEquip.bonusAT;
        P->info.totalDF += Q->infoEquip.bonusDF;
        P->info.totalMagic += Q->infoEquip.bonusMagic;
        Q = Q->next;
    }

    // Aturan penentuan Role/Title dinamis berdasarkan stat tertinggi
    int tertinggi = 0;
    P->info.activeRole = "Balanced Adventurer";

    if (P->info.totalMagic > tertinggi) {
        tertinggi = P->info.totalMagic;
        P->info.activeRole = "Master Healer / Arcane Caster";
    }
    if (P->info.totalAT > tertinggi) {
        tertinggi = P->info.totalAT;
        P->info.activeRole = "Vanguard Striker";
    }
    if (P->info.totalDF > tertinggi) {
        tertinggi = P->info.totalDF;
        P->info.activeRole = "Iron Defender";
    }
}

// 4. Memasang atau mengganti item pada karakter (menghubungkan SLL ke MLL)
void equipItemKeKarakter(ListInventory &L_Inv, ListParty &L_Party, int idItem, string namaKarakter) {
    adrItem itemTarget = findItemByID(L_Inv, idItem);
    adrKarakter karTarget = findKarakter(L_Party, namaKarakter);

    if (itemTarget == NULL) {
        cout << "[Gagal] Item ID " << idItem << " tidak ditemukan di Inventory!" << endl;
        return;
    }
    if (karTarget == NULL) {
        cout << "[Gagal] Karakter '" << namaKarakter << "' tidak ditemukan!" << endl;
        return;
    }
    if (itemTarget->info.isEquipped) {
        cout << "[Gagal] Item '" << itemTarget->info.namaItem << "' sudah dipakai karakter lain!" << endl;
        return;
    }

    // Cek kapasitas slot (Weapon maks 1, Armor maks 2)
    int countWeapon = 0, countArmor = 0;
    adrEquip Q = karTarget->firstEquip;
    adrEquip kandidatGanti = NULL;

    while (Q != NULL) {
        if (Q->infoEquip.tipe == "Weapon") countWeapon++;
        if (Q->infoEquip.tipe == "Armor") countArmor++;

        if (Q->infoEquip.tipe == itemTarget->info.tipe && kandidatGanti == NULL) {
            kandidatGanti = Q;
        }
        Q = Q->next;
    }

    // Jika slot penuh, otomatis lepas item lama yang bertipe sama
    if ((itemTarget->info.tipe == "Weapon" && countWeapon >= 1) ||
        (itemTarget->info.tipe == "Armor" && countArmor >= 2)) {

        adrItem itemLamaSLL = findItemByID(L_Inv, kandidatGanti->infoEquip.idItem);
        if (itemLamaSLL != NULL) {
            itemLamaSLL->info.isEquipped = false;
        }
        cout << "[Info] Slot " << itemTarget->info.tipe << " penuh. Melepas '"
             << kandidatGanti->infoEquip.namaItem << "'..." << endl;
        deleteEquipByID(karTarget, kandidatGanti->infoEquip.idItem);
    }

    // Pasang item baru ke Child MLL & tandai di SLL
    adrEquip equipBaru = alokasiEquip(itemTarget->info);
    insertLastEquip(karTarget, equipBaru);
    itemTarget->info.isEquipped = true;

    string roleLama = karTarget->info.activeRole;
    updateStatDanRole(karTarget);

    cout << "[Sukses] '" << itemTarget->info.namaItem << "' dipasang ke " << namaKarakter << "!" << endl;
    if (roleLama != karTarget->info.activeRole) {
        cout << ">>> PERGANTIAN ROLE: " << namaKarakter << " berubah menjadi ["
             << karTarget->info.activeRole << "]! <<<" << endl;
    }
}

// 5. Melepas item dari karakter (MLL -> SLL) dan menghitung ulang Role
void unequipItemDariKarakter(ListInventory &L_Inv, ListParty &L_Party, int idItem, string namaKarakter) {
    adrKarakter karTarget = findKarakter(L_Party, namaKarakter);
    if (karTarget == NULL) {
        cout << "[Gagal] Karakter '" << namaKarakter << "' tidak ditemukan!" << endl;
        return;
    }

    // Pastikan item memang terpasang di karakter tersebut
    adrEquip Q = karTarget->firstEquip;
    bool ketemu = false;
    string namaItemDilepas = "";
    while (Q != NULL) {
        if (Q->infoEquip.idItem == idItem) {
            ketemu = true;
            namaItemDilepas = Q->infoEquip.namaItem;
            break;
        }
        Q = Q->next;
    }

    if (!ketemu) {
        cout << "[Gagal] Item ID " << idItem << " tidak sedang dipakai oleh " << namaKarakter << "!" << endl;
        return;
    }

    deleteEquipByID(karTarget, idItem);

    adrItem itemSLL = findItemByID(L_Inv, idItem);
    if (itemSLL != NULL) {
        itemSLL->info.isEquipped = false;
    }

    string roleLama = karTarget->info.activeRole;
    updateStatDanRole(karTarget);

    cout << "[Sukses] '" << namaItemDilepas << "' dilepas dari " << namaKarakter << "." << endl;
    if (roleLama != karTarget->info.activeRole) {
        cout << ">>> PERGANTIAN ROLE: " << namaKarakter << " berubah menjadi ["
             << karTarget->info.activeRole << "]! <<<" << endl;
    }
}

// 6. Meng-update/meningkatkan stat item (dan otomatis update stat karakter jika sedang dipakai)
void upgradeStatItem(ListInventory &L_Inv, ListParty &L_Party, int idItem, int addAT, int addDF, int addMagic) {
    adrItem itemSLL = findItemByID(L_Inv, idItem);
    if (itemSLL == NULL) {
        cout << "[Gagal] Item ID " << idItem << " tidak ditemukan!" << endl;
        return;
    }
    if (addAT < 0 || addDF < 0 || addMagic < 0) {
    cout << "[Gagal] Tambahan stat tidak boleh negatif!" << endl;
    return;
}
    itemSLL->info.bonusAT += addAT;
    itemSLL->info.bonusDF += addDF;
    itemSLL->info.bonusMagic += addMagic;

    cout << "[Sukses] Stat '" << itemSLL->info.namaItem << "' berhasil di-upgrade!" << endl;

    // Jika item sedang dipakai karakter di MLL, perbarui salinan item di Child & hitung ulang Role
    if (itemSLL->info.isEquipped) {
        adrKarakter P = L_Party.first;
        while (P != NULL) {
            adrEquip Q = P->firstEquip;
            while (Q != NULL) {
                if (Q->infoEquip.idItem == idItem) {
                    Q->infoEquip = itemSLL->info;
                    string roleLama = P->info.activeRole;
                    updateStatDanRole(P);
                    if (roleLama != P->info.activeRole) {
                        cout << ">>> PERGANTIAN ROLE: Efek upgrade membuat " << P->info.namaKarakter
                             << " berubah menjadi [" << P->info.activeRole << "]! <<<" << endl;
                    }
                    return;
                }
                Q = Q->next;
            }
            P = P->next;
        }
    }
}

// 7. Traversal SLL: Menampilkan seluruh item di Shared Inventory
void tampilkanInventory(ListInventory L_Inv) {
    cout << "\n==================== SHARED EQUIPMENT INVENTORY (SLL) ====================" << endl;
    if (L_Inv.first == NULL) {
        cout << "Inventory kosong." << endl;
        return;
    }
    adrItem P = L_Inv.first;
    while (P != NULL) {
        cout << "ID: " << P->info.idItem
             << " | Nama: " << P->info.namaItem
             << " | Tipe: " << P->info.tipe
             << " | Bonus (AT/DF/MG): +" << P->info.bonusAT << "/+" << P->info.bonusDF << "/+" << P->info.bonusMagic
             << " | Status: " << (P->info.isEquipped ? "[TERPAKAI]" : "[Tersedia]") << endl;
        P = P->next;
    }
    cout << "==========================================================================" << endl;
}

// 8. Traversal MLL: Menampilkan seluruh karakter beserta equipment terpasang dan Role-nya
void tampilkanStatusParty(ListParty L_Party) {
    cout << "\n==================== STATUS PARTY & DYNAMIC ROLE (MLL) ===================" << endl;
    if (L_Party.first == NULL) {
        cout << "Belum ada karakter dalam party." << endl;
        return;
    }
    adrKarakter P = L_Party.first;
    while (P != NULL) {
        cout << "Karakter : " << P->info.namaKarakter << "  --->  Role Aktif: [" << P->info.activeRole << "]" << endl;
        cout << "Total Stat: AT = " << P->info.totalAT
             << " | DF = " << P->info.totalDF
             << " | Magic = " << P->info.totalMagic << endl;
        cout << "Equipment Terpasang:" << endl;

        adrEquip Q = P->firstEquip;
        if (Q == NULL) {
            cout << "   - (Tidak ada equipment terpasang)" << endl;
        } else {
            while (Q != NULL) {

                cout << "   - [" << Q->infoEquip.tipe << "] " << Q->infoEquip.namaItem
                     << " (ID: " << Q->infoEquip.idItem << " | +"
                     << Q->infoEquip.bonusAT << " AT, +"
                     << Q->infoEquip.bonusDF << " DF, +"
                     << Q->infoEquip.bonusMagic << " MG)" << endl;
                Q = Q->next;
            }
        }
        cout << "--------------------------------------------------------------------------" << endl;
        P = P->next;
    }
}
