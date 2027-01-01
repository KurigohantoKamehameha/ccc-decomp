#include "reading.h"

#include "game/backlog_funcs.h"
#include "game/choice_funcs.h"
#include "game/pad.h"
#include "game/sound.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

#include "../dialog/notice.h"
#include "../platform/platform.h"
#include "../psp/kernel.h"
#include "../settings.h"

#include <string.h>

// In vertical blanks, 60 each second
static const int AFTER_VOICE = 30;
static const int AFTER_BACKLOG = 60;
static const int LEAST_TIME = 90;
static const int TIME_PER_BYTE = 4;
// Fast-forward passes these faster, so that a page can still be seen.
static const int FAST_TIME = 48;

enum State {
    STATE_NONE,
    STATE_WRITING,
    STATE_DONE
};

static State s_State;
static int s_ReadUntil;
static int s_DoneSince;
static int s_VoiceEnd;
static bool s_HasVoice;

void Reading_StartText(const char *text)
{
    s_State = STATE_WRITING;
    s_HasVoice = false;
    s_ReadUntil = Kernel_GetVblankCount() + LEAST_TIME + (text ? (int)strlen(text) * TIME_PER_BYTE : 0);
}

void Reading_EndText(void)
{
    if (s_State == STATE_WRITING) {
        s_State = STATE_DONE;
        s_DoneSince = Kernel_GetVblankCount();
    }
}

bool Reading_IsPressed(int button)
{
    const int now = Kernel_GetVblankCount();
    if (button != PAD_CIRCLE || s_State == STATE_NONE)
        return false;
    if (g_Pad.btn[PAD_CIRCLE].pressed == PAD_PRESSED) {
        // The player was faster. While the text is still being written, the press only completes it.
        if (s_State == STATE_DONE)
            s_State = STATE_NONE;
        return false;
    }
    if (Kernel_GetSpeed() > 1 && s_State == STATE_DONE && !Choice_IsActive() && !Backlog_IsOpen()) {
        if (now - s_DoneSince < FAST_TIME)
            return false;
        s_State = STATE_NONE;
        return true;
    }
    if (Sound_IsStreamPlaying(g_Sound, CHANNEL_VOICE)) {
        s_HasVoice = true;
        s_VoiceEnd = now;
        return false;
    }
    if (!Settings_Get(SETTING_READS_ALONE) || s_State != STATE_DONE || Choice_IsActive())
        return false;
    if (s_HasVoice ? now - s_VoiceEnd < AFTER_VOICE : now < s_ReadUntil)
        return false;
    s_State = STATE_NONE;
    return true;
}

void Reading_Update(void)
{
    static const char *const on[LANGUAGE_COUNT] = {"オート ON", "Auto ON", "自动 ON"};
    static const char *const off[LANGUAGE_COUNT] = {"オート OFF", "Auto OFF", "自动 OFF"};
    // Whoever comes back from the backlog needs a moment.
    if (Backlog_IsOpen()) {
        s_VoiceEnd = Kernel_GetVblankCount() + AFTER_BACKLOG;
        if (s_ReadUntil < s_VoiceEnd)
            s_ReadUntil = s_VoiceEnd;
    }
    if (!Platform_TakeAction(INPUT_AUTO))
        return;
    Settings_Set(SETTING_READS_ALONE, !Settings_Get(SETTING_READS_ALONE));
    Settings_Save();
    Notice_Show(Settings_Get(SETTING_READS_ALONE) ? on : off);
}
