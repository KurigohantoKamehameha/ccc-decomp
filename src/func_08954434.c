typedef struct E { unsigned short id; unsigned short p2; unsigned short flag; } E;
typedef struct O { char *data; E *list; char p8[0x8A]; short slot[0x20]; unsigned char count; char pD3; char pD4[4]; float *pos; } O;
int func_089560AC(E *);
int func_08955640(char *, E *);
float *func_089479AC(int);
void func_08954434(O *o)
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
            int r = func_08955640(o->data, e);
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
        o->pos = func_089479AC(0xF0);
        if (src) {
            o->pos[0] = src[0];
            o->pos[1] = src[1];
            o->pos[2] = src[2];
        }
    }
}
