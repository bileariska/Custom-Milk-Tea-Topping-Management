#include "MLL.h"
#include <limits>
#include <iomanip>
#include <cctype>

void bersihkanInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string inputBaris(const string &pesan) {
    string teks;
    cout << pesan;
    getline(cin, teks);
    return teks;
}

double inputHarga(const string &pesan) {
    double harga;
    while (true) {
        cout << pesan;
        if (cin >> harga && harga > 0) {
            bersihkanInput();
            return harga;
        }
        cout << "Harga harus berupa angka lebih dari 0.\n";
        bersihkanInput();
    }
}

int inputAngka(const string &pesan) {
    int angka;
    while (true) {
        cout << pesan;
        if (cin >> angka) {
            bersihkanInput();
            return angka;
        }
        cout << "Masukkan angka yang benar.\n";
        bersihkanInput();
    }
}

string hurufBesar(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        teks[i] = static_cast<char>(toupper(static_cast<unsigned char>(teks[i])));
    }
    return teks;
}

bool hanyaAngka(const string &teks) {
    if (teks.empty()) return false;
    for (size_t i = 0; i < teks.length(); i++) {
        if (!isdigit(static_cast<unsigned char>(teks[i]))) return false;
    }
    return true;
}

bool konfirmasi(const string &pesan) {
    string jawab;
    while (true) {
        jawab = hurufBesar(inputBaris(pesan + " (Y/N): "));
        if (jawab == "Y") return true;
        if (jawab == "N") return false;
        cout << "Masukkan Y atau N.\n";
    }
}

void dataDummy(ListMilkTea &L) {
    adrParent p1 = createParent({"MT01", "Brown Sugar Milk Tea", 18000, 21000, 24000});
    insertParent(L, p1);
    insertChild(p1, createChild({"TP01", "Boba", 5000}));
    insertChild(p1, createChild({"TP02", "Grass Jelly", 4000}));
    insertChild(p1, createChild({"TP03", "Pudding", 5000}));

    adrParent p2 = createParent({"MT02", "Matcha Milk Tea", 20000, 23000, 26000});
    insertParent(L, p2);
    insertChild(p2, createChild({"TP04", "Cheese Foam", 7000}));
    insertChild(p2, createChild({"TP05", "Red Bean", 6000}));
    insertChild(p2, createChild({"TP06", "Grass Jelly", 4000}));

    adrParent p3 = createParent({"MT03", "Taro Milk Tea", 16000, 19000, 22000});
    insertParent(L, p3);
    insertChild(p3, createChild({"TP07", "Boba", 5000}));
    insertChild(p3, createChild({"TP08", "Pudding", 5000}));
    insertChild(p3, createChild({"TP09", "Oreo Crumbs", 6000}));
}

void tampilkanMenu() {
    cout << "\n========== CUSTOM MILK TEA & TOPPING MANAGEMENT ==========\n";
    cout << "1. Tambah milk tea\n";
    cout << "2. Tambah topping\n";
    cout << "3. Cari milk tea\n";
    cout << "4. Cari topping pada milk tea tertentu\n";
    cout << "5. Hapus milk tea\n";
    cout << "6. Hapus topping\n";
    cout << "7. Tampilkan semua milk tea\n";
    cout << "8. Tampilkan topping suatu milk tea\n";
    cout << "9. Tampilkan seluruh MLL\n";
    cout << "10. Hitung total harga custom\n";
    cout << "11. Milk tea termahal\n";
    cout << "12. Milk tea dengan topping terbanyak\n";
    cout << "13. Rata-rata harga topping\n";
    cout << "14. Cari topping global\n";
    cout << "0. Keluar\n";
}

void tambahMilkTea(ListMilkTea &L) {
    cout << "\n=== TAMBAH MILK TEA ===\n";
    cout << "Katalog milk tea yang sudah tersedia:\n";
    printParent(L);
    cout << "\nMasukkan data milk tea BARU.\n";

    MilkTea data;
    while (true) {
        data.id = inputBaris("ID milk tea baru (MT...): ");
        if (data.id.empty()) {
            cout << "ID tidak boleh kosong.\n";
        } else if (data.id.length() < 3 || hurufBesar(data.id.substr(0, 2)) != "MT") {
            cout << "ID harus diawali MT. Contoh: MT04.\n";
        } else if (findParent(L, data.id) != NULL) {
            cout << "ID sudah digunakan. Masukkan ID lain.\n";
        } else {
            break;
        }
    }

    while (true) {
        data.nama = inputBaris("Nama milk tea: ");
        if (data.nama.empty() || hanyaAngka(data.nama)) {
            cout << "Nama tidak boleh kosong atau hanya angka.\n";
        } else {
            break;
        }
    }

    data.hargaS = inputHarga("Harga ukuran S: Rp");
    data.hargaM = inputHarga("Harga ukuran M: Rp");
    data.hargaL = inputHarga("Harga ukuran L: Rp");

    insertParent(L, createParent(data));
    cout << "\nMilk tea berhasil ditambahkan!\n";
}

void tambahTopping(ListMilkTea &L) {
    cout << "\n=== TAMBAH TOPPING ===\n";
    printParent(L);
    if (isEmptyParent(L)) return;

    adrParent p = NULL;
    while (p == NULL) {
        string idParent = inputBaris("Pilih ID milk tea tujuan: ");
        p = findParent(L, idParent);
        if (p == NULL) cout << "ID milk tea tidak ditemukan.\n";
    }

    printChild(p);
    Topping data;

    while (true) {
        data.id = inputBaris("ID topping baru (TP...): ");
        if (data.id.empty()) {
            cout << "ID tidak boleh kosong.\n";
        } else if (data.id.length() < 3 || hurufBesar(data.id.substr(0, 2)) != "TP") {
            cout << "ID harus diawali TP. Contoh: TP06.\n";
        } else if (idToppingSudahAda(L, data.id)) {
            cout << "ID topping sudah digunakan secara global.\n";
        } else {
            break;
        }
    }

    while (true) {
        data.nama = inputBaris("Nama topping: ");
        if (data.nama.empty() || hanyaAngka(data.nama)) {
            cout << "Nama topping tidak boleh kosong atau hanya angka.\n";
        } else {
            break;
        }
    }

    data.harga = inputHarga("Harga topping: Rp");
    insertChild(p, createChild(data));
    cout << "Topping berhasil ditambahkan ke " << p->info.nama << ".\n";
}

void cariMilkTea(ListMilkTea L) {
    cout << "\n=== CARI MILK TEA ===\n";
    printParent(L);
    if (isEmptyParent(L)) return;

    string id = inputBaris("Masukkan ID milk tea: ");
    adrParent p = findParent(L, id);

    if (p == NULL) {
        cout << "Milk tea tidak ditemukan.\n";
    } else {
        cout << "Data ditemukan:\n";
        cout << p->info.id << " | " << p->info.nama << "\n";
        cout << "S: Rp" << p->info.hargaS << " | M: Rp"
             << p->info.hargaM << " | L: Rp" << p->info.hargaL << "\n";
    }
}

void cariToppingPadaMilkTea(ListMilkTea L) {
    cout << "\n=== CARI TOPPING PADA MILK TEA ===\n";
    printParent(L);
    if (isEmptyParent(L)) return;

    adrParent p = findParent(L, inputBaris("Pilih ID milk tea: "));
    if (p == NULL) {
        cout << "Milk tea tidak ditemukan.\n";
        return;
    }

    printChild(p);
    if (isEmptyChild(p)) return;

    adrChild q = findChild(p, inputBaris("Masukkan ID topping yang dicari: "));
    if (q == NULL) cout << "Topping tidak ditemukan pada milk tea tersebut.\n";
    else cout << "Ditemukan: " << q->info.id << " | " << q->info.nama
              << " | Rp" << q->info.harga << "\n";
}

void hapusMilkTea(ListMilkTea &L) {
    cout << "\n=== HAPUS MILK TEA ===\n";
    printParent(L);
    if (isEmptyParent(L)) return;

    string id = inputBaris("Masukkan ID milk tea yang akan dihapus: ");
    adrParent p = findParent(L, id);
    if (p == NULL) {
        cout << "Milk tea tidak ditemukan.\n";
        return;
    }

    cout << "Milk tea: " << p->info.nama << "\n";
    if (konfirmasi("Yakin ingin menghapus milk tea beserta seluruh toppingnya?")) {
        deleteParent(L, id);
        cout << "Milk tea dan seluruh topping yang terhubung berhasil dihapus.\n";
    } else {
        cout << "Penghapusan dibatalkan.\n";
    }
}

void hapusTopping(ListMilkTea &L) {
    cout << "\n=== HAPUS TOPPING ===\n";
    printParent(L);
    if (isEmptyParent(L)) return;

    adrParent p = findParent(L, inputBaris("Pilih ID milk tea: "));
    if (p == NULL) {
        cout << "Milk tea tidak ditemukan.\n";
        return;
    }

    printChild(p);
    if (isEmptyChild(p)) return;

    string id = inputBaris("Masukkan ID topping yang akan dihapus: ");
    adrChild q = findChild(p, id);
    if (q == NULL) {
        cout << "Topping tidak ditemukan.\n";
        return;
    }

    if (konfirmasi("Yakin ingin menghapus topping " + q->info.nama + "?")) {
        deleteChild(p, id);
        cout << "Topping berhasil dihapus.\n";
    } else {
        cout << "Penghapusan dibatalkan.\n";
    }
}

void hitungHargaCustom(ListMilkTea L) {
    cout << "\n=== HITUNG TOTAL HARGA CUSTOM ===\n";
    printParent(L);
    if (isEmptyParent(L)) return;

    adrParent p = findParent(L, inputBaris("Pilih ID milk tea: "));
    if (p == NULL) {
        cout << "Milk tea tidak ditemukan.\n";
        return;
    }

    string ukuran;
    while (true) {
        ukuran = hurufBesar(inputBaris("Pilih ukuran (S/M/L): "));
        if (ukuran == "S" || ukuran == "M" || ukuran == "L") break;
        cout << "Ukuran hanya S, M, atau L.\n";
    }

    double total = (ukuran == "S" ? p->info.hargaS :
                   ukuran == "M" ? p->info.hargaM : p->info.hargaL);

    cout << "\nPilih topping yang ingin ditambahkan.\n";
    printChild(p);
    if (!isEmptyChild(p)) {
        while (konfirmasi("Tambahkan topping?")) {
            string id = inputBaris("Masukkan ID topping: ");
            adrChild q = findChild(p, id);
            if (q == NULL) {
                cout << "Topping tidak ditemukan pada milk tea ini.\n";
            } else {
                total += q->info.harga;
                cout << q->info.nama << " ditambahkan ke pesanan.\n";
            }
        }
    }

    cout << "\nMilk tea: " << p->info.nama << "\n";
    cout << "Ukuran: " << ukuran << "\n";
    cout << "Total harga custom: Rp" << fixed << setprecision(0) << total << "\n";
}

int main() {
    ListMilkTea L;
    createList(L);
    dataDummy(L);

    cout << "Data dummy berhasil dimuat.\n";
    printAll(L);

    int pilihan;
    do {
        tampilkanMenu();
        pilihan = inputAngka("Pilihan: ");

        switch (pilihan) {
            case 1:
                tambahMilkTea(L);
                break;
            case 2:
                tambahTopping(L);
                break;
            case 3:
                cariMilkTea(L);
                break;
            case 4:
                cariToppingPadaMilkTea(L);
                break;
            case 5:
                hapusMilkTea(L);
                break;
            case 6:
                hapusTopping(L);
                break;
            case 7:
                printParent(L);
                break;
            case 8:
                printParent(L);
                if (!isEmptyParent(L)) {
                    printChild(findParent(L, inputBaris("Pilih ID milk tea: ")));
                }
                break;
            case 9:
                printAll(L);
                break;
            case 10:
                hitungHargaCustom(L);
                break;
            case 11:
                milkTeaTermahal(L);
                break;
            case 12:
                toppingTerbanyak(L);
                break;
            case 13:
                printParent(L);
                if (!isEmptyParent(L)) {
                    adrParent p = findParent(L, inputBaris("Pilih ID milk tea: "));
                    if (p == NULL) {
                        cout << "Milk tea tidak ditemukan.\n";
                    } else if (countChild(p) == 0) {
                        cout << "Milk tea belum memiliki topping.\n";
                    } else {
                        cout << "Rata-rata harga topping: Rp"
                             << fixed << setprecision(0)
                             << rataRataHargaTopping(p) << "\n";
                    }
                }
                break;
            case 14:
                cariToppingGlobal(L, inputBaris("Masukkan nama topping yang dicari: "));
                break;
            case 0:
                cout << "Program selesai.\n";
                break;
            default:
                cout << "Pilihan menu tidak tersedia.\n";
        }
    } while (pilihan != 0);

    destroyList(L);
    return 0;
}
