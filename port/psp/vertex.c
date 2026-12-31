// Reads the game's vertices, moves them through the matrices, lights them and cuts what lies behind the camera.
#include "../platform/platform.h"
#include "../settings.h"
#include "ge.h"
#include "kernel.h"

#include <math.h>
#include <string.h>

#define MAX_VERTICES 65536
#define MOST_COVER_CORNERS 6
// Shapes that end this close to the edge still cover the screen.
#define COVER_EDGE 4
#define MOST_FLASH 90
#define MAX_COORDINATE 4096.0f
// Closer to the camera than this, positions on the screen become useless.
#define MIN_W 0.00001f

typedef struct Raw {
    float weights[8];
    float uv[2];
    float color[4];
    float normal[3];
    float position[3];
} Raw;

typedef struct Format {
    int through;
    int uv, color, normal, position, weight, index;
    int weightCount, morphCount;
    int uvAt, colorAt, normalAt, positionAt;
    int size;
} Format;

static ClipVertex s_Vertices[MAX_VERTICES];
static Format s_Format;
static VertexBatch s_Batch;

static int Place(int *at, int size, int count, int *biggest)
{
    int start = (*at + size - 1) & -size;
    *at = start + size * count;
    if (count && size > *biggest)
        *biggest = size;
    return start;
}

static void ReadFormat(void)
{
    static const int sizes[4] = {1, 1, 2, 4};
    static const int colorSizes[8] = {1, 1, 1, 1, 2, 2, 2, 4};
    uint32_t type = g_Ge.regs[GE_VERTEX_TYPE];
    Format *f = &s_Format;
    int at = 0;
    int biggest = 1;
    f->uv = type & 3;
    f->color = type >> 2 & 7;
    f->normal = type >> 5 & 3;
    f->position = type >> 7 & 3;
    f->weight = type >> 9 & 3;
    f->index = type >> 11 & 3;
    f->weightCount = f->weight ? (type >> 14 & 7) + 1 : 0;
    f->morphCount = (type >> 18 & 7) + 1;
    f->through = type >> 23 & 1;
    Place(&at, sizes[f->weight], f->weightCount, &biggest);
    f->uvAt = Place(&at, sizes[f->uv], f->uv ? 2 : 0, &biggest);
    f->colorAt = Place(&at, colorSizes[f->color], f->color >= 4, &biggest);
    f->normalAt = Place(&at, sizes[f->normal], f->normal ? 3 : 0, &biggest);
    f->positionAt = Place(&at, sizes[f->position], f->position ? 3 : 0, &biggest);
    f->size = (at + biggest - 1) & -biggest;
}

static void ReadSigned(const uint8_t *from, int type, float *to, int count, int isRaw)
{
    int i;
    for (i = 0; i < count; i++) {
        if (type == 1)
            to[i] = ((const int8_t *)from)[i] * (isRaw ? 1.0f : 1.0f / 128);
        else if (type == 2)
            to[i] = ((const int16_t *)from)[i] * (isRaw ? 1.0f : 1.0f / 32768);
        else
            to[i] = ((const float *)from)[i];
    }
}

static void ReadUnsigned(const uint8_t *from, int type, float *to, int count, int isRaw)
{
    int i;
    for (i = 0; i < count; i++) {
        if (type == 1)
            to[i] = from[i] * (isRaw ? 1.0f : 1.0f / 128);
        else if (type == 2)
            to[i] = ((const uint16_t *)from)[i] * (isRaw ? 1.0f : 1.0f / 32768);
        else
            to[i] = ((const float *)from)[i];
    }
}

static void ReadOne(const uint8_t *from, Raw *raw)
{
    const Format *f = &s_Format;
    uint32_t color;
    memset(raw, 0, sizeof(*raw));
    if (f->weight)
        ReadUnsigned(from, f->weight, raw->weights, f->weightCount, 0);
    if (f->uv)
        ReadUnsigned(from + f->uvAt, f->uv, raw->uv, 2, f->through);
    if (f->normal)
        ReadSigned(from + f->normalAt, f->normal, raw->normal, 3, 0);
    if (f->color >= 4) {
        if (f->color == 7)
            color = *(const uint32_t *)(from + f->colorAt);
        else
            color = Ge_Unpack(*(const uint16_t *)(from + f->colorAt), f->color - 4);
    } else {
        color = (g_Ge.regs[GE_AMBIENT] & 0xFFFFFF) | g_Ge.regs[GE_ALPHA] << 24;
    }
    raw->color[0] = color & 0xFF;
    raw->color[1] = color >> 8 & 0xFF;
    raw->color[2] = color >> 16 & 0xFF;
    raw->color[3] = color >> 24;
    if (f->position) {
        ReadSigned(from + f->positionAt, f->position, raw->position, 3, f->through);
        if (f->through && f->position == 2)
            raw->position[2] = ((const uint16_t *)(from + f->positionAt))[2];
    }
}

static void AddScaled(float *to, const float *from, float scale, int count)
{
    while (count--)
        *to++ += *from++ * scale;
}

static void ReadVertex(uint32_t index, Raw *raw)
{
    const Format *f = &s_Format;
    const uint8_t *from = Ge_GetPointer(g_Ge.vertices + index * f->size * f->morphCount);
    int i;
    if (f->morphCount == 1) {
        ReadOne(from, raw);
        return;
    }
    memset(raw, 0, sizeof(*raw));
    for (i = 0; i < f->morphCount; i++) {
        float weight = Ge_ToFloat(g_Ge.regs[GE_MORPH_WEIGHT + i]);
        Raw part;
        ReadOne(from + i * f->size, &part);
        if (!i)
            memcpy(raw->weights, part.weights, sizeof(raw->weights));
        AddScaled(raw->uv, part.uv, weight, 2);
        AddScaled(raw->color, part.color, weight, 4);
        AddScaled(raw->normal, part.normal, weight, 3);
        AddScaled(raw->position, part.position, weight, 3);
    }
}

static void Transform(const float *m, const float in[3], float w, float out[3])
{
    int i;
    for (i = 0; i < 3; i++)
        out[i] = in[0] * m[i] + in[1] * m[3 + i] + in[2] * m[6 + i] + w * m[9 + i];
}

static float Dot(const float a[3], const float b[3])
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static void Normalize(float v[3])
{
    float length = sqrtf(Dot(v, v));
    int i;
    if (length <= 0)
        return;
    for (i = 0; i < 3; i++)
        v[i] /= length;
}

static void ReadFloats(int reg, float *out, int count)
{
    int i;
    for (i = 0; i < count; i++)
        out[i] = Ge_ToFloat(g_Ge.regs[reg + i]);
}

static void ReadColor(int reg, float out[3])
{
    out[0] = Ge_Bits(reg, 0, 8) / 255.0f;
    out[1] = Ge_Bits(reg, 8, 8) / 255.0f;
    out[2] = Ge_Bits(reg, 16, 8) / 255.0f;
}

static int ToByte(float value)
{
    return value <= 0 ? 0 : value >= 255 ? 255 : (int)(value + 0.5f);
}

static void Light(const Raw *raw, const float position[3], const float normal[3], GeVertex *out)
{
    float materials[3][3];
    float light[3];
    float sum[3];
    float shine[3] = {0, 0, 0};
    float power = Ge_ToFloat(g_Ge.regs[GE_SPECULAR_POWER]);
    float alpha = Ge_Bits(GE_ALPHA, 0, 8);
    int i, j;
    for (i = 0; i < 3; i++) {
        ReadColor(GE_AMBIENT + i, materials[i]);
        if (s_Format.color >= 4 && Ge_Bits(GE_COLOR_MATERIAL, i, 1)) {
            for (j = 0; j < 3; j++)
                materials[i][j] = raw->color[j] / 255.0f;
            if (!i)
                alpha = raw->color[3];
        }
    }
    ReadColor(GE_EMISSIVE, sum);
    ReadColor(GE_GLOBAL_AMBIENT, light);
    for (j = 0; j < 3; j++)
        sum[j] += light[j] * materials[0][j];
    for (i = 0; i < 4; i++) {
        int kind = Ge_Bits(GE_LIGHT_TYPE + i, 0, 2);
        int shape = Ge_Bits(GE_LIGHT_TYPE + i, 8, 2);
        float toLight[3];
        float falloff[3];
        float strength = 1;
        float facing;
        float colors[3][3];
        if (!Ge_Bits(GE_LIGHT_ON + i, 0, 1))
            continue;
        ReadFloats(GE_LIGHT_POSITION + i * 3, toLight, 3);
        if (shape) {
            float distance;
            for (j = 0; j < 3; j++)
                toLight[j] -= position[j];
            distance = sqrtf(Dot(toLight, toLight));
            ReadFloats(GE_LIGHT_FALLOFF + i * 3, falloff, 3);
            strength = falloff[0] + falloff[1] * distance + falloff[2] * distance * distance;
            strength = strength > 1 ? 1 / strength : 1;
        }
        Normalize(toLight);
        if (shape == 2) {
            float direction[3];
            float angle;
            ReadFloats(GE_LIGHT_DIRECTION + i * 3, direction, 3);
            Normalize(direction);
            angle = -Dot(direction, toLight);
            if (angle < Ge_ToFloat(g_Ge.regs[GE_SPOT_CUTOFF + i]))
                strength = 0;
            else
                strength *= powf(angle > 0 ? angle : 0, Ge_ToFloat(g_Ge.regs[GE_SPOT_POWER + i]));
        }
        for (j = 0; j < 3; j++)
            ReadColor(GE_LIGHT_COLOR + i * 3 + j, colors[j]);
        facing = Dot(normal, toLight);
        if (kind == 2)
            facing = facing > 0 ? powf(facing, power) : 0;
        for (j = 0; j < 3; j++)
            sum[j] += strength * (colors[0][j] * materials[0][j] + (facing > 0 ? facing * colors[1][j] * materials[1][j] : 0));
        if (kind && facing >= 0) {
            float half[3];
            float gloss;
            half[0] = toLight[0];
            half[1] = toLight[1];
            half[2] = toLight[2] + 1;
            Normalize(half);
            gloss = Dot(half, normal);
            gloss = gloss > 0 ? powf(gloss, power) : 0;
            for (j = 0; j < 3; j++)
                shine[j] += strength * gloss * colors[2][j] * materials[2][j];
        }
    }
    for (j = 0; j < 3; j++) {
        int isSeparate = Ge_Bits(GE_SEPARATE_SPECULAR, 0, 1);
        out->color[j] = ToByte((isSeparate ? sum[j] : sum[j] + shine[j]) * 255);
        out->specular[j] = isSeparate ? ToByte(shine[j] * 255) : 0;
    }
    out->color[3] = ToByte(alpha * Ge_Bits(GE_GLOBAL_ALPHA, 0, 8) / 255);
}

// How far the vertex faces one of the lights, as a texture coordinate.
static float GetEnvironment(int light, const float normal[3])
{
    float toLight[3];
    ReadFloats(GE_LIGHT_POSITION + light * 3, toLight, 3);
    Normalize(toLight);
    return (1 + Dot(normal, toLight)) / 2;
}

static void MapTexture(const Raw *raw, const float normal[3], GeVertex *out)
{
    float width = 1 << Ge_Bits(GE_TEXTURE_SIZE, 0, 4);
    float height = 1 << Ge_Bits(GE_TEXTURE_SIZE, 8, 4);
    float result[3] = {0, 0, 1};
    switch (Ge_Bits(GE_TEXTURE_MAPPING, 0, 2)) {
    case 1: {
        float source[3] = {raw->uv[0], raw->uv[1], 0};
        int from = Ge_Bits(GE_TEXTURE_MAPPING, 8, 2);
        if (!from)
            memcpy(source, raw->position, sizeof(source));
        else if (from >= 2)
            memcpy(source, raw->normal, sizeof(source));
        if (from == 2)
            Normalize(source);
        Transform(g_Ge.textureMatrix, source, 1, result);
        break;
    }
    case 2:
        result[0] = GetEnvironment(Ge_Bits(GE_ENVIRONMENT_LIGHTS, 0, 2), normal);
        result[1] = GetEnvironment(Ge_Bits(GE_ENVIRONMENT_LIGHTS, 8, 2), normal);
        break;
    default:
        result[0] = raw->uv[0] * Ge_ToFloat(g_Ge.regs[GE_TEXTURE_SCALE]) + Ge_ToFloat(g_Ge.regs[GE_TEXTURE_OFFSET]);
        result[1] = raw->uv[1] * Ge_ToFloat(g_Ge.regs[GE_TEXTURE_SCALE + 1]) + Ge_ToFloat(g_Ge.regs[GE_TEXTURE_OFFSET + 1]);
        break;
    }
    out->u = result[0] * width;
    out->v = result[1] * height;
    out->q = result[2];
}

static void Bend(Raw *raw)
{
    float position[3] = {0, 0, 0};
    float normal[3] = {0, 0, 0};
    int i;
    for (i = 0; i < s_Format.weightCount; i++) {
        float part[3];
        if (raw->weights[i] == 0)
            continue;
        Transform(&g_Ge.bones[i * 12], raw->position, 1, part);
        AddScaled(position, part, raw->weights[i], 3);
        Transform(&g_Ge.bones[i * 12], raw->normal, 0, part);
        AddScaled(normal, part, raw->weights[i], 3);
    }
    memcpy(raw->position, position, sizeof(position));
    memcpy(raw->normal, normal, sizeof(normal));
}

static void SetColor(const Raw *raw, GeVertex *out)
{
    int i;
    for (i = 0; i < 4; i++)
        out->color[i] = ToByte(raw->color[i]);
    out->specular[0] = out->specular[1] = out->specular[2] = 0;
}

static void Process(Raw *raw, ClipVertex *out)
{
    float world[3];
    float view[3];
    float normal[3];
    const float *p = g_Ge.projection;
    if (s_Format.through) {
        out->out.x = raw->position[0];
        out->out.y = raw->position[1];
        out->out.z = raw->position[2];
        out->out.u = raw->uv[0];
        out->out.v = raw->uv[1];
        out->out.q = 1;
        out->out.fog = 1;
        SetColor(raw, &out->out);
        return;
    }
    if (s_Format.weightCount)
        Bend(raw);
    if (Ge_Bits(GE_REVERSE_NORMALS, 0, 1)) {
        raw->normal[0] = -raw->normal[0];
        raw->normal[1] = -raw->normal[1];
        raw->normal[2] = -raw->normal[2];
    }
    Transform(g_Ge.world, raw->position, 1, world);
    Transform(g_Ge.world, raw->normal, 0, normal);
    Normalize(normal);
    Transform(g_Ge.view, world, 1, view);
    out->x = view[0] * p[0] + view[1] * p[4] + view[2] * p[8] + p[12];
    out->y = view[0] * p[1] + view[1] * p[5] + view[2] * p[9] + p[13];
    out->z = view[0] * p[2] + view[1] * p[6] + view[2] * p[10] + p[14];
    out->w = view[0] * p[3] + view[1] * p[7] + view[2] * p[11] + p[15];
    if (Ge_Bits(GE_LIGHTING_ON, 0, 1))
        Light(raw, world, normal, &out->out);
    else
        SetColor(raw, &out->out);
    MapTexture(raw, normal, &out->out);
    out->out.fog = (view[2] + Ge_ToFloat(g_Ge.regs[GE_FOG_END])) * Ge_ToFloat(g_Ge.regs[GE_FOG_SLOPE]);
    if (!(out->out.fog > 0))
        out->out.fog = 0;
    else if (out->out.fog > 1)
        out->out.fog = 1;
}

// Returns 0 when the vertex lies outside the area the chip can address; it drops such shapes.
static int Project(const VertexBatch *batch, const ClipVertex *in, GeVertex *out)
{
    float inverse;
    *out = in->out;
    if (batch->isThrough)
        return 1;
    if (in->w < MIN_W)
        return 0;
    inverse = 1 / in->w;
    out->x = in->x * inverse * batch->scale[0] + batch->center[0];
    out->y = in->y * inverse * batch->scale[1] + batch->center[1];
    out->z = in->z * inverse * batch->scale[2] + batch->center[2];
    if (!(out->x >= 0 && out->x < MAX_COORDINATE && out->y >= 0 && out->y < MAX_COORDINATE))
        return 0;
    out->x -= batch->offset[0];
    out->y -= batch->offset[1];
    out->z = out->z < 0 ? 0 : out->z > 65535 ? 65535 : out->z;
    out->u *= inverse;
    out->v *= inverse;
    out->q *= inverse;
    return 1;
}

static void Mix(const ClipVertex *a, const ClipVertex *b, float t, ClipVertex *out)
{
    int i;
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
    out->z = a->z + (b->z - a->z) * t;
    out->w = a->w + (b->w - a->w) * t;
    out->out.u = a->out.u + (b->out.u - a->out.u) * t;
    out->out.v = a->out.v + (b->out.v - a->out.v) * t;
    out->out.q = a->out.q + (b->out.q - a->out.q) * t;
    out->out.fog = a->out.fog + (b->out.fog - a->out.fog) * t;
    for (i = 0; i < 4; i++)
        out->out.color[i] = a->out.color[i] + (int)((b->out.color[i] - a->out.color[i]) * t);
    for (i = 0; i < 3; i++)
        out->out.specular[i] = a->out.specular[i] + (int)((b->out.specular[i] - a->out.specular[i]) * t);
}

static void DrawTriangle(const VertexBatch *batch, const ClipVertex *a, const ClipVertex *b, const ClipVertex *c)
{
    const ClipVertex *corners[3] = {a, b, c};
    ClipVertex cut[4];
    GeVertex out[4];
    int count = 0;
    int i;
    if (batch->isThrough) {
        g_Renderer->drawTriangle(&a->out, &b->out, &c->out);
        return;
    }
    if (a->z >= -a->w && b->z >= -b->w && c->z >= -c->w) {
        if (Project(batch, a, &out[0]) && Project(batch, b, &out[1]) && Project(batch, c, &out[2]))
            g_Renderer->drawTriangle(&out[0], &out[1], &out[2]);
        return;
    }
    for (i = 0; i < 3; i++) {
        const ClipVertex *from = corners[i];
        const ClipVertex *to = corners[(i + 1) % 3];
        float fromSide = from->z + from->w;
        float toSide = to->z + to->w;
        if (fromSide >= 0)
            cut[count++] = *from;
        if ((fromSide >= 0) != (toSide >= 0))
            Mix(from, to, fromSide / (fromSide - toSide), &cut[count++]);
    }
    for (i = 0; i < count; i++) {
        if (!Project(batch, &cut[i], &out[i]))
            return;
    }
    for (i = 2; i < count; i++)
        g_Renderer->drawTriangle(&out[0], &out[i - 1], &out[i]);
}

static uint32_t GetIndex(const void *indices, int i)
{
    switch (s_Format.index) {
    case 1:
        return ((const uint8_t *)indices)[i];
    case 2:
        return ((const uint16_t *)indices)[i];
    case 3:
        return ((const uint32_t *)indices)[i];
    default:
        return i;
    }
}

void Vertex_Assemble(const VertexBatch *batch, const ClipVertex *vertices)
{
    const int count = batch->count;
    GeVertex a, b;
    int i;
    switch (batch->primitive) {
    case 0:
        for (i = 0; i < count; i++) {
            if (Project(batch, &vertices[i], &a))
                g_Renderer->drawPoint(&a);
        }
        break;
    case 1:
    case 2:
        for (i = 0; i + 1 < count; i += batch->primitive == 1 ? 2 : 1) {
            if (Project(batch, &vertices[i], &a) && Project(batch, &vertices[i + 1], &b))
                g_Renderer->drawLine(&a, &b);
        }
        break;
    case 3:
        for (i = 0; i + 2 < count; i += 3)
            DrawTriangle(batch, &vertices[i], &vertices[i + 1], &vertices[i + 2]);
        break;
    // Every second triangle of a strip runs the other way round. The last corner stays last, flat colours come from it.
    case 4:
        for (i = 0; i + 2 < count; i++)
            DrawTriangle(batch, &vertices[i + (i & 1)], &vertices[i + !(i & 1)], &vertices[i + 2]);
        break;
    case 5:
        for (i = 1; i + 1 < count; i++)
            DrawTriangle(batch, &vertices[0], &vertices[i], &vertices[i + 1]);
        break;
    case 6:
        for (i = 0; i + 1 < count; i += 2) {
            if (Project(batch, &vertices[i], &a) && Project(batch, &vertices[i + 1], &b))
                g_Renderer->drawSprite(&a, &b);
        }
        break;
    default:
        Kernel_Log("primitive %d is not written", batch->primitive);
        break;
    }
}

static void ReadBatch(int primitive, int count)
{
    const float *v = g_Ge.view;
    const float *p = g_Ge.projection;
    int i, k;
    s_Batch.primitive = primitive;
    s_Batch.count = count;
    s_Batch.isThrough = s_Format.through;
    s_Batch.address = g_Ge.vertices;
    s_Batch.label = Ge_Bits(GE_NOTHING, 0, 24);
    memcpy(s_Batch.world, g_Ge.world, sizeof(s_Batch.world));
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 4; k++) {
            s_Batch.camera[i * 4 + k] = v[i * 3] * p[k] + v[i * 3 + 1] * p[4 + k] + v[i * 3 + 2] * p[8 + k] + (i == 3 ? p[12 + k] : 0);
        }
    }
    ReadFloats(GE_VIEWPORT_SCALE, s_Batch.scale, 3);
    ReadFloats(GE_VIEWPORT_CENTER, s_Batch.center, 3);
    s_Batch.offset[0] = Ge_Bits(GE_SCREEN_OFFSET, 0, 16) / 16.0f;
    s_Batch.offset[1] = Ge_Bits(GE_SCREEN_OFFSET + 1, 0, 16) / 16.0f;
}

// A bright colour over the whole screen becomes a darker one. It still covers what the game wants to hide.
static void CalmFlash(int count)
{
    float left = SCREEN_WIDTH, top = SCREEN_HEIGHT, right = 0, bottom = 0;
    int brightest = 0;
    int i, k;
    if (Ge_Bits(GE_TEXTURE_ON, 0, 1))
        return;
    for (i = 0; i < count; i++) {
        GeVertex corner;
        const int *color = s_Vertices[i].out.color;
        const int light = (color[0] * 3 + color[1] * 6 + color[2]) / 10;
        if (!Project(&s_Batch, &s_Vertices[i], &corner))
            return;
        left = corner.x < left ? corner.x : left;
        right = corner.x > right ? corner.x : right;
        top = corner.y < top ? corner.y : top;
        bottom = corner.y > bottom ? corner.y : bottom;
        brightest = light > brightest ? light : brightest;
    }
    if (left > COVER_EDGE || top > COVER_EDGE || right < SCREEN_WIDTH - COVER_EDGE || bottom < SCREEN_HEIGHT - COVER_EDGE ||
        brightest <= MOST_FLASH)
        return;
    for (i = 0; i < count; i++) {
        for (k = 0; k < 3; k++)
            s_Vertices[i].out.color[k] = s_Vertices[i].out.color[k] * MOST_FLASH / brightest;
    }
}

void Vertex_Draw(int primitive, int count)
{
    static const int indexSizes[4] = {0, 1, 2, 4};
    const int isWanted = Platform_WantsPicture();
    const void *indices;
    int i;
    ReadFormat();
    ReadBatch(primitive, count);
    indices = Ge_GetPointer(g_Ge.indices);
    for (i = 0; i < count && isWanted; i++) {
        Raw raw;
        ReadVertex(GetIndex(indices, i), &raw);
        Process(&raw, &s_Vertices[i]);
    }
    if (s_Format.index)
        g_Ge.indices += count * indexSizes[s_Format.index];
    else
        g_Ge.vertices += count * s_Format.size * s_Format.morphCount;
    if (!isWanted)
        return;
    if (count <= MOST_COVER_CORNERS && Settings_Get(SETTING_CALMS_FLASHES))
        CalmFlash(count);
    g_Renderer->begin();
    if (g_Renderer->keep)
        g_Renderer->keep(&s_Batch, s_Vertices);
    Vertex_Assemble(&s_Batch, s_Vertices);
    g_Renderer->end();
}
