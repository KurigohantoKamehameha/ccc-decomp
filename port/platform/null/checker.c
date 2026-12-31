#include "checker.h"

#include "../platform.h"

#include <math.h>
#include <stdio.h>

#define MAX_IMAGES 16384
#define MOST_MESSAGES 40
#define LARGEST_SIZE 8192

typedef struct Image {
    GraphicsKind kind;
    int width, height;
    int isFilled;
} Image;

static Image s_Images[MAX_IMAGES];
static uint32_t s_Sum;

static int Check(int isRight, const char *what, int number)
{
    static int count;
    char text[128];
    if (!isRight && count++ < MOST_MESSAGES) {
        snprintf(text, sizeof(text), "graphics check: %s (%d)", what, number);
        Platform_Log(text);
    }
    return isRight;
}

static int IsImage(int image)
{
    return image > 0 && image < MAX_IMAGES && s_Images[image].width;
}

static int NewImage(GraphicsKind kind, int width, int height)
{
    static int last;
    int i;
    Check(width > 0 && height > 0 && width <= LARGEST_SIZE && height <= LARGEST_SIZE, "size of an image", width);
    for (i = 1; i < MAX_IMAGES; i++) {
        last = last % (MAX_IMAGES - 1) + 1;
        if (!s_Images[last].width) {
            const Image image = {kind, width, height, kind != GRAPHICS_IMAGE};
            s_Images[last] = image;
            return last;
        }
    }
    return 0;
}

static void FreeImage(int image)
{
    const Image none = {0};
    if (Check(IsImage(image), "frees an image that is not there", image))
        s_Images[image] = none;
}

static void Fill(int image, const uint32_t *pixels)
{
    int i;
    if (!Check(IsImage(image), "fills an image that is not there", image))
        return;
    for (i = 0; i < s_Images[image].width * s_Images[image].height; i++)
        s_Sum += pixels[i];
    s_Images[image].isFilled = 1;
}

static void CheckDraw(const GraphicsDraw *draw, int vertexCount, int target)
{
    if (!draw->vertexCount)
        return;
    Check(target, "draws without a target", 0);
    Check(draw->firstVertex >= 0 && draw->firstVertex + draw->vertexCount <= vertexCount, "corners outside of the list", draw->firstVertex);
    Check(draw->vertexCount % 3 == 0, "half a triangle", draw->vertexCount);
    if (Check(IsImage(draw->texture), "texture is not there", draw->texture))
        Check(s_Images[draw->texture].isFilled, "texture was never filled", draw->texture);
    Check(draw->texture != target, "draws an image into itself", draw->texture);
    Check(draw->blend < GRAPHICS_BLEND_COUNT, "blend mode", draw->blend);
}

static void Play(const GraphicsVertex *vertices, int vertexCount, const GraphicsCommand *commands, int commandCount)
{
    int target = 0;
    int i;
    for (i = 0; i < vertexCount; i++) {
        const GraphicsVertex *v = &vertices[i];
        Check(isfinite(v->x) && isfinite(v->y) && isfinite(v->z) && isfinite(v->u) && isfinite(v->v) && isfinite(v->q) && isfinite(v->fog),
            "corner is no number", i);
    }
    for (i = 0; i < commandCount; i++) {
        const GraphicsCommand *command = &commands[i];
        switch (command->kind) {
        case GRAPHICS_SET_TARGET:
            target = command->as.target.color;
            Check(IsImage(target) && s_Images[target].kind == GRAPHICS_TARGET, "target is not there", target);
            Check(!command->as.target.depth || IsImage(command->as.target.depth), "depth is not there", command->as.target.depth);
            break;
        case GRAPHICS_COPY:
            Check(IsImage(command->as.copy.from) && IsImage(command->as.copy.to), "copies an image that is not there", command->as.copy.from);
            break;
        default:
            CheckDraw(&command->as.draw, vertexCount, target);
            break;
        }
    }
}

static void Show(int image, int width, int height)
{
    if (Check(IsImage(image), "shows an image that is not there", image))
        Check(width <= s_Images[image].width && height <= s_Images[image].height, "shows more than there is", image);
}

const GraphicsDevice *Checker_Open(void)
{
    static const GraphicsDevice device = {"checker", NewImage, FreeImage, Fill, Play, Show};
    return &device;
}
