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

/* I.S. sembarang
   F.S. terbentuk list kitchen kosong, L.first dan L.last bernilai Nil */
void createListKitchen(ListKitchen &L);

/* I.S. L terdefinisi
   F.S. mengembalikan true jika list kitchen kosong, false jika tidak */
bool isEmptyKitchen(ListKitchen L);

/* I.S. K terdefinisi
   F.S. mengembalikan true jika kitchen K belum punya menu, false jika sudah */
bool isEmptyMenu(adrKitchen K);

/* I.S. x berisi data kitchen
   F.S. mengembalikan alamat elemen kitchen baru berisi x, prev, next, dan firstMenu bernilai Nil */
adrKitchen createElemenKitchen(Kitchen x);

/* I.S. x berisi data menu
   F.S. mengembalikan alamat elemen menu baru berisi x, next bernilai Nil */
adrMenu createElemenMenu(Menu x);

/* I.S. L terdefinisi, mungkin kosong, P sudah dialokasi
   F.S. P menjadi elemen terakhir list kitchen */
void insertLastKitchen(ListKitchen &L, adrKitchen P);

/* I.S. K terdefinisi, P sudah dialokasi
   F.S. P menjadi menu pertama milik kitchen K */
void insertFirstMenu(adrKitchen K, adrMenu P);

/* I.S. L terdefinisi, mungkin kosong
   F.S. mengembalikan alamat kitchen dengan id idKitchen, atau Nil jika tidak ada */
adrKitchen searchKitchen(ListKitchen L, string idKitchen);

/* I.S. L terdefinisi, mungkin kosong
   F.S. M berisi alamat menu dengan id idMenu dan K berisi kitchen pemiliknya,
        K dan M bernilai Nil jika menu tidak ditemukan */
void searchMenu(ListKitchen L, string idMenu, adrKitchen &K, adrMenu &M);

/* I.S. K terdefinisi
   F.S. mengembalikan true jika menu dengan id idMenu ada di list menu K, false jika tidak */
bool isRelated(adrKitchen K, string idMenu);

/* I.S. L tidak kosong, K adalah elemen di L
   F.S. semua menu milik K dihapus, lalu K dilepas dari L dan dihapus */
void deleteKitchen(ListKitchen &L, adrKitchen K);

/* I.S. K terdefinisi, M adalah menu milik K
   F.S. M dilepas dari list menu K dan dihapus */
void deleteMenu(adrKitchen K, adrMenu M);

/* I.S. K terdefinisi
   F.S. mengembalikan jumlah menu milik kitchen K */
int countMenu(adrKitchen K);

/* I.S. L terdefinisi
   F.S. mengembalikan 1 jika menu dengan id idMenu ditemukan, 0 jika tidak */
int countKitchenOfMenu(ListKitchen L, string idMenu);

/* I.S. L terdefinisi, mungkin kosong
   F.S. menampilkan setiap kitchen beserta menunya */
void displayKitchenWithMenu(ListKitchen L);

/* I.S. L terdefinisi, mungkin kosong
   F.S. menampilkan setiap menu beserta kitchen pemiliknya */
void displayMenuWithKitchen(ListKitchen L);

/* I.S. K terdefinisi
   F.S. menampilkan semua menu milik kitchen K */
void displayMenuKitchen(adrKitchen K);

/* I.S. K terdefinisi
   F.S. mengembalikan rata-rata harga menu milik K, atau 0 jika K belum punya menu */
float averagePrice(adrKitchen K);

/* I.S. K terdefinisi
   F.S. mengembalikan persentase menu K yang stoknya 0, atau 0 jika K belum punya menu */
float soldOutPercentage(adrKitchen K);

/* I.S. L terdefinisi, mungkin kosong
   F.S. menampilkan jumlah menu, rata-rata harga, dan persentase menu habis setiap kitchen */
void displayStatistik(ListKitchen L);

#endif
