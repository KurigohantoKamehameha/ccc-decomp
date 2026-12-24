#include "game/game_over.h"

typedef struct {int f0;void *data;} Entry;

extern void GameOverMenu_UpdateMain(GameOver *),GameOverMenu_UpdateLoad(GameOver *),PopupDialog_Update(void *),Mob_Update(Entry *),Mob_UpdateParts(void *,void *,void *,void *);
extern int PopupDialog_IsOpen(void *);
void GameOverMenu_Update(GameOver *s)
{
    switch(s->f5C) {
    case 0: GameOverMenu_UpdateMain(s); break;
    case 1: GameOverMenu_UpdateLoad(s); break;
    case 2: {
        void *layout=((char *)&s->dialog);
        PopupDialog_Update(layout);
        if(!PopupDialog_IsOpen(layout)) {
            if(!s->dialog.choice) s->f54=20;
            s->f5C=0;
        }
        break;
    }
    }
    Mob_Update((*(Entry * *)&s->f48));
    Mob_UpdateParts((*(Entry * *)&s->f48)->data,0,0,0);
    if(s->f54==10) {
        Mob_Update((*(Entry * *)&s->f4C));
        Mob_UpdateParts((*(Entry * *)&s->f4C)->data,0,0,0);
    }
}
