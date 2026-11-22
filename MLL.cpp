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
