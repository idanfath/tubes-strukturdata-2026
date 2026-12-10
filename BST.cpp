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

void insertBST(adrBST &root, adrBST P)
{
  if (root == Nil)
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

adrBST searchBST(adrBST root, string key)
{
  if (root == Nil || root->key == key)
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

adrBST deleteBST(adrBST root, string key)
{
  adrBST temp;
  if (root == Nil)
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
    if (root->left == Nil)
    {
      temp = root->right;
      delete root;
      return temp;
    }
    else if (root->right == Nil)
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

void inOrder(adrBST root)
{
  if (root != Nil)
  {
    inOrder(root->left);
    cout << root->key << " ";
    inOrder(root->right);
  }
}

void preOrder(adrBST root)
{
  if (root != Nil)
  {
    cout << root->key << " ";
    preOrder(root->left);
    preOrder(root->right);
  }
}

void postOrder(adrBST root)
{
  if (root != Nil)
  {
    postOrder(root->left);
    postOrder(root->right);
    cout << root->key << " ";
  }
}

adrBST minBST(adrBST root)
{
  if (root->left == Nil)
  {
    return root;
  }
  else
  {
    return minBST(root->left);
  }
}

adrBST maxBST(adrBST root)
{
  if (root->right == Nil)
  {
    return root;
  }
  else
  {
    return maxBST(root->right);
  }
}

int heightBST(adrBST root)
{
  int kiri, kanan;
  if (root == Nil)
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

int countNodeBST(adrBST root)
{
  if (root == Nil)
  {
    return 0;
  }
  else
  {
    return 1 + countNodeBST(root->left) + countNodeBST(root->right);
  }
}
