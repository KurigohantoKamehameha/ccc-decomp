#ifndef GAME_STL_H
#define GAME_STL_H

#include "game/ref.h"
#include "game/bool.h"
#include "game/mem_funcs.h"
#include "game/new_size.h"

inline void *operator new(NewSize, void *p) { return p; }

struct input_iterator_tag {};
struct forward_iterator_tag : input_iterator_tag {};
struct bidirectional_iterator_tag : forward_iterator_tag {};

struct LNode {
    REF(LNode) next;
    REF(LNode) prev;
};

template<class T> struct TNode : LNode {
    T data;
};

struct LIterBase {
    typedef bidirectional_iterator_tag iterator_category;
    REF(LNode) node;
    LIterBase(LNode *x) : node(x) {}
    LIterBase() {}
    void incr() { node = node->next; }
    void decr() { node = node->prev; }
    bool operator==(const LIterBase &y) const { return node == y.node; }
    bool operator!=(const LIterBase &y) const { return node != y.node; }
};

template<class T> struct NonConstTraits { typedef T &reference; typedef T *pointer; };
template<class T> struct ConstTraits { typedef const T &reference; typedef const T *pointer; };

template<class T, class Tr> struct LIter : LIterBase {
    typedef LIter<T, NonConstTraits<T> > iterator;
    LIter(TNode<T> *x) : LIterBase(x) {}
    LIter() {}
    LIter(const iterator &x) : LIterBase((LNode *)x.node) {}
    typename Tr::reference operator*() const { return ((TNode<T> *)node)->data; }
    typename Tr::pointer operator->() const { return &((TNode<T> *)node)->data; }
    LIter &operator++() { incr(); return *this; }
    LIter &operator--() { decr(); return *this; }
    LIter operator++(int) { LIter tmp = *this; incr(); return tmp; }
};

template<class I> inline int __distance(const I &first, const I &last, const bidirectional_iterator_tag &)
{
    int n = 0;
    I it(first);
    while (it != last) {
        ++it;
        ++n;
    }
    return n;
}

template<class I> inline int distance(const I &first, const I &last)
{
    return __distance(first, last, typename I::iterator_category());
}

template<class T> struct List {
    typedef LIter<T, NonConstTraits<T> > iterator;
    typedef LIter<T, ConstTraits<T> > const_iterator;
    REF(TNode<T>) head;
    iterator begin() { return iterator((TNode<T> *)head->next); }
    const_iterator begin() const { return const_iterator((TNode<T> *)head->next); }
    iterator end() { return iterator(head); }
    const_iterator end() const { return const_iterator(head); }
    unsigned int size() const
    {
        unsigned int r = distance(begin(), end());
        return r;
    }
    bool empty() const { return head->next == head; }
    T &back() { return *(--end()); }
    iterator insert(iterator pos, const T &x)
    {
        TNode<T> *n = (TNode<T> *)Mem_New(sizeof(TNode<T>));
        new (&n->data) T(x);
        LNode *p = pos.node;
        LNode *q = p->prev;
        n->next = p;
        n->prev = q;
        q->next = n;
        p->prev = n;
        return iterator(n);
    }
    void push_back(const T &x) { insert(end(), x); }
    iterator erase(iterator pos)
    {
        LNode *next = pos.node->next;
        LNode *prev = pos.node->prev;
        TNode<T> *n = (TNode<T> *)pos.node;
        prev->next = next;
        next->prev = prev;
        if (n) {
            Mem_Free(n);
        }
        return iterator((TNode<T> *)next);
    }
};

#endif
