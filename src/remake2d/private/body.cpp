#include <remake2d/physic.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/math.hpp>

#include <atomic>
#include <algorithm>

namespace rmk {

u64 PhysicBody::_nextId(void) {
    static std::atomic<umax> counter {1};
    return counter.fetch_add(1, std::memory_order_relaxed);
}

PhysicBody::PhysicBody(void) = default;

PhysicBody::PhysicBody(const Geometry& shape) : m_needs_sync(true), m_id(_nextId()) {
    u8           n      = shape.pointCount();
    const Vec2d* pts    = shape.data();
    Vec2d        center = shape.center();

    m_shape_cache.center    = center;
    m_shape_cache.is_circle = (n >= 36);

    if (m_shape_cache.is_circle) {
        m_shape_cache.radius = shape.size().w / 2.0f;
    } else {
        m_shape_cache.points.assign(pts, pts + n);
    }

    m_tracker = std::make_unique<Tracker<PhysicBody>>(tracker());
}

PhysicBody::PhysicBody(const PhysicBody& other)
    : Followable(other)
    , m_type_id(other.m_type_id)
    , m_shape_cache(other.m_shape_cache)
    , m_animations(other.m_animations)
    , m_focused_anim(other.m_focused_anim)
    , m_tag(other.m_tag)
    , m_solid(other.m_solid)
    , m_needs_sync(true)
    , m_id(_nextId())
    , m_current_angle(other.m_current_angle)
{
    if (!m_tracker) m_tracker = std::make_unique<Tracker<PhysicBody>>(tracker());
}

PhysicBody& PhysicBody::operator=(const PhysicBody& other) {
    if (this != &other) {
        _detachFromWorld();
        m_type_id        = other.m_type_id;
        m_shape_cache    = other.m_shape_cache;
        m_animations     = other.m_animations;
        m_focused_anim   = other.m_focused_anim;
        m_tag            = other.m_tag;
        m_solid          = other.m_solid;
        m_needs_sync     = true;
        m_vertices_dirty = true;
        m_current_angle  = other.m_current_angle;
        if (!m_tracker) m_tracker = std::make_unique<Tracker<PhysicBody>>(tracker());
    }
    return *this;
}

PhysicBody::PhysicBody(PhysicBody&& other) noexcept
    : Followable(std::move(other))
    , m_body(other.m_body)
    , m_shape_id(other.m_shape_id)
    , m_type_id(other.m_type_id)
    , m_shape_cache(std::move(other.m_shape_cache))
    , m_vertices_dirty(other.m_vertices_dirty)
    , m_animations(std::move(other.m_animations))
    , m_focused_anim(std::move(other.m_focused_anim))
    , m_tag(std::move(other.m_tag))
    , m_solid(other.m_solid)
    , m_needs_sync(other.m_needs_sync)
    , m_id(other.m_id)
    , m_cached_velocity(other.m_cached_velocity)
    , m_current_angle(other.m_current_angle)
    , m_tracker(std::move(other.m_tracker))
{
    onContact      = std::move(other.onContact);
    onContactEnd   = std::move(other.onContactEnd);
    onContactStart = std::move(other.onContactStart);

    other.m_body      = b2_nullBodyId;
    other.m_shape_id  = b2_nullShapeId;
    other.m_id        = 0;
    other.m_current_angle = 0.0f;
}

PhysicBody& PhysicBody::operator=(PhysicBody&& other) noexcept {
    if (this != &other) {
        _detachFromWorld();

        Followable::operator=(std::move(other));

        m_type_id         = other.m_type_id;
        m_body            = other.m_body;
        m_shape_id        = other.m_shape_id;
        m_shape_cache     = std::move(other.m_shape_cache);
        m_vertices_dirty  = other.m_vertices_dirty;
        m_animations      = std::move(other.m_animations);
        m_focused_anim    = std::move(other.m_focused_anim);
        m_tag             = std::move(other.m_tag);
        m_solid           = other.m_solid;
        m_needs_sync      = other.m_needs_sync;
        m_id              = other.m_id;
        m_cached_velocity = other.m_cached_velocity;
        m_current_angle   = other.m_current_angle;
        m_tracker         = std::move(other.m_tracker);

        onContact      = std::move(other.onContact);
        onContactEnd   = std::move(other.onContactEnd);
        onContactStart = std::move(other.onContactStart);

        other.m_body     = b2_nullBodyId;
        other.m_shape_id = b2_nullShapeId;
        other.m_id       = 0;
        other.m_current_angle = 0.0f;
    }
    return *this;
}

void PhysicBody::tag(ssv t)               noexcept { m_tag = t.string(); }
std::string PhysicBody::tag(void)   const noexcept { return m_tag; }
u64 PhysicBody::ID(void)            const noexcept { return m_id; }
Vec2d PhysicBody::center(void)      const noexcept { return m_shape_cache.center; }

Dim2d PhysicBody::size(void) const noexcept {
    if (m_shape_cache.is_circle)
        return { m_shape_cache.radius * 2.0f, m_shape_cache.radius * 2.0f };
    if (m_shape_cache.points.empty()) return {0, 0};
    f32 minX = m_shape_cache.points[0].x, maxX = minX;
    f32 minY = m_shape_cache.points[0].y, maxY = minY;
    for (auto& p : m_shape_cache.points) {
        minX = std::min(minX, p.x); maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y); maxY = std::max(maxY, p.y);
    }
    return { maxX - minX, maxY - minY };
}

void PhysicBody::isSolid(bool status) noexcept {
    m_solid = status;
    if (b2Shape_IsValid(m_shape_id))
        b2Shape_EnableSensorEvents(m_shape_id, !status);
}

bool PhysicBody::isSolid(void) const noexcept {
    return m_solid;
}

void PhysicBody::translate(const Vec2d& delta) noexcept {
    transform(delta, 0, {1});
}

void PhysicBody::move(const Vec2d& pos) noexcept {
    translate(pos - center());
}

void PhysicBody::rotate(f32 angle) noexcept {
    transform({0}, angle, {1});
}

void PhysicBody::transform(const Vec2d& delta, f32 angle, const Fact2d& scaling) noexcept {

    f32 cosA = std::cos(angle);
    f32 sinA = std::sin(angle);

    Vec2d center  = m_shape_cache.center;
    Fact2d clrscl = scaling.abs();

    if (clrscl != 1) {
        constexpr f32 minSizeM = 0.01f;
        f32   minPx = std::max(1.0f, minSizeM / physic::pixelToMeter(1.0f));
        Dim2d cur   = size();

        if (clrscl.x < 1.0f && cur.w > 0.0f && cur.w * clrscl.x < minPx) clrscl.x = minPx / cur.w;
        if (clrscl.y < 1.0f && cur.h > 0.0f && cur.h * clrscl.y < minPx) clrscl.y = minPx / cur.h;
    }

    for (auto& p : m_shape_cache.points) {

        // rotation
        auto [ x , y ] = p - center;

        // scaling
        x *= clrscl.x;
        y *= clrscl.y;

        // rotation
        Vec2d rotation = {
            x * cosA - y * sinA,
            x * sinA + y * cosA
        };

        // transformation
        p = center + rotation + delta;
    }

    m_shape_cache.center += delta;
    m_shape_cache.radius *= std::max(clrscl.x, clrscl.y);

    m_current_angle += angle;

    if (b2Body_IsValid(m_body)) {
        b2Rot rot = b2MakeRot(m_current_angle);
        Vec2d pm  = physic::pixelToMeter(m_shape_cache.center);
        b2Body_SetTransform(m_body, { pm.x , pm.y }, rot);
    }

    // rebuilt shape if body must grow
    if (clrscl != 1) _rebuildShape();

    for (auto& [_, anim] : m_animations) anim.transform(delta, angle, scaling);
    m_vertices_dirty = true;
}

void PhysicBody::scale(const Fact2d& scaling) noexcept {
    transform({0}, 0, scaling);
}

void PhysicBody::resize(const Dim2d& newSize) noexcept {
    transform({0}, 0, (Fact2d)(newSize / size()));
}

void PhysicBody::linkAnimation(ssv tag, const Animation& anim) {
    std::string t(tag);
    if (m_animations.empty()) m_focused_anim = t;
    m_animations.emplace(t, anim);
    auto& a = m_animations.at(t);
    a.move(center());
    a.resize(size());
}

Animation& PhysicBody::animation(ssv name) {
    std::string n(name);
    if (n == nil && m_focused_anim != nil) {
        return m_animations.at(m_focused_anim);
    }

    auto it = m_animations.find(n);
    if (it == m_animations.end()) {
        rmk_dynamicAssert(rmk::PhysicError,
            (std::string(error::physic::animation_no_found) + n));
    }
    return it->second;
}

const Animation& PhysicBody::animation(ssv name) const {
    std::string n(name);
    if (n == nil && m_focused_anim != nil) {
        return m_animations.at(m_focused_anim);
    }

    auto it = m_animations.find(n);
    if (it == m_animations.end())
        rmk_dynamicAssert(rmk::PhysicError,
            (std::string(error::physic::animation_no_found) + n));
    return it->second;
}

void PhysicBody::focusAnimation(ssv name) {
    std::string n(name);
    auto it = m_animations.find(n);
    if (it == m_animations.end()) {
        rmk_dynamicAssert(rmk::PhysicError, (std::string(error::physic::animation_no_found) + n));
    }
    m_focused_anim = n;

}

void PhysicBody::_calculateVertices(void) const noexcept {

    if (m_focused_anim != nil) return;

    _draw_cache_.clear();
    _fill_cache_.clear();

    std::vector<Vec2d> contour;
    VertexBatch         batch;
    batch.texture = nullptr;

    if (m_shape_cache.is_circle) {
        constexpr u32 segments = 36;
        Vec2d c = m_shape_cache.center;
        f32   r = m_shape_cache.radius;

        Vec2d prev = { c.x + r, c.y };
        contour.push_back(prev);
        for (u32 i = 1; i <= segments; i++) {
            f32   angle = 2.0f * pi * i / segments;
            Vec2d cur   = { c.x + r * std::cos(angle), c.y + r * std::sin(angle) };
            contour.push_back(cur);
            batch.vertices.push_back(Vertex{ c.x,    c.y,    color() });
            batch.vertices.push_back(Vertex{ prev.x, prev.y, color() });
            batch.vertices.push_back(Vertex{ cur.x,  cur.y,  color() });
            prev = cur;
        }
    } else {
        auto& pts = m_shape_cache.points;
        u32   n   = (u32)pts.size();
        if (n == 0) { m_vertices_dirty = false; is_draw_dirty = true; is_fill_dirty = true; return; }

        for (const auto& pt : pts) contour.push_back(pt);
        contour.push_back(pts[0]);

        for (u32 i = 1; i + 1 < n; i++) {
            batch.vertices.push_back(Vertex{ pts[0].x,   pts[0].y,   color() });
            batch.vertices.push_back(Vertex{ pts[i].x,   pts[i].y,   color() });
            batch.vertices.push_back(Vertex{ pts[i+1].x, pts[i+1].y, color() });
        }
    }

    _draw_cache_.emplace_back(DrawPack{ color(), std::move(contour) });
    _fill_cache_.emplace_back(std::move(batch));

    m_vertices_dirty = false;
    is_draw_dirty    = true;
    is_fill_dirty    = true;
}

void PhysicBody::draw(const Printable& main) const noexcept {
    bool toRoot = (&main == static_cast<const Printable*>(this));

    if (!is_draw_dirty && !toRoot && _draw_id_ >= 0 && _main_id_ == main._mainId()) {
        main._draw_deep_ += _last_point_count_;
        return;
    }
    if (!is_draw_dirty && toRoot) {
        main._draw_deep_ += _last_point_count_;
        return;
    }

    auto& cache     = _draw_cache_;
    auto& mainCache = main._draw_cache_;

    u32  deep        = main._draw_deep_;
    bool isFirstTime = _draw_id_ < 0 || _main_id_ != main._mainId();

    if (!toRoot) {
        main.drawn = true;
        _inheritData(main.color(), main.layer());

        if (_main_id_ != main._mainId()) {
            _main_id_          = main._mainId();
            _draw_id_          = -1;
            _last_point_count_ = 0;
        }

        if (!isFirstTime && deep < (u32)_draw_id_) {
            mainCache.erase(mainCache.begin() + deep, mainCache.begin() + _draw_id_);
        }
    }

    if (is_draw_dirty) {
        _calculateVertices();
    }

    _current_point_count_ = (u32)cache.size();

    if (!toRoot) {
        if (isFirstTime) {
            mainCache.insert(mainCache.begin() + deep, cache.begin(), cache.end());
        } else {
            u32 overlap = std::min(_last_point_count_, _current_point_count_);
            std::copy(
                cache.begin(), cache.begin() + overlap,
                mainCache.begin() + deep
            );

            if (_last_point_count_ < _current_point_count_) {
                mainCache.insert(
                    mainCache.begin() + deep + _last_point_count_,
                    cache.begin() + _last_point_count_, cache.end()
                );
            } else if (_last_point_count_ > _current_point_count_) {
                mainCache.erase(
                    mainCache.begin() + deep + _current_point_count_,
                    mainCache.begin() + deep + _last_point_count_
                );
            }
        }

        _draw_id_ = (i32)deep;
    }

    _last_point_count_ = _current_point_count_;
    main._draw_deep_   = (toRoot ? 0 : deep) + _current_point_count_;

    drawn = true;
}

void PhysicBody::fill(const Printable& main) const noexcept {
    bool toRoot = (&main == static_cast<const Printable*>(this));

    if (!is_fill_dirty && !toRoot && _fill_id_ >= 0 && _main_fill_id_ == main._mainId()) {
        main._fill_deep_ += _last_vertex_count_;
        return;
    }
    if (!is_fill_dirty && toRoot) {
        main._fill_deep_ += _last_vertex_count_;
        return;
    }

    auto& cache     = _fill_cache_;
    auto& mainCache = main._fill_cache_;

    u32  deep        = main._fill_deep_;
    bool isFirstTime = _fill_id_ < 0 || _main_fill_id_ != main._mainId();

    if (!toRoot) {
        main.filled = true;
        _inheritData(main.color(), main.layer());

        if (_main_fill_id_ != main._mainId()) {
            _main_fill_id_      = main._mainId();
            _fill_id_           = -1;
            _last_vertex_count_ = 0;
        }

        if (!isFirstTime && deep < (u32)_fill_id_) {
            mainCache.erase(mainCache.begin() + deep, mainCache.begin() + _fill_id_);
        }
    }

    if (is_fill_dirty) {
        _calculateVertices();
    }

    _current_vertex_count_ = (u32)cache.size();

    if (!toRoot) {
        if (isFirstTime) {
            mainCache.insert(mainCache.begin() + deep, cache.begin(), cache.end());
        } else {
            u32 overlap = std::min(_last_vertex_count_, _current_vertex_count_);
            std::copy(
                cache.begin(), cache.begin() + overlap,
                mainCache.begin() + deep
            );

            if (_last_vertex_count_ < _current_vertex_count_) {
                mainCache.insert(
                    mainCache.begin() + deep + _last_vertex_count_,
                    cache.begin() + _last_vertex_count_, cache.end()
                );
            } else if (_last_vertex_count_ > _current_vertex_count_) {
                mainCache.erase(
                    mainCache.begin() + deep + _current_vertex_count_,
                    mainCache.begin() + deep + _last_vertex_count_
                );
            }
        }

        _fill_id_ = (i32)deep;
    }

    _last_vertex_count_ = _current_vertex_count_;
    main._fill_deep_    = (toRoot ? 0 : deep) + _current_vertex_count_;

    filled = true;
}

void PhysicBody::_sync(void) {
    if (!m_needs_sync) return;
    if (!b2Body_IsValid(m_body)) return;

    b2Vec2 pos      = b2Body_GetPosition(m_body);
    f32    angle    = b2Rot_GetAngle(b2Body_GetRotation(m_body));
    f32 delta_angle = angle - m_current_angle;

    Vec2d new_center = physic::meterToPixel(Vec2d{pos.x, pos.y});

    Vec2d delta = new_center - center();
    f32   cosA  = std::cos(delta_angle);
    f32   sinA  = std::sin(delta_angle);
    Vec2d c     = m_shape_cache.center;

    for (auto& p : m_shape_cache.points) {
        auto [ x , y ] = p - c;
        Vec2d rotation = {
            x * cosA - y * sinA,
            x * sinA + y * cosA
        };
        p = c + rotation + delta;
    }

    m_shape_cache.center += delta;
    for (auto& [_, anim] : m_animations) anim.transform(delta, delta_angle, {1});
    m_vertices_dirty = true;

    m_current_angle  = angle;
    m_needs_sync     = false;
}

void PhysicBody::_build(b2WorldId world) {
    _initBody(world, b2_staticBody, 0.0f, 0.0f, 0.0f);
}

void PhysicBody::_detachFromWorld(void) noexcept {
    if (b2Body_IsValid(m_body)) {
        b2DestroyBody(m_body);
    }
    m_body     = b2_nullBodyId;
    m_shape_id = b2_nullShapeId;
}

void PhysicBody::_initBody(b2WorldId world, b2BodyType type, f32 density, f32 friction, f32 bounce) {
    Vec2d pm = physic::pixelToMeter(m_shape_cache.center);

    b2BodyDef bodyDef    = b2DefaultBodyDef();
    bodyDef.type         = type;
    bodyDef.position     = {pm.x, pm.y};

    tracker();
    bodyDef.userData     = reinterpret_cast<void*>(m_tracker.get());

    m_body               = b2CreateBody(world, &bodyDef);

    b2ShapeDef shapeDef  = b2DefaultShapeDef();
    shapeDef.isSensor    = !m_solid;
    shapeDef.density     = density;

    if (m_shape_cache.is_circle) {
        b2Circle circle = _makeB2Circle(m_shape_cache);
        m_shape_id      = b2CreateCircleShape(m_body, &shapeDef, &circle);
    } else {
        b2Polygon poly  = _makeB2Polygon(m_shape_cache);
        m_shape_id      = b2CreatePolygonShape(m_body, &shapeDef, &poly);
    }

    if (b2Shape_IsValid(m_shape_id)) {
        b2Shape_SetUserData(m_shape_id, reinterpret_cast<void*>(m_tracker.get()));
        b2Shape_SetFriction(m_shape_id, friction);
        b2Shape_SetRestitution(m_shape_id, bounce);
        b2Shape_EnableSensorEvents(m_shape_id, !m_solid);
        b2Shape_EnableContactEvents(m_shape_id, true);
    }
    m_current_angle = 0.0f;
    m_needs_sync    = true;
}

void PhysicBody::_rebuildShape(void) {
    if (!b2Body_IsValid(m_body)) return;

    f32 friction    = b2Shape_IsValid(m_shape_id) ? b2Shape_GetFriction(m_shape_id)    : 0.0f;
    f32 restitution = b2Shape_IsValid(m_shape_id) ? b2Shape_GetRestitution(m_shape_id) : 0.0f;
    f32 density     = b2Shape_IsValid(m_shape_id) ? b2Shape_GetDensity(m_shape_id)     : 0.0f;

    if (b2Shape_IsValid(m_shape_id)) {
        b2DestroyShape(m_shape_id);
        m_shape_id = b2_nullShapeId;
    }

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.isSensor   = !m_solid;
    shapeDef.density    = density;

    if (m_shape_cache.is_circle) {
        b2Circle circle = _makeB2Circle(m_shape_cache);
        m_shape_id      = b2CreateCircleShape(m_body, &shapeDef, &circle);
    } else {
        b2Polygon poly  = _makeB2Polygon(m_shape_cache);
        m_shape_id      = b2CreatePolygonShape(m_body, &shapeDef, &poly);
    }

    if (b2Shape_IsValid(m_shape_id)) {
        b2Shape_SetUserData(m_shape_id, reinterpret_cast<void*>(m_tracker.get()));
        b2Shape_SetFriction(m_shape_id, friction);
        b2Shape_SetRestitution(m_shape_id, restitution);
        b2Shape_EnableSensorEvents(m_shape_id, !m_solid);
        b2Shape_EnableContactEvents(m_shape_id, true);
        b2Body_ApplyMassFromShapes(m_body);
    }
}

b2Polygon PhysicBody::_makeB2Polygon(const PhysicBody::ShapeCache& cache) {
    Vec2d center = cache.center;
    u32   n      = cache.points.size();

    if (n == 4) {
        Vec2d p0 = cache.points[0];
        Vec2d p2 = cache.points[2];
        Dim2d size = {
            std::abs(p2.x - p0.x),
            std::abs(p2.y - p0.y)
        };
        bool isAxisAligned =
            p0.x == center.x - size.w / 2 &&
            p0.y == center.y - size.h / 2 &&
            p2.x == center.x + size.w / 2 &&
            p2.y == center.y + size.h / 2;

        if (isAxisAligned) {
            Vec2d halfM = physic::pixelToMeter(Vec2d{size.w / 2.0f, size.h / 2.0f});
            return b2MakeBox(halfM.x, halfM.y);
        }
    }

    b2Vec2 verts[b2_maxPolygonVertices];
    for (u32 i = 0; i < n; i++) {
        Vec2d localPx = { cache.points[i].x - center.x, cache.points[i].y - center.y };
        Vec2d localM  = physic::pixelToMeter(localPx);
        verts[i] = {localM.x, localM.y};
    }

    b2Hull hull = b2ComputeHull(verts, n);
    if (hull.count == 0)
        rmk_dynamicAssert(rmk::PhysicError, error::physic::invalid_shape);

    return b2MakePolygon(&hull, 0.0f);
}

b2Circle PhysicBody::_makeB2Circle(const PhysicBody::ShapeCache& cache) {
    b2Circle circle;
    circle.center = {0.0f, 0.0f};
    circle.radius = physic::pixelToMeter(cache.radius);
    return circle;
}

PhysicBody::~PhysicBody(void) {
    physics._unregisterBody(this);
    _detachFromWorld();
}

StaticBody::StaticBody(const Geometry& shape) : PhysicBody(shape) {
    m_type_id = physic::id::statics;
    physics._registerBody(this);
}

StaticBody::StaticBody(const StaticBody& other) : PhysicBody(other) {
    physics._registerBody(this);
}

StaticBody& StaticBody::operator=(const StaticBody& other) {
    if (this != &other) {
        PhysicBody::operator=(other);
        physics._registerBody(this);
    }
    return *this;
}

StaticBody::StaticBody(StaticBody&& other) noexcept
    : PhysicBody(std::move(other))
{}

StaticBody& StaticBody::operator=(StaticBody&& other) noexcept {
    if (this != &other) {
        physics._unregisterBody(this);
        PhysicBody::operator=(std::move(other));
    }
    return *this;
}

DynamicBody::DynamicBody(const Geometry& shape) : PhysicBody(shape) {
    m_type_id = physic::id::dynamics;
    physics._registerBody(this);
}

DynamicBody::DynamicBody(const DynamicBody& other) : PhysicBody(other) {
    m_mass             = other.m_mass;
    m_bounce           = other.m_bounce;
    m_density          = other.m_density;
    m_bounce_threshold = other.m_bounce_threshold;
    m_infinite_bounce  = other.m_infinite_bounce;
    m_is_bullet        = other.m_is_bullet;
    m_gravity_enabled  = other.m_gravity_enabled;
    m_friction         = other.m_friction;
    m_warp_area        = other.m_warp_area;
    m_personal_limit   = other.m_personal_limit;

    physics._registerBody(this);
}

DynamicBody& DynamicBody::operator=(const DynamicBody& other) {
    if (this != &other) {
        PhysicBody::operator=(other);
        m_mass             = other.m_mass;
        m_bounce           = other.m_bounce;
        m_density          = other.m_density;
        m_bounce_threshold = other.m_bounce_threshold;
        m_infinite_bounce  = other.m_infinite_bounce;
        m_is_bullet        = other.m_is_bullet;
        m_gravity_enabled  = other.m_gravity_enabled;
        m_friction         = other.m_friction;
        m_warp_area        = other.m_warp_area;
        m_personal_limit   = other.m_personal_limit;

        physics._registerBody(this);
    }
    return *this;
}

DynamicBody::DynamicBody(DynamicBody&& other) noexcept
    : PhysicBody(std::move(other))
    , m_mass(other.m_mass)
    , m_density(other.m_density)
    , m_bounce(other.m_bounce)
    , m_bounce_threshold(other.m_bounce_threshold)
    , m_infinite_bounce(other.m_infinite_bounce)
    , m_is_bullet(other.m_is_bullet)
    , m_gravity_enabled(other.m_gravity_enabled)
    , m_friction(other.m_friction)
    , m_warp_area(other.m_warp_area)
    , m_personal_limit(other.m_personal_limit)
{
    onMove      = std::move(other.onMove);
    onMoveUp    = std::move(other.onMoveUp);
    onMoveDown  = std::move(other.onMoveDown);
    onMoveLeft  = std::move(other.onMoveLeft);
    onMoveRight = std::move(other.onMoveRight);
}

DynamicBody& DynamicBody::operator=(DynamicBody&& other) noexcept {
    if (this != &other) {
        physics._unregisterBody(this);
        PhysicBody::operator=(std::move(other));

        m_mass             = other.m_mass;
        m_bounce           = other.m_bounce;
        m_density          = other.m_density;
        m_bounce_threshold = other.m_bounce_threshold;
        m_infinite_bounce  = other.m_infinite_bounce;
        m_is_bullet        = other.m_is_bullet;
        m_gravity_enabled  = other.m_gravity_enabled;
        m_friction         = other.m_friction;
        m_warp_area        = other.m_warp_area;
        m_personal_limit   = other.m_personal_limit;

        onMove      = std::move(other.onMove);
        onMoveUp    = std::move(other.onMoveUp);
        onMoveDown  = std::move(other.onMoveDown);
        onMoveLeft  = std::move(other.onMoveLeft);
        onMoveRight = std::move(other.onMoveRight);
    }
    return *this;
}

void DynamicBody::mass(f32 m) noexcept {
    m_mass = m;
    if (b2Body_IsValid(m_body) && b2Shape_IsValid(m_shape_id) && m > 0.0f) {
        b2MassData md = b2Body_GetMassData(m_body);
        if (md.mass > 0.0f) {
            f32 currentDensity = b2Shape_GetDensity(m_shape_id);
            f32 newDensity     = currentDensity * (m / md.mass);
            b2Shape_SetDensity(m_shape_id, newDensity);
            b2Body_ApplyMassFromShapes(m_body);
            m_density = newDensity;
        }
    }
    m_needs_sync = true;
}

void DynamicBody::density(f32 d) noexcept {
    m_density = d;
    if (b2Body_IsValid(m_body) && b2Shape_IsValid(m_shape_id) && d > 0.0f) {
        b2Shape_SetDensity(m_shape_id, d);
        b2Body_ApplyMassFromShapes(m_body);
        b2MassData md = b2Body_GetMassData(m_body);
        if (md.mass > 0.0f) m_mass = md.mass;
    }
    m_needs_sync = true;
}

f32 DynamicBody::density(void) const noexcept {
    return m_density;
}

f32  DynamicBody::mass(void)            const noexcept { return m_mass; }
f32  DynamicBody::bounce(void)          const noexcept { return m_bounce; }
f32  DynamicBody::bounceThreshold(void) const noexcept { return m_bounce_threshold; }
bool DynamicBody::infiniteBounce(void)  const noexcept { return m_infinite_bounce; }
f32  DynamicBody::friction(void)        const noexcept { return m_friction; }
bool DynamicBody::gravity(void)         const noexcept { return m_gravity_enabled; }
bool DynamicBody::isBullet(void)        const noexcept { return m_is_bullet; }
Area DynamicBody::warp(void)            const noexcept { return m_warp_area; }
Area DynamicBody::limit(void)           const noexcept { return m_personal_limit; }


void DynamicBody::bounce(f32 b) noexcept {
    m_bounce = std::clamp(b, 0.0f, 1.0f);
    if (b2Shape_IsValid(m_shape_id))
        b2Shape_SetRestitution(m_shape_id, m_bounce);
}

void DynamicBody::bounceThreshold(f32 t) noexcept { m_bounce_threshold = t; }

void DynamicBody::infiniteBounce(bool status) noexcept {
    m_infinite_bounce = status;
    bounceThreshold(status ? 0.0f : 0.5f);
}

void DynamicBody::friction(f32 f) noexcept {
    m_friction = f;
    if (b2Shape_IsValid(m_shape_id))
        b2Shape_SetFriction(m_shape_id, f);
}

void DynamicBody::gravity(bool status) noexcept {
    m_gravity_enabled = status;
    if (b2Body_IsValid(m_body))
        b2Body_SetGravityScale(m_body, status ? 1.0f : 0.0f);
}

void DynamicBody::isBullet(bool b) noexcept {
    m_is_bullet = b;
    if (b2Body_IsValid(m_body))
        b2Body_SetBullet(m_body, b);
}

void DynamicBody::warp(const Area& area)  noexcept { m_warp_area      = area; }
void DynamicBody::limit(const Area& area) noexcept { m_personal_limit = area; }

void DynamicBody::jump(f32 force) noexcept {
    if (b2Body_IsValid(m_body)) {
        f32 forceM = physic::pixelToMeter(force);
        b2Body_ApplyLinearImpulseToCenter(m_body, {0.0f, -forceM}, true);
        b2Body_SetAwake(m_body, true);
        m_needs_sync = true;
    }
}

Vec2d DynamicBody::velocity(void) const noexcept {
    if (!b2Body_IsValid(m_body)) return { 0.0f };
    b2Vec2 v = b2Body_GetLinearVelocity(m_body);
    return physic::meterToPixel(Vec2d{v.x, v.y});
}

void DynamicBody::velocity(const Vec2d& v) noexcept {
    if (b2Body_IsValid(m_body)) {
        Vec2d vm = physic::pixelToMeter(v);
        b2Body_SetLinearVelocity(m_body, {vm.x, vm.y});
        b2Body_SetAwake(m_body, true);
        m_needs_sync = true;
    }
}

void DynamicBody::push(const Vec2d& force) noexcept {
    if (b2Body_IsValid(m_body)) {
        Vec2d fm = physic::pixelToMeter(force);
        b2Body_ApplyForceToCenter(m_body, (b2Vec2)(fm), true);
        b2Body_SetAwake(m_body, true);
        m_needs_sync = true;
    }
}

void DynamicBody::_applyWarp(void) {
    if (m_warp_area.w <= 0 || m_warp_area.h <= 0) return;
    if (!b2Body_IsValid(m_body)) return;

    b2Vec2 pos = b2Body_GetPosition(m_body);
    Vec2d  xy  = physic::meterToPixel(Vec2d{pos.x, pos.y});
    f32    x   = xy.x;
    f32    y   = xy.y;

    f32 left   = (f32)m_warp_area.x;
    f32 right  = (f32)m_warp_area.x + (f32)m_warp_area.w;
    f32 top    = (f32)m_warp_area.y;
    f32 bottom = (f32)m_warp_area.y + (f32)m_warp_area.h;

    bool moved = false;
    if (x < left)        { x = right;  moved = true; }
    else if (x > right)  { x = left;   moved = true; }
    if (y < top)         { y = bottom; moved = true; }
    else if (y > bottom) { y = top;    moved = true; }

    if (!moved) return;

    Vec2d pm = physic::pixelToMeter(Vec2d{x, y});
    b2Body_SetTransform(m_body, {pm.x, pm.y}, b2Body_GetRotation(m_body));
    m_needs_sync = true;
}

void DynamicBody::_applyLimit(void) {
    if (m_personal_limit.w <= 0 || m_personal_limit.h <= 0) return;
    if (!b2Body_IsValid(m_body)) return;

    b2Vec2 pos = b2Body_GetPosition(m_body);
    Vec2d  xy  = physic::meterToPixel(Vec2d{pos.x, pos.y});
    f32    x   = xy.x;
    f32    y   = xy.y;

    f32  left   = (f32)m_personal_limit.x;
    f32  right  = (f32)m_personal_limit.x + (f32)m_personal_limit.w;
    f32  top    = (f32)m_personal_limit.y;
    f32  bottom = (f32)m_personal_limit.y + (f32)m_personal_limit.h;
    bool moved  = false;

    if (x < left)        { x = left;   moved = true; }
    else if (x > right)  { x = right;  moved = true; }
    if (y < top)         { y = top;    moved = true; }
    else if (y > bottom) { y = bottom; moved = true; }

    if (moved) {
        Vec2d pm = physic::pixelToMeter(Vec2d{x, y});
        b2Vec2 v = b2Body_GetLinearVelocity(m_body);
        b2Body_SetTransform(m_body, {pm.x, pm.y}, b2Body_GetRotation(m_body));
        if (x == left || x == right)  v.x = 0.0f;
        if (y == top  || y == bottom) v.y = 0.0f;
        b2Body_SetLinearVelocity(m_body, v);
        m_needs_sync = true;
    }
}

void DynamicBody::_syncAndUpdate(void) {
    if (!b2Body_IsValid(m_body)) return;

    bool awake = b2Body_IsAwake(m_body);

    if (m_needs_sync || awake) {
        b2Vec2 pos   = b2Body_GetPosition(m_body);
        f32    angle = b2Rot_GetAngle(b2Body_GetRotation(m_body));
        f32 delta_angle = angle - m_current_angle;

        Vec2d new_center = physic::meterToPixel(Vec2d{pos.x, pos.y});

        Vec2d delta = new_center - center();
        f32   cosA  = std::cos(delta_angle);
        f32   sinA  = std::sin(delta_angle);
        Vec2d c     = m_shape_cache.center;

        for (auto& p : m_shape_cache.points) {
            auto [ x , y ] = p - c;
            Vec2d rotation = {
                x * cosA - y * sinA,
                x * sinA + y * cosA
            };
            p = c + rotation + delta;
        }

        m_shape_cache.center += delta;
        for (auto& [_, anim] : m_animations) anim.transform(delta, delta_angle, {1});
        m_vertices_dirty = true;

        b2Vec2 v          = b2Body_GetLinearVelocity(m_body);
        m_cached_velocity = physic::meterToPixel(Vec2d{v.x, v.y});
        m_current_angle   = angle;
        m_needs_sync      = false;
        m_vertices_dirty  = true;
    } else {
        m_cached_velocity = {0.0f};
    }

    _applyWarp();
    _applyLimit();

    bool moved = false;

    if      (m_cached_velocity.y < -0.01f) { onMoveUp._evaluate(tracker());   moved = true; }
    else if (m_cached_velocity.y >  0.01f) { onMoveDown._evaluate(tracker()); moved = true; }

    if      (m_cached_velocity.x < -0.01f) { onMoveLeft._evaluate(tracker());  moved = true; }
    else if (m_cached_velocity.x >  0.01f) { onMoveRight._evaluate(tracker()); moved = true; }

    if (moved) onMove._evaluate(tracker());
}

void DynamicBody::_build(b2WorldId world) {
    _initBody(world, b2_dynamicBody, m_density, m_friction, m_bounce);
    if (b2Body_IsValid(m_body)) {
        b2Body_SetBullet(m_body, m_is_bullet);
        b2Body_SetGravityScale(m_body, m_gravity_enabled ? 1.0f : 0.0f);
        b2Body_SetFixedRotation(m_body, false);

        b2MassData md = b2Body_GetMassData(m_body);
        if (md.mass > 0.0f) m_mass = md.mass;
    }
}

} // namespace rmk