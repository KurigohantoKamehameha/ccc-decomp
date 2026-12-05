typedef struct {int f0;void *data;} Entry;
typedef struct {char pad[0x48];Entry *a,*b;int f50,step,f58,mode;char gap[0x10],layout[0x104];int flag;} State;
extern void func_0887B408(State *),func_0887B0D0(State *),func_08874300(void *),func_088E6D64(Entry *),func_088E48E4(void *,void *,void *,void *);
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
    func_088E6D64(s->a);
    func_088E48E4(s->a->data,0,0,0);
    if(s->step==10) {
        func_088E6D64(s->b);
        func_088E48E4(s->b->data,0,0,0);
    }
}
