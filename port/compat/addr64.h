// The number that can hold a pointer, for systems where addresses do not start at 0 (psp/address.h). The game often keeps one in an int
// before it uses it, so the start is added again when it becomes wide.
#ifndef PORT_ADDR64_H
#define PORT_ADDR64_H

#include "../psp/address.h"

// Some files include this inside of extern "C".
extern "C++" {
template <class T> class Ref;

struct Addr {
    intptr_t number;

    Addr() = default;
    Addr(const Addr &) = default;
    Addr &operator=(const Addr &) = default;
    Addr(int value) : number(Widen(value)) {}
    Addr(unsigned int value) : number(Widen((int)value)) {}
    Addr(long value) : number(value) {}
    Addr(unsigned long value) : number((intptr_t)value) {}
    Addr(long long value) : number((intptr_t)value) {}
    Addr(unsigned long long value) : number((intptr_t)value) {}
    Addr(bool value) : number(value) {}
    Addr(char value) : number(value) {}
    Addr(unsigned char value) : number(value) {}
    Addr(short value) : number(value) {}
    Addr(unsigned short value) : number(value) {}
    template <class T> Addr(T *pointer) : number((intptr_t)pointer) {}
    template <class T> explicit Addr(const Ref<T> &pointer) : number((intptr_t)(T *)pointer) {}

    Addr &operator+=(intptr_t value) { return number += value, *this; }
    Addr &operator-=(intptr_t value) { return number -= value, *this; }
    Addr &operator&=(intptr_t value) { return number &= value, *this; }
    Addr &operator|=(intptr_t value) { return number |= value, *this; }
    Addr &operator++() { return *this += 1; }
    Addr operator++(int)
    {
        const Addr before = *this;
        number++;
        return before;
    }
    Addr &operator--() { return *this -= 1; }
    Addr operator--(int)
    {
        const Addr before = *this;
        number--;
        return before;
    }

    operator intptr_t() const { return number; }
    template <class T> explicit operator T *() const { return (T *)Address_Open(number); }

    // Friends inside of the class do not take part when none of both is an Addr.
    friend bool operator==(Addr a, Addr b) { return (uint32_t)a.number == (uint32_t)b.number; }
    friend bool operator!=(Addr a, Addr b) { return !(a == b); }
#define COMPARE_WITH(type)                                                                                             \
    friend bool operator==(Addr a, type b) { return a == Addr(b); }                                                    \
    friend bool operator==(type a, Addr b) { return Addr(a) == b; }                                                    \
    friend bool operator!=(Addr a, type b) { return !(a == Addr(b)); }                                                 \
    friend bool operator!=(type a, Addr b) { return !(Addr(a) == b); }
    COMPARE_WITH(int)
    COMPARE_WITH(unsigned int)
    COMPARE_WITH(long)
#undef COMPARE_WITH

private:
    // Another number that looks like an address does not mind either: what counts of it are the lower 4 bytes.
    static intptr_t Widen(int value) { return Address_IsPlace((uint32_t)value) ? CCC_ADDRESS_START + (intptr_t)value : value; }
};

typedef Addr UAddr;
}

#endif
