#include "game/funcs.h"
typedef struct {char pad[0xB0],seq[0x10];int mode;} State;
extern char s_interface_event_event_01_dat[1],s_interface_event_event01_mob[1],EventUI_Unload_method[1],EventUI_UpdateOpen_method[1];
extern void EventUI_SetState(void *,char *,void *),EventUI_SetPhase(void *,int);
void EventUI_UpdateLoading(State *s)
{
    switch(s->mode) {
    case 0: {
        int loaded=LayoutRes_Load(s_interface_event_event_01_dat,0x438,1);
        void *seq=s->seq;
        if(!loaded || !ResTable_Add(s_interface_event_event01_mob,0x438)) {
            EventUI_SetState(seq,EventUI_Unload_method,0);
            break;
        }
        if(LayoutRes_CenterScripts(0x438)) {
            EventUI_SetPhase(seq,1);
            break;
        }
        EventUI_SetState(seq,EventUI_Unload_method,0);
        return;
    }
    case 1: EventUI_SetState(s->seq,EventUI_UpdateOpen_method,0);break;
    }
}
