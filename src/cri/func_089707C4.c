#include "game/addr.h"
extern void func_0897C300(Addr, int *);
extern void func_0897C448(Addr, int *);
extern void func_0897C4A8(Addr, int *);
extern int func_0897AC98(Addr);

int func_089707C4(int loader, int *out, int *error)
{
    int status, buffer, code;
    *error = 0;
    buffer = 0;
    code = 0;
    func_0897C300(loader, &status);
    switch (status) {
    case 2:
        func_0897C448(loader, &buffer);
        break;
    case 3:
        func_0897C4A8(loader, &code);
        break;
    default:
        return 1;
    }
    *out = buffer;
    func_0897AC98(loader);
    if (buffer != 0)
        return 2;
    if (code == -11)
        *error = 3;
    else
        *error = 2;
    return 3;
}
