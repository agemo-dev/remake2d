#include <remake2d/sound.hpp>
#include <remake2d/private/nil.hpp>
#include <remake2d/config/config.hpp>

#include <SDL2/SDL_mixer.h>

#include <string>
#include <stdlib.h>
#include <algorithm>
#include <filesystem>

namespace rmk {

u8 Sound::volume(void) const noexcept {
    return m_volume;
}

i8 Sound::playFor(void) const noexcept {
    return m_loops_remaining;
}

Music::Music(ssv path, u8 vol) {
    std::string temp(path);
    m_music.data = Mix_LoadMUS(temp.c_str());

    if(!m_music.data) rmk_dynamicAssert(rmk::SoundError, (std::string(error::sound::sound_no_load) + " : " + Mix_GetError()));
    m_is_playing = false;
    volume(vol);
}

void Music::volume(u8 level) noexcept {
    m_volume = std::min(level, (u8)rmk::volume::max);
    if(m_is_playing) Mix_VolumeMusic(m_volume);
}

void Music::play(i8 loop) {
    if(m_current_music && m_current_music != tracker()) m_current_music->stop();

    m_current_music = tracker();
    Mix_HaltMusic();
    m_finished.store(false, std::memory_order_relaxed);

    m_loops_remaining = loop < 0 ? (i8)-1 : loop;
    m_manual_loop = loop != 0 && onRepeat.count() > 0;
    Mix_PlayMusic(m_music.data, m_manual_loop ? 1 : (loop < 0 ? -1 : (int)loop + 1));
    Mix_VolumeMusic(m_volume);
    m_is_playing = true;
}

void Music::stop(void) {
    if(!m_is_playing) return;
    m_is_playing = false;
    m_loops_remaining = 0;

    if (m_current_music != tracker()) return;
    Mix_HaltMusic();
    m_finished.store(false, std::memory_order_relaxed);
    m_current_music = nil;
}

void Music::pause(void) {
    if(m_is_playing && m_current_music == tracker()) Mix_PauseMusic();
}

void Music::resume(void) {
    if(m_is_playing && m_current_music == tracker()) Mix_ResumeMusic();
}

Music::~Music(void) {
    stop();
}

SFX::SFX(ssv path, u8 vol) {
    m_is_playing = false;
    std::string temp(path);
    config::sound::initQueue();
    m_sfx.data = Mix_LoadWAV(temp.c_str());

    if(!m_sfx.data) rmk_dynamicAssert(rmk::SoundError, (std::string(error::sound::sound_no_load) + " : " + Mix_GetError()));
    volume(vol);
}

bool SFX::_owns(u32 ch) noexcept {
    return m_channel_owners[ch] == tracker();
}

void SFX::_release(u32 ch) {
    m_channel_owners[ch] = nil;
    m_free_channels.push(ch);
}

void SFX::_refresh(void) noexcept {
    for (u32 i = 0; i < (u32)m_channel_owners.size(); i++) {
        if (_owns(i)) {
            m_channel = i;
            return;
        }
    }
    m_is_playing = false;
}

void SFX::volume(u8 level) noexcept {
    m_volume = std::min(level, (u8)rmk::volume::max);
    if(m_is_playing && _owns(m_channel)) Mix_Volume((int)m_channel, m_volume);
}

void SFX::play(i8 loop) {
    if(m_free_channels.empty()) return;
    m_channel = m_free_channels.front();
    m_free_channels.pop();

    const bool manual = loop != 0 && onRepeat.count() > 0;
    m_loops_remaining             = loop < 0 ? (i8)-1 : loop;
    m_channel_loops[m_channel]    = m_loops_remaining;
    m_channel_manual[m_channel]   = manual;
    m_channel_owners[m_channel]   = tracker();
    m_finished[m_channel].store(false, std::memory_order_relaxed);

    Mix_Volume((int)m_channel, m_volume);
    Mix_PlayChannel((int)m_channel, m_sfx.data, manual ? 0 : (loop < 0 ? -1 : (int)loop));
    m_is_playing = true;
}

void SFX::stop(void) {
    if (!m_is_playing || !_owns(m_channel)) return;
    Mix_HaltChannel((int)m_channel);
    m_finished[m_channel].store(false, std::memory_order_relaxed);
    _release(m_channel);
    _refresh();
}

void SFX::stopAll(void) {
    for (u32 i = 0; i < (u32)m_channel_owners.size(); i++) {
        if (!_owns(i)) continue;
        Mix_HaltChannel((int)i);
        m_finished[i].store(false, std::memory_order_relaxed);
        _release(i);
    }
    m_is_playing = false;
}

void SFX::pause(void) {
    if(m_is_playing && _owns(m_channel)) Mix_Pause((int)m_channel);
}

void SFX::resume(void) {
    if(m_is_playing && _owns(m_channel)) Mix_Resume((int)m_channel);
}

SFX::~SFX(void) {
    stopAll();
}

} //namespace rmk