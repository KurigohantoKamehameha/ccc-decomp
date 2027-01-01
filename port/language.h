// The language the game is shown in. It can change at any time while the game runs, so nothing may keep a text of its own:
// ask again whenever something is drawn.
#ifndef PORT_LANGUAGE_H
#define PORT_LANGUAGE_H

typedef enum Language {
    LANGUAGE_JAPANESE,
    LANGUAGE_ENGLISH,
    // Simplified, as in the fan translation by 月海原外语研究社
    LANGUAGE_CHINESE,
    LANGUAGE_COUNT
} Language;

#ifdef __cplusplus
extern "C" {
#endif
Language Language_Get(void);
void Language_Set(Language language);
#ifdef __cplusplus
}
#endif

#endif
