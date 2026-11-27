#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "MLL.h"

typedef struct nodeBST *adrBST;

struct nodeBST
{
  string key;
  adrKitchen data;
  adrBST left;
  adrBST right;
};

/* I.S. sembarang
   F.S. terbentuk tree kosong, root bernilai Nil */
void createTree(adrBST &root);

/* I.S. key berisi id kitchen, data menunjuk elemen kitchen di MLL
   F.S. mengembalikan alamat node baru berisi key dan data, left dan right bernilai Nil */
adrBST createNodeBST(string key, adrKitchen data);

/* I.S. root mungkin kosong, P sudah dialokasi
   F.S. P masuk ke tree sesuai aturan BST, tidak dimasukkan jika key sudah ada */
void insertBST(adrBST &root, adrBST P);

/* I.S. root mungkin kosong
   F.S. mengembalikan alamat node dengan key tersebut, atau Nil jika tidak ada */
adrBST searchBST(adrBST root, string key);

/* I.S. root mungkin kosong
   F.S. menampilkan key setiap node secara in-order */
void inOrder(adrBST root);

/* I.S. root mungkin kosong
   F.S. menampilkan key setiap node secara pre-order */
void preOrder(adrBST root);

/* I.S. root mungkin kosong
   F.S. menampilkan key setiap node secara post-order */
void postOrder(adrBST root);

#endif
