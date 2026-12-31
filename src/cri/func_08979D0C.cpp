#include "game/ref.h"

struct FileCalls {
    REF_FUNCTION(int, getStatus, (const char *, void *));
    REF_FUNCTION(int, open, (const char *, int, int));
    REF_FUNCTION(int, close, (int));
    REF_FUNCTION(long long, seek, (int, long long, int));
    REF_FUNCTION(int, read, (int, void *, unsigned int));
    REF_FUNCTION(int, write, (int, const void *, unsigned int));
};
extern "C" REF(FileCalls) D_08A2B6D8;

extern "C" int func_08979D0C(int file, const void *buffer, unsigned int size)
{
    return D_08A2B6D8->write(file, buffer, size);
}
