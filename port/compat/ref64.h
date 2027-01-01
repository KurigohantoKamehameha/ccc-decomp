// Pointers in the game's memory on 64-bit systems: 4 bytes, turned into a real pointer whenever they are read (include/game/ref.h).
#ifndef PORT_REF64_H
#define PORT_REF64_H

#include "../psp/address.h"

#if CCC_ADDRESS_START
#include "addr64.h"

// Callbacks often get an address as an int. It has to be whole again when the other function takes a pointer.
template <class T> struct WideArgument {
    typedef T Type;
};
template <> struct WideArgument<int> {
    typedef Addr Type;
};
template <> struct WideArgument<unsigned int> {
    typedef Addr Type;
};

template <class T> class Ref;
template <class T> struct Callable {};
template <class Result, class... Arguments> struct Callable<Result(Arguments...)> {
    Result operator()(Arguments... arguments) const
    {
        Result (*const function)(Arguments...) = *(const Ref<Result(Arguments...)> *)this;
        return ((Result(*)(typename WideArgument<Arguments>::Type...))function)(arguments...);
    }
};
#define CALLABLE(type) : public Callable<type>
#else
#define CALLABLE(type)
#endif

template <class T> class Ref CALLABLE(T) {
public:
    Ref() = default;
    Ref(const Ref &) = default;
    Ref &operator=(const Ref &) = default;
    // From any pointer or number, as in the C of the game. The 32-bit builds check the types.
    template <class U> Ref(const U &value) : m_Address(From(value)) {}
    template <class U> Ref &operator=(const U &value)
    {
        m_Address = From(value);
        return *this;
    }

    template <class U> void operator=(const U &value) volatile { m_Address = From(value); }

    operator T *() const { return Get(); }
    operator T *() const volatile { return (T *)Address_Get(m_Address); }
    template <class U> explicit operator U() const { return (U)Get(); }
    explicit operator int() const { return (int)m_Address; }
    explicit operator unsigned int() const { return m_Address; }
    T *operator->() const { return Get(); }

    Ref &operator+=(long count) { return *this = Get() + count; }
    Ref &operator-=(long count) { return *this = Get() - count; }
    Ref &operator++() { return *this += 1; }
    Ref &operator--() { return *this -= 1; }
    T *operator++(int)
    {
        T *before = Get();
        *this += 1;
        return before;
    }
    T *operator--(int)
    {
        T *before = Get();
        *this -= 1;
        return before;
    }

private:
    T *Get() const { return (T *)Address_Get(m_Address); }
    template <class U> static uint32_t From(U *pointer) { return Address_Of((const void *)pointer); }
    template <class U> static uint32_t From(const Ref<U> &other) { return Address_Of((const void *)(U *)other); }
    static uint32_t From(int address) { return (uint32_t)address; }
    static uint32_t From(unsigned int address) { return address; }
    static uint32_t From(long address) { return Address_Of((const void *)address); }
    static uint32_t From(unsigned long address) { return Address_Of((const void *)address); }
    static uint32_t From(long long address) { return Address_Of((const void *)address); }
    static uint32_t From(unsigned long long address) { return Address_Of((const void *)address); }
    static uint32_t From(decltype(nullptr)) { return 0; }

    uint32_t m_Address;
};

template <class T> struct RefTarget;
template <class T> struct RefTarget<T *> { typedef T Type; };

#define REF(type) Ref<type>
#define REF_OF(pointer) Ref<typename RefTarget<pointer>::Type>
#define REF_FUNCTION(result, name, arguments) Ref<result arguments> name

#endif
