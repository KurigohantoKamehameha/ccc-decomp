#include "game_icon.h"

#include "../install/archive.h"
#include "../platform/platform.h"
#include "../psp/game_pack.h"
#include "game_texture.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define ARCHIVE_PATH "PSP_GAME/INSDIR/GAME.DNS"
// Where the letter lies in the picture, and its ring in there
#define LETTER_LEFT 186
#define LETTER_TOP 4
#define LETTER_SIZE 132
#define CENTER_X 70
#define CENTER_Y 71
#define RING_INSIDE 42.0f
#define RING_OUTSIDE 61.5f
#define PETALS_INSIDE 30.0f
#define PLATE_CORNER 30.0f
#define PLATE_COLOR 255

static int ReadArchive(void *file, int64_t offset, void *to, int size)
{
    return Platform_ReadAt(file, offset, to, size);
}

static uint8_t *LoadTitle(int *size)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, ARCHIVE_PATH, 0);
    const ArchiveFile *found;
    uint8_t *data = 0, *plain;
    Archive archive;
    if (!file)
        return 0;
    if (Archive_Open(&archive, ReadArchive, file)) {
        found = Archive_Find(&archive, "pack/title.pak");
        data = found ? Archive_Load(&archive, found, size) : 0;
        Archive_Close(&archive);
    }
    Platform_Close(file);
    if (data && GamePack_IsCompressed(data, *size)) {
        plain = GamePack_Decompress(data, *size, size);
        free(data);
        data = plain;
    }
    return data;
}

static int FindInPack(GamePackFile *file, const char *name)
{
    GamePack pack;
    int i;
    if (!GamePack_Open(&pack, file->data, file->size))
        return 0;
    for (i = 0; i < pack.count; i++) {
        GamePack_Next(&pack, file);
        if (!strncmp(file->name, name, strlen(name)))
            return 1;
    }
    return 0;
}

// The neighbours of the letter reach into its square. Petals fly off at its upper right.
static int IsLetter(int x, int y)
{
    const float distance = hypotf((float)(x - CENTER_X), (float)(y - CENTER_Y));
    if (x > CENTER_X - 4 && y < CENTER_Y)
        return distance > PETALS_INSIDE;
    return distance > RING_INSIDE && distance < RING_OUTSIDE;
}

// How much of a point the light plate behind the letter covers, from 0 to 255. Taskbars are often dark, and so is the letter.
static int GetPlate(int x, int y)
{
    const float middle = GAME_ICON_SIZE / 2.0f;
    const float right = fmaxf(fabsf((float)x + 0.5f - middle) - (middle - PLATE_CORNER), 0);
    const float down = fmaxf(fabsf((float)y + 0.5f - middle) - (middle - PLATE_CORNER), 0);
    const float cover = PLATE_CORNER - hypotf(right, down) + 0.5f;
    return (int)(255 * fminf(fmaxf(cover, 0), 1));
}

static void Paint(uint32_t *icon, const uint32_t *title, int width)
{
    const int margin = (GAME_ICON_SIZE - LETTER_SIZE) / 2;
    int x, y, i;
    for (y = 0; y < GAME_ICON_SIZE; y++) {
        for (x = 0; x < GAME_ICON_SIZE; x++) {
            const int fromX = x - margin, fromY = y - margin;
            const int isInside = fromX >= 0 && fromY >= 0 && fromX < LETTER_SIZE && fromY < LETTER_SIZE && IsLetter(fromX, fromY);
            const uint32_t color = isInside ? title[(fromY + LETTER_TOP) * width + fromX + LETTER_LEFT] : 0;
            const uint32_t solid = color >> 24;
            uint32_t out = (uint32_t)GetPlate(x, y) << 24;
            for (i = 0; i < 24; i += 8)
                out |= ((color >> i & 0xFF) * solid + PLATE_COLOR * (255 - solid)) / 255 << i;
            icon[y * GAME_ICON_SIZE + x] = out;
        }
    }
}

uint32_t *GameIcon_Load(void)
{
    GamePackFile file = {0};
    uint32_t *title, *icon = 0;
    int width, height;
    uint8_t *data = LoadTitle(&file.size);
    file.data = data;
    if (data && FindInPack(&file, "interface/title/0000.txb") && FindInPack(&file, "tit_logo") &&
        GameTexture_ReadSize(file.data, file.size, &width, &height) && width >= LETTER_LEFT + LETTER_SIZE &&
        height >= LETTER_TOP + LETTER_SIZE) {
        title = malloc((size_t)width * height * sizeof(*title));
        icon = malloc(GAME_ICON_SIZE * GAME_ICON_SIZE * sizeof(*icon));
        if (title && icon && GameTexture_Decode(file.data, file.size, title)) {
            Paint(icon, title, width);
        } else {
            free(icon);
            icon = 0;
        }
        free(title);
    }
    free(data);
    return icon;
}
