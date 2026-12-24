#include "game/game_over.h"

typedef struct {int f0;void *data;} Entry;

extern void GameOverMenu_UpdateMain(GameOver *),GameOverMenu_UpdateLoad(GameOver *),PopupDialog_Update(void *),Mob_Update(Entry *),Mob_UpdateParts(void *,void *,void *,void *);
extern int PopupDialog_IsOpen(void *);
void GameOverMenu_Update(GameOver *s)
{
    switch(s->state) {
    case 0: GameOverMenu_UpdateMain(s); break;
    case 1: GameOverMenu_UpdateLoad(s); break;
    case 2: {
        void *layout=((char *)&s->dialog);
        PopupDialog_Update(layout);
        if(!PopupDialog_IsOpen(layout)) {
            if(!s->dialog.choice) s->result=20;
            s->state=0;
        }
        break;
    }
    }
    Mob_Update((*(Entry * *)&s->mob));
    Mob_UpdateParts((*(Entry * *)&s->mob)->data,0,0,0);
    if(s->result==10) {
        Mob_Update((*(Entry * *)&s->loadMob));
        Mob_UpdateParts((*(Entry * *)&s->loadMob)->data,0,0,0);
    }
}
