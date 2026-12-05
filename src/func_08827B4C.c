typedef struct {char pad[0xA];short a,b,c,d;} Param;
typedef struct {char pad[0x1B8C];Param *p;} State;
extern int func_08826A4C(State *),func_08827128(State *),func_088270A0(State *);
extern void func_08827D2C(State *,unsigned char),func_088271B0(State *,int);
void func_08827B4C(State *s,int slot,int a,int b,unsigned char keep)
{
    if(s->p && !func_08826A4C(s)) {
        Param *p=s->p;
        if(!slot) {p->a=a;p->b=b;}
        else if(slot==1) {p->c=a;p->d=b;}
        func_08827D2C(s,keep);
        if(keep) {
            int max=func_08827128(s);
            if(max<func_088270A0(s)) func_088271B0(s,func_08827128(s));
        } else func_088271B0(s,func_08827128(s));
    }
}
