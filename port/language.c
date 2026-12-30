#include "language.h"

static Language s_Language = LANGUAGE_JAPANESE;

Language Language_Get(void)
{
    return s_Language;
}

void Language_Set(Language language)
{
    s_Language = language;
}
