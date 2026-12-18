#include "MLL.h"

/* I.S. sembarang
   F.S. terbentuk list kitchen kosong, L.first dan L.last bernilai Nil */
void createListKitchen(ListKitchen &L)
{
  L.first = Nil;
  L.last = Nil;
}

/* I.S. L terdefinisi
   F.S. mengembalikan true jika list kitchen kosong, false jika tidak */
bool isEmptyKitchen(ListKitchen L)
{
  return L.first == Nil;
}

/* I.S. K terdefinisi
   F.S. mengembalikan true jika kitchen K belum punya menu, false jika sudah */
bool isEmptyMenu(adrKitchen K)
{
  return K->firstMenu == Nil;
}

/* I.S. x berisi data kitchen
   F.S. mengembalikan alamat elemen kitchen baru berisi x, prev, next, dan firstMenu bernilai Nil */
adrKitchen createElemenKitchen(Kitchen x)
{
  adrKitchen P = new elmKitchen;
  P->info = x;
  P->prev = Nil;
  P->next = Nil;
  P->firstMenu = Nil;
  return P;
}

/* I.S. x berisi data menu
   F.S. mengembalikan alamat elemen menu baru berisi x, next bernilai Nil */
adrMenu createElemenMenu(Menu x)
{
  adrMenu P = new elmMenu;
  P->info = x;
  P->next = Nil;
  return P;
}

/* I.S. L terdefinisi, mungkin kosong, P sudah dialokasi
   F.S. P menjadi elemen terakhir list kitchen */
void insertLastKitchen(ListKitchen &L, adrKitchen P)
{
  if (isEmptyKitchen(L))
  {
    L.first = P;
    L.last = P;
  }
  else
  {
    P->prev = L.last;
    L.last->next = P;
    L.last = P;
  }
}

/* I.S. K terdefinisi, P sudah dialokasi
   F.S. P menjadi menu pertama milik kitchen K */
void insertFirstMenu(adrKitchen K, adrMenu P)
{
  P->next = K->firstMenu;
  K->firstMenu = P;
}

/* I.S. L terdefinisi, mungkin kosong
   F.S. mengembalikan alamat kitchen dengan id idKitchen, atau Nil jika tidak ada */
adrKitchen searchKitchen(ListKitchen L, string idKitchen)
{
  adrKitchen P = L.first;
  bool found = false;
  while (P != Nil && !found)
  {
    if (P->info.idKitchen == idKitchen)
    {
      found = true;
    }
    else
    {
      P = P->next;
    }
  }
  return P;
}

/* I.S. L terdefinisi, mungkin kosong
   F.S. M berisi alamat menu dengan id idMenu dan K berisi kitchen pemiliknya,
        K dan M bernilai Nil jika menu tidak ditemukan */
void searchMenu(ListKitchen L, string idMenu, adrKitchen &K, adrMenu &M)
{
  bool found = false;
  K = L.first;
  M = Nil;
  while (K != Nil && !found)
  {
    M = K->firstMenu;
    while (M != Nil && !found)
    {
      if (M->info.idMenu == idMenu)
      {
        found = true;
      }
      else
      {
        M = M->next;
      }
    }
    if (!found)
    {
      K = K->next;
    }
  }
}

/* I.S. K terdefinisi
   F.S. mengembalikan true jika menu dengan id idMenu ada di list menu K, false jika tidak */
bool isRelated(adrKitchen K, string idMenu)
{
  adrMenu M = K->firstMenu;
  bool found = false;
  while (M != Nil && !found)
  {
    if (M->info.idMenu == idMenu)
    {
      found = true;
    }
    else
    {
      M = M->next;
    }
  }
  return found;
}

/* I.S. L tidak kosong, K adalah elemen di L
   F.S. semua menu milik K dihapus, lalu K dilepas dari L dan dihapus */
void deleteKitchen(ListKitchen &L, adrKitchen K)
{
  adrMenu M = K->firstMenu;
  adrMenu hapus;
  while (M != Nil)
  {
    hapus = M;
    M = M->next;
    delete hapus;
  }
  K->firstMenu = Nil;

  if (L.first == K && L.last == K)
  {
    L.first = Nil;
    L.last = Nil;
  }
  else if (L.first == K)
  {
    L.first = K->next;
    L.first->prev = Nil;
  }
  else if (L.last == K)
  {
    L.last = K->prev;
    L.last->next = Nil;
  }
  else
  {
    K->prev->next = K->next;
    K->next->prev = K->prev;
  }
  delete K;
}

/* I.S. K terdefinisi, M adalah menu milik K
   F.S. M dilepas dari list menu K dan dihapus */
void deleteMenu(adrKitchen K, adrMenu M)
{
  adrMenu Q;
  if (K->firstMenu == M)
  {
    K->firstMenu = M->next;
  }
  else
  {
    Q = K->firstMenu;
    while (Q->next != M)
    {
      Q = Q->next;
    }
    Q->next = M->next;
  }
  M->next = Nil;
  delete M;
}

/* I.S. K terdefinisi
   F.S. mengembalikan jumlah menu milik kitchen K */
int countMenu(adrKitchen K)
{
  int jumlah = 0;
  adrMenu M = K->firstMenu;
  while (M != Nil)
  {
    jumlah++;
    M = M->next;
  }
  return jumlah;
}

/* I.S. L terdefinisi
   F.S. mengembalikan 1 jika menu dengan id idMenu ditemukan, 0 jika tidak */
int countKitchenOfMenu(ListKitchen L, string idMenu)
{
  adrKitchen K;
  adrMenu M;
  searchMenu(L, idMenu, K, M);
  if (M != Nil)
  {
    return 1;
  }
  else
  {
    return 0;
  }
}

/* I.S. L terdefinisi, mungkin kosong
   F.S. menampilkan setiap kitchen beserta menunya */
void displayKitchenWithMenu(ListKitchen L)
{
  adrKitchen K = L.first;
  if (isEmptyKitchen(L))
  {
    cout << "Belum ada kitchen." << endl;
  }
  while (K != Nil)
  {
    cout << "[" << K->info.idKitchen << "] " << K->info.namaKitchen
         << " | " << K->info.alamat << " | " << K->info.jamOperasional
         << " | rating " << K->info.rating << endl;
    displayMenuKitchen(K);
    cout << endl;
    K = K->next;
  }
}

/* I.S. L terdefinisi, mungkin kosong
   F.S. menampilkan setiap menu beserta kitchen pemiliknya */
void displayMenuWithKitchen(ListKitchen L)
{
  adrKitchen K = L.first;
  adrMenu M;
  int jumlah = 0;
  while (K != Nil)
  {
    M = K->firstMenu;
    while (M != Nil)
    {
      cout << M->info.idMenu << " " << M->info.namaMenu
           << " -> " << K->info.idKitchen << " " << K->info.namaKitchen << endl;
      jumlah++;
      M = M->next;
    }
    K = K->next;
  }
  if (jumlah == 0)
  {
    cout << "Belum ada menu." << endl;
  }
}

/* I.S. K terdefinisi
   F.S. menampilkan semua menu milik kitchen K */
void displayMenuKitchen(adrKitchen K)
{
  adrMenu M = K->firstMenu;
  if (isEmptyMenu(K))
  {
    cout << "  (belum ada menu)" << endl;
  }
  while (M != Nil)
  {
    cout << "  " << M->info.idMenu << " " << M->info.namaMenu
         << " | " << M->info.kategori << " | Rp" << M->info.harga
         << " | stok " << M->info.stok << endl;
    M = M->next;
  }
}

/* I.S. K terdefinisi
   F.S. mengembalikan rata-rata harga menu milik K, atau 0 jika K belum punya menu */
float averagePrice(adrKitchen K)
{
  int total = 0;
  int jumlah = countMenu(K);
  adrMenu M = K->firstMenu;
  while (M != Nil)
  {
    total = total + M->info.harga;
    M = M->next;
  }
  if (jumlah == 0)
  {
    return 0;
  }
  else
  {
    return (float)total / jumlah;
  }
}

/* I.S. K terdefinisi
   F.S. mengembalikan persentase menu K yang stoknya 0, atau 0 jika K belum punya menu */
float soldOutPercentage(adrKitchen K)
{
  int habis = 0;
  int jumlah = countMenu(K);
  adrMenu M = K->firstMenu;
  while (M != Nil)
  {
    if (M->info.stok == 0)
    {
      habis++;
    }
    M = M->next;
  }
  if (jumlah == 0)
  {
    return 0;
  }
  else
  {
    return (float)habis / jumlah * 100;
  }
}

/* I.S. L terdefinisi, mungkin kosong
   F.S. menampilkan jumlah menu, rata-rata harga, dan persentase menu habis setiap kitchen */
void displayStatistik(ListKitchen L)
{
  adrKitchen K = L.first;
  if (isEmptyKitchen(L))
  {
    cout << "Belum ada kitchen." << endl;
  }
  while (K != Nil)
  {
    cout << "[" << K->info.idKitchen << "] " << K->info.namaKitchen << endl;
    cout << "  Jumlah menu : " << countMenu(K) << endl;
    if (isEmptyMenu(K))
    {
      cout << "  Rata-rata : belum ada menu" << endl;
      cout << "  Menu habis : belum ada menu" << endl;
    }
    else
    {
      cout << "  Rata-rata : Rp" << averagePrice(K) << endl;
      cout << "  Menu habis : " << soldOutPercentage(K) << "%" << endl;
    }
    K = K->next;
  }
}
