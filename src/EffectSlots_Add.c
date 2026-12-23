struct Slot { int id; void *o; float f; int x; };
extern struct Slot g_EffectSlots[1];
int EffectSlots_IsEventEffect(void);
void EffectSlots_Add(void *p){ int i; struct Slot *s = g_EffectSlots; for (i = 0; i < 36; i++, s++) { if (s->o == p) break; if (!s->o) { s->o = p; s->id = EffectSlots_IsEventEffect(); break; } } }
