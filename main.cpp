#include <iostream>
#include <string>
#include "MLL.h"
#include "BST.h"
using namespace std;

/* I.S. list kitchen L dan BST root kosong
   F.S. L dan root berisi data contoh: tiga kitchen dan tiga menu */
void insertDemoData(ListKitchen &L, adrBST &root)
{
  Kitchen dataKitchen[3] = {
      {"K01", "Dapur Nusantara", "Jl. Sukabirus 10", "10.00-22.00", 4.5f},
      {"K02", "Dapur Kopi", "Jl. Sukapura 5", "08.00-20.00", 4.2f},
      {"K03", "Dapur Sehat", "Jl. Telekomunikasi 1", "09.00-21.00", 4.0f}};
  Menu dataMenu[3] = {
      {"M01", "K01", "Nasi Goreng", "Makanan", 18000, 10},
      {"M02", "K01", "Es Teh", "Minuman", 5000, 0},
      {"M03", "K02", "Kopi Susu", "Minuman", 15000, 7}};
  for (int i = 0; i < 3; i++)
  {
    adrKitchen K = createElemenKitchen(dataKitchen[i]);
    insertLastKitchen(L, K);
    insertBST(root, createNodeBST(dataKitchen[i].idKitchen, K));
  }
  for (int i = 0; i < 3; i++)
  {
    adrBST N = searchBST(root, dataMenu[i].idKitchen);
    insertFirstMenu(N->data, createElemenMenu(dataMenu[i]));
  }
}

/* I.S. prompt berisi teks pertanyaan untuk pengguna
   F.S. prompt ditampilkan, mengembalikan satu baris input pengguna (boleh berisi spasi) */
string inputLine(string prompt)
{
  string s;
  cout << prompt;
  getline(cin >> ws, s);
  return s;
}

/* I.S. root mungkin kosong
   F.S. idKitchen berisi id dari input pengguna, mengembalikan node BST dengan id tersebut,
        atau nullptr dan menampilkan pesan jika kitchen tidak ditemukan */
adrBST cariKitchen(adrBST root, string &idKitchen)
{
  cout << "ID kitchen : ";
  cin >> idKitchen;
  adrBST N = searchBST(root, idKitchen);
  if (N == nullptr)
  {
    cout << "Kitchen tidak ditemukan." << endl;
  }
  return N;
}

int main()
{
  ListKitchen L;
  adrBST root;
  adrKitchen K;
  adrMenu M;
  string idKitchen, idMenu;
  int pilihan = -1;

  createListKitchen(L);
  createTree(root);
  insertDemoData(L, root);

  while (pilihan != 0)
  {
    cout << endl;
    cout << "===== CLOUD KITCHEN =====" << endl;
    cout << "1. Tambah kitchen" << endl;
    cout << "2. Tambah menu ke kitchen" << endl;
    cout << "3. Hapus kitchen beserta menunya" << endl;
    cout << "4. Hapus menu" << endl;
    cout << "5. Cari kitchen" << endl;
    cout << "6. Cari menu beserta kitchennya" << endl;
    cout << "7. Cek relasi kitchen dan menu" << endl;
    cout << "8. Tampilkan semua kitchen beserta menunya" << endl;
    cout << "9. Tampilkan semua menu beserta kitchennya" << endl;
    cout << "10. Tampilkan menu satu kitchen" << endl;
    cout << "11. Statistik setiap kitchen" << endl;
    cout << "12. Penelusuran BST" << endl;
    cout << "13. Informasi BST" << endl;
    cout << "14. Rata-rata harga per kategori satu kitchen" << endl;
    cout << "15. Rekomendasi menu sekategori dengan harga terdekat" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih: ";
    cin >> pilihan;
    cout << endl;

    if (pilihan == 1)
    {
      Kitchen dataKitchen;
      cout << "ID kitchen      : ";
      cin >> dataKitchen.idKitchen;
      if (searchBST(root, dataKitchen.idKitchen) != nullptr)
      {
        cout << "ID kitchen sudah dipakai." << endl;
      }
      else
      {
        dataKitchen.namaKitchen = inputLine("Nama kitchen    : ");
        dataKitchen.alamat = inputLine("Alamat          : ");
        dataKitchen.jamOperasional = inputLine("Jam operasional : ");
        cout << "Rating          : ";
        cin >> dataKitchen.rating;
        K = createElemenKitchen(dataKitchen);
        insertLastKitchen(L, K);
        insertBST(root, createNodeBST(dataKitchen.idKitchen, K));
        cout << "Kitchen ditambahkan." << endl;
      }
    }
    else if (pilihan == 2)
    {
      adrBST N = cariKitchen(root, idKitchen);
      if (N != nullptr)
      {
        Menu dataMenu;
        cout << "ID menu    : ";
        cin >> dataMenu.idMenu;
        searchMenu(L, dataMenu.idMenu, K, M);
        if (M != nullptr)
        {
          cout << "ID menu sudah dipakai." << endl;
        }
        else
        {
          dataMenu.idKitchen = idKitchen;
          dataMenu.namaMenu = inputLine("Nama menu  : ");
          dataMenu.kategori = inputLine("Kategori   : ");
          cout << "Harga      : ";
          cin >> dataMenu.harga;
          cout << "Stok       : ";
          cin >> dataMenu.stok;
          insertFirstMenu(N->data, createElemenMenu(dataMenu));
          cout << "Menu ditambahkan." << endl;
        }
      }
    }
    else if (pilihan == 3)
    {
      adrBST N = cariKitchen(root, idKitchen);
      if (N != nullptr)
      {
        K = N->data;
        root = deleteBST(root, idKitchen);
        deleteKitchen(L, K);
        cout << "Kitchen dan menunya dihapus." << endl;
      }
    }
    else if (pilihan == 4)
    {
      cout << "ID menu : ";
      cin >> idMenu;
      searchMenu(L, idMenu, K, M);
      if (M == nullptr)
      {
        cout << "Menu tidak ditemukan." << endl;
      }
      else
      {
        deleteMenu(K, M);
        cout << "Menu dihapus." << endl;
      }
    }
    else if (pilihan == 5)
    {
      adrBST N = cariKitchen(root, idKitchen);
      if (N != nullptr)
      {
        K = N->data;
        cout << "Nama            : " << K->info.namaKitchen << endl;
        cout << "Alamat          : " << K->info.alamat << endl;
        cout << "Jam operasional : " << K->info.jamOperasional << endl;
        cout << "Rating          : " << K->info.rating << endl;
      }
    }
    else if (pilihan == 6)
    {
      cout << "ID menu : ";
      cin >> idMenu;
      searchMenu(L, idMenu, K, M);
      if (M == nullptr)
      {
        cout << "Menu tidak ditemukan." << endl;
      }
      else
      {
        cout << "Menu     : " << M->info.namaMenu << " | " << M->info.kategori
             << " | Rp" << M->info.harga << " | stok " << M->info.stok << endl;
        cout << "Kitchen  : " << K->info.idKitchen << " " << K->info.namaKitchen << endl;
        cout << "Jumlah kitchen pemilik : " << countKitchenOfMenu(L, idMenu) << endl;
      }
    }
    else if (pilihan == 7)
    {
      adrBST N = cariKitchen(root, idKitchen);
      if (N != nullptr)
      {
        cout << "ID menu    : ";
        cin >> idMenu;
        if (isRelated(N->data, idMenu))
        {
          cout << "Menu " << idMenu << " milik kitchen " << idKitchen << "." << endl;
        }
        else
        {
          cout << "Menu " << idMenu << " bukan milik kitchen " << idKitchen << "." << endl;
        }
      }
    }
    else if (pilihan == 8)
    {
      displayKitchenWithMenu(L);
    }
    else if (pilihan == 9)
    {
      displayMenuWithKitchen(L);
    }
    else if (pilihan == 10)
    {
      adrBST N = cariKitchen(root, idKitchen);
      if (N != nullptr)
      {
        cout << "Menu " << N->data->info.namaKitchen << ":" << endl;
        displayMenuKitchen(N->data);
      }
    }
    else if (pilihan == 11)
    {
      displayStatistik(L);
    }
    else if (pilihan == 12)
    {
      cout << "In-order   : ";
      inOrder(root);
      cout << endl;
      cout << "Pre-order  : ";
      preOrder(root);
      cout << endl;
      cout << "Post-order : ";
      postOrder(root);
      cout << endl;
    }
    else if (pilihan == 13)
    {
      if (root == nullptr)
      {
        cout << "Tree kosong." << endl;
      }
      else
      {
        cout << "Minimum      : " << minBST(root)->key << endl;
        cout << "Maksimum     : " << maxBST(root)->key << endl;
        cout << "Tinggi       : " << heightBST(root) << endl;
        cout << "Jumlah node  : " << countNodeBST(root) << endl;
      }
    }
    else if (pilihan == 14)
    {
      adrBST N = cariKitchen(root, idKitchen);
      if (N != nullptr)
      {
        cout << "Rata-rata harga per kategori " << N->data->info.namaKitchen << ":" << endl;
        displayAveragePerCategory(N->data);
      }
    }
    else if (pilihan == 15)
    {
      cout << "ID menu : ";
      cin >> idMenu;
      searchMenu(L, idMenu, K, M);
      if (M == nullptr)
      {
        cout << "Menu tidak ditemukan." << endl;
      }
      else
      {
        adrMenu R = recommendMenu(L, M);
        if (R == nullptr)
        {
          cout << "Tidak ada menu lain berkategori " << M->info.kategori << "." << endl;
        }
        else
        {
          searchMenu(L, R->info.idMenu, K, M);
          cout << "Rekomendasi : " << R->info.idMenu << " " << R->info.namaMenu
               << " | Rp" << R->info.harga << " | " << K->info.namaKitchen << endl;
        }
      }
    }
    else if (pilihan != 0)
    {
      cout << "Pilihan tidak ada." << endl;
    }
  }
  cout << "Program selesai." << endl;
  return 0;
}
