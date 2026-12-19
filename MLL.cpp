#include "MLL.h"

/* I.S. sembarang
   F.S. terbentuk list kitchen kosong, L.first dan L.last bernilai nullptr */
void createListKitchen(ListKitchen &L)
{
  L.first = nullptr;
  L.last = nullptr;
}

/* I.S. L terdefinisi
   F.S. mengembalikan true jika list kitchen kosong, false jika tidak */
bool isEmptyKitchen(ListKitchen L)
{
  return L.first == nullptr;
}

/* I.S. K terdefinisi
   F.S. mengembalikan true jika kitchen K belum punya menu, false jika sudah */
bool isEmptyMenu(adrKitchen K)
{
  return K->firstMenu == nullptr;
}

/* I.S. x berisi data kitchen
   F.S. mengembalikan alamat elemen kitchen baru berisi x, prev, next, dan firstMenu bernilai nullptr */
adrKitchen createElemenKitchen(Kitchen x)
{
  adrKitchen P = new elmKitchen;
  P->info = x;
  P->prev = nullptr;
  P->next = nullptr;
  P->firstMenu = nullptr;
  return P;
}

/* I.S. x berisi data menu
   F.S. mengembalikan alamat elemen menu baru berisi x, next bernilai nullptr */
adrMenu createElemenMenu(Menu x)
{
  adrMenu P = new elmMenu;
  P->info = x;
  P->next = nullptr;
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
   F.S. mengembalikan alamat kitchen dengan id idKitchen, atau nullptr jika tidak ada */
adrKitchen searchKitchen(ListKitchen L, string idKitchen)
{
  adrKitchen P = L.first;
  bool found = false;
  while (P != nullptr && !found)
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
        K dan M bernilai nullptr jika menu tidak ditemukan */
void searchMenu(ListKitchen L, string idMenu, adrKitchen &K, adrMenu &M)
{
  bool found = false;
  K = L.first;
  M = nullptr;
  while (K != nullptr && !found)
  {
    M = K->firstMenu;
    while (M != nullptr && !found)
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
  while (M != nullptr && !found)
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
  while (M != nullptr)
  {
    hapus = M;
    M = M->next;
    delete hapus;
  }
  K->firstMenu = nullptr;

  if (L.first == K && L.last == K)
  {
    L.first = nullptr;
    L.last = nullptr;
  }
  else if (L.first == K)
  {
    L.first = K->next;
    L.first->prev = nullptr;
  }
  else if (L.last == K)
  {
    L.last = K->prev;
    L.last->next = nullptr;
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
  M->next = nullptr;
  delete M;
}

/* I.S. K terdefinisi
   F.S. mengembalikan jumlah menu milik kitchen K */
int countMenu(adrKitchen K)
{
  int jumlah = 0;
  adrMenu M = K->firstMenu;
  while (M != nullptr)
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
  if (M != nullptr)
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
  while (K != nullptr)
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
  while (K != nullptr)
  {
    M = K->firstMenu;
    while (M != nullptr)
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
  while (M != nullptr)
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
  while (M != nullptr)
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
  while (M != nullptr)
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
  while (K != nullptr)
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
      cout << "  Variasi kategori : " << countCategory(K) << endl;
      cout << "  Rata-rata : Rp" << averagePrice(K) << endl;
      cout << "  Menu habis : " << soldOutPercentage(K) << "%" << endl;
    }
    K = K->next;
  }
}

/* I.S. K terdefinisi, M adalah menu milik K
   F.S. mengembalikan true jika tidak ada menu sebelum M di list menu K yang kategorinya sama dengan M */
bool isFirstCategory(adrKitchen K, adrMenu M)
{
  adrMenu Q = K->firstMenu;
  bool sama = false;
  while (Q != M && !sama)
  {
    if (Q->info.kategori == M->info.kategori)
    {
      sama = true;
    }
    else
    {
      Q = Q->next;
    }
  }
  return !sama;
}

/* I.S. K terdefinisi
   F.S. mengembalikan jumlah kategori berbeda dari menu milik K */
int countCategory(adrKitchen K)
{
  int jumlah = 0;
  adrMenu M = K->firstMenu;
  while (M != nullptr)
  {
    if (isFirstCategory(K, M))
    {
      jumlah++;
    }
    M = M->next;
  }
  return jumlah;
}

/* I.S. K terdefinisi
   F.S. menampilkan rata-rata harga menu K untuk setiap kategori */
void displayAveragePerCategory(adrKitchen K)
{
  adrMenu M = K->firstMenu;
  adrMenu Q;
  int total, jumlah;
  if (isEmptyMenu(K))
  {
    cout << "  (belum ada menu)" << endl;
  }
  while (M != nullptr)
  {
    if (isFirstCategory(K, M))
    {
      total = 0;
      jumlah = 0;
      Q = M;
      while (Q != nullptr)
      {
        if (Q->info.kategori == M->info.kategori)
        {
          total = total + Q->info.harga;
          jumlah++;
        }
        Q = Q->next;
      }
      cout << "  " << M->info.kategori << " : Rp" << (float)total / jumlah
           << " (" << jumlah << " menu)" << endl;
    }
    M = M->next;
  }
}

/* I.S. L terdefinisi, M adalah menu di L
   F.S. mengembalikan menu lain sekategori dengan M yang selisih harganya paling kecil,
        atau nullptr jika tidak ada menu lain sekategori */
adrMenu recommendMenu(ListKitchen L, adrMenu M)
{
  adrKitchen K = L.first;
  adrMenu Q;
  adrMenu hasil = nullptr;
  int selisih;
  int selisihTerkecil = 0;
  while (K != nullptr)
  {
    Q = K->firstMenu;
    while (Q != nullptr)
    {
      if (Q != M && Q->info.kategori == M->info.kategori)
      {
        selisih = Q->info.harga - M->info.harga;
        if (selisih < 0)
        {
          selisih = -selisih;
        }
        if (hasil == nullptr || selisih < selisihTerkecil)
        {
          hasil = Q;
          selisihTerkecil = selisih;
        }
      }
      Q = Q->next;
    }
    K = K->next;
  }
  return hasil;
}
