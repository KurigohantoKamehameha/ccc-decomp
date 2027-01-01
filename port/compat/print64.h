// A call with any number of arguments would take the 4 bytes of a stored pointer for a whole one, with what lies behind them.
#ifndef PORT_PRINT64_H
#define PORT_PRINT64_H

#include "game/ref.h"

// Some files include this inside of extern "C".
extern "C++" {
template <class T> T *Print_Open(const Ref<T> &pointer) { return pointer; }
template <class T> const T &Print_Open(const T &value) { return value; }

template <class... Values> int sprintf(char *to, const char *format, const Values &...values)
{
    int (*const print)(char *, const char *, ...) = sprintf;
    return print(to, format, Print_Open(values)...);
}
}

#endif
