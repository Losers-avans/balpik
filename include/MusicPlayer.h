#pragma once
#include "Buzzer.h"
#include <stddef.h>

struct Note {
    uint32_t freq; // frequency in Hz (0 = rest/silence)
    uint32_t dur;  // duration in ms
};

class MusicPlayer {
public:
    MusicPlayer(Buzzer& bgmBuzzer, Buzzer& sfxBuzzer);

    void begin();

    // Start playing background music. Non-blocking.
    void playMusic(const Note* melody, size_t length, bool loop = true);
    
    // Stop background music
    void stopMusic();

    // Start playing a sound effect. Interrupts any currently playing SFX. Non-blocking.
    void playSFX(const Note* sfx, size_t length);

    // Call this continuously in your main loop
    void update();

private:
    Buzzer& _bgm;
    Buzzer& _sfx;

    const Note* _bgmMldy;
    size_t _bgmLen;
    size_t _bgmIdx;
    uint32_t _bgmNoteStart;
    bool _bgmPlaying;
    bool _bgmLoop;

    const Note* _sfxMldy;
    size_t _sfxLen;
    size_t _sfxIdx;
    uint32_t _sfxNoteStart;
    bool _sfxPlaying;
};
