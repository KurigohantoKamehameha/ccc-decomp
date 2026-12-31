// The English patch as its team hands it out: a ZIP file whose changes (PATCHFS) apply to the Japanese disc. Nothing of it is in this program.
// The patched archive is never written as a whole. It can be read as if it were there.
#ifndef PORT_ENGLISH_PATCH_H
#define PORT_ENGLISH_PATCH_H

#include "archive.h"

// What its own program asks
#define PATCH_MAESTRO 1
#define PATCH_MELTRYLLIS 2
#define PATCH_SMALL_RUBY 4

// Whether this is a ZIP file with the patch
int EnglishPatch_Check(const char *path);
// Returns 0 when it cannot be used. The Japanese archive has to stay readable until it is closed.
int EnglishPatch_Open(const char *path, int options, ArchiveReader read, void *source);
void EnglishPatch_Close(void);
// The patched archive, an ArchiveReader
int EnglishPatch_ReadArchive(void *unused, int64_t offset, void *to, int size);
// Patches one of the other files: EBOOT.BIN, as it is on the disc, DEMO01.PMF or DEMO02.PMF. The caller frees the result.
uint8_t *EnglishPatch_Apply(const char *name, const uint8_t *original, int size, int *newSize);

#endif
