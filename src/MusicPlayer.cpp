#include "MusicPlayer.h"

MusicPlayer::MusicPlayer(Buzzer& bgmBuzzer, Buzzer& sfxBuzzer)
    : _bgm(bgmBuzzer), _sfx(sfxBuzzer), 
      _bgmMldy(nullptr), _bgmLen(0), _bgmIdx(0), _bgmNoteStart(0), _bgmPlaying(false), _bgmLoop(false),
      _sfxMldy(nullptr), _sfxLen(0), _sfxIdx(0), _sfxNoteStart(0), _sfxPlaying(false) {
}

void MusicPlayer::begin() {
    _bgm.begin();
    _sfx.begin();
}

void MusicPlayer::playMusic(const Note* melody, size_t length, bool loop) {
    if (length == 0 || melody == nullptr) return;
    
    _bgmMldy = melody;
    _bgmLen = length;
    _bgmIdx = 0;
    _bgmLoop = loop;
    _bgmPlaying = true;
    _bgmNoteStart = HAL_GetTick();
    
    _bgm.setFrequency(_bgmMldy[0].freq);
}

void MusicPlayer::stopMusic() {
    _bgmPlaying = false;
    _bgm.stop();
}

void MusicPlayer::playSFX(const Note* sfx, size_t length) {
    if (length == 0 || sfx == nullptr) return;

    _sfxMldy = sfx;
    _sfxLen = length;
    _sfxIdx = 0;
    _sfxPlaying = true;
    _sfxNoteStart = HAL_GetTick();
    
    _sfx.setFrequency(_sfxMldy[0].freq);
}

void MusicPlayer::update() {
    uint32_t now = HAL_GetTick();

    // -- Update Background Music --
    if (_bgmPlaying) {
        if ((now - _bgmNoteStart) >= _bgmMldy[_bgmIdx].dur) {
            _bgmIdx++;
            if (_bgmIdx >= _bgmLen) {
                if (_bgmLoop) {
                    _bgmIdx = 0;
                } else {
                    _bgmPlaying = false;
                    _bgm.stop();
                }
            }
            if (_bgmPlaying) {
                _bgmNoteStart = now;
                _bgm.setFrequency(_bgmMldy[_bgmIdx].freq);
            }
        }
    }

    // -- Update Sound Effect --
    if (_sfxPlaying) {
        if ((now - _sfxNoteStart) >= _sfxMldy[_sfxIdx].dur) {
            _sfxIdx++;
            if (_sfxIdx >= _sfxLen) {
                _sfxPlaying = false;
                _sfx.stop();
            } else {
                _sfxNoteStart = now;
                _sfx.setFrequency(_sfxMldy[_sfxIdx].freq);
            }
        }
    }
}
