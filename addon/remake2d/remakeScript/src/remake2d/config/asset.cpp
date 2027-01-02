#include <remake2d/script.hpp>
#include <remake2d/all/assets.hpp>
#include <remake2d/config/otracker.hpp>

namespace rmk {

void SolStateConfig::initLuaAsset(void) noexcept {

    script._registerEngineType<TextureBase>("TextureBase", [](SolState::Type& ut) {
        ut["move"]       = &TextureBase::move;
        ut["rotate"]     = &TextureBase::rotate;
        ut["resize"]     = &TextureBase::resize;
        ut["scale"]      = &TextureBase::scale;
        ut["translate"]  = &TextureBase::translate;
        ut["transform"]  = &TextureBase::transform;
        ut["flipX"]      = &TextureBase::flipX;
        ut["flipY"]      = &TextureBase::flipY;
        ut["isFlippedX"] = &TextureBase::isFlippedX;
        ut["isFlippedY"] = &TextureBase::isFlippedY;
        ut["clipped"]    = &TextureBase::clipped;
        ut["unclip"]     = &TextureBase::unclip;
        ut["center"]     = &TextureBase::center;
        ut["size"]       = &TextureBase::size;
        ut["realSize"]   = &TextureBase::realSize;
        ut["shape"]      = [](const TextureBase& t) { return &t.shape(); };
        ut["clip"]       = sol::overload(
            [](TextureBase& self) -> Area  { return self.clip(); },
            [](TextureBase& self, Area& a) { return self.clip(a); }
        );
        ut["hasIntersected"] = sol::overload(
            [](const TextureBase& self, const Geometry& g)    -> bool { return self.hasIntersected(g); },
            [](const TextureBase& self, const TextureBase& o) -> bool { return self.hasIntersected(o); }
        );
    }, type::base<Printable, Trackable>);

    script._registerEngineType<Sprite, Sprite(ssv, Rectangle)>("Sprite", nullptr, type::base<TextureBase, Printable, Trackable>);

    script._registerEngineType<Animation, Animation(ssv, Rectangle, u8, Dim2d), Animation(ssv, Rectangle, u8, Dim2d, Vec2d), Animation(ssv, Rectangle, u8, Dim2d, Vec2d, u8)>("Animation", [](SolState::Type& ut) {
        ut["play"]      = sol::overload(
            [](Animation& a)                  { a.play(); },
            [](Animation& a, i8 loop)         { a.play(loop); },
            [](Animation& a, i8 loop, u8 fps) { a.play(loop, fps); }
        );
        ut["pause"]     = &Animation::pause;
        ut["resume"]    = &Animation::resume;
        ut["stop"]      = &Animation::stop;
        ut["paused"]    = &Animation::paused;
        ut["isPlaying"] = &Animation::isPlaying;
    }, type::base<Sprite, TextureBase, Printable, Trackable>,
        "onFinish" , &Animation::onFinish,
        "onRepeat" , &Animation::onRepeat
    );

    script._registerEngineType<Text, Text(ssv, Vec2d)>("Text", [](SolState::Type& ut) {
        ut["write"]           = &Text::write;
        ut["append"]       = sol::overload(
            [](Text& self, fmt f) { self.append(f); },
            [](Text& self, ssv s) { self.append(s); }
        );
        ut["clear"]          = &Text::clear;
        ut["anchorX"]         = &Text::anchorX;
        ut["anchorY"]         = &Text::anchorY;
        ut["text"]            = &Text::text;
        ut["maxLength"]     = sol::overload(
            [](Text& self)        { return self.maxLength(); },
            [](Text& self, u16 l) { self.maxLength(l); }
        );
    }, type::base<TextureBase, Printable, Trackable>);

    script._registerEngineType<DataFile, DataFile(ssv)>("DataFile", [](SolState::Type& ut) {
        ut["save"]   = sol::overload(
            [](DataFile& df, const Data& d)    { df.save(d); },
            [](DataFile& df, const Savable& d) { df.save(d); }
        );
        ut["load"]   = sol::overload(
            [](DataFile& df, Data& d)    { df.load(d); },
            [](DataFile& df, Savable& d) { df.load(d); }
        );
        ut["path"]   = &DataFile::path;
        ut["name"]   = &DataFile::name;
        ut["exist"]  = &DataFile::exist;
        ut["remove"] = &DataFile::remove;
    });

    script._registerEngineType<Script, Script(ssv)>("Script", [](SolState::Type& ut) {
        ut["update"]    = &Script::update;
        ut["get"]       = [](Script& s, ssv id, sol::this_state ts) -> sol::object {
            sol::state_view lua(ts);
            try {
                return sol::make_object(lua, s.get<sol::object>(id));
            } catch(...) {
                return sol::lua_nil;
            }
        };
    }, type::base<>,
        "onFileChanged" , &Script::onFileChanged
    );

    script._registerEngineType<Sound>("Sound", [](SolState::Type& ut) {
        ut["play"]     = sol::overload(
            [](Sound& self)         { self.play(); },
            [](Sound& self, i8 l)   { self.play(l); }
        );
        ut["stop"]     = &Sound::stop;
        ut["pause"]    = &Sound::pause;
        ut["resume"]   = &Sound::resume;
        ut["volume"]   = sol::overload(
            [](Sound& self)       { return self.volume(); },
            [](Sound& self, u8 v) { self.volume(v);       }
        );
        ut["playFor"]  = &Sound::playFor;
    }, type::base<Trackable>,
        "onFinish" , &Sound::onFinish,
        "onRepeat" , &Sound::onRepeat
    );

    script._registerEngineType<Music, Music(ssv), Music(ssv, u8)>("Music", nullptr, type::base<Sound, Trackable>);

    script._registerEngineType<SFX, SFX(ssv), SFX(ssv, u8)>("SFX", [](SolState::Type& ut) {
        ut["stopAll"] = &SFX::stopAll;
    }, type::base<Sound, Trackable>);
}

} // namespace rmk