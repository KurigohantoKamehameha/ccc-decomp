#include "game/funcs.h"
extern "C" {
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
int strcmp(const char *, const char *);
void *Heap3_NewTagged(unsigned int, int);
}
struct __attribute__((aligned(16))) Vec4 {
    float x, y;
    int z, w;
    Vec4() {}
    Vec4(float a, float b) { x = a; y = b; }
};
struct Node {
    int f0;
    char pad0[0x10 - 4];
    int f10;
    char pad1[0x20 - 0x14];
    Vec4 v20;
    char pad2[0x6C - 0x30];
    float f6C;
    Vec4 v70;
    int f80;
    char pad3[0x8C - 0x84];
    unsigned int f8C;
    char pad4[0xA0 - 0x90];
    Node() {}
    static void *operator new(unsigned int n) { return Mem_New(n); }
    static void *operator new(unsigned int n, int a) { return Heap3_NewTagged(n, a); }
};
struct Slot {
    int f0;
    int f4;
    Node *f8;
    int fC;
};
struct Entry {
    char name[0x3C];
};
struct Sub4 {
    char pad[0x10];
    int count;
    Entry *arr;
};
struct Obj {
    int f0;
    Sub4 *f4;
    char pad[0x210 - 8];
    Slot *f210;
    char pad2[0x228 - 0x214];
    unsigned char f228;
};
extern "C" Node *Model_GetMaterialTween(Obj *s, const char *name) {
    Node *res = 0;
    int i;
    if (!s->f210) return 0;
    for (i = 0; i < s->f4->count; i++) {
        char buf[0x21];
        Entry *e = &s->f4->arr[i];
        memset(buf, 0, 0x21);
        memcpy(buf, e->name, 0x20);
        if (strcmp(buf, name) == 0) {
            res = s->f210[i].f8;
            break;
        }
    }
    if (i == s->f4->count) return 0;
    if (!res) {
        if (s->f228) {
            s->f210[i].f8 = new (1) Node;
        } else {
            s->f210[i].f8 = new Node;
        }
        res = s->f210[i].f8;
        res->f0 = 0;
        res->f10 = 0;
        res->v20 = Vec4(0.0f, 0.0f);
        res->v70 = Vec4(0.0f, 0.0f);
        res->f6C = 0.0f;
        res->f80 = 0;
        res->f8C = 0xFF9B9B9B;
    }
    return res;
}
