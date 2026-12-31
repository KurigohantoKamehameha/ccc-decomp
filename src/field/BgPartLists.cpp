#include "game/ref.h"
#include "game/addr.h"
#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/new_size.h"

inline void *operator new(NewSize, void *place)
{
    return place;
}

struct Part {
    REF(FieldModel) model;
    int index, flags;
    float alpha, rotationY;
    char pad14[0xC];
    float x, y, z;
    int f2C;

    Part(const Part &o)
        : model(o.model), index(o.index), flags(o.flags), alpha(o.alpha), rotationY(o.rotationY), x(o.x), y(o.y), z(o.z)
    {
    }
};

struct AnimPart {
    REF(FieldModel) model;
    int index, flags;
    float alpha, rotationY;
    char pad14[0xC];
    float x, y, z;
    int f2C;
    Model animModel;

    AnimPart(const AnimPart &o)
        : model(o.model), index(o.index), flags(o.flags), alpha(o.alpha), rotationY(o.rotationY), x(o.x), y(o.y),
          z(o.z), animModel(o.animModel)
    {
    }

    ~AnimPart()
    {
        Model_Unload(&animModel);
        Model_Dtor(&animModel, 2);
    }
};

struct Tag {};

inline const unsigned int &Max(const unsigned int &a, const unsigned int &b)
{
    return a < b ? b : a;
}

template <class T> inline T *CopyInto(T *first, T *last, T *out, const Tag &)
{
    T *cur = out;
    for (; first != last; ++first, ++cur)
        new (cur) T(*first);
    return cur;
}

template <class T> inline T *CopyRange(T *first, T *last, T *out)
{
    return CopyInto(first, last, out, Tag());
}

template <class T> inline T *FillInto(T *first, unsigned int n, const T &value, const Tag &)
{
    T *cur = first;
    for (; n > 0; --n, ++cur)
        new (cur) T(value);
    return cur;
}

template <class T> inline T *FillRange(T *first, unsigned int n, const T &value)
{
    return FillInto(first, n, value, Tag());
}

template <class T> inline void DestroyInto(T *first, T *last, const Tag &)
{
    for (; first != last; ++first)
        first->~T();
}

template <class T> inline void DestroyRange(T *first, T *last)
{
    DestroyInto(first, last, Tag());
}

template <class T> inline T *NewItems(unsigned int n)
{
    return n ? (T *)Mem_New(n * sizeof(T)) : 0;
}

template <class T> struct PartVector;
typedef PartVector<Part> BgPartList;
typedef PartVector<AnimPart> BgAnimPartList;

extern "C" {
void BgPartList_InsertGrow(BgPartList *list, Part *pos, const Part &value, const Tag &, unsigned int n, bool atEnd);
void BgAnimPartList_InsertGrow(
    BgAnimPartList *list, AnimPart *pos, const AnimPart &value, const Tag &, unsigned int n, bool atEnd);
}

inline void InsertGrow(BgPartList *list, Part *pos, const Part &value)
{
    BgPartList_InsertGrow(list, pos, value, Tag(), 1, true);
}

inline void InsertGrow(BgAnimPartList *list, AnimPart *pos, const AnimPart &value)
{
    BgAnimPartList_InsertGrow(list, pos, value, Tag(), 1, true);
}

template <class T> struct PartVector {
    REF(T) start;
    REF(T) finish;
    REF(T) limit;

    unsigned int size() const { return finish - start; }

    unsigned int capacity() const { return limit - start; }

    T *NewCopy(unsigned int n, T *first, T *last)
    {
        T *items = NewItems<T>(n);
        CopyInto(first, last, items, Tag());
        return items;
    }

    void Set(T *newStart, T *newFinish, T *newLimit)
    {
        start = newStart;
        finish = newFinish;
        limit = newLimit;
    }

    void PushBack(const T &value)
    {
        if (finish != limit) {
            new (finish) T(value);
            ++finish;
        } else {
            InsertGrow(this, finish, value);
        }
    }
};

struct BgFieldLists {
    char pad0[0x150];
    BgPartList parts;
    BgAnimPartList animParts;
};

extern "C" {
void BgField_AddPart(BgField *bgField, const Part &part)
{
    BgFieldLists *lists = (BgFieldLists *)bgField;
    if (!BgField_HasPart(bgField, (void *)&part))
        lists->parts.PushBack(part);
}

void BgField_AddAnimPart(BgField *bgField, const AnimPart &part)
{
    BgFieldLists *lists = (BgFieldLists *)bgField;
    if (!BgField_HasAnimPart((Addr)bgField, (Addr)&part))
        lists->animParts.PushBack(part);
}

void BgPartList_InsertGrow(BgPartList *list, Part *pos, const Part &value, const Tag &, unsigned int n, bool atEnd)
{
    const unsigned int old = list->size();
    const unsigned int newLimit = old + Max(old, n);
    Part *items = NewItems<Part>(newLimit);
    Part *newFinish = items;
    newFinish = CopyRange<Part>(list->start, pos, items);
    if (n == 1) {
        new (newFinish) Part(value);
        ++newFinish;
    } else
        newFinish = FillRange(newFinish, n, value);
    if (!atEnd)
        newFinish = CopyRange<Part>(pos, list->finish, newFinish);
    Part *last = list->finish, *first = list->start;
    DestroyRange(first, last);
    if (first)
        Mem_Free(first);
    list->Set(items, newFinish, items + newLimit);
}

void BgAnimPartList_InsertGrow(
    BgAnimPartList *list, AnimPart *pos, const AnimPart &value, const Tag &, unsigned int n, bool atEnd)
{
    const unsigned int old = list->size();
    const unsigned int newLimit = old + Max(old, n);
    AnimPart *items = NewItems<AnimPart>(newLimit);
    AnimPart *newFinish = items;
    newFinish = CopyRange<AnimPart>(list->start, pos, items);
    if (n == 1) {
        new (newFinish) AnimPart(value);
        ++newFinish;
    } else
        newFinish = FillRange(newFinish, n, value);
    if (!atEnd)
        newFinish = CopyRange<AnimPart>(pos, list->finish, newFinish);
    AnimPart *last = list->finish, *first = list->start;
    DestroyRange(first, last);
    if (list->start)
        Mem_Free(list->start);
    list->Set(items, newFinish, items + newLimit);
}

void BgPartList_Reserve(BgPartList *list, unsigned int n)
{
    if (list->capacity() < n) {
        const unsigned int old = list->size();
        Part *items;
        if (list->start) {
            items = list->NewCopy(n, list->start, list->finish);
            Part *first = list->start, *last = list->finish;
            DestroyInto(first, last, Tag());
            if (list->start)
                Mem_Free(list->start);
        } else
            items = NewItems<Part>(n);
        list->Set(items, items + old, items + n);
    }
}

void BgAnimPartList_Reserve(BgAnimPartList *list, unsigned int n)
{
    if (list->capacity() < n) {
        const unsigned int old = list->size();
        AnimPart *items;
        if (list->start) {
            items = list->NewCopy(n, list->start, list->finish);
            AnimPart *first = list->start, *last = list->finish;
            DestroyInto(first, last, Tag());
            if (list->start)
                Mem_Free(list->start);
        } else
            items = NewItems<AnimPart>(n);
        list->Set(items, items + old, items + n);
    }
}
}
