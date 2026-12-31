#include "game/ref.h"
#include "game/addr.h"

struct Reader { int id, handle; int f08, status, f10, error, f18, f1C; int f20, f24; long long size; char pad30[0x35]; char f65; char pad66[5]; char f6B, f6C; char pad6D[7]; REF_FUNCTION(void, callback, (int, struct Reader *, int, int, int, int, int)); int arg; };
extern int D_08AF1504;
extern int func_089788F4(Addr, int, int *);
extern int func_08978984(Addr, int, int, int, int *);
extern void func_089789F0(Addr, int, long long *);

int func_0897CA44(struct Reader *reader)
{
    long long size;
    int busy, result;
    if (reader->handle != 0) {
        func_089789F0(reader->id, reader->handle, &size);
        reader->size = size;
        reader->status = 2;
        return 1;
    }
    if (D_08AF1504 != 0)
        return 0;
    if (reader->f65 != 0) {
        func_089788F4(reader->id, reader->f20, &busy);
        if (busy == 0) {
            reader->status = 7;
            reader->error = 1;
            return 0;
        }
    }
    if (reader->callback != 0)
        reader->callback(reader->arg, reader, 1, reader->f20, 0, 0, 0);
    result = func_08978984(reader->id, reader->f20, reader->f6C == 1 ? 10 : 3, 0, &reader->handle);
    if (reader->callback != 0)
        reader->callback(reader->arg, reader, 2, reader->f20, 0, 0, 0);
    if (result != 0 || reader->handle == 0) {
        reader->status = 7;
        reader->error = 2;
        reader->f18 = result;
        return 0;
    }
    {
        int id = reader->id;
        reader->f6B = 1;
        func_089789F0(id, reader->handle, &size);
    }
    reader->size = size;
    reader->status = 2;
    return 0;
}
