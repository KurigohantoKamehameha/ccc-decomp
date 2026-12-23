typedef struct {int f0;void *data;} Entry;
typedef struct {char pad[0x48];Entry *a,*b;int f50,step,f58,mode;char gap[0x10],layout[0x104];int flag;} State;
extern void func_0887B408(State *),func_0887B0D0(State *),func_08874300(void *),Mob_Update(Entry *),Mob_UpdateParts(void *,void *,void *,void *);
extern int func_088740EC(void *);
void func_0887AFE0(State *s)
{
    switch(s->mode) {
    case 0: func_0887B408(s); break;
    case 1: func_0887B0D0(s); break;
    case 2: {
        void *layout=s->layout;
        func_08874300(layout);
        if(!func_088740EC(layout)) {
            if(!s->flag) s->step=20;
            s->mode=0;
        }
        break;
    }
    }
    Mob_Update(s->a);
    Mob_UpdateParts(s->a->data,0,0,0);
    if(s->step==10) {
        Mob_Update(s->b);
        Mob_UpdateParts(s->b->data,0,0,0);
    }
}
