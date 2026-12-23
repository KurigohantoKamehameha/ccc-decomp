typedef struct E { unsigned short id; unsigned short p2; unsigned short flag; } E;
typedef struct O { char *data; E *list; char p8[0x8A]; short slot[0x20]; unsigned char count; char pD3; char pD4[4]; float *pos; } O;
int func_089560AC(E *);
int EffectTrackPool_New(char *, E *);
float *EffectHeap_New(int);
void Effect_CreateTracks(O *o)
{
    E *list = o->list;
    E *e = list;
    float *src = 0;
    int any;
    int i;
    if (func_089560AC(e)) src = (float *)(o->data + func_089560AC(list));
    any = 0;
    i = 0;
    while (e->id != 0x4000) {
        if (i < 0x20) {
            int r = EffectTrackPool_New(o->data, e);
            if (r >= 0) {
                o->slot[i] = r;
                o->count++;
            }
            if (e->flag && !any) any = 1;
        }
        e++;
        i++;
    }
    if (any) {
        o->pos = EffectHeap_New(0xF0);
        if (src) {
            o->pos[0] = src[0];
            o->pos[1] = src[1];
            o->pos[2] = src[2];
        }
    }
}
