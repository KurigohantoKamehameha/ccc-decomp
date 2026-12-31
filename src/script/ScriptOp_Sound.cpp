#ifdef CCC_PORT
#include "subtitles.h"
#endif
#include "game/addr.h"
#include "game/pak_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/script_funcs.h"
#include "game/script_task.h"
#include "game/script_op_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/force_inline.h"
#include "game/at3_globals.h"

inline void PlayVoice(Sound *sound, int id, int ch, unsigned char resume, int fade, int volume)
{
    Sound_PlayVoice(sound, id, ch, resume, fade, volume);
}

inline int PlayEffect(
    Sound *sound, int bank, int program, int tone, unsigned char single, int fade, int volume, int pan)
{
    return Sound_PlaySe(sound, bank, program, tone, single, fade, volume, pan);
}

inline int PlayEffectByIndex(Sound *sound, int id, unsigned char single, int fade, int volume, int pan)
{
    return Sound_PlaySeIndex(sound, id, single, fade, volume, pan);
}

inline void QueueEffect(Sound *sound, int id, int delay, unsigned char single, int fade, int volume, int pan)
{
    Sound_QueueSe(sound, id, delay, single, fade, volume, pan);
}

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE void PlayStream(Script *script, int *&channelArg, int *&id, int *&fade, int *&volumeArg)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &channelArg, &id);
    script->pc = Script_ReadOperand(script, script->pc, &fade);
    script->pc = Script_ReadOperand(script, script->pc, &volumeArg);
    int channel = *channelArg;
    Atrac *channels = g_Sound->channels;
    if (channels[channel].voiceId != *id) {
        PlayVoice(g_Sound, *id, channel, 0, *fade, *volumeArg);
    } else {
        int volume = *volumeArg;
        // Original bug: passes the id of the voice where the channel is expected.
        Sound_ApplyStreamVolume(g_Sound, *id, volume);
    }
}

FORCE_INLINE void StopStream(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int channel = *a;
    int fade = *b;
    Sound_StopVoice(g_Sound, channel, fade);
}

FORCE_INLINE void IsStreamPlaying(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int channel = *a;
    SetResult(script, Sound_IsStreamPlaying(g_Sound, channel));
}

FORCE_INLINE void PlayVoiceById(Script *script, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    int id = *a;
    int fade = *b;
    int volume = *c;
#ifdef CCC_PORT
    Subtitles_NoteScene();
#endif
    PlayVoice(g_Sound, id, CHANNEL_VOICE, 0, fade, volume);
}

FORCE_INLINE void PlayBgm(Script *script, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    int id = *a;
    int fade = *b;
    int volume = *c;
    PlayVoice(g_Sound, id, CHANNEL_BGM, 0, fade, volume);
}

FORCE_INLINE void LoadBank(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int id = *a;
    SetResult(script, Sound_LoadBank(g_Sound, id));
}

FORCE_INLINE void FreeBank(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int id = *a;
    SetResult(script, Sound_FreeBank(g_Sound, id));
}

FORCE_INLINE void StopSe(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int handle = *a;
    Sound_ReleaseSe((Addr)g_Sound, handle, 0);
}

FORCE_INLINE void FadeOutSe(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int handle = *a;
    int fade = *b;
    Sound_ReleaseSe((Addr)g_Sound, handle, fade);
}

FORCE_INLINE void SilenceStreams(Script *script)
{
    if (g_Sound)
        Sound_SilenceStreams(g_Sound);
    script->pc += 1;
}

FORCE_INLINE void ReleaseBanks(Script *script)
{
    Sound_ReleaseAllBanks(g_Sound);
    script->pc += 1;
}

FORCE_INLINE void ApplyStreamVolume(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int channel = *a;
    int volume = *b;
    Sound_ApplyStreamVolume(g_Sound, channel, volume);
}

FORCE_INLINE void FadeStreamVolume(Script *script, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    int channel = *a;
    int fadeFrames = *b;
    int volume = *c;
    Sound_SetStreamVolume((Addr)g_Sound, channel, fadeFrames, volume);
}

FORCE_INLINE void StopAllSe(Script *script)
{
    Sound_StopEffects(g_Sound);
    script->pc += 1;
}

FORCE_INLINE void QueueSe(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int id = *a;
    int delay = *b;
    QueueEffect(g_Sound, id, delay, 0, 0, FULL_VOLUME, CENTER_PAN);
}

FORCE_INLINE void FadeSeVolume(Script *script, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    Addr handle = *a;
    int volume = *b;
    int frames = *c;
    Sound_FadeSeVolume(g_Sound, (void *)handle, volume, frames);
}

FORCE_INLINE void PlaySe(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int bank = *a;
    int tone = *b;
    SetResult(script, PlayEffect(g_Sound, bank, 0, tone, 0, 0, FULL_VOLUME, CENTER_PAN));
}

FORCE_INLINE void PlaySeWithFade(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int bank = *a;
    int tone = *b;
    int fade = *script->pc;
    SetResult(script, PlayEffect(g_Sound, bank, 0, tone, 0, fade, FULL_VOLUME, CENTER_PAN));
    script->pc += 1;
}

FORCE_INLINE void PlaySeByIndex(Script *script, int *&a)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &a);
    int id = *a;
    SetResult(script, PlayEffectByIndex(g_Sound, id, 0, 0, FULL_VOLUME, CENTER_PAN));
}

FORCE_INLINE void PlaySeByIndexWithFade(Script *script, int *&a, int *&b)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    int id = *a;
    int fade = *b;
    SetResult(script, PlayEffectByIndex(g_Sound, id, 0, fade, FULL_VOLUME, CENTER_PAN));
}

FORCE_INLINE void PlaySeByIndexWithVolume(Script *script, int *&a, int *&b, int *&c)
{
    script->pc = Script_ReadOpOperands2(script, script->pc, &a, &b);
    script->pc = Script_ReadOperand(script, script->pc, &c);
    int id = *a;
    int fade = *c;
    int volume = *b;
    SetResult(script, PlayEffectByIndex(g_Sound, id, 0, fade, volume, CENTER_PAN));
}

int *ScriptOp_Sound(Script *script)
{
    int *a;
    int *b;
    int *c;
    int *d;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        PlayStream(script, a, b, c, d);
        break;
    case 1:
        StopStream(script, a, b);
        break;
    case 4: {
        int *pc = Script_ReadOpOperand(script, script->pc, &a);
        if (Sound_IsStreamPlaying(g_Sound, *a) == 1)
            return 0;
        script->pc = pc;
        break;
    }
    case 5:
        IsStreamPlaying(script, a);
        break;
    case 6:
        PlayVoiceById(script, a, b, c);
        break;
    case 7:
        PlayBgm(script, a, b, c);
        break;
    case 20:
        LoadBank(script, a);
        break;
    case 21:
        FreeBank(script, a);
        break;
    case 22:
        PlaySe(script, a, b);
        break;
    case 23:
        StopSe(script, a);
        break;
    case 24:
        PlaySeWithFade(script, a, b);
        break;
    case 25:
        FadeOutSe(script, a, b);
        break;
    case 26: {
        int *pc = Script_ReadOpOperand(script, script->pc, &a);
        if (SeVoice_IsPlaying(*a) == 1)
            return 0;
        script->pc = pc;
        break;
    }
    case 27:
        PlaySeByIndex(script, a);
        break;
    case 30:
        SilenceStreams(script);
        break;
    case 31:
        ReleaseBanks(script);
        break;
    case 32:
        ApplyStreamVolume(script, a, b);
        break;
    case 33:
        FadeStreamVolume(script, a, b, c);
        break;
    case 34:
        PlaySeByIndexWithFade(script, a, b);
        break;
    case 35:
        if (g_Save.config.voiceEnabled != 0) {
            int offset = script->pc[1];
            int voice = *(int *)(script->base + offset);
            if (voice != -1) {
                if (Pak_PendingCount())
                    return 0;
                int id = Save_SelectByPlayer(voice);
                PlayVoice(g_Sound, id, CHANNEL_VOICE, 0, 0, FULL_VOLUME);
            }
        }
        script->pc += 2;
        break;
    case 36: {
        int channel = CHANNEL_VOICE;
        if (Sound_GetAt3State(channel) == AT3_STARTED)
            return 0;
        script->pc += 1;
        break;
    }
    case 37:
        StopAllSe(script);
        break;
    case 38:
        QueueSe(script, a, b);
        break;
    case 39: {
        int *frames;
        FadeSeVolume(script, a, b, frames);
        break;
    }
    case 40: {
        int *id;
        int *volume;
        int *fade;
        PlaySeByIndexWithVolume(script, id, volume, fade);
        break;
    }
    case 41:
        StopAllSe(script);
        break;
    }
    return script->pc;
}
