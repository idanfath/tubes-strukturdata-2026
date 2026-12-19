#include "BST.h"

/* I.S. sembarang
   F.S. terbentuk tree kosong, root bernilai nullptr */
void createTree(adrBST &root)
{
  root = nullptr;
}

/* I.S. key berisi id kitchen, data menunjuk elemen kitchen di MLL
   F.S. mengembalikan alamat node baru berisi key dan data, left dan right bernilai nullptr */
adrBST createNodeBST(string key, adrKitchen data)
{
  adrBST P = new nodeBST;
  P->key = key;
  P->data = data;
  P->left = nullptr;
  P->right = nullptr;
  return P;
}

/* I.S. root mungkin kosong, P sudah dialokasi
   F.S. P masuk ke tree sesuai aturan BST, tidak dimasukkan jika key sudah ada */
void insertBST(adrBST &root, adrBST P)
{
  if (root == nullptr)
  {
    root = P;
  }
  else if (P->key < root->key)
  {
    insertBST(root->left, P);
  }
  else if (P->key > root->key)
  {
    insertBST(root->right, P);
  }
}

/* I.S. root mungkin kosong
   F.S. mengembalikan alamat node dengan key tersebut, atau nullptr jika tidak ada */
adrBST searchBST(adrBST root, string key)
{
  if (root == nullptr || root->key == key)
  {
    return root;
  }
  else if (key < root->key)
  {
    return searchBST(root->left, key);
  }
  else
  {
    return searchBST(root->right, key);
  }
}

/* I.S. root mungkin kosong
   F.S. node dengan key tersebut dihapus jika ada, mengembalikan root yang baru */
adrBST deleteBST(adrBST root, string key)
{
  adrBST temp;
  if (root == nullptr)
  {
    return root;
  }
  if (key < root->key)
  {
    root->left = deleteBST(root->left, key);
  }
  else if (key > root->key)
  {
    root->right = deleteBST(root->right, key);
  }
  else
  {
    if (root->left == nullptr)
    {
      temp = root->right;
      delete root;
      return temp;
    }
    else if (root->right == nullptr)
    {
      temp = root->left;
      delete root;
      return temp;
    }
    else
    {
      temp = minBST(root->right);
      root->key = temp->key;
      root->data = temp->data;
      root->right = deleteBST(root->right, temp->key);
    }
  }
  return root;
}

/* I.S. root mungkin kosong
   F.S. menampilkan key setiap node secara in-order */
void inOrder(adrBST root)
{
  if (root != nullptr)
  {
    inOrder(root->left);
    cout << root->key << " ";
    inOrder(root->right);
  }
}

/* I.S. root mungkin kosong
   F.S. menampilkan key setiap node secara pre-order */
void preOrder(adrBST root)
{
  if (root != nullptr)
  {
    cout << root->key << " ";
    preOrder(root->left);
    preOrder(root->right);
  }
}

/* I.S. root mungkin kosong
   F.S. menampilkan key setiap node secara post-order */
void postOrder(adrBST root)
{
  if (root != nullptr)
  {
    postOrder(root->left);
    postOrder(root->right);
    cout << root->key << " ";
  }
}

/* I.S. root tidak kosong
   F.S. mengembalikan alamat node dengan key terkecil */
adrBST minBST(adrBST root)
{
  if (root->left == nullptr)
  {
    return root;
  }
  else
  {
    return minBST(root->left);
  }
}

/* I.S. root tidak kosong
   F.S. mengembalikan alamat node dengan key terbesar */
adrBST maxBST(adrBST root)
{
  if (root->right == nullptr)
  {
    return root;
  }
  else
  {
    return maxBST(root->right);
  }
}

/* I.S. root mungkin kosong
   F.S. mengembalikan tinggi tree, 0 jika tree kosong */
int heightBST(adrBST root)
{
  int kiri, kanan;
  if (root == nullptr)
  {
    return 0;
  }
  kiri = heightBST(root->left);
  kanan = heightBST(root->right);
  if (kiri > kanan)
  {
    return 1 + kiri;
  }
  else
  {
    return 1 + kanan;
  }
}

/* I.S. root mungkin kosong
   F.S. mengembalikan jumlah node di tree */
int countNodeBST(adrBST root)
{
  if (root == nullptr)
  {
    return 0;
  }
  else
  {
    return 1 + countNodeBST(root->left) + countNodeBST(root->right);
  }
}
