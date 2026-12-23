#include "game/event_res.h"

extern "C" {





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
extern void EventRes_ClearName(EventRes *, EventFile *);
extern void *memset(void *, int, unsigned int);
EventRes *EventRes_Ctor(EventRes *s) {
    __vec_new(s->files, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(s->files2, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(s->files3, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(s->memories, 0xF, 0x84, (void *)EventPakName_Ctor);
    __vec_new(s->handles, 0xF, 0x8, (void *)EventPak_Ctor);
    __vec_new(((char *)&s->camBanks), 0x14, 0x8, (void *)EventSoundBank_Ctor);
    __vec_new(((char *)&s->textures), 0xF, 0x8, (void *)EventTexture_Ctor);
    __vec_new(((char *)&s->textureBanks), 0xA, 0x70, (void *)EventPicture_Ctor);
    __vec_new(((char *)&s->motionPaks), 0xF, 0xC, (void *)EventEffectFile_Ctor);
    __vec_new(((char *)&s->models), 0xA, 0xC, (void *)EventModelSlot_Ctor);
    __vec_new(((char *)&s->pictures), 0xF, 0x4C, (void *)EventMotion_Ctor);
    __vec_new(((char *)&s->f2B40), 0xA, 0x8, (void *)EventCamBank_Ctor);
    __vec_new(((char *)&s->actors), 0xA, 0x8, (void *)EventActor_Ctor);
    __vec_new(s->f2BE0, 0xF, 0x10, (void *)EventMotionStart_Ctor);
    s->handleCount = 0;
    s->camBankCount = 0;
    s->textureCount = 0;
    s->textureBankCount = 0;
    s->motionPakCount = 0;
    s->modelCount = 0;
    s->pictureCount = 0;
    s->f2CEC = 0;
    s->actorCount = 0;
    s->f2CF4 = 0;
    s->ready = 1;
    for (int i = 0; i < 0xF; i++) {
        EventRes_ClearName(s, &s->files[i]);
        EventRes_ClearName(s, &s->files2[i]);
        EventRes_ClearName(s, &s->files3[i]);
    }
    for (int i = 0; i < 0xF; i++) {
        memset(&s->memories[i], 0, 0x80);
    }
    for (int i = 0; i < 0xF; i++) {
        s->handles[i].handle = 0;
        s->handles[i].id = -1;
    }
    return s;
}

}
