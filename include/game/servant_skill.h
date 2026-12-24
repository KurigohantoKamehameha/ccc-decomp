#ifndef GAME_SERVANT_SKILL_H
#define GAME_SERVANT_SKILL_H

typedef struct SkillEntry {
    short id;
    short requirement;
    short first;
    short second;
    short third;
} SkillEntry;

typedef struct SkillTable {
    SkillEntry primary[10];
    SkillEntry secondary[6];
    int reserved;
    short special;
} SkillTable;

#endif
