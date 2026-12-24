#include "game/unit_events.h"
#include "game/rng.h"
extern "C" {
void List_ClearNoFail_0899FE38(void *);
int UnitPattern_CheckConds(BattleUnit *, int, int, int, int, int, int, int, int);
int UnitPattern_IsCommandAllowed(int, int);
int UnitPattern_GetPriority(int);
}

struct Al {
    Al() {}

    Al(const Al &) {}
};

struct TList : List<UnitPattern> {
    TList(const Al &a = Al())
    {
        Al t;
        Al t2(t);
        head = 0;
        TNode<UnitPattern> *n = (TNode<UnitPattern> *)Mem_New(sizeof(TNode<UnitPattern>));
        n->next = n;
        n->prev = n;
        head = n;
        List_ClearNoFail_0899FE38(this);
    }

    ~TList()
    {
        List_ClearNoFail_0899FE38(this);
        if (head)
            Mem_Free(head);
    }
};

extern "C" void BattleUnit_PickPattern(UnitPattern *ret, BattleUnit *unit, int *out, int *o1, int *o2, int *o3, int *o4)
{
    bool found = false;
    UnitPattern best;
    *o4 = -1;
    if (unit->patterns.size() == 0) {
        found = false;
    } else {
        TList tmp;
        List<UnitPattern>::iterator it;
        int total = 0;
        UnitPattern last;
        bool any = false;
        int prio = 0;
        for (it = unit->patterns.begin(); it != unit->patterns.end(); ++it) {
            UnitPattern e = *it;
            bool ok = true;
            if (e.weight == 0) {
                last = e;
                any = true;
            } else if (UnitPattern_CheckConds(
                           unit, e.cond.a, e.cond.b, e.cond.c, e.cond.d, e.cond.e, e.cond.f, e.cond.g, e.cond.h)) {
                for (int i = 0; i < 6; i++)
                    if (!UnitPattern_IsCommandAllowed(e.commands[i], unit->side)) {
                        ok = false;
                        break;
                    }
                if (ok) {
                    if (prio < e.priority)
                        prio = e.priority;
                    tmp.push_back(e);
                    total += e.weight;
                }
            }
        }
        if (tmp.size()) {
            if (prio > 0) {
                for (it = tmp.begin(); it != tmp.end();) {
                    UnitPattern e = *it;
                    if (e.priority != prio) {
                        total -= e.weight;
                        it = tmp.erase(it);
                    } else
                        ++it;
                }
            }
            int acc = 0;
            Rng g;
            int r = g.Next() % total + 1;
            int n = 0;
            for (it = tmp.begin(); it != tmp.end(); ++it) {
                UnitPattern e = *it;
                bool hit = r <= e.weight + acc;
                if (hit) {
                    best = e;
                    for (int i = 0; i < 6; i++)
                        out[i] = UnitPattern_GetPriority(e.commands[i]);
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
                out[i] = UnitPattern_GetPriority(last.commands[i]);
            best = last;
        }
    }
    if (!found)
        for (int i = 0; i < 6; i++)
            out[i] = 0;
    *ret = best;
}
