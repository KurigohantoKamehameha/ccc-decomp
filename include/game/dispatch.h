#ifndef GAME_DISPATCH_H
#define GAME_DISPATCH_H
#include "game/ref.h"
#include "game/addr.h"
#include "game/ref.h"

// Virtual functions, method pointers and constructors in the layout of the original compiler.
// A vtable is an array of 8-byte entries with the destructor in slot 1. Other compilers lay it out differently, so
// the port (CCC_PORT) reads the tables by hand. VTABLE stands where the vtable pointer is.

#ifndef CCC_PORT

#define VTABLE
#define VIRTUAL(slot, type, name, params, types, args) virtual type name params
#define VIRTUAL_DTOR(type) virtual ~type()
#define ORIGINAL_CTOR(type, params, types, args, function) type params
#define ORIGINAL_DTOR(type, function, flags) ~type()
#define HAS_METHOD(method) (*((const Fn *)method))
#define CALL_METHOD(object, method) (object->**((const Fn *)method))()

#else

typedef struct VirtualEntry {
    short offset;
    short index;
    REF(void) function;
} VirtualEntry;

enum {
    DTOR_SLOT = 1,
    DTOR_DELETE = 3
};

#define VTABLE REF(const VirtualEntry) vtable;
#define VIRTUAL(slot, type, name, params, types, args)                                                                 \
    type name params                                                                                                   \
    {                                                                                                                  \
        void *self = (char *)this + vtable[slot].offset;                                                               \
        return ((type(*) types)vtable[slot].function)args;                                                             \
    }
// The original destructor frees the object itself when it is told to delete.
#define VIRTUAL_DTOR(type)                                                                                             \
    static void operator delete(void *) {}                                                                             \
    ~type()                                                                                                            \
    {                                                                                                                  \
        void *self = (char *)this + vtable[DTOR_SLOT].offset;                                                          \
        ((void (*)(void *, int))vtable[DTOR_SLOT].function)(self, DTOR_DELETE);                                        \
    }
#define ORIGINAL_CTOR(type, params, types, args, function)                                                             \
    type params                                                                                                        \
    {                                                                                                                  \
        void *self = this;                                                                                             \
        ((void(*) types)function) args;                                                                                \
    }
#define ORIGINAL_DTOR(type, function, flags)                                                                           \
    static void operator delete(void *) {}                                                                             \
    ~type() { ((void (*)(void *, int))function)(this, flags); }

// A method pointer is an offset for `this`, a slot (0: not virtual) and the function or the place of the vtable.
static inline void CallMethod(void *object, const void *method)
{
    const VirtualEntry *entry = (const VirtualEntry *)method;
    char *self = (char *)object + entry->offset;
    if (entry->index) {
        entry = *(REF(const VirtualEntry) *)(self + (Addr)entry->function) + entry->index;
        self += entry->offset;
    }
    ((void (*)(void *))entry->function)(self);
}

static inline bool HasMethod(const void *method)
{
    const VirtualEntry *entry = (const VirtualEntry *)method;
    return entry->index || entry->function;
}
#define HAS_METHOD(method) HasMethod(method)
#define CALL_METHOD(object, method) CallMethod(object, method)

#endif

#endif
