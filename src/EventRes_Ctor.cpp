extern "C" {

typedef struct {
    char pad[0x88];
} A88;
typedef struct {
    char pad[0x84];
} A84;
typedef struct {
    int f00;
    int f04;
} A8;
typedef struct {
    A88 f000[15];
    A88 f7F8[15];
    A88 fFF0[15];
    A84 f17E8[15];
    A8 f1FA4[15];
    char f201C[20 * 8];
    char f20BC[15 * 8];
    int pad2134[3];
    char f2140[10 * 0x70];
    char f25A0[15 * 0xC];
    char f2654[10 * 0xC];
    char f26CC[15 * 0x4C];
    char f2B40[10 * 8];
    char f2B90[10 * 8];
    char f2BE0[15 * 0x10];
    int f2CD0;
    int f2CD4;
    int f2CD8;
    int f2CDC;
    int f2CE0;
    int f2CE4;
    int f2CE8;
    int f2CEC;
    int f2CF0;
    int f2CF4;
    unsigned char f2CF8;
} Obj;
extern void *__vec_new(void *, int, int, void *);
extern void EventPakRequest_Ctor(void);
extern void EventPakName_Ctor(void);
extern void EventPak_Ctor(void);
extern void EventSoundBank_Ctor(void);
extern void EventTexture_Ctor(void);
extern void EventPicture_Ctor(void);
extern void EventEffectFile_Ctor(void);
extern void EventModelSlot_Ctor(void);
extern void EventMotion_Ctor(void);
extern void EventCamBank_Ctor(void);
extern void EventActor_Ctor(void);
extern void EventMotionStart_Ctor(void);
extern void EventRes_ClearName(Obj *, A88 *);
extern void *memset(void *, int, unsigned int);
Obj *EventRes_Ctor(Obj *s) {
    __vec_new(s->f000, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(s->f7F8, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(s->fFF0, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(s->f17E8, 0xF, 0x84, (void *)EventPakName_Ctor);
    __vec_new(s->f1FA4, 0xF, 0x8, (void *)EventPak_Ctor);
    __vec_new(s->f201C, 0x14, 0x8, (void *)EventSoundBank_Ctor);
    __vec_new(s->f20BC, 0xF, 0x8, (void *)EventTexture_Ctor);
    __vec_new(s->f2140, 0xA, 0x70, (void *)EventPicture_Ctor);
    __vec_new(s->f25A0, 0xF, 0xC, (void *)EventEffectFile_Ctor);
    __vec_new(s->f2654, 0xA, 0xC, (void *)EventModelSlot_Ctor);
    __vec_new(s->f26CC, 0xF, 0x4C, (void *)EventMotion_Ctor);
    __vec_new(s->f2B40, 0xA, 0x8, (void *)EventCamBank_Ctor);
    __vec_new(s->f2B90, 0xA, 0x8, (void *)EventActor_Ctor);
    __vec_new(s->f2BE0, 0xF, 0x10, (void *)EventMotionStart_Ctor);
    s->f2CD0 = 0;
    s->f2CD4 = 0;
    s->f2CD8 = 0;
    s->f2CDC = 0;
    s->f2CE0 = 0;
    s->f2CE4 = 0;
    s->f2CE8 = 0;
    s->f2CEC = 0;
    s->f2CF0 = 0;
    s->f2CF4 = 0;
    s->f2CF8 = 1;
    for (int i = 0; i < 0xF; i++) {
        EventRes_ClearName(s, &s->f000[i]);
        EventRes_ClearName(s, &s->f7F8[i]);
        EventRes_ClearName(s, &s->fFF0[i]);
    }
    for (int i = 0; i < 0xF; i++) {
        memset(&s->f17E8[i], 0, 0x80);
    }
    for (int i = 0; i < 0xF; i++) {
        s->f1FA4[i].f00 = 0;
        s->f1FA4[i].f04 = -1;
    }
    return s;
}

}
