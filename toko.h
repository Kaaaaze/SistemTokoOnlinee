#ifndef TOKO_H
#define TOKO_H

#include <iostream>
#include <string>
#include "ui.h"
using namespace std;

struct Produk {
    string id, nama;
    int harga, stok;
    Produk* next;
};

struct Kategori {
    string id, nama;
    Kategori* next;
    Produk* firstChild;
};

typedef Produk* adrChild;
typedef Kategori* adrParent;

struct ListParent {
    adrParent first;
};

void createList(ListParent &L);
adrParent createParent(string id, string nama);
adrParent findParent(ListParent L, string id);
void insertParent(ListParent &L, adrParent P);
void deleteParent(ListParent &L, string id);
void printParent(ListParent L);

adrChild createChild(string id, string nama, int harga, int stok);
adrChild findChild(adrParent P, string id);
void insertChild(adrParent P, adrChild C);
void deleteChild(adrParent P, string id);
void printChild(adrParent P);

void printAll(ListParent L);
void beliProduk(ListParent L, string idKat, string idProd, int qty);
void hitungAset(ListParent L);
void dataAwal(ListParent &L);
void destroyList(ListParent &L);
ui::DashboardStats getDashboardStats(ListParent L);

string toUpperStr(string s);
bool isValidIdKategori(string id);
bool isValidIdSayur(string id);
bool isValidNama(string nama);

#endif
