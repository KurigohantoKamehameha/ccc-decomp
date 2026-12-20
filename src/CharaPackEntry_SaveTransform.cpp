struct Vec {float x,y,z;int w;};
struct State {int f0;void *actor;char gap[0x48];Vec position,angles;};
extern "C" Vec *Actor_BackupPos(void *),*func_08809BA8(void *);
extern "C" void CharaPackEntry_SaveTransform(State *s)
{
    if(s->actor) {
        Vec copy;
        Vec *v=Actor_BackupPos(s->actor);
        if(v)copy=*v;
        s->position=copy;
        v=func_08809BA8(s->actor);
        if(v)copy=*v;
        s->angles=copy;
    }
}
