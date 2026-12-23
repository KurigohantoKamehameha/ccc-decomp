#ifndef GAME_PTR_REF_H
#define GAME_PTR_REF_H

template<class T> struct PtrRef {
    T *p;
    PtrRef(T *q) : p(q) {}
};

#endif
