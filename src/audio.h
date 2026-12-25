// All sound is synthesised at start-up, so there are no audio files to ship. Ambience is room tone, rain-free street noise and soft typing; there is no music.
#pragma once
#include "base.h"
enum Sfx { SND_CLICK, SND_CASH, SND_STEP, SND_STEP_OUT, SND_CHIME, SND_SPRAY, SND_PICKUP, SND_PLACE, SND_INSTALL, SND_LEVEL, SND_ERROR, SND_BOOT, SND_DUST, SND_KEYS, SND_CAR, SND_COUNT };
struct Audio { bool init(); void shutdown(); void play(Sfx s, float vol = 1, float pan = 0, float pitch = 1); void ambience(float room, float street, float night, float fans); float master = .8f; };
extern Audio gAudio;
