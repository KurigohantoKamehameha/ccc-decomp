#include "game/ref.h"

struct ErrorText {
    int code;
    REF(const char) text;
};

extern const struct ErrorText D_08A25400[];
extern const char D_08A25310[];

const char *func_08984B14(int code)
{
    int i;
    for (i = 0; D_08A25400[i].text; i++) {
        if (D_08A25400[i].code == code)
            return D_08A25400[i].text;
    }
    return D_08A25310;
}
