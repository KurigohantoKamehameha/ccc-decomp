typedef struct {char pad[0xB0],seq[0x10];int mode;} State;
extern char D_089B52E0[1],D_089B5300[1],D_089B52C8[1],D_089B52B0[1];
extern int LayoutRes_Load(char *,int,int),func_088E5674(char *,int),func_088B988C(int);
extern void func_089A09FC(void *,char *,void *),func_089A0A3C(void *,int);
void func_0887889C(State *s)
{
    switch(s->mode) {
    case 0: {
        int loaded=LayoutRes_Load(D_089B52E0,0x438,1);
        void *seq=s->seq;
        if(!loaded || !func_088E5674(D_089B5300,0x438)) {
            func_089A09FC(seq,D_089B52C8,0);
            break;
        }
        if(func_088B988C(0x438)) {
            func_089A0A3C(seq,1);
            break;
        }
        func_089A09FC(seq,D_089B52C8,0);
        return;
    }
    case 1: func_089A09FC(s->seq,D_089B52B0,0);break;
    }
}
