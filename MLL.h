#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Kitchen
{
  string idKitchen;
  string namaKitchen;
  string alamat;
  string jamOperasional;
  float rating;
};

struct Menu
{
  string idMenu;
  string idKitchen;
  string namaMenu;
  string kategori;
  int harga;
  int stok;
};

typedef struct elmKitchen *adrKitchen;
typedef struct elmMenu *adrMenu;

struct elmKitchen
{
  Kitchen info;
  adrKitchen prev;
  adrKitchen next;
  adrMenu firstMenu;
};

struct elmMenu
{
  Menu info;
  adrMenu next;
};

struct ListKitchen
{
  adrKitchen first;
  adrKitchen last;
};

void createListKitchen(ListKitchen &L);

bool isEmptyKitchen(ListKitchen L);

bool isEmptyMenu(adrKitchen K);

adrKitchen createElemenKitchen(Kitchen x);

adrMenu createElemenMenu(Menu x);

void insertLastKitchen(ListKitchen &L, adrKitchen P);

void insertFirstMenu(adrKitchen K, adrMenu P);

adrKitchen searchKitchen(ListKitchen L, string idKitchen);

void searchMenu(ListKitchen L, string idMenu, adrKitchen &K, adrMenu &M);

bool isRelated(adrKitchen K, string idMenu);

void deleteKitchen(ListKitchen &L, adrKitchen K);

void deleteMenu(adrKitchen K, adrMenu M);

int countMenu(adrKitchen K);

int countKitchenOfMenu(ListKitchen L, string idMenu);

void displayKitchenWithMenu(ListKitchen L);

void displayMenuWithKitchen(ListKitchen L);

void displayMenuKitchen(adrKitchen K);

float averagePrice(adrKitchen K);

float soldOutPercentage(adrKitchen K);

void displayStatistik(ListKitchen L);

bool isFirstCategory(adrKitchen K, adrMenu M);

int countCategory(adrKitchen K);

void displayAveragePerCategory(adrKitchen K);

adrMenu recommendMenu(ListKitchen L, adrMenu M);

#endif
