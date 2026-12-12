#include "MLL.h"

void createListKitchen(ListKitchen &L)
{
  L.first = Nil;
  L.last = Nil;
}

bool isEmptyKitchen(ListKitchen L)
{
  return L.first == Nil;
}

bool isEmptyMenu(adrKitchen K)
{
  return K->firstMenu == Nil;
}

adrKitchen createElemenKitchen(Kitchen x)
{
  adrKitchen P = new elmKitchen;
  P->info = x;
  P->prev = Nil;
  P->next = Nil;
  P->firstMenu = Nil;
  return P;
}

adrMenu createElemenMenu(Menu x)
{
  adrMenu P = new elmMenu;
  P->info = x;
  P->next = Nil;
  return P;
}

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

void insertFirstMenu(adrKitchen K, adrMenu P)
{
  P->next = K->firstMenu;
  K->firstMenu = P;
}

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
