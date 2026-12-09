#include <remake2d/tilegrid.hpp>
#include <remake2d/window.hpp>
#include <remake2d/math.hpp>

namespace rmk {

TileGrid::TileGrid(const Vec2d& center, const Dim2d& size, const Grid2d& cut)
    : m_cut(cut), m_size(size), m_center(center) {
    _build();
}

void TileGrid::_build(void) noexcept {
    if (m_cut == 0) return;

    m_cells.resize(m_cut.x * m_cut.y);

    Dim2d size = m_size / (Dim2d) m_cut;

    for (usize row = 0; row < m_cut.y; row++) {
        for (usize col = 0; col < m_cut.x; col++) {
            auto& cell = m_cells[row * m_cut.x + col];
            cell.x = m_center.x - m_size.w / 2 + col * size.w;
            cell.y = m_center.y - m_size.h / 2 + row * size.h;
            cell.w = size.w;
            cell.h = size.h;
        }
    }

    is_fill_dirty = true;
    is_draw_dirty = true;
}

void TileGrid::move(const Vec2d& center) noexcept {
    transform(center - m_center, {1});
}

void TileGrid::resize(const Dim2d& size) noexcept {
    transform({0}, (Fact2d)(size / m_size));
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
    Fact2d limit = (Fact2d)((Dim2d)(m_cut) / m_size);

    m_center += delta;
    m_size   *= (Dim2d) scaling.abs().max(limit);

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
    if (m_cut == 0) return Area{0, 0, 0, 0};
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