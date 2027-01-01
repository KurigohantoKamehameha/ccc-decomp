// A translation beside the Japanese version: only what it changed is stored, in a folder of its own. Packs become folders with their
// changed files, as in a mod.
#ifndef PORT_TRANSLATION_H
#define PORT_TRANSLATION_H

#include "../language.h"
#include "archive.h"

// Compares the two archives and writes the differences. Returns 0 when it worked, otherwise what to tell the player.
const char *Translation_Install(Language language, ArchiveReader readJapanese, void *japanese, ArchiveReader readTranslated, void *source);
// Takes away an older one, as another version of it may have changed other files.
void Translation_Remove(Language language);

#endif
