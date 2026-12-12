#include "header.h"

int main() {
    ListInventory L_Inv;
    ListParty L_Party;
    createListInventory(L_Inv);
    createListParty(L_Party);

    // Data Awal Karakter Deltarune (Parent MLL)
    insertLastKarakter(L_Party, alokasiKarakter("Kris", 10, 4, 2));
    insertLastKarakter(L_Party, alokasiKarakter("Susie", 14, 3, 1));
    insertLastKarakter(L_Party, alokasiKarakter("Ralsei", 8, 2, 10));

    // Data Awal Item Deltarune (Node SLL)
    insertLastItem(L_Inv, alokasiItem(101, "Spookysword", "Weapon", 11, 0, 0));
    insertLastItem(L_Inv, alokasiItem(102, "Mane Ax", "Weapon", 12, 0, 0));
    insertLastItem(L_Inv, alokasiItem(103, "Ragger", "Weapon", 3, 0, 6));
    insertLastItem(L_Inv, alokasiItem(104, "Amber Card", "Armor", 0, 6, 0));
    insertLastItem(L_Inv, alokasiItem(105, "Jevilstail", "Armor", 2, 2, 6));
    insertLastItem(L_Inv, alokasiItem(106, "Iron Shackle", "Armor", 2, 7, 0));

    int pilihan;
    do {
        cout << "\n=== DELTARUNE: EQUIPMENT LOADOUT & DYNAMIC ROLE ===" << endl;
        cout << "1. Lihat Status Party & Role (MLL)" << endl;
        cout << "2. Lihat Shared Inventory (SLL)" << endl;
        cout << "3. Simpan / Tambah Item Baru ke Inventory" << endl;
        cout << "4. Pasang / Ganti Equipment ke Karakter" << endl;
        cout << "5. Lepas (Unequip) Equipment dari Karakter" << endl;
        cout << "6. Upgrade Stat Item" << endl;
        cout << "7. Buang Item dari Inventory" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
            tampilkanStatusParty(L_Party);
        } else if (pilihan == 2) {
            tampilkanInventory(L_Inv);
        } else if (pilihan == 3) {
            int id, at, df, mg;
            string nama, tipe;
            cout << "ID Item Baru : "; cin >> id;
            cin.ignore();
            cout << "Nama Item    : "; getline(cin, nama);
            cout << "Tipe (Weapon/Armor): "; cin >> tipe;
            cout << "Bonus AT     : "; cin >> at;
            cout << "Bonus DF     : "; cin >> df;
            cout << "Bonus Magic  : "; cin >> mg;
            tambahItemKeInventory(L_Inv, id, nama, tipe, at, df, mg);
        } else if (pilihan == 4) {
            int id;
            string namaKar;
            cout << "Nama Karakter (Kris/Susie/Ralsei): "; cin >> namaKar;
            cout << "ID Item yang akan dipasang         : "; cin >> id;
            equipItemKeKarakter(L_Inv, L_Party, id, namaKar);
        } else if (pilihan == 5) {
            int id;
            string namaKar;
            cout << "Nama Karakter (Kris/Susie/Ralsei): "; cin >> namaKar;
            cout << "ID Item yang akan dilepas          : "; cin >> id;
            unequipItemDariKarakter(L_Inv, L_Party, id, namaKar);
        } else if (pilihan == 6) {
            int id, addAT, addDF, addMG;
            cout << "ID Item yang akan di-upgrade: "; cin >> id;
            cout << "Tambahan AT    : "; cin >> addAT;
            cout << "Tambahan DF    : "; cin >> addDF;
            cout << "Tambahan Magic : "; cin >> addMG;
            upgradeStatItem(L_Inv, L_Party, id, addAT, addDF, addMG);
        } else if (pilihan == 7) {
            int id;
            cout << "ID Item yang akan dibuang: "; cin >> id;
            hapusItemDariInventory(L_Inv, id);
        }
    } while (pilihan != 0);

    return 0;
}
