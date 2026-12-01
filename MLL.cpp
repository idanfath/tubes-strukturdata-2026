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
