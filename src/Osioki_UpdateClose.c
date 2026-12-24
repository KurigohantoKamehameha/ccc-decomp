typedef struct { char pad[0x2FC]; char sequence[0x10]; int mode; char gap[0x61C]; int handle; } State;
extern const char Osioki_Unload_method[1];
extern void Effect_RequestEnd(int);
extern int EffectSystem_IsAlive(int);
extern void Osioki_SetPhase(void *, int);
extern void Osioki_SetState(void *, const char *, void *);
void Osioki_UpdateClose(State *s)
{
    switch (s->mode) {
    case 0:
        if (s->handle)
            Effect_RequestEnd(s->handle);
        Osioki_SetPhase(s->sequence, 1);
        break;
    case 1:
        if (s->handle) {
            if (!EffectSystem_IsAlive(s->handle)) {
                s->handle = 0;
                Osioki_SetState(s->sequence, Osioki_Unload_method, 0);
            }
        } else {
            Osioki_SetState(s->sequence, Osioki_Unload_method, 0);
        }
        break;
    }
}
