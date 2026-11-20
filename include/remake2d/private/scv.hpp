#ifndef REMAKE2D_SCV_
#define REMAKE2D_SCV_

#include <remake2d/numeric.hpp>
#include <remake2d/private/struct.hpp>

#include <variant>
#include <type_traits>

namespace rmk {

template<typename DataType, typename ViewType, typename... OwnerTypes>
class SmartContainerView {

public:
    using const_iterator         = typename ViewType::iterator;
    using iterator               = const_iterator;
    using const_reverse_iterator = typename ViewType::reverse_iterator;
    using reverse_iterator       = const_reverse_iterator;

protected:
    std::variant<ViewType, OwnerTypes...> m_data;

public:
    rmk_heritableBaseClass(SmartContainerView);

public:
    inline ViewType        view (void) const noexcept;
    inline const DataType *data (void) const noexcept;

public:
    inline usize size    (void) const noexcept;
    inline bool empty    (void) const noexcept;
    inline bool acquired (void) const noexcept;

public:
    inline operator ViewType (void) const noexcept { return view(); }

public:
    iterator               begin   (void) const noexcept;
    iterator               end     (void) const noexcept;
    const_iterator         cbegin  (void) const noexcept;
    const_iterator         cend    (void) const noexcept;
    reverse_iterator       rbegin  (void) const noexcept;
    reverse_iterator       rend    (void) const noexcept;
    const_reverse_iterator crbegin (void) const noexcept;
    const_reverse_iterator crend   (void) const noexcept;
};

} // namespace rmk

#include <remake2d/template/private/scv.tpp>

#endif