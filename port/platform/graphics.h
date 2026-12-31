// What the port asks of a graphics card. A picture is a list of commands that is played in one go, so a new library only
// has to fill in the few functions of GraphicsDevice. Everything the PSP does lies in psp/hardware.c.
#ifndef PORT_GRAPHICS_H
#define PORT_GRAPHICS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum GraphicsKind {
    // Four bytes for each point, red first
    GRAPHICS_IMAGE,
    // The same, but can also be drawn to
    GRAPHICS_TARGET,
    // 16 bits like the PSP's, because with more some shapes that lie in one plane would cover each other
    GRAPHICS_DEPTH
} GraphicsKind;

// What becomes of the new colour N with its alpha A on top of the old colour O.
typedef enum GraphicsBlend {
    GRAPHICS_BLEND_OFF,
    // N * A + O * (1 - A)
    GRAPHICS_BLEND_ALPHA,
    // N * A + O
    GRAPHICS_BLEND_ADD,
    // O - N * A
    GRAPHICS_BLEND_SUBTRACT,
    // N * O
    GRAPHICS_BLEND_MULTIPLY,
    // N * A + O * (1 - N)
    GRAPHICS_BLEND_SCREEN,
    // N * A - O * N
    GRAPHICS_BLEND_INVERT,
    GRAPHICS_BLEND_COUNT
} GraphicsBlend;

// The order is the PSP's.
typedef enum GraphicsCompare {
    GRAPHICS_NEVER,
    GRAPHICS_ALWAYS,
    GRAPHICS_EQUAL,
    GRAPHICS_NOT_EQUAL,
    GRAPHICS_LESS,
    GRAPHICS_LESS_EQUAL,
    GRAPHICS_GREATER,
    GRAPHICS_GREATER_EQUAL
} GraphicsCompare;

// Places are in points of the PSP's screen, the depth goes from 0 to 1. All values run straight over the screen; the texture
// coordinates are divided by q for every point.
typedef struct GraphicsVertex {
    float x, y, z;
    float u, v, q;
    float fog;
    uint8_t color[4];
    uint8_t specular[4];
} GraphicsVertex;

// Numbers for the shader, in its order.
typedef struct GraphicsShade {
    // One divided by the size of the texture
    float texelU, texelV;
    float hasTexture;
    // The PSP's texture function and its two options
    float function;
    float usesAlpha;
    float isDoubled;
    float hasFog;
    // A GraphicsCompare, and what to compare with from 0 to 255
    float alphaTest;
    float alphaValue;
    float alphaMask;
    // The PSP stores 5 bits of each colour, which takes a little brightness with every layer. This asks for the same loss.
    float isStored;
    // The alpha counts twice for blending.
    float isAlphaDoubled;
    // The GraphicsBlend: the shader already multiplies with the alpha.
    float blend;
    // The exponent for the brightness of a finished picture, or 0
    float gamma;
    // Whether an enlarged picture gets sharp edges
    float sharpens;
    float unused;
    float fogColor[4];
    float environment[4];
} GraphicsShade;

typedef struct GraphicsDraw {
    int firstVertex;
    int vertexCount;
    int texture;
    int isLinear;
    int clampsU, clampsV;
    GraphicsBlend blend;
    GraphicsCompare depthTest;
    int writesDepth;
    int writesColor;
    int writesAlpha;
    int left, top, right, bottom;
    float minDepth, maxDepth;
    GraphicsShade shade;
} GraphicsDraw;

typedef enum GraphicsCommandKind {
    GRAPHICS_SET_TARGET,
    GRAPHICS_DRAW,
    GRAPHICS_COPY
} GraphicsCommandKind;

typedef struct GraphicsCommand {
    GraphicsCommandKind kind;
    union {
        // Depth 0 means none. The size is that of the PSP; the target may have more points.
        struct {
            int color, depth;
            int width, height;
            int isNew;
        } target;
        GraphicsDraw draw;
        // Both have the same size.
        struct {
            int from, to;
        } copy;
    } as;
} GraphicsCommand;

typedef struct GraphicsDevice {
    const char *name;
    // Images are numbers from 1 on; 0 means that there was no memory for it.
    int (*newImage)(GraphicsKind kind, int width, int height);
    void (*freeImage)(int image);
    // Fills a whole image before the next picture is played.
    void (*fill)(int image, const uint32_t *pixels);
    void (*play)(const GraphicsVertex *vertices, int vertexCount, const GraphicsCommand *commands, int commandCount);
    // Puts the upper left part of an image on the screen.
    void (*show)(int image, int width, int height);
    // How many times the PSP's points the player wants now, for a picture of so many points. May be missing.
    int (*getScale)(int width, int height);
    // Redraws the upper left part of an image, filled just now, into a target of twice its size before the next picture is
    // played. For movies; may be missing.
    void (*enlarge)(int from, int to, int width, int height);
} GraphicsDevice;

typedef struct GraphicsOptions {
    // So many times the PSP's points in both directions
    int scale;
    // Shows all of them at once, for test runs that do not follow a clock.
    int isTest;
} GraphicsOptions;

// The graphics card, or 0 for the software renderer.
const GraphicsDevice *Platform_GetGraphics(GraphicsOptions *options);

#ifdef __cplusplus
}
#endif

#endif
