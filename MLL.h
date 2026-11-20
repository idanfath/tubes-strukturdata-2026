#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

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

#endif
