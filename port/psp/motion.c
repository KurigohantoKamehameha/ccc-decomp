#include "motion.h"

#include "../compat/label.h"
#include "../platform/platform.h"
#include "kernel.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define NONE (-1)
#define BUCKETS 4096
// A thing that is this many points of the PSP's screen away from where it was has jumped there.
#define FARTHEST_2D 60.0f
#define FARTHEST_3D 160.0f
#define FARTHEST_W 1.5f
// Half of a scene that jumps means that the camera did.
#define MOST_JUMPS 0.4f
#define LEAST_PARTS 8
#define CHECKED_CORNERS 4
#define ROUNDS 3
// Texture coordinates that change by more texels belong to another picture on the same texture.
#define MOST_SLIDE 16.0f
#define MOST_SLIDE_PART 0.125f
// What is left of its area halfway. A turn by 60 degrees leaves three quarters.
#define LEAST_AREA 0.7f
// How far from the middle of the picture the target of the camera may be
#define CENTER_ROOM 0.01f

void *Motion_Grow(void *list, int count, int *room, int size)
{
    if (count < *room)
        return list;
    while (count >= *room)
        *room = *room ? *room * 2 : 4096;
    list = realloc(list, (size_t)*room * size);
    if (!list)
        Platform_Fatal("no memory for the picture");
    return list;
}

void Motion_ClearStep(Step *step)
{
    step->commandCount = 0;
    step->vertices.count = 0;
    step->partCount = 0;
    step->pointCount = 0;
    step->fillCount = 0;
    step->oldCount = 0;
    step->shown = 0;
    step->isPlayed = 0;
    step->isOnce = 0;
    step->hasView = 0;
    step->view.isFree = 0;
}

static uint32_t MixIn(uint32_t mark, uint32_t value)
{
    mark = (mark ^ value) * 0x9E3779B1u;
    return mark ^ mark >> 15;
}

static void FindMiddle(Part *part, const ClipVertex *points)
{
    float x = 0, y = 0, w = 0;
    int i;
    for (i = 0; i < part->batch.count; i++) {
        if (part->batch.isThrough) {
            x += points[i].out.x;
            y += points[i].out.y;
        } else {
            x += points[i].x;
            y += points[i].y;
            w += points[i].w;
        }
    }
    x /= part->batch.count;
    y /= part->batch.count;
    w /= part->batch.count;
    part->x = x;
    part->y = y;
    part->w = w;
    part->u = points[0].out.u;
    part->v = points[0].out.v;
    if (!part->batch.isThrough && w > 0) {
        part->x = x / w * part->batch.scale[0] + part->batch.center[0] - part->batch.offset[0];
        part->y = y / w * part->batch.scale[1] + part->batch.center[1] - part->batch.offset[1];
    }
}

void Motion_BeginPart(Step *step)
{
    Part *part;
    step->parts = Motion_Grow(step->parts, step->partCount, &step->partRoom, sizeof(*step->parts));
    part = &step->parts[step->partCount];
    memset(part, 0, sizeof(*part));
    part->partner = NONE;
    part->still = NONE;
}

// The camera is that of the scene when what it looks at lies in the middle.
static void FindView(Step *step, const VertexBatch *batch)
{
    const float *m = batch->camera;
    const float *at = step->view.target;
    float place[4];
    int i;
    if (!step->view.isFree)
        FreeCamera_GetView(&step->view);
    if (!step->view.isFree)
        return;
    for (i = 0; i < 4; i++)
        place[i] = at[0] * m[i] + at[1] * m[4 + i] + at[2] * m[8 + i] + m[12 + i];
    if (place[3] <= 0 || fabsf(place[0]) > place[3] * CENTER_ROOM || fabsf(place[1]) > place[3] * CENTER_ROOM)
        return;
    step->hasView = 1;
    memcpy(step->camera, m, sizeof(step->camera));
}

void Motion_Keep(Step *step, const VertexBatch *batch, const ClipVertex *vertices, const Shape *shape, const GraphicsDraw *draw)
{
    const uint32_t form = MixIn(batch->primitive | batch->isThrough << 4, batch->count);
    Part *part = &step->parts[step->partCount];
    part->shape = *shape;
    if (!batch->count)
        return;
    part->isKept = 1;
    if (!step->hasView && !batch->isThrough)
        FindView(step, batch);
    part->batch = *batch;
    part->firstPoint = step->pointCount;
    step->points = Motion_Grow(step->points, step->pointCount + batch->count, &step->pointRoom, sizeof(*step->points));
    memcpy(&step->points[step->pointCount], vertices, batch->count * sizeof(*vertices));
    step->pointCount += batch->count;
    part->kind = MixIn(MixIn(form, draw->texture), draw->blend | draw->depthTest << 4 | draw->writesDepth << 8);
    // Without the texture, because faces change theirs.
    part->place = MixIn(form, batch->address);
    if (batch->label)
        part->kind = part->place = MixIn(form, ~batch->label);
    FindMiddle(part, vertices);
}

void Motion_SetEdges(Step *step, const Edges *edges)
{
    step->parts[step->partCount].shape.edges = *edges;
}

void Motion_RepeatPart(Step *step)
{
    Part *part;
    Motion_BeginPart(step);
    part = &step->parts[step->partCount];
    *part = part[-1];
    part->kind = ~part->kind;
    part->place = ~part->place;
    part->shape.isSharp = 0;
}

void Motion_EndPart(Step *step, int command, int firstVertex, int vertexCount)
{
    Part *part = &step->parts[step->partCount++];
    part->command = command;
    part->firstVertex = firstVertex;
    part->vertexCount = vertexCount;
}

// Returns 0 when the matrix cannot be turned around.
static int Invert(const float in[16], double out[16])
{
    double m[4][8];
    int i, k, row;
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 4; k++) {
            m[i][k] = in[i * 4 + k];
            m[i][4 + k] = i == k;
        }
    }
    for (i = 0; i < 4; i++) {
        int best = i;
        double scale;
        for (row = i + 1; row < 4; row++) {
            if (fabs(m[row][i]) > fabs(m[best][i]))
                best = row;
        }
        if (m[best][i] == 0)
            return 0;
        for (k = 0; k < 8; k++) {
            const double old = m[i][k];
            m[i][k] = m[best][k];
            m[best][k] = old;
        }
        scale = 1 / m[i][i];
        for (k = 0; k < 8; k++)
            m[i][k] *= scale;
        for (row = 0; row < 4; row++) {
            const double factor = m[row][i];
            if (row == i)
                continue;
            for (k = 0; k < 8; k++)
                m[row][k] -= factor * m[i][k];
        }
    }
    for (i = 0; i < 16; i++)
        out[i] = m[i / 4][4 + i % 4];
    return 1;
}

// From a place in the picture of one camera to that in the picture of the other. Returns 0 when nothing has moved.
static int GetCameraMove(const float *now, const float *then, float move[16])
{
    static float lastNow[16], lastThen[16], last[16];
    static int isValid;
    const size_t size = sizeof(lastNow);
    if (!memcmp(now, then, size))
        return 0;
    if (memcmp(now, lastNow, size) || memcmp(then, lastThen, size)) {
        double back[16];
        int i, k, j;
        memcpy(lastNow, now, size);
        memcpy(lastThen, then, size);
        isValid = Invert(now, back);
        for (i = 0; i < 4 && isValid; i++) {
            for (k = 0; k < 4; k++) {
                double sum = 0;
                for (j = 0; j < 4; j++)
                    sum += back[i * 4 + j] * then[j * 4 + k];
                last[i * 4 + k] = (float)sum;
            }
        }
    }
    memcpy(move, last, size);
    return isValid;
}

// Matching

typedef struct Finder {
    int buckets[BUCKETS];
    int *next;
    int room;
} Finder;

static uint32_t GetName(const Part *part, int byPlace)
{
    return byPlace ? part->place : part->kind;
}

static int HasPlace(const Part *part)
{
    return part->isKept && !part->batch.isThrough;
}

static uint32_t GetWorldName(const Part *part)
{
    uint32_t words[12];
    uint32_t name = 0;
    int i;
    memcpy(words, part->batch.world, sizeof(words));
    for (i = 0; i < 12; i++)
        name = MixIn(name, words[i]);
    return name;
}

static float GetWay(const Part *a, const Part *b)
{
    const float x = fabsf(a->x - b->x);
    const float y = fabsf(a->y - b->y);
    return x > y ? x : y;
}

static int IsSameView(const VertexBatch *a, const VertexBatch *b)
{
    return !memcmp(a->world, b->world, sizeof(a->world)) && !memcmp(a->scale, b->scale, sizeof(a->scale)) &&
           !memcmp(a->center, b->center, sizeof(a->center));
}

// Whether it is scenery that only the camera has moved. The first corners must lie where the camera's movement puts them.
static int IsStanding(const Step *step, const Part *part, const Step *before, const Part *other)
{
    const ClipVertex *now = &step->points[part->firstPoint];
    const ClipVertex *then = &before->points[other->firstPoint];
    float m[16];
    int i;
    if (part->batch.isThrough || part->batch.label || part->place != other->place || !IsSameView(&part->batch, &other->batch) ||
        !GetCameraMove(part->batch.camera, other->batch.camera, m))
        return 0;
    for (i = 0; i < part->batch.count && i < CHECKED_CORNERS; i++) {
        const ClipVertex *p = &now[i];
        const float x = p->x * m[0] + p->y * m[4] + p->z * m[8] + p->w * m[12];
        const float y = p->x * m[1] + p->y * m[5] + p->z * m[9] + p->w * m[13];
        const float room = (fabsf(then[i].x) + fabsf(then[i].y) + fabsf(then[i].w)) * 0.01f;
        if (fabsf(x - then[i].x) > room || fabsf(y - then[i].y) > room)
            return 0;
    }
    return 1;
}

static int IsNear(const Part *a, const Part *b)
{
    if (a->batch.isThrough)
        return GetWay(a, b) <= FARTHEST_2D && fabsf(a->u - b->u) <= MOST_SLIDE && fabsf(a->v - b->v) <= MOST_SLIDE;
    // A name is enough, and around the camera the place on the screen says little.
    if (a->batch.label || a->w <= 0 || b->w <= 0)
        return 1;
    return GetWay(a, b) <= FARTHEST_3D && a->w < b->w * FARTHEST_W && b->w < a->w * FARTHEST_W;
}

static int IsWaiting(const Part *part, int byPlace)
{
    return part->isKept && part->partner == NONE && part->batch.label != LABEL_NEW &&
        part->batch.label != LABEL_CUT && !(byPlace && part->batch.isThrough);
}

static void ClearFinder(Finder *finder, const Step *step)
{
    if (finder->room < step->partCount) {
        finder->room = step->partCount * 2;
        finder->next = realloc(finder->next, finder->room * sizeof(*finder->next));
        if (!finder->next)
            Platform_Fatal("no memory for the picture");
    }
    memset(finder->buckets, 0xFF, sizeof(finder->buckets));
}

static void FillFinder(Finder *finder, const Step *step, int byPlace)
{
    int i;
    ClearFinder(finder, step);
    // From the end, so that each list starts with what was drawn first.
    for (i = step->partCount - 1; i >= 0; i--) {
        int *bucket = &finder->buckets[GetName(&step->parts[i], byPlace) % BUCKETS];
        if (!IsWaiting(&step->parts[i], byPlace))
            continue;
        finder->next[i] = *bucket;
        *bucket = i;
    }
}

static int FindNearest(const Finder *finder, const Step *step, const Step *own, const Part *part, int byPlace, float most)
{
    const uint32_t name = GetName(part, byPlace);
    float leastWay = most;
    int best = NONE;
    int at;
    for (at = finder->buckets[name % BUCKETS]; at != NONE; at = finder->next[at]) {
        const Part *other = &step->parts[at];
        float way;
        if (other->partner != NONE || GetName(other, byPlace) != name ||
            !(IsNear(part, other) || (byPlace && IsStanding(own, part, step, other))))
            continue;
        way = GetWay(part, other) + fabsf(part->w - other->w);
        if (way <= leastWay && (best == NONE || way < leastWay)) {
            best = at;
            leastWay = way;
            if (way == 0)
                break;
        }
    }
    return best;
}

// Several things can look alike, such as two students or the rows of a list. Two are the same when each is the nearest one of
// the other; otherwise a new row would take the place of its neighbour. What stands still goes first.
static void FindPartners(Step *step, Step *before, int byPlace)
{
    static Finder finders[2];
    int round, i;
    FillFinder(&finders[0], before, byPlace);
    FillFinder(&finders[1], step, byPlace);
    for (round = 0; round < ROUNDS; round++) {
        const float most = round ? FLT_MAX : 0;
        for (i = 0; i < step->partCount; i++) {
            Part *part = &step->parts[i];
            int other;
            if (!IsWaiting(part, byPlace))
                continue;
            other = FindNearest(&finders[0], before, step, part, byPlace, most);
            if (other == NONE || (round && FindNearest(&finders[1], step, before, &before->parts[other], byPlace, most) != i))
                continue;
            part->partner = other;
            before->parts[other].partner = i;
        }
    }
}

// Cut scenery has other corners each time, but whatever stood in the same place shows how the camera moved.
static void FindStill(Step *step, const Step *before)
{
    static Finder finder;
    int i, at;
    ClearFinder(&finder, before);
    for (i = before->partCount - 1; i >= 0; i--) {
        int *bucket;
        if (!HasPlace(&before->parts[i]))
            continue;
        bucket = &finder.buckets[GetWorldName(&before->parts[i]) % BUCKETS];
        finder.next[i] = *bucket;
        *bucket = i;
    }
    for (i = 0; i < step->partCount; i++) {
        Part *part = &step->parts[i];
        if (!HasPlace(part) || part->batch.label != LABEL_CUT)
            continue;
        for (at = finder.buckets[GetWorldName(part) % BUCKETS]; at != NONE; at = finder.next[at]) {
            if (IsSameView(&part->batch, &before->parts[at].batch))
                break;
        }
        part->still = at;
    }
}

// The camera that most of the standing scenery is seen with, in this step and in the one before.
static void FindMainCamera(Step *step, const Step *before)
{
    const Part *chosen = 0;
    int votes = 0;
    int i;
    for (i = 0; i < step->partCount; i++) {
        const Part *part = &step->parts[i];
        if (!HasPlace(part) || part->partner == NONE || !IsSameView(&part->batch, &before->parts[part->partner].batch))
            continue;
        if (!votes)
            chosen = part;
        votes += !memcmp(chosen->batch.camera, part->batch.camera, sizeof(part->batch.camera)) ? 1 : -1;
    }
    step->hasMainCamera = chosen != 0;
    if (!chosen)
        return;
    memcpy(step->mainCamera, chosen->batch.camera, sizeof(step->mainCamera));
    memcpy(step->mainCameraBefore, before->parts[chosen->partner].batch.camera, sizeof(step->mainCameraBefore));
}

int Motion_Match(Step *step, Step *before)
{
    int seen = 0;
    int jumps = 0;
    int i;
    if (step->isOnce || !before->partCount || !step->partCount || step->width != before->width)
        return 0;
    for (i = 0; i < before->partCount; i++)
        before->parts[i].partner = NONE;
    FindPartners(step, before, 1);
    FindPartners(step, before, 0);
    FindStill(step, before);
    FindMainCamera(step, before);
    for (i = 0; i < step->partCount; i++) {
        const Part *part = &step->parts[i];
        if (part->isKept && !part->batch.isThrough && !part->batch.label && part->w > 0) {
            seen++;
            jumps += part->partner == NONE || !IsNear(part, &before->parts[part->partner]);
        }
    }
    return seen < LEAST_PARTS || jumps <= seen * MOST_JUMPS;
}

// Drawing in between

static float Blend(float from, float to, float along)
{
    return from + (to - from) * along;
}

// Whether the texture only slides a little under the shape. Otherwise it is the next picture of a film, or it starts over.
static int IsSliding(const ClipVertex *from, const ClipVertex *to, int count)
{
    float least[2] = {to[0].out.u, to[0].out.v};
    float most[2] = {to[0].out.u, to[0].out.v};
    float way[2] = {0, 0};
    int i, k;
    for (i = 0; i < count; i++) {
        const float now[2] = {to[i].out.u, to[i].out.v};
        const float then[2] = {from[i].out.u, from[i].out.v};
        for (k = 0; k < 2; k++) {
            least[k] = fminf(least[k], now[k]);
            most[k] = fmaxf(most[k], now[k]);
            way[k] = fmaxf(way[k], fabsf(now[k] - then[k]));
        }
    }
    for (k = 0; k < 2; k++) {
        if (way[k] > MOST_SLIDE || way[k] > (most[k] - least[k]) * MOST_SLIDE_PART)
            return 0;
    }
    return 1;
}

// Twice the area of a triangle on the screen, or 0 when a corner is behind the camera.
static float GetArea(const ClipVertex *a, const ClipVertex *b, const ClipVertex *c)
{
    float ax, ay;
    if (a->w <= 0 || b->w <= 0 || c->w <= 0)
        return 0;
    ax = a->x / a->w;
    ay = a->y / a->w;
    return fabsf((b->x / b->w - ax) * (c->y / c->w - ay) - (c->x / c->w - ax) * (b->y / b->w - ay));
}

static ClipVertex GetMiddle(const ClipVertex *a, const ClipVertex *b)
{
    ClipVertex middle;
    middle.x = a->x + b->x;
    middle.y = a->y + b->y;
    middle.w = a->w + b->w;
    return middle;
}

// Halfway through half a turn a shape would have no width.
static int HasTurned(const Part *part, const ClipVertex *from, const ClipVertex *to)
{
    const int step = part->batch.primitive == 3 ? 3 : 1;
    float then = 0, now = 0, between = 0;
    int i;
    for (i = 0; i + 2 < part->batch.count; i += step) {
        const ClipVertex a = GetMiddle(&from[i], &to[i]);
        const ClipVertex b = GetMiddle(&from[i + 1], &to[i + 1]);
        const ClipVertex c = GetMiddle(&from[i + 2], &to[i + 2]);
        then += GetArea(&from[i], &from[i + 1], &from[i + 2]);
        now += GetArea(&to[i], &to[i + 1], &to[i + 2]);
        between += GetArea(&a, &b, &c);
    }
    return between < fminf(then, now) * LEAST_AREA;
}

// The same letters or sparks, not others that took their place in the list.
static int IsSameContent(const Part *part, const ClipVertex *from, const ClipVertex *to)
{
    int i;
    if (!part->batch.isThrough)
        return !HasTurned(part, from, to);
    for (i = 0; i < part->batch.count; i++) {
        if (fabsf(to[i].out.u - from[i].out.u) > MOST_SLIDE || fabsf(to[i].out.v - from[i].out.v) > MOST_SLIDE ||
            fabsf(to[i].out.x - from[i].out.x) > FARTHEST_2D || fabsf(to[i].out.y - from[i].out.y) > FARTHEST_2D)
            return 0;
    }
    return 1;
}

static void MixVertices(const Part *part, const ClipVertex *from, const ClipVertex *to, float along, ClipVertex *out)
{
    const int isThrough = part->batch.isThrough;
    const int isSliding = !isThrough && IsSliding(from, to, part->batch.count);
    int i, k;
    for (i = 0; i < part->batch.count; i++) {
        out[i] = to[i];
        if (isThrough) {
            out[i].out.x = Blend(from[i].out.x, to[i].out.x, along);
            out[i].out.y = Blend(from[i].out.y, to[i].out.y, along);
        } else {
            out[i].x = Blend(from[i].x, to[i].x, along);
            out[i].y = Blend(from[i].y, to[i].y, along);
            out[i].z = Blend(from[i].z, to[i].z, along);
            out[i].w = Blend(from[i].w, to[i].w, along);
            if (isSliding) {
                out[i].out.u = Blend(from[i].out.u, to[i].out.u, along);
                out[i].out.v = Blend(from[i].out.v, to[i].out.v, along);
            }
            out[i].out.fog = Blend(from[i].out.fog, to[i].out.fog, along);
        }
        for (k = 0; k < 4; k++)
            out[i].out.color[k] = (int)(Blend(from[i].out.color[k], to[i].out.color[k], along) + 0.5f);
        for (k = 0; k < 3; k++)
            out[i].out.specular[k] = (int)(Blend(from[i].out.specular[k], to[i].out.specular[k], along) + 0.5f);
    }
}

// What stands still moves with the camera only.
static void MixCameras(const float m[16], const ClipVertex *to, int count, float along, ClipVertex *out)
{
    int i;
    for (i = 0; i < count; i++) {
        const ClipVertex p = to[i];
        out[i] = p;
        out[i].x = Blend(p.x * m[0] + p.y * m[4] + p.z * m[8] + p.w * m[12], p.x, along);
        out[i].y = Blend(p.x * m[1] + p.y * m[5] + p.z * m[9] + p.w * m[13], p.y, along);
        out[i].z = Blend(p.x * m[2] + p.y * m[6] + p.z * m[10] + p.w * m[14], p.z, along);
        out[i].w = Blend(p.x * m[3] + p.y * m[7] + p.z * m[11] + p.w * m[15], p.w, along);
    }
}

static float s_Turn[16];
static int s_HasTurn;

// Places as rows, from the world to the camera
static void LookAt(const float *eye, const float *target, double out[4][4])
{
    double z[3], x[3], y[3];
    double length;
    int i;
    for (i = 0; i < 3; i++)
        z[i] = eye[i] - target[i];
    length = sqrt(z[0] * z[0] + z[1] * z[1] + z[2] * z[2]);
    for (i = 0; i < 3; i++)
        z[i] /= length;
    length = sqrt(z[0] * z[0] + z[2] * z[2]);
    x[0] = z[2] / length;
    x[1] = 0;
    x[2] = -z[0] / length;
    y[0] = z[1] * x[2];
    y[1] = z[2] * x[0] - z[0] * x[2];
    y[2] = -z[1] * x[0];
    memset(out, 0, sizeof(double) * 16);
    out[3][3] = 1;
    for (i = 0; i < 3; i++) {
        out[i][0] = x[i];
        out[i][1] = y[i];
        out[i][2] = z[i];
        out[3][0] -= eye[i] * x[i];
        out[3][1] -= eye[i] * y[i];
        out[3][2] -= eye[i] * z[i];
    }
}

static void Multiply(double out[4][4], double a[4][4], double b[4][4])
{
    double result[4][4];
    int i, k;
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 4; k++)
            result[i][k] = a[i][0] * b[0][k] + a[i][1] * b[1][k] + a[i][2] * b[2][k] + a[i][3] * b[3][k];
    }
    memcpy(out, result, sizeof(result));
}

static int InvertDouble(double in[4][4], double out[4][4])
{
    float copy[16];
    int i;
    for (i = 0; i < 16; i++)
        copy[i] = (float)in[i / 4][i % 4];
    return Invert(copy, &out[0][0]);
}

void Motion_Turn(const Step *step, const Step *before, float along, float turn, float tilt)
{
    float eye[3], target[3];
    double camera[4][4], view[4][4], back[4][4], move[4][4];
    int i;
    s_HasTurn = 0;
    if ((turn == 0 && tilt == 0) || !step->hasView)
        return;
    if (!before->hasView)
        before = step;
    for (i = 0; i < 16; i++)
        camera[i / 4][i % 4] = Blend(before->camera[i], step->camera[i], along);
    for (i = 0; i < 3; i++) {
        eye[i] = Blend(before->view.eye[i], step->view.eye[i], along);
        target[i] = Blend(before->view.target[i], step->view.target[i], along);
    }
    if (eye[0] == target[0] && eye[2] == target[2])
        return;
    // From the picture back to the world, into the turned view, and with the old view's way to the picture forth again
    LookAt(eye, target, view);
    if (!InvertDouble(camera, move) || !InvertDouble(view, back))
        return;
    FreeCamera_Rotate(eye, target, turn, tilt);
    LookAt(eye, target, view);
    Multiply(move, move, view);
    Multiply(move, move, back);
    Multiply(move, move, camera);
    for (i = 0; i < 16; i++)
        s_Turn[i] = (float)move[i / 4][i % 4];
    s_HasTurn = 1;
}

static void TurnVertices(ClipVertex *points, int count)
{
    const float *m = s_Turn;
    int i;
    for (i = 0; i < count; i++) {
        const ClipVertex p = points[i];
        points[i].x = p.x * m[0] + p.y * m[4] + p.z * m[8] + p.w * m[12];
        points[i].y = p.x * m[1] + p.y * m[5] + p.z * m[9] + p.w * m[13];
        points[i].z = p.x * m[2] + p.y * m[6] + p.z * m[10] + p.w * m[14];
        points[i].w = p.x * m[3] + p.y * m[7] + p.z * m[11] + p.w * m[15];
    }
}

// Things that come, go or change their shape still stand in the scene, so they follow its camera.
static int IsInScene(const Part *part, const Step *step)
{
    return step->hasMainCamera && !part->batch.isThrough && !memcmp(part->batch.camera, step->mainCamera, sizeof(step->mainCamera));
}

// Returns 0 when it stays where it is.
static int MoveBetween(const Step *step, const Step *before, const Part *part, float along, ClipVertex *points)
{
    const int count = part->batch.count;
    const ClipVertex *to = &step->points[part->firstPoint];
    const ClipVertex *from = 0;
    float move[16];
    if (part->partner != NONE)
        from = &before->points[before->parts[part->partner].firstPoint];
    if (from && !memcmp(from, to, count * sizeof(*to)))
        return 0;
    if (part->batch.isThrough && !from)
        return 0;
    if (from && (IsSameContent(part, from, to) || IsStanding(step, part, before, &before->parts[part->partner])))
        MixVertices(part, from, to, along, points);
    else if (part->still != NONE && GetCameraMove(part->batch.camera, before->parts[part->still].batch.camera, move))
        MixCameras(move, to, count, along, points);
    else if (IsInScene(part, step) && GetCameraMove(step->mainCamera, step->mainCameraBefore, move))
        MixCameras(move, to, count, along, points);
    else
        return 0;
    return 1;
}

int Motion_DrawBetween(const Step *step, const Step *before, const Part *part, float along)
{
    static ClipVertex *points;
    static int room;
    const int count = part->batch.count;
    int hasMoved, turns;
    if (!part->isKept)
        return 0;
    points = Motion_Grow(points, count, &room, sizeof(*points));
    turns = s_HasTurn && !part->batch.isThrough && !memcmp(part->batch.camera, step->camera, sizeof(step->camera));
    hasMoved = MoveBetween(step, before, part, along, points);
    if (!hasMoved && !turns)
        return 0;
    if (!hasMoved)
        memcpy(points, &step->points[part->firstPoint], count * sizeof(*points));
    if (turns)
        TurnVertices(points, count);
    Vertex_Assemble(&part->batch, points);
    return 1;
}

void Motion_AddVertices(VertexList *to, const GraphicsVertex *from, int count)
{
    if (!count)
        return;
    to->list = Motion_Grow(to->list, to->count + count, &to->room, sizeof(*to->list));
    memcpy(&to->list[to->count], from, count * sizeof(*from));
    to->count += count;
}
