#include <remake2d/physic.hpp>
#include <remake2d/tracker.hpp>
#include <remake2d/utility.hpp>
#include <remake2d/math.hpp>

#include <algorithm>
#include <atomic>

namespace rmk {

constexpr usize  RESERVED_STATICS  = 128;
constexpr usize  RESERVED_DYNAMICS = 128;
constexpr usize  RESERVED_BODIES   = RESERVED_DYNAMICS + RESERVED_STATICS;

constexpr u16 MAX_SUB_STEPS_PER_FRAME = 5;

template<physic::id ID> void PhysicManager::eraseFrom(PhysicBody& body) {

    if constexpr (ID == physic::id::statics) {
        auto found = std::find_if(m_statics.begin(), m_statics.end(),
            [&body](Tracker<StaticBody>& t) { return t.locate() == &body; });
        if (found != m_statics.end()) m_statics.erase(found);
    }

    else if constexpr (ID == physic::id::dynamics) {
        auto found = std::find_if(m_dynamics.begin(), m_dynamics.end(),
            [&body](Tracker<DynamicBody>& t) { return t.locate() == &body; });
        if (found != m_dynamics.end()) m_dynamics.erase(found);
    }
}


PhysicManager::PhysicManager(void) {
    b2WorldDef worldDef  = b2DefaultWorldDef();
    worldDef.gravity     = { 0.0f , m_gravity };
    m_world              = b2CreateWorld(&worldDef);

	m_bodies  .reserve(RESERVED_BODIES);
	m_statics .reserve(RESERVED_STATICS);
	m_dynamics.reserve(RESERVED_DYNAMICS);
}

PhysicManager::~PhysicManager(void) {
    m_boundary_walls.clear();
    if (b2World_IsValid(m_world)) b2DestroyWorld(m_world);
}

PhysicManager& PhysicManager::getInstance(void) {
    static PhysicManager instance;
    return instance;
}

Tracker<PhysicBody>* PhysicManager::_ownerOf(b2ShapeId shape) noexcept {
    if (!b2Shape_IsValid(shape)) return nullptr;
    auto* owner = reinterpret_cast<Tracker<PhysicBody>*>(b2Shape_GetUserData(shape));
    return (owner && _isValidBody(*owner)) ? owner : nullptr;
}

void PhysicManager::remove(PhysicBody& body) {
    m_body_map.erase(body.m_id);

    auto it = std::find_if(m_bodies.begin(), m_bodies.end(),
        [&body](Tracker<PhysicBody>& t) { return t.locate() == &body; });
    if (it == m_bodies.end())
        rmk_dynamicAssert(rmk::PhysicError, error::physic::body_not_found);

    body._detachFromWorld();
    m_bodies.erase(it);

         if (body.m_type_id == physic::id::statics)  eraseFrom<physic::id::statics>(body);
    else if (body.m_type_id == physic::id::dynamics) eraseFrom<physic::id::dynamics>(body);
}

Area PhysicManager::world(void) const noexcept { return m_world_size; }

void PhysicManager::gravitationalConstant(f32 g) noexcept {
    m_gravity = g;
    if (b2World_IsValid(m_world))
        b2World_SetGravity(m_world, {0.0f, g});
}

f32 PhysicManager::gravitationalConstant(void) const noexcept { return m_gravity; }

void PhysicManager::pixelsPerMeter(f32 ptm) noexcept { m_ptm = ptm > 0.0f ? ptm : 32.0f; }
f32  PhysicManager::pixelsPerMeter(void)    const noexcept { return m_ptm; }

void PhysicManager::useFixedStep(bool s) noexcept { m_use_fixed_step = s; m_accumulator = 0.0; }
bool PhysicManager::useFixedStep(void)   const noexcept { return m_use_fixed_step; }

void PhysicManager::fixedStep(f32 s) noexcept { m_fixed_step = s > 0.0f ? s : 1.0f / 60.0f; }
f32  PhysicManager::fixedStep(void)  const noexcept { return m_fixed_step; }

std::vector<Tracker<PhysicBody>>&   PhysicManager::bodies(void)    noexcept { return m_bodies;   }
std::vector<Tracker<StaticBody>>&   PhysicManager::statics(void)   noexcept { return m_statics;  }
std::vector<Tracker<DynamicBody>>&  PhysicManager::dynamics(void)  noexcept { return m_dynamics; }

void PhysicManager::world(const Area& area) noexcept {
    if (m_world_size.x == area.x && m_world_size.y == area.y &&
        m_world_size.w == area.w && m_world_size.h == area.h) return;

    m_world_size = area;
    _rebuildBoundary();
}

void PhysicManager::_rebuildBoundary(void) {
    m_boundary_walls.clear();

    if (m_world_size.w <= 0 || m_world_size.h <= 0) return;

    f32 thick  = 50.0f;
    f32 half_t = thick / 2.0f;

    f32 wx = (f32)m_world_size.x;
    f32 wy = (f32)m_world_size.y;
    f32 ww = (f32)m_world_size.w;
    f32 wh = (f32)m_world_size.h;

    f32 cx = wx + ww / 2.0f;
    f32 cy = wy + wh / 2.0f;

    f32 wall_left   = wx - half_t;
    f32 wall_right  = wx + ww + half_t;
    f32 wall_top    = wy - half_t;
    f32 wall_bottom = wy + wh + half_t;

    f32 extended_height = wh + (thick * 2.0f);

    auto addWall = [&](const Vec2d& center, const Dim2d& dim) {
        Rectangle rect(center, dim);
        auto wall = std::make_unique<StaticBody>(rect);
        wall->isSolid(true);
        m_boundary_walls.push_back(std::move(wall));
    };

    addWall({cx, wall_top},    {ww, thick});
    addWall({cx, wall_bottom}, {ww, thick});
    addWall({wall_left,  cy},  {thick, extended_height});
    addWall({wall_right, cy},  {thick, extended_height});
}

void PhysicManager::_registerBody(PhysicBody *body) noexcept {
    auto existing = m_body_map.find(body->m_id);
    if (existing != m_body_map.end()) {
        if (existing->second.locate() == body && !b2Body_IsValid(body->m_body)) body->_build(m_world);
        return;
    }

    body->_build(m_world);
    Tracker<PhysicBody> t = body->tracker();
    m_bodies.emplace_back(t);

         if (body->m_type_id == physic::id::statics)   m_statics.emplace_back(t);
    else if (body->m_type_id == physic::id::dynamics)  m_dynamics.emplace_back(t);

    m_body_map[body->m_id] = t;
}

void PhysicManager::_unregisterBody(PhysicBody *body) noexcept {
    m_body_map.erase(body->m_id);

        m_bodies.erase(std::remove_if(m_bodies.begin(), m_bodies.end(),
            [body](Tracker<PhysicBody>& t) { return t.locate() == body; }), m_bodies.end());

         if (body->m_type_id == physic::id::statics)  eraseFrom<physic::id::statics>(*body);
    else if (body->m_type_id == physic::id::dynamics) eraseFrom<physic::id::dynamics>(*body);
}

bool PhysicManager::_isValidBody(Tracker<PhysicBody>& body) const {
    if (!body) return false;
    auto it = m_body_map.find(body->m_id);
    return it != m_body_map.end() && it->second == body;
}

void PhysicManager::_beginContact(b2ShapeId a, b2ShapeId b) noexcept {
    auto* first  = _ownerOf(a);
    auto* second = _ownerOf(b);
    if (!first || !second) return;

    m_touching.emplace_back(a, b);
    (*first)->onContactStart._evaluate(*first, *second);
    (*second)->onContactStart._evaluate(*second, *first);
}

void PhysicManager::_endContact(b2ShapeId a, b2ShapeId b) noexcept {
    std::erase_if(m_touching, [a, b](const std::pair<b2ShapeId, b2ShapeId>& pair) {
        return (B2_ID_EQUALS(pair.first, a) && B2_ID_EQUALS(pair.second, b))
            || (B2_ID_EQUALS(pair.first, b) && B2_ID_EQUALS(pair.second, a));
    });

    auto* first  = _ownerOf(a);
    auto* second = _ownerOf(b);
    if (!first || !second) return;

    (*first)->onContactEnd._evaluate(*first, *second);
    (*second)->onContactEnd._evaluate(*second, *first);
}

void PhysicManager::_emitContacts(void) noexcept {
    std::erase_if(m_touching, [this](const std::pair<b2ShapeId, b2ShapeId>& pair) {
        return !_ownerOf(pair.first) || !_ownerOf(pair.second);
    });

    for (const auto& [a, b] : m_touching) {
        auto* first  = _ownerOf(a);
        auto* second = _ownerOf(b);
        (*first)->onContact._evaluate(*first, *second);
        (*second)->onContact._evaluate(*second, *first);
    }
}

void PhysicManager::_stepAndDispatch(f32 step, i32 sub_steps) noexcept {
    b2World_Step(m_world, step, sub_steps);

    const b2ContactEvents contacts = b2World_GetContactEvents(m_world);
    const b2SensorEvents  sensors  = b2World_GetSensorEvents(m_world);

    for (int i = 0; i < contacts.beginCount; ++i)
        _beginContact(contacts.beginEvents[i].shapeIdA, contacts.beginEvents[i].shapeIdB);
    for (int i = 0; i < sensors.beginCount; ++i)
        _beginContact(sensors.beginEvents[i].sensorShapeId, sensors.beginEvents[i].visitorShapeId);

    for (int i = 0; i < contacts.endCount; ++i)
        _endContact(contacts.endEvents[i].shapeIdA, contacts.endEvents[i].shapeIdB);
    for (int i = 0; i < sensors.endCount; ++i)
        _endContact(sensors.endEvents[i].sensorShapeId, sensors.endEvents[i].visitorShapeId);
}

void PhysicManager::update(void) {
    if (m_bodies.empty()) return;

    fmax tick = delta.tick();
    constexpr i32 sub_steps = 4;

    if (m_use_fixed_step) {
        fmax clamped = (tick <= 0.0 || tick > 1.0) ? m_fixed_step : tick;
        m_accumulator += clamped;

        i32 executed = 0;
        while (m_accumulator >= m_fixed_step && executed < MAX_SUB_STEPS_PER_FRAME) {
            _stepAndDispatch(m_fixed_step, sub_steps);
            m_accumulator -= m_fixed_step;
            ++executed;
        }
    } else {
        f32 step = (tick <= 0.0 || tick > 0.1) ? 1.0f / 60.0f : (f32)tick;
        _stepAndDispatch(step, sub_steps);
    }
    _emitContacts();

    for (auto& body : m_bodies) {
        if (!body) continue;

             if (body->m_type_id == physic::id::statics)  body->_sync();
        else if (body->m_type_id == physic::id::dynamics) body.locate<DynamicBody>()->_syncAndUpdate();

        if (body->m_vertices_dirty && body->filled) body->_calculateVertices();
    }
}

} // namespace rmk