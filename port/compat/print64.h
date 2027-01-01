// A call with any number of arguments would take the 4 bytes of a stored pointer for a whole one, with what lies behind them.
#ifndef PORT_PRINT64_H
#define PORT_PRINT64_H

#include "game/addr.h"
#include "game/ref.h"

// Some files include this inside of extern "C".
extern "C++" {
template <class T> T *Print_Open(const Ref<T> &pointer) { return pointer; }
template <class T> const T &Print_Open(const T &value) { return value; }
#if CCC_ADDRESS_START
// The address of a text is often in an int. A number loses nothing when it is wider.
inline intptr_t Print_Open(int value) { return Addr(value); }
inline intptr_t Print_Open(unsigned int value) { return Addr(value); }
inline intptr_t Print_Open(Addr value) { return (intptr_t)Address_Open(value); }
#endif

template <class... Values> int sprintf(char *to, const char *format, const Values &...values)
{
    int (*const print)(char *, const char *, ...) = sprintf;
    return print(to, format, Print_Open(values)...);
}
}

#endif
