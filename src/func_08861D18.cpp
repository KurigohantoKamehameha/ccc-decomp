#include "game/stl.h"
struct Cond { int a, b, c, d, e, f, g, h; Cond() { a = b = c = d = e = f = g = h = 0; } };
struct Entry { int f0, f4, f8; int fC[6], f24[6]; Cond cond; int weight, prio;
    Entry() { f0 = 0; f4 = f8 = 0; weight = prio = 0; for (int i = 0; i < 6; i++) { fC[i] = 0; f24[i] = 0; } } };
struct S { char p[0x14]; int f14; char q[0x11BC]; List<Entry> list; };
extern "C" {
void List_ClearNoFail_0899FE38(void *);
int func_08861BF8(S *, int, int, int, int, int, int, int, int);
int func_08861A78(int, int);
int func_08861A80(int);
int rand(void);
}
struct Al { Al() {} Al(const Al &) {} };
struct TList : List<Entry> { TList(const Al &a = Al()) { Al t; Al t2(t); head = 0; TNode<Entry> *n = (TNode<Entry> *)Mem_New(sizeof(TNode<Entry>)); n->next = n; n->prev = n; head = n; List_ClearNoFail_0899FE38(this); } ~TList() { List_ClearNoFail_0899FE38(this); if (head) Mem_Free(head); } };
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" void func_08861D18(Entry *ret, S *s, int *out, int *o1, int *o2, int *o3, int *o4)
{
    bool found = false;
    Entry best;
    *o4 = -1;
    if (s->list.size() == 0) {
        found = false;
    } else {
        TList tmp;
        List<Entry>::iterator it;
        int total = 0;
        Entry last;
        bool any = false;
        int prio = 0;
        for (it = s->list.begin(); it != s->list.end(); ++it) {
            Entry e = *it;
            bool ok = true;
            if (e.weight == 0) {
                last = e;
                any = true;
            } else if (func_08861BF8(s, e.cond.a, e.cond.b, e.cond.c, e.cond.d, e.cond.e, e.cond.f, e.cond.g, e.cond.h)) {
                for (int i = 0; i < 6; i++)
                    if (!func_08861A78(e.fC[i], s->f14)) {
                        ok = false;
                        break;
                    }
                if (ok) {
                    if (prio < e.prio)
                        prio = e.prio;
                    tmp.push_back(e);
                    total += e.weight;
                }
            }
        }
        if (tmp.size()) {
            if (prio > 0) {
                for (it = tmp.begin(); it != tmp.end();) {
                    Entry e = *it;
                    if (e.prio != prio) {
                        total -= e.weight;
                        it = tmp.erase(it);
                    } else
                        ++it;
                }
            }
            int acc = 0;
            Rng g;
            int r = g.next() % total + 1;
            int n = 0;
            for (it = tmp.begin(); it != tmp.end(); ++it) {
                Entry e = *it;
                bool hit = r <= e.weight + acc;
                if (hit) {
                    best = e;
                    for (int i = 0; i < 6; i++)
                        out[i] = func_08861A80(e.fC[i]);
                    *o1 = e.f0;
                    *o2 = e.f4;
                    *o3 = e.f8;
                    found = true;
                    *o4 = n;
                    break;
                }
                acc += e.weight;
                n++;
            }
        } else if (any) {
            found = true;
            for (int i = 0; i < 6; i++)
                out[i] = func_08861A80(last.fC[i]);
            best = last;
        }
    }
    if (!found)
        for (int i = 0; i < 6; i++)
            out[i] = 0;
    *ret = best;
}
