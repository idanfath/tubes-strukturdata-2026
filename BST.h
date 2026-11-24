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

#endif
