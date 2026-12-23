#ifdef __cplusplus
extern "C" {
#endif
typedef struct Slot { int id; char pad04[0x14]; unsigned int b0 : 1, b1 : 1, b2 : 1, rest : 29; char pad1C[8]; } Slot;
typedef struct Mgr { Slot *slots; int cap; int count; } Mgr;
extern Mgr D_08A2B500;
int EffectSystem_IsBattle(void);
void EffectPack_Release(Slot *);
static inline void Release(Slot *s) { EffectPack_Release(s); if (D_08A2B500.count > 0) D_08A2B500.count--; }
void Slot_StopById(int id) {
    Slot *s = 0; unsigned int t = EffectSystem_IsBattle(); int all = id == 0; int i;
    for (i = 0; i < D_08A2B500.cap; i++) {
        s = &D_08A2B500.slots[i];
        if (s->id && s->b2 == t) {
            if (all ? !s->b1 : id == s->id) {
                Release(s);
                if (!all) break;
            }
        }
        if (s->id && s->b2 && all) Release(s);
    }
}
#ifdef __cplusplus
}
#endif
