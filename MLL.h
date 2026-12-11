#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct MilkTea {
    string id;
    string nama;
    double hargaS;
    double hargaM;
    double hargaL;
};

struct Topping {
    string id;
    string nama;
    double harga;
};

struct elemenTopping;
struct elemenMilkTea;

typedef elemenMilkTea* adrParent;
typedef elemenTopping* adrChild;

struct elemenTopping {
    Topping info;
    adrChild next;
    adrChild prev;
};

struct elemenMilkTea {
    MilkTea info;
    adrParent next;
    adrParent prev;
    adrChild firstChild;
    adrChild lastChild;
};

struct ListMilkTea {
    adrParent first;
    adrParent last;
};

void createList(ListMilkTea &L);
bool isEmptyParent(ListMilkTea L);
bool isEmptyChild(adrParent parent);
adrParent createParent(MilkTea data);
adrChild createChild(Topping data);
void insertParent(ListMilkTea &L, adrParent parent);
void insertChild(adrParent parent, adrChild child);
adrParent findParent(ListMilkTea L, string idMilkTea);
adrChild findChild(adrParent parent, string idTopping);
bool idToppingSudahAda(ListMilkTea L, string idTopping);
bool deleteParent(ListMilkTea &L, string idMilkTea);
bool deleteChild(adrParent parent, string idTopping);
void printParent(ListMilkTea L);
void printChild(adrParent parent);
void printAll(ListMilkTea L);
int countChild(adrParent parent);
double totalHarga(adrParent parent, string ukuran);
double rataRataHargaTopping(adrParent parent);
void milkTeaTermahal(ListMilkTea L);
void toppingTerbanyak(ListMilkTea L);
void cariToppingGlobal(ListMilkTea L, string namaTopping);
void destroyList(ListMilkTea &L);

#endif
