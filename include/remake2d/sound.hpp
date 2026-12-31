#ifndef REMAKE2D_SOUND_
#define REMAKE2D_SOUND_

#include <remake2d/signal.hpp>
#include <remake2d/string.hpp>
#include <remake2d/tracker.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/config/resource.hpp>

#include <queue>
#include <array>
#include <atomic>
#include <memory>

namespace rmk {

void _pollSound(void) noexcept;

class Sound : public Trackable {

protected:
    u8      m_volume{64};
    i8      m_loops_remaining{0};
    bool    m_is_playing{false};

public:
    Signal<> onFinish;
    Signal<> onRepeat;

protected:
    Sound(void) = default;

public:
    Sound(const Sound&)                 = default;
    Sound(Sound&&) noexcept             = default;
    Sound& operator=(const Sound&)      = default;
    Sound& operator=(Sound&&) noexcept  = default;

public:
    i8 playFor(void) const noexcept;
    u8 volume(void)  const noexcept;

public:
    virtual void play(i8 = 0) = 0;
    virtual void stop(void)   = 0;
    virtual void pause(void)  = 0;
    virtual void resume(void) = 0;
    virtual void volume(u8) noexcept = 0;

public:
    virtual ~Sound(void) = default;

private:
    friend class System;
};

class Music : public Sound {
private:
    MUS    m_music;
    bool   m_manual_loop{false};

private:
    inline static UnsafeTracker<Music> m_current_music;
    inline static std::atomic<bool>    m_finished{false};

public:
    Music(ssv, u8 = 64);
    Music(void)                        = delete;
    Music(const Music&)                = default;
    Music(Music&&) noexcept            = default;
    Music& operator=(const Music&)     = default;
    Music& operator=(Music&&) noexcept = default;

public:
    void play(i8 = 0)        override;
    void stop(void)          override;
    void pause(void)         override;
    void resume(void)        override;
    void volume(u8) noexcept override;

public:
    ~Music(void) override;

private:
    friend class System;
    friend void _hookMusicFinished(void);
    friend void _pollSound(void) noexcept;
};

class SFX : public Sound {
private:
    CHK       m_sfx;
    u32       m_channel{0};

private:
    inline static std::queue<u32>                                     m_free_channels;
    inline static std::array<UnsafeTracker<SFX>, (usize)channel::max> m_channel_owners;
    inline static std::array<std::atomic<bool>, (usize)channel::max>  m_finished{};
    inline static std::array<i8, (usize)channel::max>                 m_channel_loops{};
    inline static std::array<bool, (usize)channel::max>               m_channel_manual{};

public:
    SFX(ssv, u8 = 64);
    SFX(void)                      = delete;
    SFX(const SFX&)                = default;
    SFX(SFX&&) noexcept            = default;
    SFX& operator=(const SFX&)     = default;
    SFX& operator=(SFX&&) noexcept = default;

public:
    void stopAll(void);

public:
    void play(i8 = 0)        override;
    void stop(void)          override;
    void pause(void)         override;
    void resume(void)        override;
    void volume(u8) noexcept override;

public:
    ~SFX(void) override;

private:
    bool _owns(u32)       noexcept;
    void _refresh(void)   noexcept;
    static void _release(u32);

private:
    friend class System;
    friend void _channelFinished(int);
    friend void _pollSound(void) noexcept;
    friend void config::sound::initQueue(void) noexcept;
};

enum class volume : u8 {
    min = 0,
    max = 128
};

} // namespace rmk
#endif