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

EventRes *EventRes_Ctor(EventRes *eventRes)
{
    __vec_new(eventRes->files, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(eventRes->files2, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(eventRes->files3, 0xF, 0x88, (void *)EventPakRequest_Ctor);
    __vec_new(eventRes->pakNames, 0xF, 0x84, (void *)EventPakName_Ctor);
    __vec_new(eventRes->paks, 0xF, 0x8, (void *)EventPak_Ctor);
    __vec_new(((char *)&eventRes->soundBanks), 0x14, 0x8, (void *)EventSoundBank_Ctor);
    __vec_new(((char *)&eventRes->textures), 0xF, 0x8, (void *)EventTexture_Ctor);
    __vec_new(((char *)&eventRes->pictures), 0xA, 0x70, (void *)EventPicture_Ctor);
    __vec_new(((char *)&eventRes->effectFiles), 0xF, 0xC, (void *)EventEffectFile_Ctor);
    __vec_new(((char *)&eventRes->models), 0xA, 0xC, (void *)EventModelSlot_Ctor);
    __vec_new(((char *)&eventRes->motions), 0xF, 0x4C, (void *)EventMotion_Ctor);
    __vec_new(((char *)&eventRes->camBanks), 0xA, 0x8, (void *)EventCamBank_Ctor);
    __vec_new(((char *)&eventRes->actors), 0xA, 0x8, (void *)EventActor_Ctor);
    __vec_new(eventRes->motionStarts, 0xF, 0x10, (void *)EventMotionStart_Ctor);
    eventRes->pakCount = 0;
    eventRes->soundBankCount = 0;
    eventRes->textureCount = 0;
    eventRes->pictureCount = 0;
    eventRes->effectFileCount = 0;
    eventRes->modelCount = 0;
    eventRes->motionCount = 0;
    eventRes->camBankCount = 0;
    eventRes->actorCount = 0;
    eventRes->motionStartCount = 0;
    eventRes->ready = 1;
    for (int i = 0; i < 0xF; i++) {
        EventRes_ClearName(eventRes, &eventRes->files[i]);
        EventRes_ClearName(eventRes, &eventRes->files2[i]);
        EventRes_ClearName(eventRes, &eventRes->files3[i]);
    }
    for (int i = 0; i < 0xF; i++) {
        memset(&eventRes->pakNames[i], 0, 0x80);
    }
    for (int i = 0; i < 0xF; i++) {
        eventRes->paks[i].handle = 0;
        eventRes->paks[i].id = -1;
    }
    return eventRes;
}
}
