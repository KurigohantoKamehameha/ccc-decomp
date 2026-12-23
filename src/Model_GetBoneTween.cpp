#include "game/funcs.h"
extern "C" {
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int strcmp(const char *, const char *);
void *Heap3_NewTagged(unsigned int, int);
}
struct __attribute__((aligned(16))) Vec4 {
    float x, y, z;
    int w;
    Vec4() {}
    Vec4(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Node {
    int f0;
    char pad0[0x10 - 4];
    int f10;
    char pad1[0x50 - 0x14];
    Vec4 v50;
    int f60;
    char pad2[0xA0 - 0x64];
    Vec4 vA0;
    int fB0;
    char pad3[0xF0 - 0xB4];
    Vec4 vF0;
    Node() {}
    static void *operator new(unsigned int n) { return Mem_New(n); }
    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};
struct Slot {
    int f0;
    int f4;
    int f8;
    Node *fC;
};
struct Entry {
    char name[0x38];
};
struct Sub4 {
    char pad[0x18];
    int count;
    Entry *arr;
};
struct Obj {
    int f0;
    Sub4 *f4;
    char pad[0x204 - 8];
    Slot *f204;
    char pad2[0x228 - 0x208];
    unsigned char f228;
};
extern "C" Node *Model_GetBoneTween(Obj *s, const char *name) {
    Node *res = 0;
    int i;
    if (!s->f204) return 0;
    for (i = 0; i < s->f4->count; i++) {
        char buf[0x21];
        Entry *e = &s->f4->arr[i];
        memset(buf, 0, 0x21);
        memcpy(buf, e->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = s->f204[i].fC;
            break;
        }
    }
    if (i == s->f4->count) return 0;
    if (!res) {
        if (s->f228) {
            s->f204[i].fC = new (1) Node;
        } else {
            s->f204[i].fC = new Node;
        }
        res = s->f204[i].fC;
        res->f0 = 0;
        res->v50 = Vec4(0.0f, 0.0f, 0.0f);
        res->f10 = 0;
        res->vF0 = Vec4(0.0f, 0.0f, 0.0f);
        res->fB0 = 0;
        res->vA0 = Vec4(1.0f, 1.0f, 1.0f);
        res->f60 = 0;
    }
    return res;
}
