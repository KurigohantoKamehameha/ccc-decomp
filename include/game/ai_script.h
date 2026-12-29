#ifndef GAME_AI_SCRIPT_H
#define GAME_AI_SCRIPT_H

// First word of a command in the list that Actor_RunAiScript works through.
enum AiCommand {
    AI_COMMAND_IF = 0,
    AI_COMMAND_SET = 1,
    AI_COMMAND_END = 3,
    AI_COMMAND_SET_FLAG = 4,
    AI_COMMAND_SAY_RANDOM = 8,
    AI_COMMAND_SAY_RANDOM_ONCE = 9,
    AI_COMMAND_CLEAR_LOG = 10,
    AI_COMMAND_SET_TIMER = 11,
    AI_COMMAND_SET_RANDOM_TIMER = 12,
    AI_COMMAND_SAY_RANDOM_PAIR = 13,
    AI_COMMAND_SAY_BY_SERVANT_ONCE = 14,
    AI_COMMAND_SAY_BY_SERVANT = 15,
    AI_COMMAND_JUMP_IF = 16,
    AI_COMMAND_SAY_RANDOM_ONCE_IF = 17,
    AI_COMMAND_RUN_SUB_SCRIPT = 18,
    AI_COMMAND_SAY_ALL_ONCE = 19,
    AI_COMMAND_CHASE_FOE_ONCE = 20,
    AI_COMMAND_SET_GOAL = 21
};

// Conditions from here on are tested on the master of the other side.
enum { AICOND_ON_FOE = 200 };

// What an actor can be after (Actor::aiGoal); the goals from CHASE_FOE to 7 need a foe that can be seen.
enum AiGoal {
    AI_GOAL_PICK = -1,
    AI_GOAL_HUNT_ENEMIES = 0,
    AI_GOAL_COLLECT_TREASURE = 1,
    AI_GOAL_CHASE_FOE = 3
};

// A line is four words; text and voice are offsets into the script, speaker -1 says nothing.
enum AiLineField {
    AI_LINE_SPEAKER,
    AI_LINE_TEXT,
    AI_LINE_TIME,
    AI_LINE_VOICE,
    AI_LINE_SIZE
};

#endif
