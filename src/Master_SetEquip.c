#include "game/actor.h"
typedef struct {char pad[0xA];short a,b,c,d;} Param;

extern int Chara_GetKind(Actor *),Chara_GetMaxMp(Actor *),Chara_GetMp(Actor *);
extern void Chara_RecalcMaxMp(Actor *,unsigned char),Chara_SetMp(Actor *,int);
void Master_SetEquip(Actor *s,int slot,int a,int b,unsigned char keep)
{
    if(s->data && !Chara_GetKind(s)) {
        Param *p=s->data;
        if(!slot) {p->a=a;p->b=b;}
        else if(slot==1) {p->c=a;p->d=b;}
        Chara_RecalcMaxMp(s,keep);
        if(keep) {
            int max=Chara_GetMaxMp(s);
            if(max<Chara_GetMp(s)) Chara_SetMp(s,Chara_GetMaxMp(s));
        } else Chara_SetMp(s,Chara_GetMaxMp(s));
    }
}
