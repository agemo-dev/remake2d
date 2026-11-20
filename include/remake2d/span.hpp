#ifndef REMAKE2D_SPAN_
#define REMAKE2D_SPAN_

#include <remake2d/concept.hpp>
#include <remake2d/numeric.hpp>
#include <remake2d/private/scv.hpp>
#include <remake2d/private/struct.hpp>
#include <remake2d/private/ivector.hpp>

#include <span>
#include <vector>
#include <initializer_list>

namespace rmk {

constexpr const usize SBO_SIZE = 16;

template<typename Data> class SmartArrayView : public SmartContainerView<Data, std::span<const Data>, IVector<std::remove_const_t<Data>, SBO_SIZE>, std::vector<std::remove_const_t<Data>>> {

private:
    using ConstType = const Data;
    using MutType   = std::remove_const_t<Data>;

public:
    SmartArrayView(std::initializer_list<Data>);
    template<typename T> requires IsBasicContainer<Data, T> SmartArrayView(T&&);

public:
    rmk_baseClass(SmartArrayView);

public:
    std::vector<MutType> vector (void) const noexcept;

public:
    ~SmartArrayView (void) = default;
};

template<typename T> using sav      = SmartArrayView<T>;
template<typename T> using Span     = std::span<T>;
template<typename T> using InitList = std::initializer_list<T>;

} // namespace rmk

#include <remake2d/template/span.tpp>

#endif