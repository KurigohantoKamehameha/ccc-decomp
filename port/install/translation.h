// The English version beside the Japanese one: only what the patch changed is stored, in the folder of ENGLISH_FOLDER. Packs become
// folders with their changed files, as in a mod.
#ifndef PORT_TRANSLATION_H
#define PORT_TRANSLATION_H

#include "archive.h"

// Compares the two archives and writes the differences. Returns 0 when it worked, otherwise what to tell the player.
const char *Translation_Install(ArchiveReader readJapanese, void *japanese, ArchiveReader readEnglish, void *english);

#endif
