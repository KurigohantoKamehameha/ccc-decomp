#include "game/ref.h"

struct Table
{
  REF(void) index;
  REF(void) data;
  int indexCount;
  int dataCount;
  unsigned short kind;
  int f14;
};
struct Header
{
  int f00;
  int f04;
  int f08;
  int pad0C[13];
#ifdef CCC_BIG_ENDIAN
  long long size;
  int pad48[5];
#else
  int size;
  int pad44[6];
#endif
  unsigned hash;
  int pad60[15];
  int checked;
};
extern unsigned short func_089835AC(struct Header *);
extern int func_08980B88(unsigned char *);
extern void *func_08986D70(int, void *, int);
extern int func_08983634(struct Header *);
extern char *func_08980AC0(void *, int, const char *, int *);
extern void func_08986F98(void *);
extern int func_0898625C(void *);
extern int D_08A2B7F8;
extern const char D_08A24A34[];
extern const char D_08A24A3C[];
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

int func_08981658(struct Table *table, unsigned char *data, struct Header *header, int heap)
{
  int indexSize;
  int dataSize;
  void *root;
  void *index;
  void *rows;
  int *rowSize;
  int size;
  unsigned short kind;
  kind = func_089835AC(header);
  size = header->size - 0x10;
  table->kind = kind;
  table->f14 = header->f08;
  indexSize = 0;
  dataSize = 0;
  if (func_08980B88(data) == 1)
  {
    decode(data + 0x10, size);
  }
  if (((D_08A2B7F8 != 0) && (header->hash != 0)) && (header->checked != 0))
  {
    if (header->hash != checksum(0xBEEFDEAD, data + 0x10, size))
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
  if (func_08983634(header) == 0)
  {
    index = func_08980AC0(root, 0, D_08A24A34, &indexSize);
    rowSize = &dataSize;
    rows = func_08980AC0(root, 0, D_08A24A3C, rowSize);
    func_08986F98(root);
    table->index = func_08986D70(heap, index, indexSize);
    if (table->index == 0)
    {
      header->hash = 0;
      return 0;
    }
    table->data = func_08986D70(heap, rows, dataSize);
    if (table->data == 0)
    {
      header->hash = 0;
      func_08986F98(table->index);
      return 0;
    }
    table->indexCount = func_0898625C(table->index);
    table->dataCount = func_0898625C(table->data);
  }
  else
  {
    table->data = root;
    table->indexCount = 0;
    table->dataCount = func_0898625C(root);
  }
  return 1;
}
