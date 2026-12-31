#ifndef REMAKE2D_RANDOM_TPP_
#define REMAKE2D_RANDOM_TPP_

#include <remake2d/utility.hpp>

#include <algorithm>
#include <type_traits>

namespace rmk {

template<IsBasicType T> T Random::rand(const T& min, const T& max) noexcept {
	_ensureSeeded();

	if constexpr (std::integral<T>) {
		using Wide = std::conditional_t<(sizeof(T) > 1), T, std::conditional_t<std::is_signed_v<T>, short, unsigned short>>;
		const Wide a = (Wide)min, b = (Wide)max;
		std::uniform_int_distribution<Wide> dist(std::min(a, b), std::max(a, b));
		return (T)dist(m_gen);

	} else if constexpr (std::floating_point<T>) {
		std::uniform_real_distribution<T> dist(std::min(min, max), std::max(min, max));
		return dist(m_gen);

	}

	return nil;
}


template<typename T>
T Random::choice(sav<T> choices) noexcept {
    _ensureSeeded();
    std::vector<T> vec(choices.begin(), choices.end());
    if(vec.empty()) return nil;

    std::uniform_int_distribution<u32> dist(0, (u32)vec.size() - 1);
    return vec[dist(m_gen)];
}

}//namespace rmk

#endif