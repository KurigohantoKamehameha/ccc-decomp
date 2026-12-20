#include "game/actor.h"
typedef struct {char pad[0xA];short a,b,c,d;} Param;

extern int Chara_GetKind(Actor *),Chara_GetHp(Actor *),func_088270A0(Actor *);
extern void func_08827D2C(Actor *,unsigned char),func_088271B0(Actor *,int);
void func_08827B4C(Actor *s,int slot,int a,int b,unsigned char keep)
{
    if(s->data && !Chara_GetKind(s)) {
        Param *p=s->data;
        if(!slot) {p->a=a;p->b=b;}
        else if(slot==1) {p->c=a;p->d=b;}
        func_08827D2C(s,keep);
        if(keep) {
            int max=Chara_GetHp(s);
            if(max<func_088270A0(s)) func_088271B0(s,Chara_GetHp(s));
        } else func_088271B0(s,Chara_GetHp(s));
    }
}
