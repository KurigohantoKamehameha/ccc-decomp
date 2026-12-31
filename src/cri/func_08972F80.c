#include "game/ref.h"
#include "game/addr.h"

struct Settings { int enabled; REF(char) path; REF(char) path2; char buffer[0x100]; char buffer2[0x100]; };
extern REF(void) D_08AF0D5C;
extern struct Settings D_08AF0D64;
extern const char D_08A22108[];
extern void criCs_Enter(void *);
extern void criCs_Leave(void *);
extern void func_089845E4(char *, int, const char *, const char *);

int func_08972F80(const char *path, const char *path2)
{
    int none;
    criCs_Enter(D_08AF0D5C);
    if (path == 0) {
        D_08AF0D64.path = 0;
        D_08AF0D64.buffer[0] = 0;
    } else {
        func_089845E4(D_08AF0D64.buffer, 0x100, D_08A22108, path);
        D_08AF0D64.path = D_08AF0D64.buffer;
    }
    if (path2 == 0) {
        D_08AF0D64.path2 = 0;
        D_08AF0D64.buffer2[0] = 0;
    } else {
        func_089845E4(D_08AF0D64.buffer2, 0x100, D_08A22108, path2);
        D_08AF0D64.path2 = D_08AF0D64.buffer2;
    }
    none = 0;
    if ((Addr)path != none)
        D_08AF0D64.enabled = 1;
    else
        D_08AF0D64.enabled = 0;
    criCs_Leave(D_08AF0D5C);
    return 0;
}
