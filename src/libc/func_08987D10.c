#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Heap { int f00, f04, f08; };
struct Column { char pad00[0xA]; short f0A; char pad0C[0x1C]; };
struct Cache { int index, row; };
struct Object { REF(struct Heap) heap; struct Heap copy; int arg; REF(char) data; int size; REF(char) rows; REF(char) strings; REF(char) f24; REF(char) binary; unsigned short columnCount, rowLength; int rowCount; REF(struct Column) columns; struct Cache cache[4]; REF(void) work; REF(void) columnWork; };
struct Header { short f00; unsigned short f02; int f04, f08, f0C; unsigned short columnCount, rowLength; int rowCount; };
struct Iff { int magic; unsigned size; };
extern REF(const char) D_08AF2A84;
extern const char D_08A25D2C[UNSIZED], D_08A25D88[UNSIZED], D_08A25DBC[UNSIZED], D_08A25DC8[UNSIZED];
extern void *memset(void *, int, UAddr);
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern int func_08987544(char *, struct Iff *);
extern int func_089875A4(char *, struct Header *);
extern int func_08986308(struct Object *, char *, struct Column *);
extern int func_08987BA8(struct Object *, unsigned);

struct Object *func_08987D10(struct Object *object, void *work, int count, struct Column *columns, void *columnWork, char *data, unsigned size, struct Heap *heap, int arg)
{
    struct Iff iff;
    struct Header header;
    unsigned i;
    char *cursor;
    int magic = 0x40555446;
    D_08AF2A84 = D_08A25D2C;
    memset(object, 0, 0x60);
    object->work = work;
    object->columnWork = columnWork;
    object->copy = *heap;
    object->arg = arg;
    object->heap = &object->copy;
    cursor = data;
    cursor += func_08987544(data, &iff);
    if (iff.magic != magic) {
        func_089848EC(0, D_08A25D88);
        return 0;
    }
    if (iff.size + 8 > size) {
        func_089848EC(0, D_08A25DC8);
        return 0;
    }
    object->size = iff.size;
    object->data = cursor;
    cursor += func_089875A4(cursor, &header);
    object->rows = object->data + header.f04;
    object->strings = object->data + header.f08;
    object->f24 = object->data + header.f02;
    object->binary = object->rows + header.f0C;
    object->columnCount = header.columnCount;
    object->rowLength = header.rowLength;
    object->rowCount = header.rowCount;
    object->columns = columns;
    if (columns == 0) {
        func_08984A78(0, D_08A25DBC, -3);
        return 0;
    }
    for (i = 0; i < object->columnCount; i++) {
        cursor += func_08986308(object, cursor, &object->columns[i]);
        object->columns[i].f0A = func_08987BA8(object, i);
    }
    object->cache[0].index = -1;
    object->cache[0].row = 0;
    object->cache[1].index = -1;
    object->cache[1].row = 0;
    object->cache[2].index = -1;
    object->cache[2].row = 0;
    object->cache[3].index = -1;
    object->cache[3].row = 0;
    return object;
}
