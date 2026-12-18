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

void createTree(adrBST &root);

adrBST createNodeBST(string key, adrKitchen data);

void insertBST(adrBST &root, adrBST P);

adrBST searchBST(adrBST root, string key);

adrBST deleteBST(adrBST root, string key);

void inOrder(adrBST root);

void preOrder(adrBST root);

void postOrder(adrBST root);

adrBST minBST(adrBST root);

adrBST maxBST(adrBST root);

int heightBST(adrBST root);

int countNodeBST(adrBST root);

#endif
