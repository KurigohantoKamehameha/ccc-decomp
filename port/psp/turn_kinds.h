// What the files that know the layouts share
#ifndef PORT_TURN_KINDS_H
#define PORT_TURN_KINDS_H

#include <stdint.h>

// TURN_CHECK builds this on any machine, for tools/check_turn.c.
#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__ || defined(TURN_CHECK)
#define TURNS_FILES 1
#endif

// What is known of a byte
enum {
    TURN_UNKNOWN,
    TURN_NUMBER,
    TURN_BYTES
};

typedef struct TurnFile {
    const char *name;
    uint8_t *data;
    uint8_t *known;
    int size;
    int wrong;
} TurnFile;

typedef void (*TurnKind)(TurnFile *);

// The value of a number, whether it is turned already or not
uint32_t Turn_Get4(const TurnFile *file, int at);
int Turn_Get2(const TurnFile *file, int at);
// Numbers that are turned already stay as they are.
void Turn_Words(TurnFile *file, int at, int count);
void Turn_Halves(TurnFile *file, int at, int count);
void Turn_Bytes(TurnFile *file, int at, int count);
// Every word from here to there of which nothing is known yet
void Turn_Rest(TurnFile *file, int at, int end);
// A word with the distance from itself. Gives the place, or 0.
int Turn_Pointer(TurnFile *file, int at);
int Turn_HasExtension(const char *name, const char *extension);
void Turn_Part(const char *name, TurnKind kind, TurnFile *whole, int at, int size);

#ifdef TURN_CHECK
void Turn_CheckPart(TurnFile *file);
void Turn_Check(const TurnFile *file);
#endif

void Turn_Texture(TurnFile *file);
void Turn_TextureAt(TurnFile *file, int at);
void Turn_Model(TurnFile *file);
void Turn_Motion(TurnFile *file);
void Turn_LayoutMotion(TurnFile *file);
void Turn_UvAnim(TurnFile *file);
void Turn_ColorAnim(TurnFile *file);
void Turn_MaterialAnim(TurnFile *file);
void Turn_Camera(TurnFile *file);
void Turn_AnimArchive(TurnFile *file);
void Turn_EffectPack(TurnFile *file);
void Turn_SoundHead(TurnFile *file);
void Turn_FieldMesh(TurnFile *file);
void Turn_Design(TurnFile *file);
void Turn_Routes(TurnFile *file);
void Turn_Table(TurnFile *file);
void Turn_Script(TurnFile *file);
void Turn_AllWords(TurnFile *file);
void Turn_AllHalves(TurnFile *file);
void Turn_AllBytes(TurnFile *file);

#endif
