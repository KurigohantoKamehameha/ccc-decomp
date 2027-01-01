// Lets a graphics card do the drawing. The shapes of a whole picture are collected and played when the game shows it.
// The card never writes into the game's memory, so pictures the game made there are found again by their address.
#include "hardware.h"

#include "../compat/label.h"
#include "../compat/own_letters.h"
#include "../platform/platform.h"
#include "kernel.h"
#include "motion.h"
#include "pack.h"
#include "symbols.h"
#include "texture.h"
#include "../settings.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PICTURES 128
#define MAX_TEXTURES 12000
#define BUCKETS 4096
#define VRAM_BASE 0x04000000u
#define SCREEN_STRIDE 512
#define DEEPEST 65535.0f
#define LOGIC_BLACK 0
#define LOGIC_COPY 3
// Textures nobody used for this many pictures make room for others.
#define TEXTURE_LIFE 90
#define STEPS_PER_SECOND 30
#define TEXTURE_REPLACES 3
// Shapes that end this close to the edge of the picture still cover it.
#define COVER_EDGE 1.5f
// Blurred copies are half a point larger than the picture on each side.
#define COPY_EDGE 1.25f
// Like in game.hlsl
#define PIECE_SIZE 1024
#define MOST_COVER_VERTICES 6
#define LEAST_OPAQUE 250
// A thing at the edge of the screen that is this wide spans it. Others belong to the side where they begin.
#define SPREAD_WIDTH 400
#define RIGHT_HALF 200
// Between these is the center of the turn counter of a battle.
#define SIDES_LEFT_END 195
#define SIDES_RIGHT_START 285
// Below the health and the names
#define SIDES_TOP_END 56
#define MENU_HEADING_END 40
#define MENU_HINT_LEFT 170
#define MENU_CORNER_TOP 238
#define MENU_CORNER_LEFT 290
#define MENU_BUTTONS_TOP 250
#define MENU_BUTTONS_LEFT 200
#define MENU_BOX_TOP 84
#define MENU_COLUMN_LEFT 300
#define MENU_NUMBERS_LEFT 412
#define MENU_VALUES_LEFT 217
#define MENU_LIST_LEFT 200
#define MENU_LIST_RIGHT 460
#define MENU_LINE_LEFT 100
#define MENU_LINE_RIGHT 472
#define MENU_LINE_HEIGHT 10
#define MENU_TITLE_HEIGHT 70
#define LEAST_CHARACTER_HEIGHT 200
// The window of a dialogue gets wider between its text and the pattern at its right end.
#define WINDOW_LEFT 160
#define WINDOW_RIGHT 384
// A bar behind words may slide this far from the edges. In the last columns at its ends the colour changes no more than this.
#define BAR_EDGE 16
#define BAR_COLUMNS 5
#define ROW_REACH 24
#define SMOOTH_STEP 24
// The frame, in points of the PSP's screen
#define FRAME_CELL 17.0f
#define FRAME_LINE 0.5f
#define FRAME_SHADOW 14.0f
#define FRAME_DARKEST 0.15f
#define FRAME_FADE 0.75f
// A movie whose brightest spot is darker than this darkens the frame with it. The frame needs this many steps to follow.
#define FULL_LIGHT 96
#define LEAST_EFFECT_WIDTH 200
#define LEAST_EFFECT_HEIGHT 136
// Already a weak effect has a full frame, which needs a few steps to come and go.
#define EFFECT_STRENGTH 4
#define EFFECT_STEP 40
#define LIGHT_STEPS 15
#define LIGHT_STRIDE 8
#define NARROWEST 1.0f
#define WIDEST 4.0f
#define NARROWEST_SIDE 4
// In degrees, how far the camera may be ahead of the last step, and what is too little to see. What lies further aside was not drawn.
#define MOST_TURN 9.0f
#define LEAST_TURN 0.01f
// When the player may not turn it any more, this much of the rest stays from picture to picture.
#define TURN_LEFT 0.7f

// A picture in the game's memory whose pixels are on the graphics card. The mark is made from what the memory holds instead;
// when it changes, the game has put something else there. Sizes are those of the PSP.
typedef struct Picture {
    uint32_t address;
    int stride;
    int width, height;
    int rows;
    int image;
    int scale;
    int marginX, marginY;
    // What the PSP uses of it, and whether it was made from a picture of the screen
    int usedWidth, usedHeight;
    int isCopy;
    uint32_t mark;
    int markedAt;
    int usedAt;
    int isNew;
    // The last steps that read it and that drew into it
    int readAt, drawnAt;
} Picture;

typedef struct Texture {
    struct Texture *next;
    uint32_t address;
    uint32_t format;
    uint32_t size;
    uint32_t palette;
    int stride;
    int image;
    // Those of the image, which a texture pack can make larger
    int width, height;
    uint32_t mark;
    int usedAt;
    // Whether a part of it lets nothing through, and whether that has only one colour
    int isChecked, isOpaque, isPlain;
    uint32_t color;
    // The picture comes from a texture pack.
    int isReplaced;
    // Letters a texture pack is not used for. They are sharpened, to go with everything it makes finer.
    int isLetters;
    // For a movie: its picture redrawn with twice the points
    int enlarged;
    int checkedParts[4];
    // The buttons in it, how they looked when they were painted, and a finer image that has nothing but them, or 0
    const SymbolPlace *symbols;
    int symbolLook;
    int layer, layerScale;
} Texture;

static const GraphicsDevice *s_Device;
static int s_Scale = 1;
static int s_MarginX, s_MarginY;
static int s_MarginsSince;
static int s_IsOn;
static int s_Now = 1;
static int s_Light;
static Picture s_Pictures[MAX_PICTURES];
static Picture *s_Target;
static Texture s_Textures[MAX_TEXTURES];
static Texture *s_Buckets[BUCKETS];
static int s_White;
static int s_Depth;
static int s_Scratch;
static int s_ScratchWidth, s_ScratchHeight;
static int s_Movie;
// How bright the frame around a movie is
static int s_MovieLight;
static uint32_t s_Palette[256];
static uint32_t s_PaletteMark;

// The step the game is drawing, the last complete one and the one before that
static Step s_Steps[3];
static Step *s_Step = &s_Steps[0];
static Step *s_Done = &s_Steps[1];
static Step *s_Before = &s_Steps[2];
// Pictures of the screen for each step of the game, and how many of the last step's have been shown
static int s_PicturesPerStep = 1;
static int s_ShownPictures;
static int s_IsMixed;
static int s_IsTest;
// Where new vertices go: into the step, or into a picture between two
static VertexList *s_Out = &s_Steps[0].vertices;

// One 2D thing of the game, from Label_Place. What happens to it is clear once all of it is there.
typedef struct Thing {
    uint32_t label;
    LabelPlace place;
    int firstVertex, firstPart, firstCommand;
    // Whether all of it was opaque, and the lowest strength of its colours
    int isOpaque;
    int alpha, light;
    // Whether it has only one colour, and whether its left and right end can go on with their last column
    int isPlain, isSmooth;
    uint32_t color;
    int hasColor;
} Thing;

static Thing s_Thing;
static int s_IsThingNew;
// The step has a page whose sides are taken by a frame.
static int s_HasPage;
// The same for the background of the menu, which has no frame
static int s_HasMenuPage;
// What the texture of the current shape is read from
static Level s_Level;
static Fetch s_Fetch;
static Texture *s_Texture;
// Another number when buttons have to be painted again
static int s_SymbolLook;

static GraphicsDraw s_Next;
static Shape s_Shape;
static int s_EffectAlpha, s_EffectWanted;
static int s_IsSkipped;

static GraphicsCommand *AddCommand(GraphicsCommandKind kind)
{
    GraphicsCommand *command;
    s_Step->commands = Motion_Grow(s_Step->commands, s_Step->commandCount, &s_Step->commandRoom, sizeof(*s_Step->commands));
    command = &s_Step->commands[s_Step->commandCount++];
    memset(command, 0, sizeof(*command));
    command->kind = kind;
    return command;
}

static void LogOnce(int *isLogged, const char *text, int value)
{
    if (!*isLogged)
        Kernel_Log(text, value);
    *isLogged = 1;
}

static uint32_t Turn(uint32_t value, int bits)
{
    return value << bits | value >> (32 - bits);
}

static uint32_t MakeMark(const void *data, size_t size)
{
    const uint32_t *words = data;
    uint32_t lanes[4] = {0x9E3779B1u, 0x85EBCA77u, 0xC2B2AE3Du, 0x27D4EB2Fu};
    size_t i;
    int k;
    for (i = 0; i + 4 <= size / 4; i += 4) {
        for (k = 0; k < 4; k++)
            lanes[k] = Turn(lanes[k] ^ words[i + k], 13) * 0x9E3779B1u;
    }
    for (; i < size / 4; i++)
        lanes[i & 3] = Turn(lanes[i & 3] ^ words[i], 13) * 0x9E3779B1u;
    return Turn(lanes[0], 1) ^ Turn(lanes[1], 7) ^ Turn(lanes[2], 12) ^ Turn(lanes[3], 18) ^ (uint32_t)size;
}

// Both ends have to lie in the game's memory.
static int IsReadable(uint32_t address, size_t size)
{
    return size && Kernel_IsGameAddress(address) && Kernel_IsGameAddress(address + (uint32_t)size - 1);
}

// Pictures

static void Mark(Picture *picture)
{
    const size_t size = (size_t)picture->stride * picture->rows * 2;
    if (picture->markedAt == s_Now)
        return;
    picture->markedAt = s_Now;
    picture->mark = IsReadable(picture->address, size) ? MakeMark(Address_Get(picture->address), size) : 0;
}

static int IsStillThere(const Picture *picture)
{
    const size_t size = (size_t)picture->stride * picture->rows * 2;
    return IsReadable(picture->address, size) && MakeMark(Address_Get(picture->address), size) == picture->mark;
}

static Picture *FindPicture(uint32_t address, int stride)
{
    int i;
    for (i = 0; i < MAX_PICTURES; i++) {
        if (s_Pictures[i].image && s_Pictures[i].address == address && s_Pictures[i].stride == stride)
            return &s_Pictures[i];
    }
    return 0;
}

// The image goes once the step that may still use it is played.
static void ForgetImage(int image)
{
    s_Step->old = Motion_Grow(s_Step->old, s_Step->oldCount, &s_Step->oldRoom, sizeof(*s_Step->old));
    s_Step->old[s_Step->oldCount++] = image;
}

static int GetScale(int width)
{
    // The small ones are for blur and shadows, which would lose their softness.
    return width == SCREEN_STRIDE ? s_Scale : 1;
}

// Small ones get the same part of their width.
static int GetMargin(int margin, int stride)
{
    return (margin * stride + SCREEN_STRIDE / 2) / SCREEN_STRIDE;
}

// Asked for by what draws into it. Pictures that are only read keep the size they were made with.
static Picture *GetPicture(uint32_t address, int stride, int height, int rows, int scale)
{
    Picture *picture = FindPicture(address, stride);
    const int marginX = GetMargin(s_MarginX, stride);
    const int marginY = GetMargin(s_MarginY, stride);
    int i;
    if (picture &&
        (picture->height != height || picture->scale != scale || picture->marginX != marginX || picture->marginY != marginY)) {
        ForgetImage(picture->image);
        picture->image = 0;
        picture = 0;
    }
    if (!picture) {
        picture = &s_Pictures[0];
        for (i = 1; i < MAX_PICTURES && picture->image; i++) {
            if (!s_Pictures[i].image || s_Pictures[i].usedAt < picture->usedAt)
                picture = &s_Pictures[i];
        }
        if (picture->image)
            ForgetImage(picture->image);
        memset(picture, 0, sizeof(*picture));
        picture->address = address;
        picture->stride = picture->width = stride;
        picture->height = height;
        picture->scale = scale;
        picture->marginX = marginX;
        picture->marginY = marginY;
        picture->usedWidth = stride == SCREEN_STRIDE ? SCREEN_WIDTH : stride;
        picture->usedHeight = height;
        picture->image = s_Device->newImage(GRAPHICS_TARGET, (stride + 2 * marginX) * scale, (height + 2 * marginY) * scale);
        picture->isNew = 1;
        if (!picture->image)
            Platform_Fatal("no memory on the graphics card");
    }
    picture->rows = rows;
    picture->usedAt = s_Now;
    return picture;
}

static void SetTarget(Picture *picture)
{
    GraphicsCommand *command;
    if (s_Target == picture)
        return;
    s_Target = picture;
    command = AddCommand(GRAPHICS_SET_TARGET);
    command->as.target.color = picture->image;
    command->as.target.depth = picture->width == SCREEN_STRIDE ? s_Depth : 0;
    command->as.target.width = picture->width + 2 * picture->marginX;
    command->as.target.height = picture->height + 2 * picture->marginY;
    command->as.target.isNew = picture->isNew;
    picture->isNew = 0;
}

static void CopyImage(int from, int to)
{
    GraphicsCommand *command = AddCommand(GRAPHICS_COPY);
    command->as.copy.from = from;
    command->as.copy.to = to;
    s_Target = 0;
}

// A picture that is drawn onto itself is read from a copy.
static int CopyToScratch(const Picture *picture)
{
    const int width = (picture->width + 2 * picture->marginX) * picture->scale;
    const int height = (picture->height + 2 * picture->marginY) * picture->scale;
    if (width != s_ScratchWidth || height != s_ScratchHeight) {
        if (s_Scratch)
            ForgetImage(s_Scratch);
        s_Scratch = s_Device->newImage(GRAPHICS_TARGET, width, height);
        s_ScratchWidth = width;
        s_ScratchHeight = height;
    }
    CopyImage(picture->image, s_Scratch);
    return s_Scratch;
}

// Textures

// The step before may still be drawn with what the image holds now, so new contents wait for their own step. Takes the pixels
// or the picture of a texture pack.
static ImageFill *FillImage(int image, uint32_t *pixels, PackPicture *picture)
{
    ImageFill *fill;
    s_Step->fills = Motion_Grow(s_Step->fills, s_Step->fillCount, &s_Step->fillRoom, sizeof(*s_Step->fills));
    fill = &s_Step->fills[s_Step->fillCount++];
    fill->image = image;
    fill->pixels = pixels;
    fill->picture = picture;
    fill->enlarged = 0;
    fill->symbols = 0;
    return fill;
}

static uint32_t *NewPixels(int width, int height)
{
    uint32_t *pixels = malloc((size_t)width * height * 4);
    if (!pixels)
        Platform_Fatal("no memory for textures");
    return pixels;
}

static uint32_t *Decode(const Level *level, Fetch fetch)
{
    uint32_t *pixels = NewPixels(level->width, level->height);
    int x, y;
    for (y = 0; y < level->height; y++) {
        for (x = 0; x < level->width; x++)
            pixels[y * level->width + x] = fetch(level, x, y);
    }
    return pixels;
}

static void ForgetEnlarged(Texture *texture)
{
    if (texture->enlarged)
        ForgetImage(texture->enlarged);
    texture->enlarged = 0;
}

static void ForgetLayer(Texture *texture)
{
    if (texture->layer)
        ForgetImage(texture->layer);
    texture->layer = 0;
}

static void FillLayer(Texture *texture, const Level *level)
{
    const int scale = s_Scale < SYMBOL_SCALE ? s_Scale : SYMBOL_SCALE;
    const int width = level->width * scale;
    const int height = level->height * scale;
    uint32_t *pixels;
    if (texture->layer && texture->layerScale != scale)
        ForgetLayer(texture);
    if (!texture->layer)
        texture->layer = s_Device->newImage(GRAPHICS_IMAGE, width, height);
    texture->layerScale = scale;
    if (!texture->layer)
        return;
    pixels = NewPixels(width, height);
    memset(pixels, 0, (size_t)width * height * 4);
    Symbols_Paint(texture->symbols, pixels, width, height, scale, level->palette);
    FillImage(texture->layer, pixels, 0);
}

// The sharp edges of an enlarged picture would make a small drawing coarse, so the buttons get a layer of their own. The pictures of
// a pack are fine enough.
static void PaintSymbols(Texture *texture, const Level *level, ImageFill *fill)
{
    if (fill->picture) {
        ForgetLayer(texture);
        fill->symbols = texture->symbols;
        fill->width = texture->width;
        fill->height = texture->height;
        fill->symbolScale = texture->width / level->width;
        fill->palette = NewPixels(256, 1);
        memcpy(fill->palette, level->palette, 256 * 4);
        return;
    }
    Symbols_Erase(texture->symbols, fill->pixels, level->width, level->height, 1);
    if (s_Scale > 1)
        FillLayer(texture, level);
    else
        ForgetLayer(texture);
    if (!texture->layer)
        Symbols_Paint(texture->symbols, fill->pixels, level->width, level->height, 1, level->palette);
}

static int IsMovie(const Texture *texture, const Level *level)
{
    return s_Thing.place == LABEL_MOVIE && !texture->isReplaced && level->width >= SCREEN_WIDTH && level->height >= SCREEN_HEIGHT;
}

static void EnlargeMovie(Texture *texture, ImageFill *fill)
{
    if (!texture->enlarged)
        texture->enlarged = s_Device->newImage(GRAPHICS_TARGET, texture->width * 2, texture->height * 2);
    fill->enlarged = texture->enlarged;
}

// Returns 0 when the graphics card has no room.
static int FillTexture(Texture *texture, const Level *level, Fetch fetch)
{
    int width = level->width;
    int height = level->height;
    const int isLetters = Pack_IsOpen() && English_HasOwnLetters(level->pixels);
    PackPicture *picture = Pack_IsOpen() && !isLetters ? Pack_Find(level, &width, &height) : 0;
    ImageFill *fill;
    if (texture->image && (texture->width != width || texture->height != height)) {
        ForgetImage(texture->image);
        texture->image = 0;
        ForgetEnlarged(texture);
        ForgetLayer(texture);
    }
    if (!texture->image)
        texture->image = s_Device->newImage(GRAPHICS_IMAGE, width, height);
    if (!texture->image) {
        if (picture)
            free(Pack_Finish(picture));
        return 0;
    }
    texture->width = width;
    texture->height = height;
    texture->isReplaced = picture != 0;
    texture->isLetters = isLetters;
    fill = FillImage(texture->image, picture ? 0 : Decode(level, fetch), picture);
    if (s_Device->enlarge && s_Scale > 1 && Settings_Get(SETTING_REDRAWS_MOVIES) && IsMovie(texture, level))
        EnlargeMovie(texture, fill);
    else
        ForgetEnlarged(texture);
    texture->symbols = Symbols_Find(level);
    texture->symbolLook = s_SymbolLook;
    if (texture->symbols)
        PaintSymbols(texture, level, fill);
    else
        ForgetLayer(texture);
    return 1;
}

static void FreeTexture(Texture *texture)
{
    Texture **link = &s_Buckets[texture->address / 16 % BUCKETS];
    while (*link != texture)
        link = &(*link)->next;
    *link = texture->next;
    ForgetImage(texture->image);
    ForgetEnlarged(texture);
    ForgetLayer(texture);
    memset(texture, 0, sizeof(*texture));
}

static void FreeUnusedTextures(int life)
{
    int i;
    for (i = 0; i < MAX_TEXTURES; i++) {
        if (s_Textures[i].image && s_Now - s_Textures[i].usedAt > life)
            FreeTexture(&s_Textures[i]);
    }
}

static Texture *NewTexture(void)
{
    static int last;
    int i;
    for (i = 0; i < MAX_TEXTURES; i++) {
        last = (last + 1) % MAX_TEXTURES;
        if (!s_Textures[last].image)
            return &s_Textures[last];
    }
    FreeUnusedTextures(0);
    for (i = 0; i < MAX_TEXTURES; i++) {
        if (!s_Textures[i].image)
            return &s_Textures[i];
    }
    Platform_Fatal("too many textures in one picture");
}

static int GetTexture(const Level *level, Fetch fetch)
{
    const uint32_t address = Address_Of(level->pixels);
    const uint32_t format = Ge_Bits(GE_TEXTURE_FORMAT, 0, 4) | Ge_Bits(GE_TEXTURE_MODE, 0, 1) << 4;
    const uint32_t size = Ge_Bits(GE_TEXTURE_SIZE, 0, 16);
    const uint32_t palette = Texture_UsesPalette() ? s_PaletteMark : 0;
    const size_t bytes = (format & 15) < 8 ? (size_t)level->stride * level->height
                                           : (size_t)level->stride * level->height / ((format & 3) == 0 ? 2 : 1);
    Texture **bucket = &s_Buckets[address / 16 % BUCKETS];
    Texture *texture = *bucket;
    uint32_t mark;
    while (texture && (texture->address != address || texture->format != format || texture->size != size ||
                          texture->palette != palette || texture->stride != level->stride))
        texture = texture->next;
    if (texture && texture->usedAt == s_Now) {
        s_Texture = texture;
        return texture->enlarged ? texture->enlarged : texture->image;
    }
    if (!IsReadable(address, bytes))
        return 0;
    mark = MakeMark(level->pixels, bytes);
    if (!texture) {
        texture = NewTexture();
        texture->address = address;
        texture->format = format;
        texture->size = size;
        texture->palette = palette;
        texture->stride = level->stride;
        if (!FillTexture(texture, level, fetch))
            return 0;
        texture->next = *bucket;
        *bucket = texture;
    } else if (mark != texture->mark || (texture->symbols && texture->symbolLook != s_SymbolLook)) {
        if (!FillTexture(texture, level, fetch))
            Platform_Fatal("no memory on the graphics card");
    }
    if (mark != texture->mark)
        texture->isChecked = 0;
    texture->mark = mark;
    texture->usedAt = s_Now;
    s_Texture = texture;
    return texture->enlarged ? texture->enlarged : texture->image;
}

static void UsePictureEdges(const Picture *picture)
{
    Edges *edges = &s_Shape.edges;
    edges->textureX = picture->marginX;
    edges->textureY = picture->marginY;
    edges->textureWidth = picture->usedWidth;
    edges->textureHeight = picture->usedHeight;
    if ((picture->isCopy || picture->width == SCREEN_STRIDE) && s_Thing.place != LABEL_WHOLE)
        edges->kind = EDGE_BY_TEXTURE;
}

static void SetUpTexture(void)
{
    static int isLevelLogged;
    Level levels[MAX_LEVELS];
    Fetch fetch;
    Picture *picture = 0;
    int isCopied = 0;
    int image;
    if (Texture_UsesPalette() && Texture_IsPaletteNew()) {
        Texture_ReadPalette(s_Palette);
        s_PaletteMark = MakeMark(s_Palette, sizeof(s_Palette));
    }
    if (!Texture_Read(levels, s_Palette, &fetch))
        return;
    if (Ge_Bits(GE_TEXTURE_FILTER, 2, 1) && Ge_Bits(GE_TEXTURE_MODE, 16, 3))
        LogOnce(&isLevelLogged, "the game's own smaller textures for the distance are not used", 0);
    if (Ge_Bits(GE_TEXTURE_FORMAT, 0, 4) == GE_FORMAT_5551)
        picture = FindPicture(Address_Of(levels[0].pixels), levels[0].stride / 2);
    if (picture && IsStillThere(picture)) {
        image = picture == s_Target ? CopyToScratch(picture) : picture->image;
        picture->usedAt = s_Now;
        picture->readAt = s_Now;
        isCopied = !Ge_Bits(GE_TEXTURE_FILTER, 8, 1);
        s_Next.shade.texelU = 1.0f / (picture->width + 2 * picture->marginX);
        s_Next.shade.texelV = 1.0f / (picture->height + 2 * picture->marginY);
        UsePictureEdges(picture);
        // The picture ends where the texture may go on.
        s_Next.clampsU = s_Next.clampsV = 1;
    } else {
        image = GetTexture(&levels[0], fetch);
        s_Level = levels[0];
        s_Fetch = fetch;
        s_Next.shade.texelU = 1.0f / levels[0].width;
        s_Next.shade.texelV = 1.0f / levels[0].height;
        s_Next.shade.sharpens = s_Scale > 1 && Ge_Bits(GE_VERTEX_TYPE, 23, 1) && !s_Texture->isReplaced && !s_Texture->enlarged &&
            (Settings_Get(SETTING_SHARPENS) || s_Texture->isLetters);
        s_Next.clampsU = Ge_Bits(GE_TEXTURE_WRAP, 0, 1);
        s_Next.clampsV = Ge_Bits(GE_TEXTURE_WRAP, 8, 1);
    }
    if (!image)
        return;
    // Colours that come from a stored picture lose nothing when stored again as they are.
    if (isCopied && !Ge_Bits(GE_DITHER_ON, 0, 1))
        s_Next.shade.isStored = 0;
    s_Next.texture = image;
    s_Next.isLinear = Ge_Bits(GE_TEXTURE_FILTER, 8, 1) && !s_Next.shade.sharpens;
    s_Next.shade.hasTexture = 1;
    s_Shape.isSharp = s_Next.shade.sharpens != 0;
    s_Next.shade.function = Ge_Bits(GE_TEXTURE_FUNCTION, 0, 3);
    s_Next.shade.usesAlpha = Ge_Bits(GE_TEXTURE_FUNCTION, 8, 1);
    s_Next.shade.isDoubled = Ge_Bits(GE_TEXTURE_FUNCTION, 16, 1);
}

// Drawing

#define ANY_FIXED 0xFFFFFFFFu

// Every way of blending in the game's code. The numbers are the equation, the factor of the old colour and that of the new.
static GraphicsBlend GetBlend(void)
{
    static const struct {
        uint16_t mode;
        uint32_t fixedSource, fixedTarget;
        GraphicsBlend blend;
        int isAlphaDoubled;
    } blends[] = {
        {0x032, ANY_FIXED, ANY_FIXED, GRAPHICS_BLEND_ALPHA, 0},
        {0x0A2, ANY_FIXED, 0xFFFFFF, GRAPHICS_BLEND_ADD, 0},
        {0x0A6, ANY_FIXED, 0xFFFFFF, GRAPHICS_BLEND_ADD, 1},
        {0x2A2, ANY_FIXED, 0xFFFFFF, GRAPHICS_BLEND_SUBTRACT, 0},
        {0x0A0, ANY_FIXED, 0, GRAPHICS_BLEND_MULTIPLY, 0},
        {0x012, ANY_FIXED, ANY_FIXED, GRAPHICS_BLEND_SCREEN, 0},
        {0x102, ANY_FIXED, ANY_FIXED, GRAPHICS_BLEND_INVERT, 0},
        {0x0AA, 0xFFFFFF, 0, GRAPHICS_BLEND_OFF, 0},
    };
    static int isLogged;
    const uint32_t mode = g_Ge.regs[GE_BLEND] & 0x7FF;
    const uint32_t source = g_Ge.regs[GE_BLEND_FIXED_SOURCE] & 0xFFFFFF;
    const uint32_t target = g_Ge.regs[GE_BLEND_FIXED_TARGET] & 0xFFFFFF;
    size_t i;
    if (!Ge_Bits(GE_BLEND_ON, 0, 1))
        return GRAPHICS_BLEND_OFF;
    for (i = 0; i < sizeof(blends) / sizeof(blends[0]); i++) {
        if (blends[i].mode == mode && (blends[i].fixedSource == ANY_FIXED || blends[i].fixedSource == source) &&
            (blends[i].fixedTarget == ANY_FIXED || blends[i].fixedTarget == target)) {
            s_Next.shade.isAlphaDoubled = blends[i].isAlphaDoubled;
            return blends[i].blend;
        }
    }
    LogOnce(&isLogged, "blending %03X is not written for graphics cards", (int)mode);
    return GRAPHICS_BLEND_ALPHA;
}

static void ReadColor(int reg, float out[4])
{
    out[0] = Ge_Bits(reg, 0, 8);
    out[1] = Ge_Bits(reg, 8, 8);
    out[2] = Ge_Bits(reg, 16, 8);
}

static void CheckOptions(void)
{
    static int isStencilLogged, isColorLogged, isLogicLogged, isMaskLogged;
    if (Ge_Bits(GE_STENCIL_TEST_ON, 0, 1))
        LogOnce(&isStencilLogged, "the stencil is not written for graphics cards", 0);
    if (Ge_Bits(GE_COLOR_TEST_ON, 0, 1))
        LogOnce(&isColorLogged, "the colour test is not written for graphics cards", 0);
    if (Ge_Bits(GE_LOGIC_ON, 0, 1) && Ge_Bits(GE_LOGIC, 0, 4) != LOGIC_COPY && Ge_Bits(GE_LOGIC, 0, 4) != LOGIC_BLACK)
        LogOnce(&isLogicLogged, "colour logic %d is not written for graphics cards", (int)Ge_Bits(GE_LOGIC, 0, 4));
    if (g_Ge.regs[GE_MASK_COLOR] & 0xFFFFFF)
        LogOnce(&isMaskLogged, "colour masks are not written for graphics cards", 0);
}

// Limits at the edges of the PSP's picture include the margin.
static void SetLimits(const Picture *picture)
{
    const int isScreen = picture->width == SCREEN_STRIDE;
    const int left = Ge_Bits(GE_SCISSOR_START, 0, 10);
    const int top = Ge_Bits(GE_SCISSOR_START, 10, 10);
    const int right = Ge_Bits(GE_SCISSOR_END, 0, 10) + 1;
    const int bottom = Ge_Bits(GE_SCISSOR_END, 10, 10) + 1;
    const int isInPage = isScreen && s_HasPage && s_Shape.edges.kind == EDGE_NONE;
    s_Next.left = left ? left + picture->marginX : 0;
    s_Next.top = top ? top + picture->marginY : 0;
    s_Next.right = right + (isScreen && right < SCREEN_WIDTH ? 1 : 2) * picture->marginX;
    s_Next.bottom = bottom + (isScreen && bottom < SCREEN_HEIGHT ? 1 : 2) * picture->marginY;
    if (isInPage && g_Ge.regs[GE_PLACE] % 256 <= LABEL_MOVIE) {
        s_Next.left = left + picture->marginX;
        s_Next.top = top + picture->marginY;
        s_Next.right = right + picture->marginX;
        s_Next.bottom = bottom + picture->marginY;
    }
}

static void StartThing(uint32_t label);

static void Begin(void)
{
    const uint32_t address = VRAM_BASE | (g_Ge.regs[GE_FRAME_ADDRESS] & 0x1FFFF0);
    const int stride = Ge_Bits(GE_FRAME_STRIDE, 0, 11);
    const int isThrough = Ge_Bits(GE_VERTEX_TYPE, 23, 1);
    const int isClear = Ge_Bits(GE_CLEAR_MODE, 0, 1);
    float start = 0;
    float end = DEEPEST;
    Picture *picture;
    s_IsSkipped = !stride;
    if (s_IsSkipped)
        return;
    if (s_Thing.label != g_Ge.regs[GE_PLACE])
        StartThing(g_Ge.regs[GE_PLACE]);
    memset(&s_Next, 0, sizeof(s_Next));
    s_Texture = 0;
    s_Next.firstVertex = s_Step->vertices.count;
    s_Next.texture = s_White;
    picture = GetPicture(Address_Of(Ge_GetPointer(address)), stride, stride == SCREEN_STRIDE ? SCREEN_HEIGHT : stride,
        stride == SCREEN_STRIDE ? SCREEN_HEIGHT : stride / 2, GetScale(stride));
    Mark(picture);
    // What builds on its own last picture would do so twice if it were drawn for a picture in between as well.
    if (picture->drawnAt != s_Now && (picture->readAt == s_Now || (!isClear && Ge_Bits(GE_BLEND_ON, 0, 1) && !picture->isNew)))
        s_Step->isOnce = 1;
    picture->drawnAt = s_Now;
    SetTarget(picture);
    memset(&s_Shape, 0, sizeof(s_Shape));
    s_Shape.edges.x = picture->marginX;
    s_Shape.edges.y = picture->marginY;
    s_Shape.edges.width = picture->usedWidth;
    s_Shape.edges.height = picture->usedHeight;
    if (isClear) {
        s_Shape.edges.kind = EDGE_BY_PLACE;
        s_Shape.edges.reachX = picture->marginX;
        s_Shape.edges.reachY = picture->marginY;
        picture->isCopy = 0;
    }
    s_Next.shade.isStored = !isClear;
    if (!isClear && Ge_Bits(GE_TEXTURE_ON, 0, 1)) {
        SetUpTexture();
        // Copying it for this has ended the drawing.
        SetTarget(picture);
    }
    SetLimits(picture);
    s_Shape.isSmooth = Ge_Bits(GE_SMOOTH, 0, 1);
    s_Shape.isBlack = !isClear && Ge_Bits(GE_LOGIC_ON, 0, 1) && Ge_Bits(GE_LOGIC, 0, 4) == LOGIC_BLACK;
    s_Shape.hidesFace = !isClear && Ge_Bits(GE_CULL_ON, 0, 1);
    s_Shape.shownFace = Ge_Bits(GE_CULL_FACE, 0, 1);
    s_Next.depthTest = GRAPHICS_ALWAYS;
    s_Next.shade.alphaTest = GRAPHICS_ALWAYS;
    if (isClear) {
        s_Next.writesColor = Ge_Bits(GE_CLEAR_MODE, 8, 1);
        s_Next.writesAlpha = Ge_Bits(GE_CLEAR_MODE, 9, 1);
        s_Next.writesDepth = Ge_Bits(GE_CLEAR_MODE, 10, 1);
    } else {
        CheckOptions();
        s_Next.writesColor = 1;
        s_Next.blend = GetBlend();
        s_Next.shade.blend = s_Next.blend;
        if (Ge_Bits(GE_DEPTH_TEST_ON, 0, 1)) {
            s_Next.depthTest = Ge_Bits(GE_DEPTH_TEST, 0, 3);
            s_Next.writesDepth = !Ge_Bits(GE_DEPTH_WRITE_OFF, 0, 1);
        }
        if (Ge_Bits(GE_ALPHA_TEST_ON, 0, 1)) {
            s_Next.shade.alphaTest = Ge_Bits(GE_ALPHA_TEST, 0, 3);
            s_Next.shade.alphaMask = Ge_Bits(GE_ALPHA_TEST, 16, 8);
            s_Next.shade.alphaValue = Ge_Bits(GE_ALPHA_TEST, 8, 8) & Ge_Bits(GE_ALPHA_TEST, 16, 8);
        }
        s_Next.shade.hasFog = Ge_Bits(GE_FOG_ON, 0, 1) && !isThrough;
        ReadColor(GE_FOG_COLOR, s_Next.shade.fogColor);
        ReadColor(GE_TEXTURE_COLOR, s_Next.shade.environment);
    }
    if (picture->width != SCREEN_STRIDE) {
        s_Next.depthTest = GRAPHICS_ALWAYS;
        s_Next.writesDepth = 0;
    }
    // Shapes given in screen coordinates have no depth limits. What lies outside of them is cut off by the card.
    if (!isThrough) {
        start = Ge_Bits(GE_MIN_DEPTH, 0, 16);
        end = Ge_Bits(GE_MAX_DEPTH, 0, 16);
        if (end <= start)
            end = start + 1;
    }
    if (s_PicturesPerStep > 1)
        Motion_BeginPart(s_Step);
    s_Shape.depthStart = start;
    s_Shape.depthScale = 1 / (end - start);
    s_Next.minDepth = start / DEEPEST;
    s_Next.maxDepth = end / DEEPEST;
}

static int IsSameDraw(const GraphicsDraw *a, const GraphicsDraw *b)
{
    return !memcmp(&a->texture, &b->texture, sizeof(*a) - ((const char *)&a->texture - (const char *)a));
}

static void Keep(const VertexBatch *batch, const ClipVertex *vertices)
{
    if (!s_IsSkipped && s_PicturesPerStep > 1)
        Motion_Keep(s_Step, batch, vertices, &s_Shape, &s_Next);
}

// The sides of a page: the grid of the battles, dark and calm, darker outwards and with a shadow next to the page.
typedef struct FrameBrush {
    int light, alpha;
    // How wide the sides are
    int x, y;
} FrameBrush;

static void AddBox(float left, float top, float right, float bottom, const uint8_t colors[4][4])
{
    static const int order[6] = {0, 1, 2, 2, 1, 3};
    int i;
    for (i = 0; i < 6; i++) {
        GraphicsVertex *to;
        s_Out->list = Motion_Grow(s_Out->list, s_Out->count, &s_Out->room, sizeof(*s_Out->list));
        to = &s_Out->list[s_Out->count++];
        memset(to, 0, sizeof(*to));
        to->x = order[i] & 1 ? right : left;
        to->y = order[i] >> 1 ? bottom : top;
        to->q = 1;
        memcpy(to->color, colors[order[i]], 4);
    }
}

// The nearer to the page a point of the frame lies, the brighter it is, except in the shadow.
static void GetFrameColor(const FrameBrush *brush, const uint8_t color[3], float distance, float size, uint8_t out[4])
{
    const float shadow = distance < FRAME_SHADOW ? distance / FRAME_SHADOW : 1;
    const float part = brush->light / 255.0f * (1 - FRAME_FADE * distance / size) * (FRAME_DARKEST + (1 - FRAME_DARKEST) * shadow);
    int i;
    for (i = 0; i < 3; i++)
        out[i] = (uint8_t)(color[i] * part);
    out[3] = (uint8_t)brush->alpha;
}

// One side. Along is the way out from the page, which is across for the sides and down for above and below.
static void AddFrameBox(const FrameBrush *brush, const uint8_t color[3], int side, float from, float to, float start, float end)
{
    const int isAcross = brush->x > 0;
    const float size = isAcross ? brush->x : brush->y;
    const float page = isAcross ? SCREEN_WIDTH : SCREEN_HEIGHT;
    uint8_t near[4], far[4], colors[4][4];
    const float a = side < 0 ? size - from : size + page + from;
    const float b = side < 0 ? size - to : size + page + to;
    const float middle = (from + to) / 2;
    const int isThin = to - from < 1;
    int i;
    GetFrameColor(brush, color, isThin ? middle : from, size, near);
    GetFrameColor(brush, color, isThin ? middle : to, size, far);
    for (i = 0; i < 4; i++)
        memcpy(colors[i], (isAcross ? i & 1 : i >> 1) == (side > 0) ? far : near, 4);
    if (isAcross)
        AddBox(a < b ? a : b, start, a < b ? b : a, end, colors);
    else
        AddBox(start, a < b ? a : b, end, a < b ? b : a, colors);
}

static void AddFrame(const FrameBrush *brush)
{
    static const uint8_t ground[3] = {10, 24, 38};
    static const uint8_t line[3] = {26, 78, 96};
    static const uint8_t black[3] = {0, 0, 0};
    const float size = brush->x ? brush->x : brush->y;
    const float length = brush->x ? SCREEN_HEIGHT : SCREEN_WIDTH;
    const float shadow = size < FRAME_SHADOW ? size : FRAME_SHADOW;
    int side;
    float at;
    for (side = -1; side <= 1; side += 2) {
        if (Settings_Get(SETTING_PLAIN_FRAME)) {
            AddFrameBox(brush, black, side, 0, size, 0, length);
            continue;
        }
        AddFrameBox(brush, ground, side, 0, shadow, 0, length);
        AddFrameBox(brush, ground, side, shadow, size, 0, length);
        for (at = FRAME_CELL / 2; at < size; at += FRAME_CELL)
            AddFrameBox(brush, line, side, at, at + FRAME_LINE, 0, length);
        for (at = FRAME_CELL / 2; at < length; at += FRAME_CELL) {
            AddFrameBox(brush, line, side, 0, shadow, at, at + FRAME_LINE);
            AddFrameBox(brush, line, side, shadow, size, at, at + FRAME_LINE);
        }
    }
}

static void DrawFrame(int light, int alpha)
{
    const FrameBrush brush = {light, alpha, s_MarginX, s_MarginY};
    GraphicsDraw draw;
    memset(&draw, 0, sizeof(draw));
    draw.firstVertex = s_Step->vertices.count;
    draw.texture = s_White;
    draw.right = SCREEN_WIDTH + 2 * s_MarginX;
    draw.bottom = SCREEN_HEIGHT + 2 * s_MarginY;
    draw.writesColor = 1;
    draw.maxDepth = 1;
    draw.depthTest = GRAPHICS_ALWAYS;
    draw.blend = draw.shade.blend = alpha < 255 ? GRAPHICS_BLEND_ALPHA : GRAPHICS_BLEND_OFF;
    draw.shade.alphaTest = GRAPHICS_ALWAYS;
    if (s_PicturesPerStep > 1)
        Motion_BeginPart(s_Step);
    AddFrame(&brush);
    draw.vertexCount = s_Step->vertices.count - draw.firstVertex;
    AddCommand(GRAPHICS_DRAW)->as.draw = draw;
    if (s_PicturesPerStep > 1)
        Motion_EndPart(s_Step, s_Step->commandCount - 1, draw.firstVertex, draw.vertexCount);
}

static const Texture *CheckTexture(const GraphicsVertex *list, int count);

static int IsPlain(const GraphicsVertex *list, int count)
{
    return !s_Next.shade.hasTexture || (s_Texture && CheckTexture(list, count)->isPlain);
}

// A colour from one edge of the picture to the other also covers the margin there.
static void CoverMargin(GraphicsVertex *list, int count, Edges *edges)
{
    const float left = edges->x + COVER_EDGE;
    const float top = edges->y + COVER_EDGE;
    const float right = edges->x + edges->width - COVER_EDGE;
    const float bottom = edges->y + edges->height - COVER_EDGE;
    int sides = 0;
    int i;
    if (!edges->x && !edges->y)
        return;
    for (i = 0; i < count; i++)
        sides |= (list[i].x <= left) | (list[i].x >= right) << 1 | (list[i].y <= top) << 2 | (list[i].y >= bottom) << 3;
    if (edges->kind != EDGE_BY_PLACE && (((sides & 3) != 3 && (sides & 12) != 12) || !IsPlain(list, count)))
        return;
    if (edges->kind != EDGE_BY_PLACE) {
        edges->kind = EDGE_BY_PLACE;
        edges->reachX = (sides & 3) == 3 ? edges->x : 0;
        edges->reachY = (sides & 12) == 12 ? edges->y : 0;
    }
    for (i = 0; i < count; i++) {
        GraphicsVertex *vertex = &list[i];
        vertex->x += vertex->x <= left ? -edges->reachX : vertex->x >= right ? edges->reachX : 0;
        vertex->y += vertex->y <= top ? -edges->reachY : vertex->y >= bottom ? edges->reachY : 0;
    }
}

static int IsNear(uint32_t a, uint32_t b)
{
    int i;
    for (i = 0; i < 32; i += 8) {
        const int change = (int)(a >> i & 255) - (int)(b >> i & 255);
        if (change > SMOOTH_STEP || change < -SMOOTH_STEP)
            return 0;
    }
    return 1;
}

// Looks at the part of the texture that is used. That is only done again when it changes.
static const Texture *CheckTexture(const GraphicsVertex *list, int count)
{
    const int limits[2] = {s_Level.width, s_Level.height};
    float parts[4] = {s_Level.width, s_Level.height, 0, 0};
    uint32_t first;
    int box[4];
    int i, x, y;
    for (i = 0; i < count; i++) {
        parts[0] = list[i].u < parts[0] ? list[i].u : parts[0];
        parts[1] = list[i].v < parts[1] ? list[i].v : parts[1];
        parts[2] = list[i].u > parts[2] ? list[i].u : parts[2];
        parts[3] = list[i].v > parts[3] ? list[i].v : parts[3];
    }
    for (i = 0; i < 4; i++) {
        const int limit = limits[i & 1];
        box[i] = parts[i] < 0 ? 0 : parts[i] > limit ? limit : (int)parts[i];
    }
    if (s_Texture->isChecked && !memcmp(box, s_Texture->checkedParts, sizeof(box)))
        return s_Texture;
    s_Texture->isChecked = s_Texture->isOpaque = s_Texture->isPlain = 1;
    memcpy(s_Texture->checkedParts, box, sizeof(box));
    first = s_Fetch(&s_Level, box[0] < limits[0] ? box[0] : 0, box[1] < limits[1] ? box[1] : 0);
    s_Texture->color = first;
    for (y = box[1]; y < box[3] && (s_Texture->isOpaque || s_Texture->isPlain); y++) {
        for (x = box[0]; x < box[2]; x++) {
            const uint32_t color = s_Fetch(&s_Level, x, y);
            s_Texture->isOpaque &= color >> 24 >= LEAST_OPAQUE;
            s_Texture->isPlain &= color == first;
        }
    }
    return s_Texture;
}

static int IsOpaque(const GraphicsVertex *list, int count)
{
    if (s_Next.blend > GRAPHICS_BLEND_ALPHA || !s_Next.shade.hasTexture || !s_Texture)
        return 0;
    return !s_Next.shade.usesAlpha || CheckTexture(list, count)->isOpaque;
}

// The frame gets dark together with the movie, but does not flicker with it.
static int FollowMovie(void)
{
    const int most = 255 / LIGHT_STEPS;
    int brightest = 0;
    int light, change, x, y;
    for (y = 0; y < SCREEN_HEIGHT; y += LIGHT_STRIDE) {
        for (x = 0; x < SCREEN_WIDTH; x += LIGHT_STRIDE) {
            const int green = s_Fetch(&s_Level, x, y) >> 8 & 0xFF;
            brightest = green > brightest ? green : brightest;
        }
    }
    light = brightest >= FULL_LIGHT ? 255 : brightest * 255 / FULL_LIGHT;
    change = light - s_MovieLight;
    s_MovieLight += change > most ? most : change < -most ? -most : change;
    return s_MovieLight;
}

// From -1 at the left end of a bar to 1 at the right one
static int GetBarPart(float x)
{
    return x <= BAR_EDGE ? -1 : x >= SCREEN_WIDTH - BAR_EDGE ? 1 : 0;
}

// The picture has to end with the bar, and nothing but soft changes may be there.
static int IsEndSmooth(const GraphicsVertex *vertex, int side)
{
    const int column = side < 0 ? 0 : s_Level.width - 1;
    int x, y;
    if (vertex->u != (side < 0 ? 0 : s_Level.width) || s_Level.width < BAR_COLUMNS)
        return 0;
    for (y = 0; y < s_Level.height; y++) {
        for (x = 1; x < BAR_COLUMNS; x++) {
            if (!IsNear(s_Fetch(&s_Level, column, y), s_Fetch(&s_Level, column - side * x, y)))
                return 0;
        }
    }
    return 1;
}

static void NoteColors(const GraphicsVertex *list)
{
    int i;
    const Texture *texture = s_Next.shade.hasTexture && s_Texture ? CheckTexture(list, s_Next.vertexCount) : 0;
    const uint32_t color = texture ? texture->color : 0xFFFFFFFF;
    if (s_Next.shade.hasTexture && !texture)
        s_Thing.isPlain = s_Thing.isSmooth = 0;
    if (texture) {
        s_Thing.isPlain &= texture->isPlain;
        for (i = 0; i < s_Next.vertexCount && s_Thing.isSmooth && !texture->isPlain; i++) {
            const int side = GetBarPart(list[i].x - s_MarginX);
            s_Thing.isSmooth = !side || IsEndSmooth(&list[i], side);
        }
    }
    s_Thing.isPlain &= !s_Thing.hasColor || s_Thing.color == color;
    s_Thing.color = color;
    s_Thing.hasColor = 1;
}

static int IsMenu(void)
{
    return s_Thing.place >= LABEL_MENU && s_Thing.place <= LABEL_MENU_BOX;
}

static void NotePicture(void)
{
    const GraphicsVertex *list = &s_Step->vertices.list[s_Next.firstVertex];
    int i;
    if (!s_Next.vertexCount)
        return;
    if (s_Thing.place == LABEL_PICTURE || IsMenu())
        NoteColors(list);
    if (!s_Thing.isOpaque)
        return;
    // A movie is drawn in a few stripes of the same texture.
    if (s_Thing.place == LABEL_MOVIE) {
        if (!s_Thing.light && s_Texture)
            s_Thing.light = FollowMovie() + 1;
        return;
    }
    s_Thing.isOpaque = s_Shape.edges.kind == EDGE_NONE && IsOpaque(list, s_Next.vertexCount);
    for (i = 0; i < s_Next.vertexCount; i++) {
        const uint8_t *color = list[i].color;
        const int light = color[0] > color[1] ? (color[0] > color[2] ? color[0] : color[2]) : color[1] > color[2] ? color[1] : color[2];
        s_Thing.alpha = color[3] < s_Thing.alpha ? color[3] : s_Thing.alpha;
        s_Thing.light = light > s_Thing.light ? light : s_Thing.light;
    }
}

// How bright the picture is, as far as large shapes tell. Clearing makes it dark, and a fade covers what was there before.
static void NoteLight(void)
{
    const GraphicsVertex *list = &s_Step->vertices.list[s_Next.firstVertex];
    float left = SCREEN_WIDTH, top = SCREEN_HEIGHT, right = 0, bottom = 0;
    int light = 0, alpha = 255;
    int i, k;
    if (s_MarginX || s_MarginY || !s_Target || s_Target->width != SCREEN_STRIDE || s_Next.blend > GRAPHICS_BLEND_ALPHA)
        return;
    if (s_Next.vertexCount > MOST_COVER_VERTICES) {
        s_Light = 255;
        return;
    }
    for (i = 0; i < s_Next.vertexCount; i++) {
        left = list[i].x < left ? list[i].x : left;
        right = list[i].x > right ? list[i].x : right;
        top = list[i].y < top ? list[i].y : top;
        bottom = list[i].y > bottom ? list[i].y : bottom;
        for (k = 0; k < 3; k++)
            light = list[i].color[k] > light ? list[i].color[k] : light;
        alpha = list[i].color[3] < alpha ? list[i].color[3] : alpha;
    }
    if (left > COVER_EDGE || top > COVER_EDGE || right < SCREEN_WIDTH - COVER_EDGE || bottom < SCREEN_HEIGHT - COVER_EDGE)
        return;
    alpha = s_Next.blend == GRAPHICS_BLEND_OFF ? 255 : alpha;
    s_Light = (s_Light * (255 - alpha) + light * alpha) / 255;
}

// From -1 at the left part of a window to 1 at the right one
static float GetWindowPart(float x)
{
    const float part = (x - WINDOW_LEFT) * 2 / (WINDOW_RIGHT - WINDOW_LEFT) - 1;
    return part < -1 ? -1 : part > 1 ? 1 : part;
}

// Every rectangle of a bar has six corners.
static void MoveBar(GraphicsVertex *list, int count, const Edges *edges)
{
    int i, k;
    if (edges->bar == BAR_TITLE) {
        for (i = 0; i < count; i++)
            list[i].x += (GetBarPart(list[i].x - edges->x) > 0 ? 2 * (edges->moveX + edges->barShift) : 0) - edges->barShift;
        return;
    }
    for (i = 0; i + 6 <= count; i += 6) {
        int isEnd = 0;
        for (k = i; k < i + 6; k++) {
            const int end = GetBarPart(list[k].x - edges->x);
            const int longer = end > 0 ? edges->moveX + edges->barShift : end < 0 ? edges->barShift - edges->moveX : 0;
            isEnd = end ? end * longer : isEnd;
            list[k].x += longer - edges->barShift;
            list[k].u += edges->bar == BAR_PLAIN ? 0 : longer;
        }
        // The filter knows the width of the piece from this.
        for (k = i; k < i + 6 && isEnd && edges->bar == BAR_SHARP; k++)
            list[k].fog += isEnd;
    }
}

static void MoveVertices(GraphicsVertex *list, int count, const Edges *edges)
{
    int i;
    if (edges->stretchX || edges->stretchY) {
        for (i = 0; i < count; i++) {
            list[i].x += (list[i].x - edges->x - SCREEN_WIDTH / 2) * 2 * edges->stretchX / SCREEN_WIDTH + edges->moveX;
            list[i].y += (list[i].y - edges->y - SCREEN_HEIGHT / 2) * 2 * edges->stretchY / SCREEN_HEIGHT;
        }
        return;
    }
    if (edges->bar) {
        MoveBar(list, count, edges);
        return;
    }
    if (!edges->moveX && !edges->moveY)
        return;
    for (i = 0; i < count; i++) {
        list[i].x += edges->isWindow ? GetWindowPart(list[i].x - edges->x) * edges->moveX : edges->isSpreadX && list[i].x < edges->x + SCREEN_WIDTH / 2 ? -edges->moveX : edges->moveX;
        list[i].y += edges->isSpreadY && list[i].y < edges->y + SCREEN_HEIGHT / 2 ? -edges->moveY : edges->moveY;
    }
}

// Limits move along, unless they are those of the whole picture.
static void MoveLimits(GraphicsDraw *draw, const Edges *edges)
{
    if (!edges->isSpreadX && !edges->isWindow && (draw->left > 0 || draw->right < SCREEN_WIDTH + 2 * edges->x)) {
        draw->left += edges->moveX;
        draw->right += edges->moveX;
    }
    if (!edges->isSpreadY && (draw->top > 0 || draw->bottom < SCREEN_HEIGHT + 2 * edges->y)) {
        draw->top += edges->moveY;
        draw->bottom += edges->moveY;
    }
}

static void StretchThingBy(int x, int y, int moveX)
{
    Edges move = {0};
    int i;
    move.x = s_MarginX;
    move.y = s_MarginY;
    move.moveX = moveX;
    move.stretchX = x;
    move.stretchY = y;
    MoveVertices(&s_Step->vertices.list[s_Thing.firstVertex], s_Step->vertices.count - s_Thing.firstVertex, &move);
    for (i = s_Thing.firstPart; i < s_Step->partCount; i++) {
        s_Step->parts[i].shape.edges.stretchX = x;
        s_Step->parts[i].shape.edges.stretchY = y;
        s_Step->parts[i].shape.edges.moveX = moveX;
    }
}

static void StretchThing(int x, int y)
{
    StretchThingBy(x, y, 0);
}

// How far a part of a dialogue goes to the side. What reaches both edges of the PSP's screen has been taken care of.
static int GetDialogueMove(float left, float right)
{
    if (left <= COVER_EDGE && right >= SCREEN_WIDTH - COVER_EDGE)
        return 0;
    return s_Thing.place == LABEL_BOTTOM && left + right >= SCREEN_WIDTH ? s_MarginX : -s_MarginX;
}

static void ApplyMove(const Edges *move)
{
    int i;
    MoveVertices(&s_Step->vertices.list[s_Thing.firstVertex], s_Step->vertices.count - s_Thing.firstVertex, move);
    for (i = s_Thing.firstCommand; i < s_Step->commandCount; i++) {
        if (s_Step->commands[i].kind == GRAPHICS_DRAW)
            MoveLimits(&s_Step->commands[i].as.draw, move);
    }
    for (i = s_Thing.firstPart; i < s_Step->partCount; i++) {
        s_Step->parts[i].shape.edges.moveX = move->moveX;
        s_Step->parts[i].shape.edges.moveY = move->moveY;
        s_Step->parts[i].shape.edges.isSpreadX = move->isSpreadX;
        s_Step->parts[i].shape.edges.isSpreadY = move->isSpreadY;
        s_Step->parts[i].shape.edges.isWindow = move->isWindow;
    }
}

static void MoveThingBy(int x, int y)
{
    Edges move = {0};
    move.x = s_MarginX;
    move.y = s_MarginY;
    move.moveX = x;
    move.moveY = y;
    ApplyMove(&move);
}

// The turn counter stays in the middle. Its pictures have empty borders, so only their centers count.
static int GetSideMove(float x, float y)
{
    if (y < SIDES_TOP_END && x > SIDES_LEFT_END && x < SIDES_RIGHT_START)
        return 0;
    return x < SCREEN_WIDTH / 2 ? -s_MarginX : s_MarginX;
}

static void PlaceInBattle(float left, float top, float right, float bottom)
{
    const float x = (left + right) / 2, y = (top + bottom) / 2;
    const int isAcross = left <= COVER_EDGE && right >= SCREEN_WIDTH - COVER_EDGE;
    if (isAcross && top <= COVER_EDGE && bottom >= SCREEN_HEIGHT - COVER_EDGE)
        StretchThing(s_MarginX, s_MarginY);
    else if (isAcross && s_MarginX)
        StretchThing(s_MarginX, 0);
    else
        MoveThingBy(isAcross ? 0 : GetSideMove(x, y), y < SIDES_TOP_END ? -s_MarginY : s_MarginY);
}

static void MoveThing(float left, float top, float right, float bottom)
{
    const int isDialogue = s_Thing.place >= LABEL_BOTTOM && s_Thing.place <= LABEL_TOP;
    Edges move = {0};
    move.x = s_MarginX;
    move.y = s_MarginY;
    move.isSpreadY = s_Thing.place == LABEL_AROUND;
    move.isWindow = s_Thing.place == LABEL_BOTTOM && left < WINDOW_LEFT && right > WINDOW_RIGHT;
    move.isSpreadX = !isDialogue && s_Thing.place != LABEL_RIGHT && (move.isSpreadY || right - left >= SPREAD_WIDTH);
    move.moveX = move.isWindow || move.isSpreadX ? s_MarginX : isDialogue ? GetDialogueMove(left, right) : left >= RIGHT_HALF || s_Thing.place == LABEL_RIGHT ? s_MarginX : -s_MarginX;
    if (s_Thing.place == LABEL_TOP)
        move.moveY = -s_MarginY;
    else
        move.moveY = move.isSpreadY || isDialogue || top + bottom >= SCREEN_HEIGHT ? s_MarginY : -s_MarginY;
    ApplyMove(&move);
}

// A layer that does not hide the scene, but ends where the PSP's screen did. Plain colours go on into the margin instead.
static int IsEffect(float left, float top, float right, float bottom)
{
    const int isAcross = left <= COVER_EDGE && right >= SCREEN_WIDTH - COVER_EDGE;
    const int isDown = top <= COVER_EDGE && bottom >= SCREEN_HEIGHT - COVER_EDGE;
    if (s_Thing.place != LABEL_PICTURE || s_Shape.edges.kind != EDGE_NONE || (s_Thing.isOpaque && isAcross && isDown))
        return 0;
    return s_MarginY ? isDown && right - left >= LEAST_EFFECT_WIDTH : isAcross && bottom - top >= LEAST_EFFECT_HEIGHT;
}

// Light and shade over the scene. What is drawn on top of a page belongs to that page.
static int IsLight(void)
{
    return !s_HasPage && s_Next.blend > GRAPHICS_BLEND_ALPHA;
}

// Decoration along the upper or lower edge from one side to the other
static int IsBand(float left, float top, float right, float bottom)
{
    return s_Thing.place == LABEL_PICTURE && s_Shape.edges.kind == EDGE_NONE && !s_HasPage && s_MarginX && left <= COVER_EDGE &&
        right >= SCREEN_WIDTH - COVER_EDGE && bottom - top < LEAST_EFFECT_HEIGHT && (top <= COVER_EDGE || bottom >= SCREEN_HEIGHT - COVER_EDGE);
}

// A bar behind words, or a line under them, from one side to the other
static int IsBar(float left, float top, float right, float bottom)
{
    return (s_Thing.place == LABEL_PICTURE || IsMenu()) && s_Shape.edges.kind == EDGE_NONE && !s_HasPage && s_MarginX &&
        s_Thing.hasColor && s_Thing.isSmooth &&
        left <= BAR_EDGE && (right >= SCREEN_WIDTH - BAR_EDGE || (s_HasMenuPage && s_Thing.isPlain && left <= 0)) && right - left <= SCREEN_WIDTH + BAR_EDGE && bottom - top < LEAST_EFFECT_HEIGHT;
}

static void StretchBar(int isShifted, int isTitle)
{
    Edges move = {0};
    int i;
    move.x = s_MarginX;
    move.y = s_MarginY;
    move.moveX = s_MarginX + BAR_EDGE;
    move.barShift = isShifted ? s_MarginX : 0;
    for (i = s_Thing.firstCommand; i < s_Step->commandCount; i++) {
        GraphicsDraw *draw = &s_Step->commands[i].as.draw;
        if (s_Step->commands[i].kind != GRAPHICS_DRAW)
            continue;
        move.bar = isTitle ? BAR_TITLE : s_Thing.isPlain ? BAR_PLAIN : draw->shade.sharpens ? BAR_SHARP : BAR_PICTURE;
        draw->clampsU |= !s_Thing.isPlain && !isTitle;
        MoveVertices(&s_Step->vertices.list[draw->firstVertex], draw->vertexCount, &move);
    }
    for (i = s_Thing.firstPart; i < s_Step->partCount; i++) {
        s_Step->parts[i].shape.edges.bar = isTitle ? BAR_TITLE : s_Thing.isPlain ? BAR_PLAIN : s_Step->parts[i].shape.isSharp ? BAR_SHARP : BAR_PICTURE;
        s_Step->parts[i].shape.edges.moveX = move.moveX;
        s_Step->parts[i].shape.edges.barShift = move.barShift;
    }
}

// The frame comes with the effect and goes with it, but does not flash like it.
static void DrawEffectFrame(void)
{
    const int alpha = s_Step->vertices.list[s_Thing.firstVertex].color[3] * EFFECT_STRENGTH;
    s_EffectWanted = alpha > s_EffectWanted ? alpha : s_EffectWanted;
    if (s_HasPage || !s_EffectAlpha)
        return;
    DrawFrame(255, s_EffectAlpha);
    s_HasPage = 1;
}

static void FollowEffect(void)
{
    const int wanted = s_EffectWanted > 255 ? 255 : s_EffectWanted;
    const int change = wanted - s_EffectAlpha;
    s_EffectAlpha += change > EFFECT_STEP ? EFFECT_STEP : change < -EFFECT_STEP ? -EFFECT_STEP : change;
    s_EffectWanted = 0;
}

// One colour over everything has no edge that would need a frame.
static int IsPlainPage(float left, float top, float right, float bottom)
{
    return s_Thing.place == LABEL_PICTURE && s_Thing.isPlain && s_Thing.hasColor && s_Shape.edges.kind == EDGE_NONE && !s_HasPage && left <= COVER_EDGE &&
        top <= COVER_EDGE && right >= SCREEN_WIDTH - COVER_EDGE && bottom >= SCREEN_HEIGHT - COVER_EDGE;
}

// Headings are at the left, and beside them and in the lower corner there is something for the right. High pictures there are characters.
static int GetMenuMove(float left, float top, float right, float bottom)
{
    const int isCharacter = !s_Thing.isPlain && bottom - top >= LEAST_CHARACTER_HEIGHT;
    return isCharacter && left >= RIGHT_HALF ? s_MarginX : Hardware_GetMenuMove(left, (top + bottom) / 2, s_Thing.place);
}

// A row of a list that begins further to the right
static int IsMenuRow(float left, float right)
{
    if (!s_MarginX || left > MENU_LIST_LEFT || (s_Thing.place != LABEL_MENU_LIST && s_Thing.place != LABEL_MENU_NUMBERS))
        return 0;
    return right > 2 * SCREEN_WIDTH || (s_Thing.isPlain && right >= MENU_LIST_RIGHT);
}

static void PlaceInMenu(float left, float top, float right, float bottom)
{
    const int isAcross = left <= COVER_EDGE && right >= SCREEN_WIDTH - COVER_EDGE;
    if (s_Shape.edges.kind == EDGE_BY_PLACE)
        return;
    if (isAcross && top <= COVER_EDGE && bottom >= SCREEN_HEIGHT - COVER_EDGE) {
        StretchThing(s_MarginX, s_MarginY);
        s_HasMenuPage = 1;
    } else if (s_Thing.place == LABEL_MENU_MIDDLE) {
        return;
    } else if (IsBar(left, top, right, bottom)) {
        StretchBar(1, 0);
    } else if (s_MarginX && left <= MENU_LINE_LEFT && right >= MENU_LINE_RIGHT && bottom - top <= MENU_LINE_HEIGHT) {
        // A line that begins where it did, but goes on to the right edge
        const float part = (2 * s_MarginX + BAR_EDGE) / (MENU_LINE_RIGHT - left);
        StretchThingBy((int)(part * SCREEN_WIDTH / 2), 0, (int)(-s_MarginX + (SCREEN_WIDTH / 2 - left) * part));
    } else if (s_MarginX && left <= BAR_EDGE && right > 2 * SCREEN_WIDTH) {
        // The rows of a list. Only the first quarter of their picture shows anything.
        StretchThing(s_MarginX + s_MarginX / 10 + ROW_REACH, 0);
    } else if (IsMenuRow(left, right)) {
        const float part = 2 * s_MarginX / (right > SCREEN_WIDTH ? (right - left) / 4 : right - left);
        StretchThingBy((int)(part * SCREEN_WIDTH / 2), 0, (int)(-s_MarginX + (SCREEN_WIDTH / 2 - left) * part));
    } else {
        MoveThingBy(GetMenuMove(left, top, right, bottom), 0);
    }
}

// The title of a page in the menu that is a picture together with the line below it
static int IsMenuTitle(float left, float top, float right, float bottom)
{
    return s_HasMenuPage && s_MarginX && s_Thing.place == LABEL_PICTURE && left <= BAR_EDGE && top <= COVER_EDGE && right >= SCREEN_WIDTH - BAR_EDGE &&
        bottom <= MENU_TITLE_HEIGHT;
}

static void FinishThing(void)
{
    float left = SCREEN_WIDTH, top = SCREEN_HEIGHT, right = 0, bottom = 0;
    int i;
    if (s_Thing.place == LABEL_MIDDLE || s_Thing.place == LABEL_WHOLE || !s_Target || s_Target->width != SCREEN_STRIDE || (!s_MarginX && !s_MarginY) ||
        s_Thing.firstVertex >= s_Step->vertices.count)
        return;
    for (i = s_Thing.firstVertex; i < s_Step->vertices.count; i++) {
        const float x = s_Step->vertices.list[i].x - s_MarginX;
        const float y = s_Step->vertices.list[i].y - s_MarginY;
        left = x < left ? x : left;
        right = x > right ? x : right;
        top = y < top ? y : top;
        bottom = y > bottom ? y : bottom;
    }
    if (IsMenu())
        PlaceInMenu(left, top, right, bottom);
    else if (s_Thing.place == LABEL_SIDES)
        PlaceInBattle(left, top, right, bottom);
    else if (s_Thing.place > LABEL_MOVIE)
        MoveThing(left, top, right, bottom);
    else if (IsMenuTitle(left, top, right, bottom))
        StretchBar(1, 1);
    else if (IsPlainPage(left, top, right, bottom))
        StretchThing(s_MarginX, s_MarginY);
    else if (IsEffect(left, top, right, bottom)) {
        if (IsLight())
            StretchThing(s_MarginX, s_MarginY);
        else
            DrawEffectFrame();
    } else if (IsBar(left, top, right, bottom)) {
        StretchBar(IsMenu(), 0);
    } else if (IsBand(left, top, right, bottom)) {
        StretchThing(s_MarginX, 0);
    } else if (s_Thing.isOpaque && left <= COVER_EDGE && top <= COVER_EDGE && right >= SCREEN_WIDTH - COVER_EDGE &&
        bottom >= SCREEN_HEIGHT - COVER_EDGE) {
        DrawFrame(s_Thing.light < 255 ? s_Thing.light : 255, s_Thing.alpha);
        s_HasPage = 1;
    }
}

static void StartThing(uint32_t label)
{
    FinishThing();
    s_Thing.label = label;
    s_Thing.place = label & 255;
    s_Thing.firstVertex = s_Step->vertices.count;
    s_Thing.firstPart = s_Step->partCount;
    s_Thing.firstCommand = s_Step->commandCount;
    s_Thing.isOpaque = 1;
    s_Thing.alpha = 255;
    s_Thing.light = 0;
    s_Thing.isPlain = s_Thing.isSmooth = 1;
    s_Thing.hasColor = 0;
    s_IsThingNew = 1;
}

// The buttons on top of what was just drawn, in the same shape
static void DrawLayer(void)
{
    const GraphicsDraw draw = s_Next;
    int i;
    for (i = 0; i < draw.vertexCount; i++) {
        GraphicsVertex *to;
        s_Out->list = Motion_Grow(s_Out->list, s_Out->count, &s_Out->room, sizeof(*s_Out->list));
        to = &s_Out->list[s_Out->count++];
        *to = s_Out->list[draw.firstVertex + i];
        if (s_Shape.isSharp) {
            to->fog = 0;
            memset(to->specular, 0, sizeof(to->specular));
        }
    }
    s_Next.firstVertex = draw.firstVertex + draw.vertexCount;
    s_Next.texture = s_Texture->layer;
    s_Next.isLinear = 1;
    s_Next.clampsU = s_Next.clampsV = 1;
    s_Next.shade.sharpens = 0;
    s_Next.shade.usesAlpha = 1;
    if (s_Next.blend == GRAPHICS_BLEND_OFF)
        s_Next.shade.blend = s_Next.blend = GRAPHICS_BLEND_ALPHA;
    AddCommand(GRAPHICS_DRAW)->as.draw = s_Next;
    if (s_PicturesPerStep > 1) {
        Motion_RepeatPart(s_Step);
        Motion_EndPart(s_Step, s_Step->commandCount - 1, s_Next.firstVertex, s_Next.vertexCount);
    }
    s_Next = draw;
}

// Effects are drawn into the scene, and those for the whole screen see it without perspective.
static int IsScreenEffect(const GraphicsVertex *list, int count)
{
    const float *p = g_Ge.projection;
    int sides = 0;
    int i;
    if ((!s_MarginX && !s_MarginY) || s_HasPage || s_Thing.place != LABEL_MIDDLE || s_Shape.edges.kind != EDGE_NONE ||
        s_Next.blend == GRAPHICS_BLEND_OFF || !s_Target || s_Target->width != SCREEN_STRIDE ||
        Ge_Bits(GE_VERTEX_TYPE, 23, 1) || p[11] != 0 || p[15] != 1)
        return 0;
    for (i = 0; i < count; i++)
        sides |= (list[i].x <= s_MarginX + COVER_EDGE) | (list[i].x >= s_MarginX + SCREEN_WIDTH - COVER_EDGE) << 1;
    return sides == 3;
}

static void End(void)
{
    GraphicsCommand *last = s_Step->commandCount ? &s_Step->commands[s_Step->commandCount - 1] : 0;
    s_Next.vertexCount = s_Step->vertices.count - s_Next.firstVertex;
    if (!s_IsSkipped && s_Next.vertexCount && s_Shape.edges.kind != EDGE_BY_TEXTURE &&
        (s_Shape.edges.kind == EDGE_BY_PLACE || s_Next.vertexCount <= MOST_COVER_VERTICES)) {
        CoverMargin(&s_Step->vertices.list[s_Next.firstVertex], s_Next.vertexCount, &s_Shape.edges);
        if (s_PicturesPerStep > 1)
            Motion_SetEdges(s_Step, &s_Shape.edges);
    }
    if (!s_IsSkipped && IsScreenEffect(&s_Step->vertices.list[s_Next.firstVertex], s_Next.vertexCount)) {
        s_Shape.edges.stretchX = s_MarginX;
        s_Shape.edges.stretchY = s_MarginY;
        MoveVertices(&s_Step->vertices.list[s_Next.firstVertex], s_Next.vertexCount, &s_Shape.edges);
        if (s_PicturesPerStep > 1)
            Motion_SetEdges(s_Step, &s_Shape.edges);
    }
    if (s_IsSkipped || (!s_Next.vertexCount && s_PicturesPerStep == 1))
        return;
    if (s_Thing.place == LABEL_PICTURE || s_Thing.place == LABEL_MOVIE || IsMenu())
        NotePicture();
    NoteLight();
    if (!s_IsThingNew && last && last->kind == GRAPHICS_DRAW && IsSameDraw(&last->as.draw, &s_Next))
        last->as.draw.vertexCount += s_Next.vertexCount;
    else
        AddCommand(GRAPHICS_DRAW)->as.draw = s_Next;
    s_IsThingNew = 0;
    if (s_PicturesPerStep > 1)
        Motion_EndPart(s_Step, s_Step->commandCount - 1, s_Next.firstVertex, s_Next.vertexCount);
    if (s_Next.shade.hasTexture && s_Texture && s_Texture->layer && s_Next.vertexCount)
        DrawLayer();
    s_Next.firstVertex = s_Step->vertices.count;
}

static void Flush(void)
{
}

// The corners of a copy that lie on the edge of the picture they come from take its margin along to that of the target.
static void ReachMargin(GraphicsVertex *to, const GeVertex *place)
{
    const Edges *edges = &s_Shape.edges;
    const float u = place->u / place->q;
    const float v = place->v / place->q;
    const int sideX = u <= COPY_EDGE ? -1 : u >= edges->textureWidth - COPY_EDGE;
    const int sideY = v <= COPY_EDGE ? -1 : v >= edges->textureHeight - COPY_EDGE;
    to->x += sideX * edges->x;
    to->y += sideY * edges->y;
    to->u += sideX * edges->textureX * place->q;
    to->v += sideY * edges->textureY * place->q;
    if (s_Target && s_Target->width != SCREEN_STRIDE) {
        s_Target->isCopy = 1;
        if (sideX > 0)
            s_Target->usedWidth = (int)(place->x + 0.5f);
        if (sideY > 0)
            s_Target->usedHeight = (int)(place->y + 0.5f);
    }
}

static GraphicsVertex *AddVertex(const GeVertex *place, const GeVertex *color)
{
    GraphicsVertex *to;
    int i;
    s_Out->list = Motion_Grow(s_Out->list, s_Out->count, &s_Out->room, sizeof(*s_Out->list));
    to = &s_Out->list[s_Out->count++];
    to->x = place->x + s_Shape.edges.x;
    to->y = place->y + s_Shape.edges.y;
    to->z = (place->z - s_Shape.depthStart) * s_Shape.depthScale;
    to->u = place->u + s_Shape.edges.textureX * place->q;
    to->v = place->v + s_Shape.edges.textureY * place->q;
    to->q = place->q;
    if (s_Shape.edges.kind == EDGE_BY_TEXTURE)
        ReachMargin(to, place);
    to->fog = place->fog;
    for (i = 0; i < 4; i++)
        to->color[i] = s_Shape.isBlack && i < 3 ? 0 : color->color[i];
    for (i = 0; i < 3; i++)
        to->specular[i] = s_Shape.isBlack ? 0 : color->specular[i];
    to->specular[3] = 0;
    return to;
}

// The filter for sharp pictures must not read beyond the part of the texture that is meant. These pictures have neither fog nor a shine,
// so the two carry the size of that part and where in it each corner is.
static void MarkPiece(GraphicsVertex *list, int count)
{
    float lowU = list[0].u, highU = lowU, lowV = list[0].v, highV = lowV;
    int i;
    if (!s_Shape.isSharp)
        return;
    for (i = 1; i < count; i++) {
        lowU = list[i].u < lowU ? list[i].u : lowU;
        highU = list[i].u > highU ? list[i].u : highU;
        lowV = list[i].v < lowV ? list[i].v : lowV;
        highV = list[i].v > highV ? list[i].v : highV;
    }
    for (i = 0; i < count; i++) {
        list[i].fog = (float)((int)(highU - lowU + 0.5f) + (int)(highV - lowV + 0.5f) * PIECE_SIZE);
        list[i].specular[0] = highU > lowU ? (uint8_t)((list[i].u - lowU) * 255 / (highU - lowU) + 0.5f) : 0;
        list[i].specular[1] = highV > lowV ? (uint8_t)((list[i].v - lowV) * 255 / (highV - lowV) + 0.5f) : 0;
    }
}

static void DrawTriangle(const GeVertex *a, const GeVertex *b, const GeVertex *c)
{
    const float area = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
    if (s_IsSkipped || area == 0 || (s_Shape.hidesFace && (area > 0) != s_Shape.shownFace))
        return;
    AddVertex(a, s_Shape.isSmooth ? a : c);
    AddVertex(b, s_Shape.isSmooth ? b : c);
    MarkPiece(AddVertex(c, c) - 2, 3);
}

// A rectangle from two corners. Depth and colours come from the second one.
static void DrawSprite(const GeVertex *a, const GeVertex *b)
{
    // With the corners on the other diagonal the picture lies on its side.
    const int isTurned = (b->x < a->x) != (b->y < a->y);
    GeVertex corners[4];
    int i;
    if (s_IsSkipped || a->x == b->x || a->y == b->y)
        return;
    for (i = 0; i < 4; i++) {
        const int isRight = i & 1;
        const int isLow = i >> 1;
        const GeVertex *u = (isTurned ? isLow : isRight) ? b : a;
        const GeVertex *v = (isTurned ? isRight : isLow) ? b : a;
        corners[i] = *b;
        corners[i].x = isRight ? b->x : a->x;
        corners[i].y = isLow ? b->y : a->y;
        corners[i].u = u->u / u->q;
        corners[i].v = v->v / v->q;
        corners[i].q = 1;
    }
    AddVertex(&corners[0], b);
    AddVertex(&corners[1], b);
    AddVertex(&corners[2], b);
    AddVertex(&corners[2], b);
    AddVertex(&corners[1], b);
    MarkPiece(AddVertex(&corners[3], b) - 5, 6);
}

static void DrawBox(GeVertex corners[4])
{
    AddVertex(&corners[0], &corners[0]);
    AddVertex(&corners[1], &corners[1]);
    AddVertex(&corners[2], &corners[2]);
    AddVertex(&corners[2], &corners[2]);
    AddVertex(&corners[1], &corners[1]);
    AddVertex(&corners[3], &corners[3]);
}

// Lines and points are one point of the PSP's screen thick.
static void DrawLine(const GeVertex *a, const GeVertex *b)
{
    const float width = b->x > a->x ? b->x - a->x : a->x - b->x;
    const float height = b->y > a->y ? b->y - a->y : a->y - b->y;
    const float sideX = width > height ? 0 : 0.5f;
    GeVertex corners[4] = {*a, *a, *b, *b};
    int i;
    if (s_IsSkipped)
        return;
    for (i = 0; i < 4; i++) {
        corners[i].x += i & 1 ? sideX : -sideX;
        corners[i].y += i & 1 ? 0.5f - sideX : sideX - 0.5f;
        if (!s_Shape.isSmooth)
            memcpy(corners[i].color, b->color, sizeof(b->color));
    }
    DrawBox(corners);
}

static void DrawPoint(const GeVertex *a)
{
    GeVertex corners[4] = {*a, *a, *a, *a};
    int i;
    if (s_IsSkipped)
        return;
    for (i = 0; i < 4; i++) {
        corners[i].x = (float)(int)a->x + (i & 1);
        corners[i].y = (float)(int)a->y + (i >> 1);
    }
    DrawBox(corners);
}

static void Copy(void)
{
    const int size = Ge_Bits(GE_COPY_START, 0, 1) ? 4 : 2;
    const int stride = Ge_Bits(GE_COPY_SOURCE_STRIDE, 0, 11);
    const int height = Ge_Bits(GE_COPY_SIZE, 10, 10) + 1;
    const uint32_t from =
        Address_Of(Ge_GetPointer(Ge_Bits(GE_COPY_SOURCE, 0, 24) | Ge_Bits(GE_COPY_SOURCE_STRIDE, 16, 8) << 24));
    const uint32_t to = Address_Of(Ge_GetPointer(Ge_Bits(GE_COPY_TARGET, 0, 24) | Ge_Bits(GE_COPY_TARGET_STRIDE, 16, 8) << 24));
    const int isWhole = !(g_Ge.regs[GE_COPY_SOURCE_POSITION] & 0xFFFFF) && !(g_Ge.regs[GE_COPY_TARGET_POSITION] & 0xFFFFF) &&
        stride == (int)Ge_Bits(GE_COPY_TARGET_STRIDE, 0, 11);
    Picture *source = size == 2 ? FindPicture(from, stride) : 0;
    Picture *target;
    if (!source || !isWhole || !IsStillThere(source)) {
        g_SoftwareRenderer.copy();
        return;
    }
    source->usedAt = s_Now;
    source->readAt = s_Now;
    target = GetPicture(to, stride, source->height, height, source->scale);
    CopyImage(source->image, target->image);
    target->isNew = 0;
    target->isCopy = source->isCopy || source->width == SCREEN_STRIDE;
    target->usedWidth = source->usedWidth;
    target->usedHeight = source->usedHeight;
    target->drawnAt = s_Now;
    target->markedAt = 0;
    Mark(target);
}

static void ShowMemory(const void *frame, int stride, int format)
{
    uint32_t *pixels = NewPixels(SCREEN_WIDTH, SCREEN_HEIGHT);
    int x, y;
    for (y = 0; y < SCREEN_HEIGHT; y++) {
        for (x = 0; x < SCREEN_WIDTH; x++) {
            const int at = y * stride + x;
            const uint32_t pixel = format == GE_FORMAT_8888 ? ((const uint32_t *)frame)[at] : ((const uint16_t *)frame)[at];
            pixels[y * SCREEN_WIDTH + x] = Ge_Unpack(pixel, format);
        }
    }
    if (!s_Movie)
        s_Movie = s_Device->newImage(GRAPHICS_IMAGE, SCREEN_WIDTH, SCREEN_HEIGHT);
    FillImage(s_Movie, pixels, 0);
}

// What a step changes for good happens when it is drawn for the first time.
static void Prepare(Step *step)
{
    int i;
    for (i = 0; i < step->fillCount; i++) {
        ImageFill *fill = &step->fills[i];
        if (fill->picture)
            fill->pixels = Pack_Finish(fill->picture);
        if (fill->symbols) {
            Symbols_Erase(fill->symbols, fill->pixels, fill->width, fill->height, fill->symbolScale);
            Symbols_Paint(fill->symbols, fill->pixels, fill->width, fill->height, fill->symbolScale, fill->palette);
            free(fill->palette);
        }
        s_Device->fill(fill->image, fill->pixels);
        if (fill->enlarged)
            s_Device->enlarge(fill->image, fill->enlarged, SCREEN_WIDTH, SCREEN_HEIGHT);
        free(fill->pixels);
    }
    step->fillCount = 0;
}

// The picture as the game made it. Later steps may build on it, so this happens to every step, seen or not.
static void PlayDone(void)
{
    int i;
    if (s_Done->isPlayed)
        return;
    Prepare(s_Done);
    s_Device->play(s_Done->vertices.list, s_Done->vertices.count, s_Done->commands, s_Done->commandCount);
    for (i = 0; i < s_Done->oldCount; i++)
        s_Device->freeImage(s_Done->old[i]);
    s_Done->oldCount = 0;
    s_Done->isPlayed = 1;
}

// A picture between the last two steps. Every part is moved, cut and laid out again.
static void PlayBetween(float along)
{
    static VertexList vertices;
    static GraphicsCommand *commands;
    static int room;
    Picture *const target = s_Target;
    int i;
    Prepare(s_Done);
    if (room < s_Done->commandCount) {
        room = s_Done->commandCount * 2;
        commands = realloc(commands, room * sizeof(*commands));
        if (!commands)
            Platform_Fatal("no memory for the picture");
    }
    memcpy(commands, s_Done->commands, s_Done->commandCount * sizeof(*commands));
    for (i = 0; i < s_Done->commandCount; i++) {
        if (commands[i].kind == GRAPHICS_DRAW)
            commands[i].as.draw.vertexCount = 0;
    }
    vertices.count = 0;
    s_IsSkipped = 0;
    s_Target = 0;
    s_Out = &vertices;
    for (i = 0; i < s_Done->partCount; i++) {
        const Part *part = &s_Done->parts[i];
        GraphicsDraw *draw = &commands[part->command].as.draw;
        const int first = vertices.count;
        s_Shape = part->shape;
        if (!Motion_DrawBetween(s_Done, s_Before, part, along))
            Motion_AddVertices(&vertices, &s_Done->vertices.list[part->firstVertex], part->vertexCount);
        else {
            if (part->shape.edges.kind == EDGE_BY_PLACE)
                CoverMargin(&vertices.list[first], vertices.count - first, &s_Shape.edges);
            MoveVertices(&vertices.list[first], vertices.count - first, &s_Shape.edges);
        }
        if (!draw->vertexCount)
            draw->firstVertex = first;
        draw->vertexCount += vertices.count - first;
    }
    s_Out = &s_Step->vertices;
    s_Target = target;
    s_Device->play(vertices.list, vertices.count, commands, s_Done->commandCount);
}

// The shorter way stays as long as it is, so that nothing of the PSP's picture is lost.
static void FitMargins(float shape, int *x, int *y)
{
    *x = *y = 0;
    if (shape < NARROWEST || shape > WIDEST)
        return;
    if (shape > (float)SCREEN_WIDTH / SCREEN_HEIGHT)
        *x = (int)((SCREEN_HEIGHT * shape - SCREEN_WIDTH) / 2 + 0.5f);
    else
        *y = (int)((SCREEN_WIDTH / shape - SCREEN_HEIGHT) / 2 + 0.5f);
}

static float GetWindowShape(void)
{
    int width, height;
    Platform_GetDrawableSize(&width, &height);
    return height > 0 ? (float)width / height : 0;
}

static void ReadMargins(int *x, int *y)
{
    const int shape = Settings_Get(SETTING_SHAPE);
    FitMargins(shape == SHAPE_AUTOMATIC ? GetWindowShape() : shape / 1000.0f, x, y);
}

// What the original picture leaves free of another window. A few points are not worth a frame.
static void ReadSides(int *x, int *y)
{
    *x = *y = 0;
    if (Settings_Get(SETTING_SHAPE) == SHAPE_ORIGINAL && !Settings_Get(SETTING_PLAIN_FRAME) && !s_IsTest)
        FitMargins(GetWindowShape(), x, y);
    *x = *x < NARROWEST_SIDE ? 0 : *x;
    *y = *y < NARROWEST_SIDE ? 0 : *y;
}

static void AddShownPicture(const Step *step, GraphicsDraw *draw, int sideX, int sideY)
{
    static const uint8_t white[4][4] = {{255, 255, 255, 255}, {255, 255, 255, 255}, {255, 255, 255, 255}, {255, 255, 255, 255}};
    const float width = step->width / step->scale;
    const float height = step->height / step->scale;
    int i;
    AddBox(sideX, sideY, sideX + width, sideY + height, white);
    for (i = 0; i < s_Out->count; i++) {
        s_Out->list[i].u = s_Out->list[i].x - sideX;
        s_Out->list[i].v = s_Out->list[i].y - sideY;
    }
    draw->vertexCount = s_Out->count;
    draw->texture = step->shown;
    draw->clampsU = draw->clampsV = 1;
    draw->shade.texelU = 1.0f / (width + (step->isMovie ? 0 : SCREEN_STRIDE - SCREEN_WIDTH));
    draw->shade.texelV = 1.0f / height;
    draw->shade.hasTexture = 1;
    draw->shade.function = TEXTURE_REPLACES;
}

// Without jumps, because a cut would be a flash at the edge of the eye.
static int FollowLight(int light)
{
    static int now;
    const int most = 255 / LIGHT_STEPS;
    const int change = light - now;
    now += change > most ? most : change < -most ? -most : change;
    return now;
}

// Puts the frame around the picture and changes its brightness. The picture itself stays as it is, because the game may still read it.
static void ShowPicture(const Step *step)
{
    static int image, imageWidth, imageHeight;
    static VertexList vertices;
    const int level = Settings_Get(SETTING_BRIGHTNESS) - Settings_GetDefault(SETTING_BRIGHTNESS);
    FrameBrush brush = {FollowLight(step->light), 255, 0, 0};
    GraphicsCommand commands[3];
    int width, height, scale, i;
    ReadSides(&brush.x, &brush.y);
    // A picture from the game's memory is small, but the lines of the frame are thin.
    scale = brush.x || brush.y ? s_Scale : step->scale;
    width = step->width / step->scale + 2 * brush.x;
    height = step->height / step->scale + 2 * brush.y;
    if (image && (imageWidth != width * scale || imageHeight != height * scale)) {
        s_Device->freeImage(image);
        image = 0;
    }
    if (!image && (level || brush.x || brush.y))
        image = s_Device->newImage(GRAPHICS_TARGET, width * scale, height * scale);
    if (!image || (!level && !brush.x && !brush.y)) {
        s_Device->show(step->shown, step->width, step->height);
        return;
    }
    imageWidth = width * scale;
    imageHeight = height * scale;
    memset(commands, 0, sizeof(commands));
    commands[0].kind = GRAPHICS_SET_TARGET;
    commands[0].as.target.color = image;
    commands[0].as.target.width = width;
    commands[0].as.target.height = height;
    commands[0].as.target.isNew = 1;
    vertices.count = 0;
    s_Out = &vertices;
    AddShownPicture(step, &commands[1].as.draw, brush.x, brush.y);
    commands[2].as.draw.firstVertex = vertices.count;
    commands[2].as.draw.texture = s_White;
    if (brush.x || brush.y)
        AddFrame(&brush);
    s_Out = &s_Step->vertices;
    commands[2].as.draw.vertexCount = vertices.count - commands[2].as.draw.firstVertex;
    for (i = 1; i < 3; i++) {
        GraphicsDraw *draw = &commands[i].as.draw;
        commands[i].kind = GRAPHICS_DRAW;
        draw->depthTest = GRAPHICS_ALWAYS;
        draw->writesColor = draw->writesAlpha = 1;
        draw->right = width;
        draw->bottom = height;
        draw->maxDepth = 1;
        draw->shade.alphaTest = GRAPHICS_ALWAYS;
        draw->shade.gamma = level ? Settings_GetGamma() : 0;
    }
    s_Device->play(vertices.list, vertices.count, commands, commands[2].as.draw.vertexCount ? 3 : 2);
    s_Device->show(image, imageWidth, imageHeight);
}

static float LimitTurn(float turn)
{
    return turn > MOST_TURN ? MOST_TURN : turn < -MOST_TURN ? -MOST_TURN : turn;
}

// The hand is ahead of the last step, and the picture lies between the last two. Turning the scene by the rest makes the camera
// follow the hand at once.
static int FollowHand(float along)
{
    static float turn, tilt;
    if (!s_IsMixed)
        turn = tilt = 0;
    else if (s_Done->view.isFree && s_Before->view.isFree) {
        const CameraView *from = &s_Before->view, *to = &s_Done->view;
        FreeCamera_GetHand(&turn, &tilt);
        // Tests do not wait between the pictures. There the hand is always one step ahead.
        if (s_IsTest) {
            turn = to->turn + (to->turn - from->turn) * along;
            tilt = to->tilt + (to->tilt - from->tilt) * along;
        }
        turn = LimitTurn(turn - from->turn - (to->turn - from->turn) * along);
        tilt = LimitTurn(tilt - from->tilt - (to->tilt - from->tilt) * along);
    } else {
        turn *= TURN_LEFT;
        tilt *= TURN_LEFT;
    }
    if (fabsf(turn) < LEAST_TURN && fabsf(tilt) < LEAST_TURN)
        turn = tilt = 0;
    Motion_Turn(s_Done, s_Before, along, turn, tilt);
    return turn != 0 || tilt != 0;
}

static void ShowNext(void)
{
    float along;
    int isTurned;
    if (s_ShownPictures >= s_PicturesPerStep)
        return;
    s_ShownPictures++;
    along = (float)s_ShownPictures / s_PicturesPerStep;
    isTurned = s_PicturesPerStep > 1 && FollowHand(along);
    if (s_IsMixed && (isTurned || s_ShownPictures < s_PicturesPerStep))
        PlayBetween(along);
    else
        PlayDone();
    Kernel_CountPicture();
    if (s_Done->shown)
        ShowPicture(s_Done);
}

// Pictures per second are 30 or a multiple of 60. The game always makes 30; the others lie between two of those.
static int ReadRate(void)
{
    static int now;
    const int rate = Settings_Get(SETTING_RATE);
    const int pictures = rate < 2 * STEPS_PER_SECOND ? 1 : rate / (2 * STEPS_PER_SECOND) * 2;
    if (pictures != now)
        Kernel_SetPictureRate(pictures * STEPS_PER_SECOND);
    now = pictures;
    return Kernel_GetSpeed() > 1 ? 1 : pictures;
}

// Pictures that are drawn again get the new size by themselves.
static void UpdateScale(void)
{
    int scale = s_Scale;
    int marginX, marginY;
    int depth;
    ReadMargins(&marginX, &marginY);
    if (s_Device->getScale && !s_IsTest)
        scale = s_Device->getScale(SCREEN_STRIDE + 2 * marginX, SCREEN_HEIGHT + 2 * marginY);
    if (scale == s_Scale && marginX == s_MarginX && marginY == s_MarginY)
        return;
    depth = s_Device->newImage(
        GRAPHICS_DEPTH, (SCREEN_STRIDE + 2 * marginX) * scale, (SCREEN_HEIGHT + 2 * marginY) * scale);
    if (!depth)
        return;
    s_MarginX = marginX;
    s_MarginY = marginY;
    s_MarginsSince = s_Now;
    ForgetImage(s_Depth);
    s_Depth = depth;
    s_Scale = scale;
}

static void Show(const void *frame, int stride, int format)
{
    Picture *picture = format == GE_FORMAT_5551 ? FindPicture(Address_Of(frame), stride) : 0;
    Step *oldest = s_Before;
    StartThing(0);
    s_HasPage = s_HasMenuPage = 0;
    FollowEffect();
    if (picture && !IsStillThere(picture))
        picture = 0;
    if (!picture)
        ShowMemory(frame, stride, format);
    s_Step->shown = picture ? picture->image : s_Movie;
    s_Step->scale = picture ? picture->scale : 1;
    s_Step->width = (SCREEN_WIDTH + (picture ? 2 * picture->marginX : 0)) * s_Step->scale;
    s_Step->height = (SCREEN_HEIGHT + (picture ? 2 * picture->marginY : 0)) * s_Step->scale;
    s_Step->isMovie = !picture;
    s_Step->light = picture ? s_Light : 255;
    s_Light = 0;
    // The next step builds on the last one, even when there was no time to show it.
    PlayDone();
    s_Before = s_Done;
    s_Done = s_Step;
    s_Step = oldest;
    Motion_ClearStep(s_Step);
    s_Out = &s_Step->vertices;
    s_Target = 0;
    s_Now++;
    UpdateScale();
    s_SymbolLook = Symbols_Update() * 16 + s_Scale;
    if (s_Now % TEXTURE_LIFE == 0)
        FreeUnusedTextures(TEXTURE_LIFE);
    s_ShownPictures = 0;
    s_IsMixed = s_PicturesPerStep > 1 && picture && Motion_Match(s_Done, s_Before);
    if (s_PicturesPerStep == 1 || s_IsTest) {
        do
            ShowNext();
        while (s_ShownPictures < s_PicturesPerStep);
    }
    s_PicturesPerStep = ReadRate();
}

static const Renderer s_Renderer = {Begin, End, Keep, Flush, DrawTriangle, DrawSprite, DrawLine, DrawPoint, Copy, Show, ShowNext};

int Hardware_IsOn(void)
{
    return s_IsOn;
}

int Hardware_GetMenuMove(float x, float y, int place)
{
    const int columnLeft = place == LABEL_MENU ? SCREEN_WIDTH : place == LABEL_MENU_NUMBERS ? MENU_NUMBERS_LEFT : MENU_COLUMN_LEFT;
    const int isHint = y < MENU_HEADING_END && x >= MENU_HINT_LEFT;
    const int isInCorner = (y > MENU_CORNER_TOP && x >= MENU_CORNER_LEFT) || (y > MENU_BUTTONS_TOP && x >= MENU_BUTTONS_LEFT);
    if (place == LABEL_MENU_MIDDLE)
        return 0;
    if (place == LABEL_MENU_VALUES && y < MENU_CORNER_TOP)
        return y >= MENU_HEADING_END && x >= MENU_VALUES_LEFT ? 0 : -s_MarginX;
    if (place == LABEL_MENU_BOX && y > MENU_BOX_TOP && y < MENU_BUTTONS_TOP)
        return 0;
    return isHint || isInCorner || x >= columnLeft ? s_MarginX : -s_MarginX;
}

void Hardware_GetMargins(int *x, int *y)
{
    *x = s_MarginX;
    *y = s_MarginY;
}

int Hardware_HasNewMargins(void)
{
    return s_MarginsSince && s_Now - s_MarginsSince <= 2;
}

int Hardware_Start(const GraphicsDevice *device, const GraphicsOptions *options)
{
    static const uint32_t white = 0xFFFFFFFF;
    if (!device)
        return 0;
    s_Device = device;
    s_Scale = options->scale < 1 ? 1 : options->scale;
    s_IsOn = 1;
    s_PicturesPerStep = 1;
    s_IsTest = options->isTest;
    s_White = device->newImage(GRAPHICS_IMAGE, 1, 1);
    s_Depth = device->newImage(GRAPHICS_DEPTH, SCREEN_STRIDE * s_Scale, SCREEN_HEIGHT * s_Scale);
    if (!s_White || !s_Depth)
        return 0;
    device->fill(s_White, &white);
    s_Done->isPlayed = s_Before->isPlayed = 1;
    g_Renderer = &s_Renderer;
    return 1;
}
