extern "C" int func_08806C80(int, int); extern "C" int func_08806CD0(int, int);
extern "C" int DungeonMenu_IsItemBlocked(int z, int a, int b){ if (func_08806C80(a, b)) return 1; if (func_08806CD0(a, b)) return 1; return 0; }
