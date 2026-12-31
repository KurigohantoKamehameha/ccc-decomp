#include "game/ref.h"

struct CriCheap
{
  int f0;
  REF(struct CriCheap) next;
  REF(char) top;
  int fC;
  int f10;
  char data[4];
};
extern const char D_08A24C30[];
extern const char D_08A24C70[];
extern const char D_08A24CA0[];
extern int func_089848EC(int, const char *);
int criCheap_Free(struct CriCheap *cheap, char *memory)
{
  struct CriCheap *entry;
  if (cheap == 0)
  {
    func_089848EC(0, D_08A24CA0);
    return -1;
  }
  entry = cheap;
  while (entry->top != memory)
  {
    entry = entry->next;
    if (entry == 0)
      break;
  }
  if (entry == 0)
  {
    func_089848EC(0, D_08A24C30);
    return -1;
  }
  if (entry->next != 0)
  {
    if (entry->next->next != 0)
    {
    func_089848EC(0, D_08A24C70);
    return -1;
    }
    entry->next = 0;
  }
  else
    entry->next = 0;
  entry->top = entry->data;
  return 0;
}
