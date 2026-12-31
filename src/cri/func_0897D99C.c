#include "game/ref.h"
#include "game/addr.h"

struct Config { int kind; REF(char) name; int f08; int handle; REF_FUNCTION(void, select, (void)); };
extern int D_08AF150C, D_08AF1530, D_08AF1510[8];
extern char D_08AF1534[0x1000];
extern void func_08984668(void *, int);
extern void func_0896E918(int, char *);
extern int func_0898432C(void);
extern int func_08979A4C(void);
extern void func_0897D930(void);
extern void func_0897D920(void);
extern int func_0897E450(struct Config *, char *, int);

int func_0897D99C(int arg)
{
    int kinds[8];
    struct Config config;
    char name[0x20];
    int kind, handle;
    unsigned i;
    for (i = 0; i < 8; i++)
        D_08AF1510[i] = 0;
    D_08AF150C = 1;
    D_08AF1530 = arg;
    func_08984668(D_08AF1534, 0x1000);
    for (i = 0; i < 8; i++)
        kinds[i] = -1;
    kinds[0] = 0;
    kinds[1] = 7;
    for (i = 0; i < 8; i++) {
        kind = kinds[i];
        if (kind == -1)
            break;
        func_0896E918(kind, name);
        if (kind == 7) {
            handle = func_0898432C();
            config.select = func_0897D930;
        } else {
            config.select = func_0897D920;
            handle = func_08979A4C();
        }
        config.name = name;
        config.handle = handle;
        config.f08 = 0;
        config.kind = kind;
        if (func_0897E450(&config, D_08AF1534 + kind * 0x200, 0x200) != 0)
            return -1;
    }
    return 0;
}
