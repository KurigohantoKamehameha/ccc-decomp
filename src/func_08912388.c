void Sound_StopNote(int, int);
void func_08912388(int unused, int id, int fade)
{
    if (id) Sound_StopNote(id, fade);
}
