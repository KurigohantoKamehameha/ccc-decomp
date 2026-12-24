extern "C" {
void Sound_StopNote(int, int);

void Sound_ReleaseSe(int unused, int id, int fade)
{
    if (id)
        Sound_StopNote(id, fade);
}
}
