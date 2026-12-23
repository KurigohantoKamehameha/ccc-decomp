extern "C" {
typedef struct Eff { char pad00[0x90]; short f90; } Eff;
typedef struct Step { int motion; int voice; } Step;
typedef struct Seq { Step *steps; int f04; int delay; } Seq;
typedef struct Layout { char pad[0x60]; } Layout;
typedef struct Obj {
    char pad00[0x48]; char f48[8]; Layout f50; Layout fB0; char f110[0x30]; int state; int kind; char pad148[8]; Eff *f150; int f154; int step; int count; int voice; int delay;
} Obj;
extern int D_08A29338;
extern Seq D_089BD460[1];
extern void *g_Sound;
Eff *EffectSystem_Create(int, int);
void Se_Play(int);
int EffectSystem_IsAlive(Eff *);
int Layout_PlayMotion(Layout *, int, int, int);
void Layout_ClearFlags(Layout *, int);
int Layout_IsMotionStop(Layout *);
void Layout_SetFlags(Layout *, int);
void Layout_Update(Layout *);
void func_088BBBCC(void *);
void Sound_PlayVoice(void *, int, int, unsigned char, int, int);
void Poem_UpdateLight(Obj *);
int Sound_IsStreamPlaying(void *, int);
void func_088BBBD8(void);
void Poem_Detach(void);
void func_088BA8B8(void *);
static inline void PlayVoice(int id) {
    int z = 0;
    Sound_PlayVoice(g_Sound, id, 1, z, 0, 0x7F);
}
void Poem_Update(Obj *o) {
    switch (o->state) {
    case 0:
        o->f150 = EffectSystem_Create(0x203203C, 1);
        if (o->f150) {
            o->f150->f90 |= 0x4000;
        }
        Se_Play(0x21F);
        o->state++;
        break;
    case 1:
        if (o->f150) {
            if (!EffectSystem_IsAlive(o->f150)) {
                o->f150 = 0;
                o->state++;
            }
        } else {
            o->state++;
        }
        break;
    case 2:
        Layout_PlayMotion(&o->f50, 0, 1, 0);
        Layout_ClearFlags(&o->f50, D_08A29338);
        o->state++;
        break;
    case 3:
        if (Layout_IsMotionStop(&o->f50)) {
            Layout_SetFlags(&o->f50, D_08A29338);
            o->state++;
        }
        break;
    case 4:
        Layout_PlayMotion(&o->fB0, 0, 1, 0);
        Layout_ClearFlags(&o->fB0, D_08A29338);
        func_088BBBCC(o->f48);
        o->state++;
        break;
    case 5: {
        Seq *seq = &D_089BD460[o->kind];
        Step *st = &seq->steps[o->step];
        int voice = st->voice;
        int motion = st->motion;
        int delay = seq->delay;
        if (voice < 0) {
            Layout_PlayMotion(&o->fB0, motion, 1, 0);
            o->state = 7;
        } else if (o->step < o->count) {
            o->voice = voice;
            o->delay = delay;
            if (o->delay <= 0) PlayVoice(voice);
            Layout_PlayMotion(&o->fB0, motion, 1, 0);
            o->step++;
            o->state = 6;
        }
        Poem_UpdateLight(o);
        break;
    }
    case 6:
        if (--o->delay == 0) {
            o->delay = -1;
            PlayVoice(o->voice);
        } else if (!Sound_IsStreamPlaying(g_Sound, 1) && Layout_IsMotionStop(&o->fB0)) {
            o->state = 5;
        }
        Poem_UpdateLight(o);
        break;
    case 7:
        if (Layout_IsMotionStop(&o->fB0)) {
            Layout_SetFlags(&o->fB0, D_08A29338);
            o->state = 8;
        } else {
            Poem_UpdateLight(o);
        }
        break;
    case 8:
        func_088BBBD8();
        Poem_Detach();
        return;
    }
    func_088BA8B8(o->f110);
    Layout_Update(&o->f50);
    Layout_Update(&o->fB0);
}
}
