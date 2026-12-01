#include <remake2d/tilegrid.hpp>
#include <remake2d/window.hpp>
#include <remake2d/math.hpp>

namespace rmk {

TileGrid::TileGrid(const Vec2d& center, const Dim2d& size, const Grid2d& cut)
    : m_cut(cut), m_size(size), m_center(center) {
    _build();
}

void TileGrid::_build(void) noexcept {
    m_cells.clear();

    if (m_cut == 0) return;

    Dim2d cell = { m_size.w / m_cut.x, m_size.h / m_cut.y };
    m_cells.reserve(m_cut.x * m_cut.y);

    for (usize row = 0; row < m_cut.y; row++) {
        for (usize col = 0; col < m_cut.x; col++) {
            Vec2d pos = {
                m_center.x - m_size.w / 2 + col * cell.w,
                m_center.y - m_size.h / 2 + row * cell.h
            };
            m_cells.push_back(Area(pos, cell));
        }
    }

    is_fill_dirty = true;
    is_draw_dirty = true;
}

void TileGrid::move(const Vec2d& center) noexcept {
    transform(center - m_center, {1});
}

void TileGrid::resize(const Dim2d& size) noexcept {
    transform({0}, { size.w / m_size.w, size.h / m_size.h });
}

void TileGrid::translate(const Vec2d& delta) noexcept {
    transform(delta, {1});
}

void TileGrid::scale(const Fact2d& scaling) noexcept {
    transform({0}, scaling);
}

void TileGrid::cut(const Grid2d& c) noexcept {
    m_cut = c;
    _build();
}

void TileGrid::transform(const Vec2d& delta, const Fact2d& scaling) noexcept {
    Fact2d clrscl = scaling.abs().eps();

    m_center += delta;
    m_size   *= clrscl.as<Dim2d>();

    _build();
}

usize TileGrid::count(void) const noexcept {
    return m_cells.size();
}

Dim2d TileGrid::size(void) const noexcept {
    return m_size;
}

Grid2d TileGrid::cut(void) const noexcept {
    return m_cut;
}

Vec2d TileGrid::center(void) const noexcept {
    return m_center;
}

Area TileGrid::cell(const Grid2d& pos) const noexcept {
    if (m_cut.x == 0) return Area{0, 0, 0, 0};
    usize idx = pos.y * m_cut.x + pos.x;
    if (idx >= m_cells.size()) return Area{0, 0, 0, 0};
    return m_cells[idx];
}

std::vector<Area>& TileGrid::cells(void) noexcept {
    return m_cells;
}

const std::vector<Area>& TileGrid::cells(void) const noexcept {
    return m_cells;
}

void TileGrid::draw(const Printable& main) const noexcept {

    from(main);

    for (const auto& cell : m_cells) cell.draw(main);

    is_draw_dirty = false;
    drawn         = true;
}

void TileGrid::fill(const Printable& main) const noexcept {

    from(main);

    for (const auto& cell : m_cells) cell.fill(main);

    is_fill_dirty = false;
    filled        = true;
}

} //namespace rmk