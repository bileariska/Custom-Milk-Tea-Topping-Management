#include "MLL.h"
#include <iomanip>
#include <cctype>

string lowerText(string s) {
    for (size_t i = 0; i < s.length(); i++) {
        s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

void createList(ListMilkTea &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmptyParent(ListMilkTea L) {
    return L.first == NULL;
}

bool isEmptyChild(adrParent parent) {
    return parent == NULL || parent->firstChild == NULL;
}

adrParent createParent(MilkTea data) {
    adrParent p = new elemenMilkTea;
    p->info = data;
    p->next = NULL;
    p->prev = NULL;
    p->firstChild = NULL;
    p->lastChild = NULL;
    return p;
}

adrChild createChild(Topping data) {
    adrChild q = new elemenTopping;
    q->info = data;
    q->next = NULL;
    q->prev = NULL;
    return q;
}

void insertParent(ListMilkTea &L, adrParent parent) {
    if (parent == NULL) return;

    if (isEmptyParent(L)) {
        L.first = parent;
        L.last = parent;
    } else {
        parent->prev = L.last;
        L.last->next = parent;
        L.last = parent;
    }
}

void insertChild(adrParent parent, adrChild child) {
    if (parent == NULL || child == NULL) return;

    if (isEmptyChild(parent)) {
        parent->firstChild = child;
        parent->lastChild = child;
    } else {
        child->prev = parent->lastChild;
        parent->lastChild->next = child;
        parent->lastChild = child;
    }
}

adrParent findParent(ListMilkTea L, string idMilkTea) {
    adrParent p = L.first;
    while (p != NULL) {
        if (p->info.id == idMilkTea) return p;
        p = p->next;
    }
    return NULL;
}

adrChild findChild(adrParent parent, string idTopping) {
    if (parent == NULL) return NULL;

    adrChild q = parent->firstChild;
    while (q != NULL) {
        if (q->info.id == idTopping) return q;
        q = q->next;
    }
    return NULL;
}

bool idToppingSudahAda(ListMilkTea L, string idTopping) {
    for (adrParent p = L.first; p != NULL; p = p->next) {
        for (adrChild q = p->firstChild; q != NULL; q = q->next) {
            if (q->info.id == idTopping) return true;
        }
    }
    return false;
}

bool deleteChild(adrParent parent, string idTopping) {
    adrChild q = findChild(parent, idTopping);
    if (q == NULL) return false;

    if (q == parent->firstChild && q == parent->lastChild) {
        parent->firstChild = NULL;
        parent->lastChild = NULL;
    } else if (q == parent->firstChild) {
        parent->firstChild = q->next;
        parent->firstChild->prev = NULL;
    } else if (q == parent->lastChild) {
        parent->lastChild = q->prev;
        parent->lastChild->next = NULL;
    } else {
        q->prev->next = q->next;
        q->next->prev = q->prev;
    }

    delete q;
    return true;
}

bool deleteParent(ListMilkTea &L, string idMilkTea) {
    adrParent p = findParent(L, idMilkTea);
    if (p == NULL) return false;

    while (p->firstChild != NULL) {
        deleteChild(p, p->firstChild->info.id);
    }

    if (p == L.first && p == L.last) {
        L.first = NULL;
        L.last = NULL;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = NULL;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = NULL;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }

    delete p;
    return true;
}

void printParent(ListMilkTea L) {
    if (isEmptyParent(L)) {
        cout << "Data milk tea masih kosong.\n";
        return;
    }

    cout << left << setw(9) << "ID" << setw(27) << "Nama"
         << setw(13) << "Harga S" << setw(13) << "Harga M"
         << "Harga L\n";
    cout << string(69, '-') << "\n";

    for (adrParent p = L.first; p != NULL; p = p->next) {
        cout << left << setw(9) << p->info.id
             << setw(27) << p->info.nama
             << setw(13) << fixed << setprecision(0) << p->info.hargaS
             << setw(13) << p->info.hargaM
             << p->info.hargaL << "\n";
    }
}

void printChild(adrParent parent) {
    if (parent == NULL) {
        cout << "Milk tea tidak ditemukan.\n";
        return;
    }

    cout << "\nDaftar topping " << parent->info.nama << ":\n";
    if (isEmptyChild(parent)) {
        cout << "Belum ada topping untuk milk tea ini.\n";
        return;
    }

    cout << left << setw(9) << "ID" << setw(25) << "Nama" << "Harga\n";
    cout << string(46, '-') << "\n";
    for (adrChild q = parent->firstChild; q != NULL; q = q->next) {
        cout << left << setw(9) << q->info.id << setw(25) << q->info.nama
             << "Rp" << fixed << setprecision(0) << q->info.harga << "\n";
    }
}

int countChild(adrParent parent) {
    int jumlah = 0;
    if (parent == NULL) return 0;

    for (adrChild q = parent->firstChild; q != NULL; q = q->next) {
        jumlah++;
    }
    return jumlah;
}

double totalHarga(adrParent parent, string ukuran) {
    if (parent == NULL) return 0;

    double total = 0;
    if (ukuran == "S") total = parent->info.hargaS;
    else if (ukuran == "M") total = parent->info.hargaM;
    else if (ukuran == "L") total = parent->info.hargaL;

    for (adrChild q = parent->firstChild; q != NULL; q = q->next) {
        total += q->info.harga;
    }
    return total;
}

void printAll(ListMilkTea L) {
    if (isEmptyParent(L)) {
        cout << "Struktur MLL masih kosong.\n";
        return;
    }

    for (adrParent p = L.first; p != NULL; p = p->next) {
        cout << "\n==============================================\n";
        cout << p->info.id << " - " << p->info.nama << "\n";
        cout << "Harga S: Rp" << fixed << setprecision(0) << p->info.hargaS
             << " | M: Rp" << p->info.hargaM
             << " | L: Rp" << p->info.hargaL << "\n";
        printChild(p);
        cout << "Jumlah topping: " << countChild(p) << "\n";
    }
}

double rataRataHargaTopping(adrParent parent) {
    int jumlah = countChild(parent);
    if (jumlah == 0) return 0;

    double total = 0;
    for (adrChild q = parent->firstChild; q != NULL; q = q->next) {
        total += q->info.harga;
    }
    return total / jumlah;
}

void milkTeaTermahal(ListMilkTea L) {
    if (isEmptyParent(L)) {
        cout << "Data milk tea masih kosong.\n";
        return;
    }

    double hargaMaks = -1;
    adrParent pMaks = NULL;
    string ukuranMaks;

    for (adrParent p = L.first; p != NULL; p = p->next) {
        if (p->info.hargaS > hargaMaks) {
            hargaMaks = p->info.hargaS;
            pMaks = p;
            ukuranMaks = "S";
        }
        if (p->info.hargaM > hargaMaks) {
            hargaMaks = p->info.hargaM;
            pMaks = p;
            ukuranMaks = "M";
        }
        if (p->info.hargaL > hargaMaks) {
            hargaMaks = p->info.hargaL;
            pMaks = p;
            ukuranMaks = "L";
        }
    }

    cout << "Milk tea dengan harga dasar tertinggi: "
         << pMaks->info.nama << " (" << pMaks->info.id << ")\n";
    cout << "Ukuran " << ukuranMaks << " | Rp"
         << fixed << setprecision(0) << hargaMaks << "\n";
}

void toppingTerbanyak(ListMilkTea L) {
    if (isEmptyParent(L)) {
        cout << "Data milk tea masih kosong.\n";
        return;
    }

    int maksimum = -1;
    for (adrParent p = L.first; p != NULL; p = p->next) {
        if (countChild(p) > maksimum) maksimum = countChild(p);
    }

    cout << "Milk tea dengan topping terbanyak:\n";
    for (adrParent p = L.first; p != NULL; p = p->next) {
        if (countChild(p) == maksimum) {
            cout << p->info.id << " | " << p->info.nama
                 << " | " << maksimum << " topping\n";
        }
    }
}

void cariToppingGlobal(ListMilkTea L, string namaTopping) {
    bool ditemukan = false;
    string target = lowerText(namaTopping);

    for (adrParent p = L.first; p != NULL; p = p->next) {
        for (adrChild q = p->firstChild; q != NULL; q = q->next) {
            if (lowerText(q->info.nama).find(target) != string::npos) {
                cout << q->info.id << " | " << q->info.nama
                     << " | Rp" << fixed << setprecision(0) << q->info.harga
                     << " | Milk tea: " << p->info.nama
                     << " (" << p->info.id << ")\n";
                ditemukan = true;
            }
        }
    }

    if (!ditemukan) cout << "Topping tidak ditemukan.\n";
}

void destroyList(ListMilkTea &L) {
    while (L.first != NULL) {
        deleteParent(L, L.first->info.id);
    }
}
