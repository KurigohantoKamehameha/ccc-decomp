// The guide and the licences. The program for Windows is a single file, so it carries them inside and writes them into its folder.
#include "../../codec/inflate.h"
#include "system_sdl.h"

#include <SDL3/SDL.h>

typedef struct PlayerFile {
    const char *name;
    const uint8_t *data;
    int size, fullSize;
} PlayerFile;

#include "player_files.h"

static void Write(const PlayerFile *file)
{
    uint8_t *text = SDL_malloc((size_t)file->fullSize);
    char path[1024];
    System_GetHomePath(path, sizeof(path), file->name);
    System_MakeParentFolder(path);
    if (text && Inflate(file->data, file->size, text, file->fullSize) == file->fullSize)
        SDL_SaveFile(path, text, (size_t)file->fullSize);
    SDL_free(text);
}

// The guide names the version, so after an update it is another one.
static int IsThere(const PlayerFile *guide)
{
    char path[1024];
    size_t size = 0;
    uint8_t *text = SDL_malloc((size_t)guide->fullSize);
    void *data;
    int isSame;
    System_GetHomePath(path, sizeof(path), guide->name);
    data = SDL_LoadFile(path, &size);
    isSame = text && data && size == (size_t)guide->fullSize && Inflate(guide->data, guide->size, text, guide->fullSize) == guide->fullSize &&
             !SDL_memcmp(data, text, size);
    SDL_free(data);
    SDL_free(text);
    return isSame;
}

void System_WritePlayerFiles(void)
{
    size_t i;
    if (IsThere(&s_PlayerFiles[0]))
        return;
    // The guide comes last, so that it stands for all of them.
    for (i = SDL_arraysize(s_PlayerFiles); i-- > 0;)
        Write(&s_PlayerFiles[i]);
}
