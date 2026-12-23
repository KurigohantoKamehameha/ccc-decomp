typedef struct {int f0;void *data;} Entry;
typedef struct {char pad[0x48];Entry *a,*b;int f50,step,f58,mode;char gap[0x10],layout[0x104];int flag;} State;
extern void GameOverMenu_UpdateMain(State *),GameOverMenu_UpdateLoad(State *),PopupDialog_Update(void *),Mob_Update(Entry *),Mob_UpdateParts(void *,void *,void *,void *);
extern int PopupDialog_IsOpen(void *);
void GameOverMenu_Update(State *s)
{
    switch(s->mode) {
    case 0: GameOverMenu_UpdateMain(s); break;
    case 1: GameOverMenu_UpdateLoad(s); break;
    case 2: {
        void *layout=s->layout;
        PopupDialog_Update(layout);
        if(!PopupDialog_IsOpen(layout)) {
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
