#include "input_method.h"

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <imm.h>

#define MAX_KEYBOARDS 32

static HKL s_Before;

static HWND GetHandle(SDL_Window *window)
{
    return SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, 0);
}

static int GetLanguage(HKL keyboard)
{
    return PRIMARYLANGID(LOWORD((UINT_PTR)keyboard));
}

static HKL FindKeyboard(int language)
{
    HKL list[MAX_KEYBOARDS];
    const int count = GetKeyboardLayoutList(MAX_KEYBOARDS, list);
    int i;
    for (i = 0; i < count; i++) {
        if (GetLanguage(list[i]) == language)
            return list[i];
    }
    return 0;
}

void InputMethod_Start(SDL_Window *window, PlatformTyping typing)
{
    const int wanted = typing == PLATFORM_TYPING_JAPANESE ? LANG_JAPANESE : typing == PLATFORM_TYPING_CHINESE ? LANG_CHINESE : 0;
    const HWND handle = GetHandle(window);
    HKL keyboard = GetKeyboardLayout(0);
    HIMC context;
    if (wanted && GetLanguage(keyboard) != wanted && FindKeyboard(wanted)) {
        s_Before = keyboard;
        keyboard = FindKeyboard(wanted);
        ActivateKeyboardLayout(keyboard, 0);
    }
    context = ImmGetContext(handle);
    if (!context)
        return;
    // Hiragana, typed in Latin letters or on the kana keys as the player is used to. Full width is only for Japanese.
    if (GetLanguage(keyboard) == LANG_JAPANESE || GetLanguage(keyboard) == LANG_CHINESE) {
        const DWORD width = wanted == LANG_JAPANESE ? IME_CMODE_FULLSHAPE : 0;
        DWORD conversion, sentence;
        ImmSetOpenStatus(context, wanted != 0);
        if (wanted && ImmGetConversionStatus(context, &conversion, &sentence))
            ImmSetConversionStatus(context, (conversion & ~IME_CMODE_KATAKANA) | IME_CMODE_NATIVE | width, sentence);
    }
    ImmReleaseContext(handle, context);
}

void InputMethod_Stop(void)
{
    if (s_Before)
        ActivateKeyboardLayout(s_Before, 0);
    s_Before = 0;
}

#else

void InputMethod_Start(SDL_Window *window, PlatformTyping typing)
{
    (void)window;
    (void)typing;
}

void InputMethod_Stop(void)
{
}

#endif
