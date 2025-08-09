#include "../Utilities/AudioPlayer.h"

#include <Windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

void AudioPlayer::PlayAudio(const char* audioPath, const bool async)
{
    if (async) PlaySound(TEXT(audioPath), nullptr, SND_FILENAME | SND_ASYNC);
    else PlaySound(TEXT(audioPath), nullptr, SND_FILENAME | SND_SYNC);

}
