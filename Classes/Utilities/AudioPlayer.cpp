#include "../Utilities/AudioPlayer.h"

#include <Windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

void AudioPlayer::PlayAudio(const char* audioPath)
{
    PlaySound(TEXT(audioPath), nullptr, SND_FILENAME | SND_SYNC);
}
