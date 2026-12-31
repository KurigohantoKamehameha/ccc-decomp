// What the parts of the graphics chip share: ge.c follows the lists, vertex.c turns vertices into screen positions,
// raster.c fills pixels and hardware.c lets a graphics card do it.
#ifndef PORT_GE_H
#define PORT_GE_H

#include "address.h"

#include <stdint.h>

// Register numbers are the command numbers of the display lists.
enum {
    // Does nothing on the PSP. The port hides its labels in it.
    GE_NOTHING = 0x00,
    GE_VERTEX_ADDRESS = 0x01,
    GE_INDEX_ADDRESS = 0x02,
    GE_PRIMITIVE = 0x04,
    GE_BEZIER = 0x05,
    GE_SPLINE = 0x06,
    GE_JUMP = 0x08,
    GE_BOX_JUMP = 0x09,
    GE_CALL = 0x0A,
    GE_RETURN = 0x0B,
    GE_END = 0x0C,
    GE_SIGNAL = 0x0E,
    GE_FINISH = 0x0F,
    GE_BASE = 0x10,
    GE_VERTEX_TYPE = 0x12,
    GE_OFFSET = 0x13,
    GE_ORIGIN = 0x14,
    GE_LIGHTING_ON = 0x17,
    GE_LIGHT_ON = 0x18,
    GE_CULL_ON = 0x1D,
    GE_TEXTURE_ON = 0x1E,
    GE_FOG_ON = 0x1F,
    GE_DITHER_ON = 0x20,
    GE_BLEND_ON = 0x21,
    GE_ALPHA_TEST_ON = 0x22,
    GE_DEPTH_TEST_ON = 0x23,
    GE_STENCIL_TEST_ON = 0x24,
    GE_COLOR_TEST_ON = 0x27,
    GE_LOGIC_ON = 0x28,
    GE_BONE_INDEX = 0x2A,
    GE_BONE_DATA = 0x2B,
    GE_MORPH_WEIGHT = 0x2C,
    GE_WORLD_INDEX = 0x3A,
    GE_WORLD_DATA = 0x3B,
    GE_VIEW_INDEX = 0x3C,
    GE_VIEW_DATA = 0x3D,
    GE_PROJECTION_INDEX = 0x3E,
    GE_PROJECTION_DATA = 0x3F,
    GE_TEXTURE_MATRIX_INDEX = 0x40,
    GE_TEXTURE_MATRIX_DATA = 0x41,
    GE_VIEWPORT_SCALE = 0x42,
    GE_VIEWPORT_CENTER = 0x45,
    GE_TEXTURE_SCALE = 0x48,
    GE_TEXTURE_OFFSET = 0x4A,
    GE_SCREEN_OFFSET = 0x4C,
    GE_SMOOTH = 0x50,
    GE_REVERSE_NORMALS = 0x51,
    GE_COLOR_MATERIAL = 0x53,
    GE_EMISSIVE = 0x54,
    GE_AMBIENT = 0x55,
    GE_DIFFUSE = 0x56,
    GE_SPECULAR = 0x57,
    GE_ALPHA = 0x58,
    GE_SPECULAR_POWER = 0x5B,
    GE_GLOBAL_AMBIENT = 0x5C,
    GE_GLOBAL_ALPHA = 0x5D,
    GE_SEPARATE_SPECULAR = 0x5E,
    GE_LIGHT_TYPE = 0x5F,
    GE_LIGHT_POSITION = 0x63,
    GE_LIGHT_DIRECTION = 0x6F,
    GE_LIGHT_FALLOFF = 0x7B,
    GE_SPOT_POWER = 0x87,
    GE_SPOT_CUTOFF = 0x8B,
    GE_LIGHT_COLOR = 0x8F,
    GE_CULL_FACE = 0x9B,
    GE_FRAME_ADDRESS = 0x9C,
    GE_FRAME_STRIDE = 0x9D,
    GE_DEPTH_ADDRESS = 0x9E,
    GE_DEPTH_STRIDE = 0x9F,
    GE_TEXTURE_ADDRESS = 0xA0,
    GE_TEXTURE_STRIDE = 0xA8,
    GE_PALETTE_ADDRESS = 0xB0,
    GE_PALETTE_ADDRESS_HIGH = 0xB1,
    GE_COPY_SOURCE = 0xB2,
    GE_COPY_SOURCE_STRIDE = 0xB3,
    GE_COPY_TARGET = 0xB4,
    GE_COPY_TARGET_STRIDE = 0xB5,
    GE_TEXTURE_SIZE = 0xB8,
    GE_TEXTURE_MAPPING = 0xC0,
    GE_ENVIRONMENT_LIGHTS = 0xC1,
    GE_TEXTURE_MODE = 0xC2,
    GE_TEXTURE_FORMAT = 0xC3,
    GE_LOAD_PALETTE = 0xC4,
    GE_PALETTE_FORMAT = 0xC5,
    GE_TEXTURE_FILTER = 0xC6,
    GE_TEXTURE_WRAP = 0xC7,
    GE_TEXTURE_LEVEL = 0xC8,
    GE_TEXTURE_FUNCTION = 0xC9,
    GE_TEXTURE_COLOR = 0xCA,
    GE_FOG_END = 0xCD,
    GE_FOG_SLOPE = 0xCE,
    GE_FOG_COLOR = 0xCF,
    GE_TEXTURE_SLOPE = 0xD0,
    GE_FRAME_FORMAT = 0xD2,
    GE_CLEAR_MODE = 0xD3,
    GE_SCISSOR_START = 0xD4,
    GE_SCISSOR_END = 0xD5,
    GE_MIN_DEPTH = 0xD6,
    GE_MAX_DEPTH = 0xD7,
    GE_COLOR_TEST = 0xD8,
    GE_COLOR_TEST_VALUE = 0xD9,
    GE_COLOR_TEST_MASK = 0xDA,
    GE_ALPHA_TEST = 0xDB,
    GE_STENCIL_TEST = 0xDC,
    GE_STENCIL_ACTION = 0xDD,
    GE_DEPTH_TEST = 0xDE,
    GE_BLEND = 0xDF,
    GE_BLEND_FIXED_SOURCE = 0xE0,
    GE_BLEND_FIXED_TARGET = 0xE1,
    GE_DITHER = 0xE2,
    GE_LOGIC = 0xE6,
    GE_DEPTH_WRITE_OFF = 0xE7,
    GE_MASK_COLOR = 0xE8,
    GE_MASK_ALPHA = 0xE9,
    GE_COPY_START = 0xEA,
    GE_COPY_SOURCE_POSITION = 0xEB,
    GE_COPY_TARGET_POSITION = 0xEC,
    GE_COPY_SIZE = 0xEE,
    // Not used by the PSP: a number for each 2D thing and its LabelPlace
    GE_PLACE = 0xF1
};

enum {
    GE_FORMAT_5650,
    GE_FORMAT_5551,
    GE_FORMAT_4444,
    GE_FORMAT_8888
};

typedef struct GeState {
    uint32_t regs[256];
    uint32_t vertices;
    uint32_t indices;
    float world[12];
    float view[12];
    float projection[16];
    float textureMatrix[12];
    float bones[8 * 12];
    uint8_t palette[1024];
} GeState;

extern GeState g_Ge;

// Position in pixels with the depth from 0 to 65535. Texture coordinates are in texels and divided by the distance.
typedef struct GeVertex {
    float x, y, z;
    float u, v, q;
    float fog;
    int color[4];
    int specular[3];
} GeVertex;

static inline uint32_t Ge_Bits(int reg, int shift, int count)
{
    return g_Ge.regs[reg] >> shift & ((1u << count) - 1);
}

// Numbers in commands are floats without their lowest 8 bits.
static inline float Ge_ToFloat(uint32_t command)
{
    union {
        uint32_t bits;
        float value;
    } number;
    number.bits = command << 8;
    return number.value;
}

// Video memory repeats every 2 MB.
static inline void *Ge_GetPointer(uint32_t address)
{
    address &= 0x0FFFFFFF;
    if (address >> 24 == 4)
        address &= 0x041FFFFF;
    return Address_Get(address);
}

// Red in the lowest byte, alpha in the highest.
uint32_t Ge_Unpack(uint32_t pixel, int format);

// A vertex before the division by w. Shapes in screen coordinates only use the second part.
typedef struct ClipVertex {
    float x, y, z, w;
    GeVertex out;
} ClipVertex;

// One draw command and how its vertices get to the screen.
typedef struct VertexBatch {
    int primitive;
    int count;
    int isThrough;
    float scale[3], center[3], offset[2];
    // Where the game keeps the vertices
    uint32_t address;
    // The name from Label_Shapes, or 0
    uint32_t label;
    // Where the thing stands, and the view and projection in one
    float world[12];
    float camera[16];
} VertexBatch;

void Vertex_Draw(int primitive, int count);
// Cuts what lies behind the camera and gives the shapes to the renderer.
void Vertex_Assemble(const VertexBatch *batch, const ClipVertex *vertices);

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272

// Every draw command gives its shapes between begin and end. They may wait until flush, so nothing may read the picture or
// change textures before that.
typedef struct Renderer {
    void (*begin)(void);
    void (*end)(void);
    // Not every renderer has it: the same shapes before they are cut, to draw them a little further on later.
    void (*keep)(const VertexBatch *batch, const ClipVertex *vertices);
    void (*flush)(void);
    void (*drawTriangle)(const GeVertex *a, const GeVertex *b, const GeVertex *c);
    void (*drawSprite)(const GeVertex *a, const GeVertex *b);
    void (*drawLine)(const GeVertex *a, const GeVertex *b);
    void (*drawPoint)(const GeVertex *a);
    // Copies a rectangle of pixels between two places in memory.
    void (*copy)(void);
    void (*show)(const void *frame, int stride, int format);
    // Not every renderer has it: called for each picture of the screen, which may be more than the game makes.
    void (*showNext)(void);
} Renderer;

extern const Renderer *g_Renderer;
extern const Renderer g_SoftwareRenderer;

#endif
