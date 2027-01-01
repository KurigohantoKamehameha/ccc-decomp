// OpenGL 2.1, for cards that are too old for the newer libraries. It only allows drawing from one thread, but the game has
// several, so everything it asks for waits in a list until the thread of the window comes by.
#include "graphics_backend.h"
#include "graphics_sdl.h"
#include "movie.h"
#include "window.h"
#include "../../settings.h"

#include "../../shaders/game_shaders_glsl.h"
#include "../../shaders/movie_shaders_glsl.h"
#include "../platform.h"

#include <SDL3/SDL_opengl.h>
#include <stddef.h>
#include <string.h>

#define MAX_IMAGES 16384
#define SCREEN_STRIDE 512
#define ATTRIBUTE_COUNT 5
#define SHADE_VECTORS (sizeof(GraphicsShade) / (4 * sizeof(float)))
// Values of the shader
#define REPLACE_FUNCTION 3
#define MOST_ANISOTROPY 8

#define GL_FUNCTIONS(X) \
    X(void, ActiveTexture, (GLenum)) \
    X(void, AttachShader, (GLuint, GLuint)) \
    X(void, BindAttribLocation, (GLuint, GLuint, const char *)) \
    X(void, BindBuffer, (GLenum, GLuint)) \
    X(void, BindFramebuffer, (GLenum, GLuint)) \
    X(void, BindRenderbuffer, (GLenum, GLuint)) \
    X(void, BindTexture, (GLenum, GLuint)) \
    X(void, BlendEquation, (GLenum)) \
    X(void, BlendFunc, (GLenum, GLenum)) \
    X(void, BufferData, (GLenum, ptrdiff_t, const void *, GLenum)) \
    X(GLenum, CheckFramebufferStatus, (GLenum)) \
    X(void, Clear, (GLbitfield)) \
    X(void, ColorMask, (GLboolean, GLboolean, GLboolean, GLboolean)) \
    X(void, CompileShader, (GLuint)) \
    X(void, CopyTexSubImage2D, (GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei)) \
    X(GLuint, CreateProgram, (void)) \
    X(GLuint, CreateShader, (GLenum)) \
    X(void, DeleteFramebuffers, (GLsizei, const GLuint *)) \
    X(void, DeleteRenderbuffers, (GLsizei, const GLuint *)) \
    X(void, DeleteTextures, (GLsizei, const GLuint *)) \
    X(void, DepthFunc, (GLenum)) \
    X(void, DepthMask, (GLboolean)) \
    X(void, DepthRange, (GLdouble, GLdouble)) \
    X(void, Disable, (GLenum)) \
    X(void, DrawArrays, (GLenum, GLint, GLsizei)) \
    X(void, Enable, (GLenum)) \
    X(void, EnableVertexAttribArray, (GLuint)) \
    X(void, FramebufferRenderbuffer, (GLenum, GLenum, GLenum, GLuint)) \
    X(void, FramebufferTexture2D, (GLenum, GLenum, GLenum, GLuint, GLint)) \
    X(void, GenBuffers, (GLsizei, GLuint *)) \
    X(void, GenFramebuffers, (GLsizei, GLuint *)) \
    X(void, GenRenderbuffers, (GLsizei, GLuint *)) \
    X(void, GenTextures, (GLsizei, GLuint *)) \
    X(void, GenerateMipmap, (GLenum)) \
    X(void, GetIntegerv, (GLenum, GLint *)) \
    X(void, GetProgramInfoLog, (GLuint, GLsizei, GLsizei *, char *)) \
    X(void, GetProgramiv, (GLuint, GLenum, GLint *)) \
    X(void, GetShaderInfoLog, (GLuint, GLsizei, GLsizei *, char *)) \
    X(void, GetShaderiv, (GLuint, GLenum, GLint *)) \
    X(const GLubyte *, GetString, (GLenum)) \
    X(GLint, GetUniformLocation, (GLuint, const char *)) \
    X(void, LinkProgram, (GLuint)) \
    X(void, PixelStorei, (GLenum, GLint)) \
    X(void, Finish, (void)) \
    X(void, ReadPixels, (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *)) \
    X(void, RenderbufferStorage, (GLenum, GLenum, GLsizei, GLsizei)) \
    X(void, Scissor, (GLint, GLint, GLsizei, GLsizei)) \
    X(void, ShaderSource, (GLuint, GLsizei, const char *const *, const GLint *)) \
    X(void, TexImage2D, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *)) \
    X(void, TexParameteri, (GLenum, GLenum, GLint)) \
    X(void, TexSubImage2D, (GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *)) \
    X(void, Uniform1i, (GLint, GLint)) \
    X(void, Uniform4fv, (GLint, GLsizei, const GLfloat *)) \
    X(void, UseProgram, (GLuint)) \
    X(void, VertexAttribPointer, (GLuint, GLint, GLenum, GLboolean, GLsizei, const void *)) \
    X(void, Viewport, (GLint, GLint, GLsizei, GLsizei))

#define DECLARE(result, name, arguments) static result(APIENTRY *gl##name##_) arguments;
GL_FUNCTIONS(DECLARE)

typedef enum JobKind {
    JOB_NEW,
    JOB_FREE,
    JOB_FILL,
    JOB_ENLARGE,
    JOB_PLAY
} JobKind;

// Data and commands are copies that belong to the job.
typedef struct Job {
    JobKind kind;
    int image;
    // Where an enlarged picture goes
    int target;
    GraphicsKind imageKind;
    int width, height;
    void *data;
    int dataCount;
    GraphicsCommand *commands;
    int commandCount;
} Job;

typedef struct Image {
    GLuint texture;
    GLuint renderbuffer;
    GLuint framebuffer;
    int width, height;
    // Has smaller pictures for the distance
    int hasLevels;
    // How it is read at the moment: linear, clamped across, clamped down
    int reading;
} Image;

static SDL_Window *s_Window;
static SDL_GLContext s_Context;
static int s_IsTest;
static Image s_Images[MAX_IMAGES];
static Uint8 s_IsUsed[MAX_IMAGES];
static int s_LastImage;
static Job *s_Jobs;
static int s_JobCount;
static int s_JobRoom;
static GLuint s_VertexBuffer;
static GLint s_PlacePlace;
static GLint s_ShadePlace;
static GLuint s_Program;
static GLuint s_MovieProgram;
static Image s_MovieImages[MOVIE_IMAGE_COUNT];
static int s_Shown;
static int s_ShownWidth, s_ShownHeight;
static int s_IsShownNew;
static GLint s_MostAnisotropy;

// Asking for work, on any thread

static Job *AddJob(JobKind kind, int image)
{
    Job *job;
    if (s_JobCount == s_JobRoom) {
        s_JobRoom = s_JobRoom * 2 + 64;
        s_Jobs = SDL_realloc(s_Jobs, s_JobRoom * sizeof(*s_Jobs));
    }
    if (!s_Jobs)
        Platform_Fatal("no memory for the picture");
    job = &s_Jobs[s_JobCount++];
    memset(job, 0, sizeof(*job));
    job->kind = kind;
    job->image = image;
    return job;
}

static void *CopyData(const void *data, size_t size)
{
    void *copy = SDL_malloc(size ? size : 1);
    if (!copy)
        Platform_Fatal("no memory for the picture");
    if (size)
        memcpy(copy, data, size);
    return copy;
}

static int NewImage(GraphicsKind kind, int width, int height)
{
    Job *job;
    int i;
    for (i = 1; i < MAX_IMAGES; i++) {
        s_LastImage = s_LastImage % (MAX_IMAGES - 1) + 1;
        if (!s_IsUsed[s_LastImage])
            break;
    }
    if (i == MAX_IMAGES)
        return 0;
    s_IsUsed[s_LastImage] = 1;
    job = AddJob(JOB_NEW, s_LastImage);
    job->imageKind = kind;
    job->width = width;
    job->height = height;
    // The size is asked for before the job is done.
    s_Images[s_LastImage].width = width;
    s_Images[s_LastImage].height = height;
    return s_LastImage;
}

static void FreeImage(int image)
{
    AddJob(JOB_FREE, image);
    s_IsUsed[image] = 0;
}

static void FillImage(int image, const uint32_t *pixels)
{
    const int width = s_Images[image].width;
    const int height = s_Images[image].height;
    Job *job = AddJob(JOB_FILL, image);
    job->width = width;
    job->height = height;
    job->data = CopyData(pixels, (size_t)width * height * 4);
}

static void EnlargeImage(int from, int to, int width, int height)
{
    Job *job = AddJob(JOB_ENLARGE, from);
    job->target = to;
    job->width = width;
    job->height = height;
}

static void Play(const GraphicsVertex *vertices, int vertexCount, const GraphicsCommand *commands, int commandCount)
{
    Job *job = AddJob(JOB_PLAY, 0);
    job->data = CopyData(vertices, vertexCount * sizeof(*vertices));
    job->dataCount = vertexCount;
    job->commands = CopyData(commands, commandCount * sizeof(*commands));
    job->commandCount = commandCount;
}

// Doing it, on the thread of the window

static void MakeImage(const Job *job)
{
    Image *image = &s_Images[job->image];
    memset(image, 0, sizeof(*image));
    image->width = job->width;
    image->height = job->height;
    if (job->imageKind == GRAPHICS_DEPTH) {
        glGenRenderbuffers_(1, &image->renderbuffer);
        glBindRenderbuffer_(GL_RENDERBUFFER, image->renderbuffer);
        glRenderbufferStorage_(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, job->width, job->height);
        return;
    }
    glGenTextures_(1, &image->texture);
    glBindTexture_(GL_TEXTURE_2D, image->texture);
    glTexImage2D_(GL_TEXTURE_2D, 0, GL_RGBA8, job->width, job->height, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
    // Set to something at once, because without the smaller pictures it expects usually a texture counts as incomplete.
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    if (job->imageKind == GRAPHICS_TARGET) {
        glGenFramebuffers_(1, &image->framebuffer);
        glBindFramebuffer_(GL_FRAMEBUFFER, image->framebuffer);
        glFramebufferTexture2D_(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, image->texture, 0);
        if (glCheckFramebufferStatus_(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
            Platform_Fatal("OpenGL cannot draw into textures here. Please choose another renderer.");
    }
}

static void DeleteImage(Image *image)
{
    if (image->framebuffer)
        glDeleteFramebuffers_(1, &image->framebuffer);
    if (image->texture)
        glDeleteTextures_(1, &image->texture);
    if (image->renderbuffer)
        glDeleteRenderbuffers_(1, &image->renderbuffer);
    image->framebuffer = image->texture = image->renderbuffer = 0;
}

static void UseTexture(int number, int isLinear, int clampsU, int clampsV)
{
    Image *image = &s_Images[number];
    const int reading = (isLinear != 0) | (clampsU != 0) << 1 | (clampsV != 0) << 2;
    glBindTexture_(GL_TEXTURE_2D, image->texture);
    if (image->reading == reading)
        return;
    image->reading = reading;
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
        !isLinear ? GL_NEAREST : image->hasLevels ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    if (image->hasLevels && s_MostAnisotropy > 1)
        glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, isLinear ? SDL_min(s_MostAnisotropy, MOST_ANISOTROPY) : 1);
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, isLinear ? GL_LINEAR : GL_NEAREST);
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, clampsU ? GL_CLAMP_TO_EDGE : GL_REPEAT);
    glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, clampsV ? GL_CLAMP_TO_EDGE : GL_REPEAT);
}

static void UseVertices(const GraphicsVertex *vertices, int count)
{
    glBindBuffer_(GL_ARRAY_BUFFER, s_VertexBuffer);
    glBufferData_(GL_ARRAY_BUFFER, count * sizeof(*vertices), vertices, GL_STREAM_DRAW);
}

static void SetPlace(int width, int height)
{
    const float place[4] = {2.0f / width, 2.0f / height, 0, 0};
    glUniform4fv_(s_PlacePlace, 1, place);
}

typedef struct Target {
    int width, height;
    float scale;
    int hasDepth;
} Target;

static void SetTarget(const GraphicsCommand *command, Target *target)
{
    const Image *color = &s_Images[command->as.target.color];
    target->width = command->as.target.width;
    target->height = command->as.target.height;
    target->scale = (float)color->width / target->width;
    target->hasDepth = command->as.target.depth != 0;
    glBindFramebuffer_(GL_FRAMEBUFFER, color->framebuffer);
    glFramebufferRenderbuffer_(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER,
        target->hasDepth ? s_Images[command->as.target.depth].renderbuffer : 0);
    glViewport_(0, 0, color->width, color->height);
    SetPlace(target->width, target->height);
    if (command->as.target.isNew) {
        glDisable_(GL_SCISSOR_TEST);
        glColorMask_(1, 1, 1, 1);
        glDepthMask_(1);
        glClear_(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
}

static void SetBlend(GraphicsBlend blend)
{
    static const struct {
        GLenum source, target, equation;
    } factors[GRAPHICS_BLEND_COUNT] = {
        {GL_ONE, GL_ZERO, GL_FUNC_ADD},
        {GL_ONE, GL_ONE_MINUS_SRC_ALPHA, GL_FUNC_ADD},
        {GL_ONE, GL_ONE, GL_FUNC_ADD},
        {GL_ONE, GL_ONE, GL_FUNC_REVERSE_SUBTRACT},
        {GL_DST_COLOR, GL_ZERO, GL_FUNC_ADD},
        {GL_SRC_ALPHA, GL_ONE_MINUS_SRC_COLOR, GL_FUNC_ADD},
        {GL_SRC_ALPHA, GL_SRC_COLOR, GL_FUNC_SUBTRACT},
    };
    if (blend == GRAPHICS_BLEND_OFF) {
        glDisable_(GL_BLEND);
        return;
    }
    glEnable_(GL_BLEND);
    glBlendFunc_(factors[blend].source, factors[blend].target);
    glBlendEquation_(factors[blend].equation);
}

static void Draw(const GraphicsDraw *draw, const Target *target)
{
    static const GLenum compares[] = {GL_NEVER, GL_ALWAYS, GL_EQUAL, GL_NOTEQUAL, GL_LESS, GL_LEQUAL, GL_GREATER, GL_GEQUAL};
    const int right = SDL_min(draw->right, target->width);
    const int bottom = SDL_min(draw->bottom, target->height);
    const int left = (int)(draw->left * target->scale);
    const int top = (int)(draw->top * target->scale);
    if (right <= draw->left || bottom <= draw->top)
        return;
    glEnable_(GL_SCISSOR_TEST);
    glScissor_(left, top, (int)(right * target->scale) - left, (int)(bottom * target->scale) - top);
    if (target->hasDepth && (draw->depthTest != GRAPHICS_ALWAYS || draw->writesDepth))
        glEnable_(GL_DEPTH_TEST);
    else
        glDisable_(GL_DEPTH_TEST);
    glDepthFunc_(compares[draw->depthTest]);
    glDepthMask_(draw->writesDepth != 0);
    glDepthRange_(draw->minDepth, draw->maxDepth);
    glColorMask_(draw->writesColor != 0, draw->writesColor != 0, draw->writesColor != 0, draw->writesAlpha != 0);
    SetBlend(draw->blend);
    UseTexture(draw->texture, draw->isLinear, draw->clampsU, draw->clampsV);
    glUniform4fv_(s_ShadePlace, SHADE_VECTORS, &draw->shade.texelU);
    glDrawArrays_(GL_TRIANGLES, draw->firstVertex, draw->vertexCount);
}

static void PlayCommands(const Job *job)
{
    Target target = {1, 1, 1, 0};
    int i;
    UseVertices(job->data, job->dataCount);
    for (i = 0; i < job->commandCount; i++) {
        const GraphicsCommand *command = &job->commands[i];
        if (command->kind == GRAPHICS_SET_TARGET) {
            SetTarget(command, &target);
        } else if (command->kind == GRAPHICS_COPY) {
            const Image *from = &s_Images[command->as.copy.from];
            glBindFramebuffer_(GL_FRAMEBUFFER, from->framebuffer);
            glBindTexture_(GL_TEXTURE_2D, s_Images[command->as.copy.to].texture);
            glCopyTexSubImage2D_(GL_TEXTURE_2D, 0, 0, 0, 0, 0, from->width, from->height);
        } else {
            if (command->as.draw.vertexCount)
                Draw(&command->as.draw, &target);
        }
    }
}

static void MakeLevels(Image *image)
{
    if (!Settings_Get(SETTING_SMOOTHS_DISTANCE) && !image->hasLevels)
        return;
    glGenerateMipmap_(GL_TEXTURE_2D);
    image->hasLevels = 1;
    image->reading = -1;
}

static GLuint MakeShader(GLenum stage, const char *text);
static int LinkProgram(GLuint program);

static int MakeMovieProgram(void)
{
    // The first attribute holds the corners of one triangle over the whole picture.
    static const char vertexText[] = "attribute vec3 in_var_TEXCOORD0;\nvoid main() { gl_Position = vec4(in_var_TEXCOORD0, 1.0); }\n";
    const GLuint vertexShader = MakeShader(GL_VERTEX_SHADER, vertexText);
    const GLuint pixelShader = MakeShader(GL_FRAGMENT_SHADER, s_MoviePixelGlsl);
    const GLuint program = glCreateProgram_();
    if (!vertexShader || !pixelShader)
        return 0;
    glAttachShader_(program, vertexShader);
    glAttachShader_(program, pixelShader);
    glBindAttribLocation_(program, 0, "in_var_TEXCOORD0");
    if (!LinkProgram(program))
        return 0;
    glUseProgram_(program);
    glUniform1i_(glGetUniformLocation_(program, "u_Values"), 0);
    glUniform1i_(glGetUniformLocation_(program, "u_Picture"), 1);
    s_MovieProgram = program;
    return 1;
}

static int MakeMovieImages(int width, int height)
{
    int i;
    if (s_MovieImages[MOVIE_FIRST].width == width && s_MovieImages[MOVIE_FIRST].height == height)
        return 1;
    for (i = MOVIE_FIRST; i <= MOVIE_CLEAN; i++) {
        Image *image = &s_MovieImages[i];
        DeleteImage(image);
        glGenTextures_(1, &image->texture);
        glBindTexture_(GL_TEXTURE_2D, image->texture);
        glTexImage2D_(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_FLOAT, 0);
        glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri_(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glGenFramebuffers_(1, &image->framebuffer);
        glBindFramebuffer_(GL_FRAMEBUFFER, image->framebuffer);
        glFramebufferTexture2D_(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, image->texture, 0);
        if (glCheckFramebufferStatus_(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
            return 0;
        image->width = width;
        image->height = height;
    }
    return 1;
}

static void RedrawMovie(const Job *job)
{
    static const GraphicsVertex corners[3] = {{.x = -1, .y = -1}, {.x = 3, .y = -1}, {.x = -1, .y = 3}};
    const Image *const source = &s_Images[job->image];
    GLint place;
    int i;
    if ((!s_MovieProgram && !MakeMovieProgram()) || !MakeMovieImages(job->width, job->height)) {
        SDL_Log("movie: %s", SDL_GetError());
        glUseProgram_(s_Program);
        return;
    }
    UseTexture(job->image, 0, 1, 1);
    s_MovieImages[MOVIE_SOURCE] = *source;
    s_MovieImages[MOVIE_FINISHED] = s_Images[job->target];
    UseVertices(corners, 3);
    glUseProgram_(s_MovieProgram);
    place = glGetUniformLocation_(s_MovieProgram, "u_Layer");
    glDisable_(GL_SCISSOR_TEST);
    glDisable_(GL_DEPTH_TEST);
    glDisable_(GL_BLEND);
    glColorMask_(1, 1, 1, 1);
    for (i = 0; i < MOVIE_STEP_COUNT; i++) {
        const MovieStep *step = &g_MovieSteps[i];
        const Image *target = &s_MovieImages[step->target];
        const int scale = step->target == MOVIE_FINISHED ? 2 : 1;
        MovieLayer layer;
        Movie_GetLayer(i, job->width, job->height, source->width, source->height, &layer);
        glBindFramebuffer_(GL_FRAMEBUFFER, target->framebuffer);
        glViewport_(0, 0, job->width * scale, job->height * scale);
        glActiveTexture_(GL_TEXTURE1);
        glBindTexture_(GL_TEXTURE_2D, s_MovieImages[step->picture].texture);
        glActiveTexture_(GL_TEXTURE0);
        glBindTexture_(GL_TEXTURE_2D, s_MovieImages[step->values].texture);
        glUniform4fv_(place, sizeof(layer) / (4 * sizeof(float)), &layer.isEnlarging);
        glDrawArrays_(GL_TRIANGLES, 0, 3);
    }
    glUseProgram_(s_Program);
}

static void DoJobs(void)
{
    int i;
    for (i = 0; i < s_JobCount; i++) {
        Job *job = &s_Jobs[i];
        switch (job->kind) {
        case JOB_NEW:
            MakeImage(job);
            break;
        case JOB_FREE:
            DeleteImage(&s_Images[job->image]);
            break;
        case JOB_FILL:
            glBindTexture_(GL_TEXTURE_2D, s_Images[job->image].texture);
            glTexSubImage2D_(GL_TEXTURE_2D, 0, 0, 0, job->width, job->height, GL_RGBA, GL_UNSIGNED_BYTE, job->data);
            MakeLevels(&s_Images[job->image]);
            break;
        case JOB_ENLARGE:
            RedrawMovie(job);
            break;
        default:
            PlayCommands(job);
            break;
        }
        SDL_free(job->data);
        SDL_free(job->commands);
    }
    s_JobCount = 0;
}

static uint32_t *ReadShown(int *width, int *height)
{
    uint32_t *pixels;
    if (!s_Shown || !s_Images[s_Shown].texture)
        return 0;
    pixels = SDL_malloc((size_t)s_ShownWidth * s_ShownHeight * 4);
    if (!pixels)
        return 0;
    // A movie's picture is only a texture until it is put into a frame.
    if (!s_Images[s_Shown].framebuffer) {
        glGenFramebuffers_(1, &s_Images[s_Shown].framebuffer);
        glBindFramebuffer_(GL_FRAMEBUFFER, s_Images[s_Shown].framebuffer);
        glFramebufferTexture2D_(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, s_Images[s_Shown].texture, 0);
    }
    glBindFramebuffer_(GL_FRAMEBUFFER, s_Images[s_Shown].framebuffer);
    glFinish_();
    glReadPixels_(0, 0, s_ShownWidth, s_ShownHeight, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    *width = s_ShownWidth;
    *height = s_ShownHeight;
    return pixels;
}

static void Show(int image, int width, int height)
{
    s_Shown = image;
    s_ShownWidth = width;
    s_ShownHeight = height;
    s_IsShownNew = 1;
    if (s_IsTest) {
        static const uint32_t nothing[1];
        uint32_t *pixels;
        SDL_GL_MakeCurrent(s_Window, s_Context);
        DoJobs();
        pixels = Platform_WantsPicture() ? ReadShown(&width, &height) : 0;
        SDL_GL_MakeCurrent(s_Window, 0);
        Platform_Present(pixels ? pixels : nothing, pixels ? width : 1, pixels ? height : 1);
        SDL_free(pixels);
    }
}

static void DrawIntoWindow(void)
{
    const Image *image = &s_Images[s_Shown];
    GraphicsVertex corners[6];
    GraphicsShade shade = {0};
    int width, height, shownWidth, shownHeight, i;
    float scale;
    SDL_GetWindowSizeInPixels(s_Window, &width, &height);
    scale = GraphicsSdl_FitPicture(width, height, s_ShownWidth, s_ShownHeight);
    shownWidth = (int)(s_ShownWidth * scale + 0.5f);
    shownHeight = (int)(s_ShownHeight * scale + 0.5f);
    memset(corners, 0, sizeof(corners));
    for (i = 0; i < 6; i++) {
        const int corner = i < 3 ? i : 6 - i;
        const int isRight = corner & 1;
        const int isLow = corner >> 1;
        corners[i].x = isRight;
        // Windows start at the bottom, the pictures at the top.
        corners[i].y = !isLow;
        corners[i].u = isRight ? s_ShownWidth : 0;
        corners[i].v = isLow ? s_ShownHeight : 0;
        corners[i].q = 1;
        memset(corners[i].color, 255, sizeof(corners[i].color));
    }
    shade.texelU = 1.0f / image->width;
    shade.texelV = 1.0f / image->height;
    shade.hasTexture = 1;
    shade.function = REPLACE_FUNCTION;
    shade.alphaTest = GRAPHICS_ALWAYS;
    glBindFramebuffer_(GL_FRAMEBUFFER, 0);
    glDisable_(GL_SCISSOR_TEST);
    glDisable_(GL_DEPTH_TEST);
    glDisable_(GL_BLEND);
    glColorMask_(1, 1, 1, 1);
    glClear_(GL_COLOR_BUFFER_BIT);
    glViewport_((width - shownWidth) / 2, (height - shownHeight) / 2, shownWidth, shownHeight);
    SetPlace(1, 1);
    UseVertices(corners, 6);
    UseTexture(s_Shown, 1, 1, 1);
    glUniform4fv_(s_ShadePlace, SHADE_VECTORS, &shade.texelU);
    glDrawArrays_(GL_TRIANGLES, 0, 6);
}

static void Update(int isWindowOld)
{
    static int isSynced = 1;
    DoJobs();
    if (!s_Shown || (!s_IsShownNew && !isWindowOld))
        return;
    if (isSynced != Settings_Get(SETTING_VSYNC))
        SDL_GL_SetSwapInterval(isSynced = Settings_Get(SETTING_VSYNC));
    DrawIntoWindow();
    SDL_GL_SwapWindow(s_Window);
    s_IsShownNew = 0;
}

// Starting

static SDL_FunctionPointer FindFunction(const char *name)
{
    char extension[64];
    SDL_FunctionPointer function = SDL_GL_GetProcAddress(name);
    // Drawing into textures came as an extension first.
    if (!function) {
        SDL_snprintf(extension, sizeof(extension), "%sEXT", name);
        function = SDL_GL_GetProcAddress(extension);
    }
    if (!function)
        SDL_SetError("%s is missing", name);
    return function;
}

static int LoadFunctions(void)
{
#define LOAD(result, name, arguments) \
    if (!(gl##name##_ = (result(APIENTRY *) arguments)FindFunction("gl" #name))) \
        return 0;
    GL_FUNCTIONS(LOAD)
    return 1;
}

static GLuint MakeShader(GLenum stage, const char *text)
{
    const char *texts[2] = {"#version 120\n", text};
    const GLuint shader = glCreateShader_(stage);
    GLint isFine = 0;
    glShaderSource_(shader, 2, texts, 0);
    glCompileShader_(shader);
    glGetShaderiv_(shader, GL_COMPILE_STATUS, &isFine);
    if (!isFine) {
        char log[512] = "";
        glGetShaderInfoLog_(shader, sizeof(log), 0, log);
        SDL_SetError("shader: %s", log);
    }
    return isFine ? shader : 0;
}

static int LinkProgram(GLuint program)
{
    GLint isFine = 0;
    glLinkProgram_(program);
    glGetProgramiv_(program, GL_LINK_STATUS, &isFine);
    if (!isFine) {
        char log[512] = "";
        glGetProgramInfoLog_(program, sizeof(log), 0, log);
        SDL_SetError("shaders: %s", log);
    }
    return isFine;
}

static int MakeProgram(void)
{
    static const struct {
        GLint count;
        GLenum type;
        size_t offset;
    } attributes[ATTRIBUTE_COUNT] = {
        {3, GL_FLOAT, offsetof(GraphicsVertex, x)},
        {3, GL_FLOAT, offsetof(GraphicsVertex, u)},
        {1, GL_FLOAT, offsetof(GraphicsVertex, fog)},
        {4, GL_UNSIGNED_BYTE, offsetof(GraphicsVertex, color)},
        {4, GL_UNSIGNED_BYTE, offsetof(GraphicsVertex, specular)},
    };
    const GLuint vertexShader = MakeShader(GL_VERTEX_SHADER, s_VertexGlsl);
    const GLuint pixelShader = MakeShader(GL_FRAGMENT_SHADER, s_PixelGlsl);
    const GLuint program = glCreateProgram_();
    int i;
    if (!vertexShader || !pixelShader)
        return 0;
    glAttachShader_(program, vertexShader);
    glAttachShader_(program, pixelShader);
    for (i = 0; i < ATTRIBUTE_COUNT; i++) {
        char name[24];
        SDL_snprintf(name, sizeof(name), "in_var_TEXCOORD%d", i);
        glBindAttribLocation_(program, i, name);
    }
    if (!LinkProgram(program))
        return 0;
    glUseProgram_(program);
    s_Program = program;
    s_PlacePlace = glGetUniformLocation_(program, "u_Place");
    s_ShadePlace = glGetUniformLocation_(program, "u_Shade");
    glGenBuffers_(1, &s_VertexBuffer);
    glBindBuffer_(GL_ARRAY_BUFFER, s_VertexBuffer);
    for (i = 0; i < ATTRIBUTE_COUNT; i++) {
        glEnableVertexAttribArray_(i);
        glVertexAttribPointer_(i, attributes[i].count, attributes[i].type, attributes[i].type == GL_UNSIGNED_BYTE,
            sizeof(GraphicsVertex), (const void *)attributes[i].offset);
    }
    glActiveTexture_(GL_TEXTURE0);
    glPixelStorei_(GL_UNPACK_ALIGNMENT, 4);
    glPixelStorei_(GL_PACK_ALIGNMENT, 4);
    return 1;
}

static void Close(void)
{
    if (s_Context)
        SDL_GL_DestroyContext(s_Context);
    if (s_Window && s_IsTest)
        SDL_DestroyWindow(s_Window);
    s_Context = 0;
    s_Window = 0;
}

// Only windows made for OpenGL can be used, so another one takes the old one's place.
static SDL_Window *ReplaceWindow(SDL_Window *old)
{
    int width, height, x, y;
    SDL_Window *window;
    SDL_GetWindowSize(old, &width, &height);
    SDL_GetWindowPosition(old, &x, &y);
    window = SDL_CreateWindow(SDL_GetWindowTitle(old), width, height, SDL_WINDOW_OPENGL | WINDOW_FLAGS);
    if (window) {
        SDL_SetWindowPosition(window, x, y);
        SDL_DestroyWindow(old);
    }
    return window;
}

static const GraphicsDevice *Open(SDL_Window **window, const char *driver, int savesPower, int *mostScale)
{
    static GraphicsDevice device = {"opengl", NewImage, FreeImage, FillImage, Play, Show, GraphicsSdl_GetScale, 0};
    GLint most = 0;
    (void)driver;
    (void)savesPower;
    s_IsTest = !window;
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 0);
    s_Window = window ? ReplaceWindow(*window) : SDL_CreateWindow("test", 64, 64, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
    if (window && s_Window)
        *window = s_Window;
    if (s_Window)
        s_Context = SDL_GL_CreateContext(s_Window);
    if (!s_Context || !LoadFunctions() || !MakeProgram()) {
        SDL_Log("opengl: %s", SDL_GetError());
        Close();
        return 0;
    }
    SDL_Log("graphics card: opengl %s, %s", glGetString_(GL_VERSION), glGetString_(GL_RENDERER));
    glGetIntegerv_(GL_MAX_TEXTURE_SIZE, &most);
    *mostScale = SDL_clamp(*mostScale, 1, SDL_max(most / SCREEN_STRIDE, 1));
    if (SDL_GL_ExtensionSupported("GL_EXT_texture_filter_anisotropic"))
        glGetIntegerv_(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &s_MostAnisotropy);
    if (SDL_GL_ExtensionSupported("GL_ARB_texture_float"))
        device.enlarge = EnlargeImage;
    SDL_GL_SetSwapInterval(1);
    if (s_IsTest)
        SDL_GL_MakeCurrent(s_Window, 0);
    return &device;
}

const GraphicsBackend g_GlBackend = {Open, Close, Update, ReadShown};
