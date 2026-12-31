#include "game/addr.h"
#include "game/unsized.h"
struct Reader { char pad00[8]; int f08; char f0C[0xA0]; int fAC; char padB0[4]; int status; char padB8[0xC]; char lock[0x10]; int fD4, fD8, fDC, fE0; char padE4[0x1C]; int f100; };
extern const char D_08A23ABC[UNSIZED];
extern struct { long long limit; } D_08AF14F8;
extern int func_08984348(void *, int);
extern void func_08984A78(int, const char *, int);
extern int func_0897B98C(struct Reader *, long long, int, Addr, int);
extern int func_0896EB0C(int, int);
extern void func_0897BF90(struct Reader *);
extern void func_0897DFBC(int, void *);
extern void func_0897AF5C(struct Reader *);

int func_0897B460(struct Reader *reader, Addr unused, long long offset, int size, Addr buffer, int limit)
{
    int result, status;
    if (func_08984348(reader->lock, 1) == 1) {
        func_08984A78(0, D_08A23ABC, -4);
        return -4;
    }
    reader->fDC = reader->fD4;
    reader->fE0 = reader->fD8;
    result = func_0897B98C(reader, offset, size, buffer, limit);
    status = reader->status;
    func_08984348(reader->lock, 0);
    if (D_08AF14F8.limit >= size && func_0896EB0C(reader->f100, reader->f08) != 0) {
        func_0897BF90(reader);
        status = reader->status;
    }
    if (status == 1)
        func_0897DFBC(reader->fAC, reader->f0C);
    else
        func_0897AF5C(reader);
    return result;
}
