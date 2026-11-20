#ifndef REMAKE2D_SCENE_
#define REMAKE2D_SCENE_

#include <remake2d/span.hpp>
#include <remake2d/actor.hpp>
#include <remake2d/string.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/private/layer.hpp>

#include <map>
#include <span>
#include <vector>
#include <string>
#include <functional>

namespace rmk {

class Scene : public Trackable {

public:
    using Frame = std::function<void(void)>;

private:
    std::multimap<i16, Tracker<Actor>>      m_actors_map;
    std::multimap<i16, Frame>               m_layers_map;
    mutable std::vector<Tracker<Actor>>     m_actors_cache;
    mutable std::vector<Frame>              m_layers_cache;
    Frame                                   m_main;
    mutable bool                            m_cache_dirty{true};
    bool                                    m_is_active{true};

public:
    Scene(void)                        = default;
    Scene(const Scene&)                = delete;
    Scene(Scene&&) noexcept            = default;
    Scene& operator=(const Scene&)     = delete;
    Scene& operator=(Scene&&) noexcept = default;

public:
    void update(void) const;
    void remove(Actor&);
    void add(Actor&, i16 = 0);
    void execute(const Frame&);
    void add(const Frame&, i16 = 0);

public:
    void setLayerActive(i16, bool);
    void active(bool)         noexcept;
    bool active(void)   const noexcept;
    void setActorActive(Actor&, bool);

private:
    void _rebuildCache(void) const;
};


class Act : public Trackable {

private:
    std::map<std::string, std::vector<std::string>> m_links;
    std::map<std::string, Tracker<Scene>>           m_scenes;
    std::vector<std::string>                        m_focused_tags;
    mutable std::vector<Tracker<Scene>>             m_focused_cache;
    mutable bool                                    m_focus_dirty{true};

public:
    Act(void)                    = default;
    Act(Act&&)                   = default;
    Act(const Act&)              = delete;
    Act& operator=(Act&&)        = default;
    Act& operator=(const Act&)   = delete;

public:
    void focus(ssv);
    void add(ssv, Scene&);
    void link(ssv, sav<ssv>);

public:
    void update(void)                const;
    void updates(void)               const;
    void update(ssv)    const;

public:
    Tracker<Scene>       scene(ssv);
    const Tracker<Scene> scene(ssv) const;

private:
    void _rebuildFocusCache(void) const;
    std::vector<std::string> _resolveTag(ssv) const;
};

} // namespace rmk

#endif