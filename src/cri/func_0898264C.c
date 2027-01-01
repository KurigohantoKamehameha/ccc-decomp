#include "game/ref.h"
#include "game/addr.h"

struct Table
{
  int f00;
  REF(void) first;
  REF(void) second;
  REF(void) third;
  int firstCount;
  int secondCount;
  int thirdCount;
  int f1C;
  int pad20[2];
  unsigned short kind;
};
struct Header
{
  int f00;
  int f04;
  int f08;
  int pad0C[17];
#ifdef CCC_BIG_ENDIAN
  long long size;
  int pad58[2];
#else
  int size;
  int pad54[3];
#endif
  unsigned hash;
  int pad64[7];
  unsigned short kind;
  short pad82[13];
  int checked;
};
extern int func_08980B88(unsigned char *);
extern void *func_08986D70(int, void *, int);
extern void *func_08980AC0(void *, int, const char *, int *);
extern void func_08986F98(void *);
extern int func_0898625C(void *);
extern void func_089825D8(struct Table *);
extern int D_08A2B7F8;
extern const char D_08A24A44[];
extern const char D_08A24A4C[];
extern const char D_08A24A54[];
inline static void decode(unsigned char *data, unsigned size)
{
  unsigned i;
  int key = 0x655F;
  for (i = 0; i < size; i++)
  {
    *(data++) ^= key;
    key *= 0x4115;
  }

}

inline static unsigned checksum(unsigned hash, unsigned char *data, unsigned size)
{
  while ((size--) != 0)
    hash = (hash * 0x301) + (*(data++));

  return (hash != 0) ? (~hash) : (~1);
}

int func_0898264C(struct Table *table, unsigned char *data, struct Header *header, int heap, int context)
{
  int sizes[3];
  void *root;
  void *first;
  void *second;
  void *third;
  int size;
  int firstSize;
  int id = header->f08;
  size = header->size - 0x10;
  table->f00 = id;
  table->f1C = context;
  table->kind = header->kind;
  sizes[0] = 0;
  sizes[1] = 0;
  sizes[2] = 0;
  if (func_08980B88(data) == 1)
  {
    decode(data + 0x10, size);
  }
  if (((D_08A2B7F8 != 0) && (header->hash != 0)) && (header->checked != 0))
  {
    if (header->hash != checksum(0xBEEF00, data + 0x10, size))
    {
      return 0;
    }
  }
  root = func_08986D70(heap, data + 0x10, header->size);
  if (root == 0)
  {
    header->hash = 0;
    return 0;
  }
  first = func_08980AC0(root, 0, D_08A24A44, &sizes[0]);
  second = func_08980AC0(root, 0, D_08A24A4C, &sizes[1]);
  third = func_08980AC0(root, 0, D_08A24A54, &sizes[2]);
  func_08986F98(root);
  firstSize = sizes[0];
  table->first = func_08986D70(heap, first, firstSize);
  if (table->first == 0)
  {
    func_089825D8(table);
    header->hash = 0;
    return 0;
  }
  table->second = func_08986D70(heap, second, sizes[1]);
  if (table->second == 0)
  {
    func_089825D8(table);
    header->hash = 0;
    return 0;
  }
  table->third = func_08986D70(heap, third, sizes[2]);
  if (table->third == 0)
  {
    func_089825D8(table);
    header->hash = 0;
    return 0;
  }
  table->firstCount = func_0898625C(table->first);
  table->secondCount = func_0898625C(table->second);
  table->thirdCount = func_0898625C(table->third);
  return 1;
}
