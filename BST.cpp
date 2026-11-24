#include "BST.h"

void createTree(adrBST &root)
{
  root = Nil;
}

adrBST createNodeBST(string key, adrKitchen data)
{
  adrBST P = new nodeBST;
  P->key = key;
  P->data = data;
  P->left = Nil;
  P->right = Nil;
  return P;
}
