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

static int IsJapanese(HKL keyboard)
{
    return PRIMARYLANGID(LOWORD((UINT_PTR)keyboard)) == LANG_JAPANESE;
}

static HKL FindJapanese(void)
{
    HKL list[MAX_KEYBOARDS];
    const int count = GetKeyboardLayoutList(MAX_KEYBOARDS, list);
    int i;
    for (i = 0; i < count; i++) {
        if (IsJapanese(list[i]))
            return list[i];
    }
    return 0;
}

void InputMethod_Start(SDL_Window *window, int isJapanese)
{
    const HWND handle = GetHandle(window);
    HKL keyboard = GetKeyboardLayout(0);
    HIMC context;
    if (isJapanese && !IsJapanese(keyboard) && FindJapanese()) {
        s_Before = keyboard;
        keyboard = FindJapanese();
        ActivateKeyboardLayout(keyboard, 0);
    }
    context = ImmGetContext(handle);
    if (!context)
        return;
    // Hiragana, typed in Latin letters or on the kana keys as the player is used to
    if (IsJapanese(keyboard)) {
        DWORD conversion, sentence;
        ImmSetOpenStatus(context, isJapanese);
        if (isJapanese && ImmGetConversionStatus(context, &conversion, &sentence))
            ImmSetConversionStatus(context, (conversion & ~IME_CMODE_KATAKANA) | IME_CMODE_NATIVE | IME_CMODE_FULLSHAPE, sentence);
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

void InputMethod_Start(SDL_Window *window, int isJapanese)
{
    (void)window;
    (void)isJapanese;
}

void InputMethod_Stop(void)
{
}

#endif
