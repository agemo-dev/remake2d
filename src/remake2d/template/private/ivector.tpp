#ifndef REMAKE2D_IVECTOR_TPP_
#define REMAKE2D_IVECTOR_TPP_

#include <memory>
#include <iterator>
#include <algorithm>

namespace rmk {

template <typename T, usize C>
IVector<T, C>::~IVector(void) {
    clear();
}

template <typename T, usize C>
IVector<T, C>::IVector(const IVector& other) {
    std::uninitialized_copy(other.data(), other.data() + other.m_size, data());
    m_size = other.m_size;
}

template <typename T, usize C>
IVector<T, C>::IVector(IVector&& other) {
    std::uninitialized_move(other.data(), other.data() + other.m_size, data());
    m_size = other.m_size;
}

template <typename T, usize C>
IVector<T, C>::IVector(std::initializer_list<T> list) {
    assign(list.begin(), list.end());
}

template <typename T, usize C>
IVector<T, C>::IVector(const std::vector<T>& other) {
    assign(other.begin(), other.end());
}

template <typename T, usize C>
template <typename InputIt>
IVector<T, C>::IVector(InputIt first, InputIt last) {
    assign(first, last);
}

template <typename T, usize C>
IVector<T, C>& IVector<T, C>::operator=(IVector<T, C>&& o) {
    if (this != &o) {
        this->~IVector();
        new (this) IVector(std::move(o));
    }
    return *this;
}

template <typename T, usize C>
IVector<T, C>& IVector<T, C>::operator=(const IVector<T, C>& o) {
    if (this != &o) {
        this->~IVector();
        new (this) IVector(o);
    }
    return *this;
}

template <typename T, usize C>
IVector<T, C>::IVector(std::vector<T>&& other) {
    assign(std::make_move_iterator(other.begin()), std::make_move_iterator(other.end()));
}

template <typename T, usize C>
IVector<T, C>& IVector<T, C>::operator=(std::initializer_list<T> list) {
    assign(list.begin(), list.end());
    return *this;
}

template <typename T, usize C>
IVector<T, C>& IVector<T, C>::operator=(const std::vector<T>& other) {
    assign(other.begin(), other.end());
    return *this;
}

template <typename T, usize C>
IVector<T, C>& IVector<T, C>::operator=(std::vector<T>&& other) {
    assign(std::make_move_iterator(other.begin()), std::make_move_iterator(other.end()));
    return *this;
}

template <typename T, usize C>
template <typename InputIt>
void IVector<T, C>::assign(InputIt first, InputIt last) {
    clear();
    for (; first != last && m_size < C; ++first, ++m_size) {
        ::new (static_cast<void*>(data() + m_size)) T(*first);
    }
}

template <typename T, usize C>
void IVector<T, C>::reserve(size_type n) noexcept {
    (void)n;
}

template <typename T, usize C>
bool IVector<T, C>::push_back(const T& value) noexcept {
    return push(value);
}

template <typename T, usize C>
bool IVector<T, C>::push_back(T&& value) noexcept {
    if (m_size >= C) return false;
    ::new (static_cast<void*>(data() + m_size)) T(std::move(value));
    m_size++;
    return true;
}

template <typename T, usize C>
bool IVector<T, C>::push(const T& value) noexcept {
    if (m_size >= C) return false;
    ::new (static_cast<void*>(data() + m_size)) T(value);
    m_size++;
    return true;
}

template <typename T, usize Capacity>
bool IVector<T, Capacity>::pushAndSort(const T& value) noexcept {
    if (m_size >= Capacity) return false;

    pointer ptr = data();
    usize low = 0;
    usize high = m_size;

    while (low < high) {
        usize mid = low + (high - low) / 2;
        if (ptr[mid] < value) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    usize insert_pos = low;

    if (m_size > insert_pos) {
        ::new (static_cast<void*>(ptr + m_size)) T(std::move(ptr[m_size - 1]));
        for (usize i = m_size - 1; i > insert_pos; --i) {
            ptr[i] = std::move(ptr[i - 1]);
        }
        ptr[insert_pos] = value;
    } else {
        ::new (static_cast<void*>(ptr + insert_pos)) T(value);
    }

    m_size++;
    return true;
}

template <typename T, usize C>
void IVector<T, C>::pop(void) noexcept {
    if (! (m_size > 0)) return;
    m_size--;
    data()[m_size].~T();
}

template <typename T, usize C>
typename IVector<T, C>::iterator IVector<T, C>::erase(typename IVector<T, C>::iterator it) noexcept {
    if (it == end() || m_size == 0) return end();

    for (auto next = it + 1; next != end(); ++it, ++next) *it = std::move(*next);

    m_size--;
    data()[m_size].~T();

    return it;
}

template <typename T, usize C>
void IVector<T, C>::clear(void) noexcept {
    while (m_size > 0) pop();
}

template <typename T, usize C>
typename IVector<T, C>::pointer IVector<T, C>::data(void) noexcept {
    return reinterpret_cast<pointer>(m_data);
}

template <typename T, usize C>
typename IVector<T, C>::const_pointer IVector<T, C>::data(void) const noexcept { 
    return reinterpret_cast<const_pointer>(m_data);
}

template <typename T, usize C>
typename IVector<T, C>::reference IVector<T, C>::operator[](size_type index) {
    return data()[index];
}

template <typename T, usize C>
typename IVector<T, C>::const_reference IVector<T, C>::operator[](size_type index) const {
    return data()[index];
}

template <typename T, usize C>
bool IVector<T, C>::empty(void) const noexcept {
    return m_size == 0;
}

template <typename T, usize C>
typename IVector<T, C>::size_type IVector<T, C>::size(void) const noexcept {
    return m_size;
}

template <typename T, usize C>
typename IVector<T, C>::size_type IVector<T, C>::capacity(void) const noexcept {
    return C;
}

template <typename T, usize C>
typename IVector<T, C>::iterator IVector<T, C>::begin(void) noexcept {
    return iterator(data());
}

template <typename T, usize C>
typename IVector<T, C>::iterator IVector<T, C>::end(void) noexcept {
    return iterator(data() + m_size);
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator IVector<T, C>::begin(void) const noexcept {
    return const_iterator(data());
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator IVector<T, C>::end(void)  const noexcept {
    return const_iterator(data() + m_size);
}

template <typename T, usize C>
IVector<T, C>::iterator::iterator(pointer p) : m_ptr(p) {}

template <typename T, usize C>
typename IVector<T, C>::iterator::reference
IVector<T, C>::iterator::operator*(void) const {
    return *m_ptr;
}

template <typename T, usize C>
typename IVector<T, C>::iterator::pointer
IVector<T, C>::iterator::operator->(void) const {
    return m_ptr;
}

template <typename T, usize C>
typename IVector<T, C>::iterator::reference
IVector<T, C>::iterator::operator[](difference_type n) const {
    return m_ptr[n];
}

template <typename T, usize C>
typename IVector<T, C>::iterator&
IVector<T, C>::iterator::operator++(void) noexcept {
    m_ptr++;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::iterator
IVector<T, C>::iterator::operator++(int) noexcept {
    iterator tmp = *this;
    m_ptr++;
    return tmp;
}

template <typename T, usize C>
typename IVector<T, C>::iterator&
IVector<T, C>::iterator::operator--(void) noexcept {
    m_ptr--;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::iterator
IVector<T, C>::iterator::operator--(int) noexcept {
    iterator tmp = *this;
    m_ptr--;
    return tmp;
}

template <typename T, usize C>
typename IVector<T, C>::iterator&
IVector<T, C>::iterator::operator+=(difference_type n) noexcept {
    m_ptr += n;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::iterator&
IVector<T, C>::iterator::operator-=(difference_type n) noexcept {
    m_ptr -= n;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::iterator IVector<T, C>::iterator::operator+(difference_type n) const noexcept {
    return iterator(m_ptr + n);
}

template <typename T, usize C>
typename IVector<T, C>::iterator IVector<T, C>::iterator::operator-(difference_type n) const noexcept {
    return iterator(m_ptr - n);
}

template <typename T, usize C>
typename IVector<T, C>::iterator::difference_type IVector<T, C>::iterator::operator-(const iterator& other) const noexcept {
    return m_ptr - other.m_ptr;
}

template <typename T, usize C>
typename IVector<T, C>::iterator operator+(typename IVector<T, C>::iterator::difference_type n, typename IVector<T, C>::iterator it) noexcept {
    return it + n;
}

template <typename T, usize C>
IVector<T, C>::const_iterator::const_iterator(const_pointer p) : m_ptr(p) {}

template <typename T, usize C>
typename IVector<T, C>::const_iterator::reference
IVector<T, C>::const_iterator::operator*(void) const {
    return *m_ptr;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator::pointer
IVector<T, C>::const_iterator::operator->(void) const {
    return m_ptr;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator::reference
IVector<T, C>::const_iterator::operator[](difference_type n) const {
    return m_ptr[n];
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator&
IVector<T, C>::const_iterator::operator++(void) noexcept {
    m_ptr++;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator
IVector<T, C>::const_iterator::operator++(int) noexcept {
    const_iterator tmp = *this;
    m_ptr++;
    return tmp;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator&
IVector<T, C>::const_iterator::operator--(void) noexcept {
    m_ptr--;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator
IVector<T, C>::const_iterator::operator--(int) noexcept {
    const_iterator tmp = *this;
    m_ptr--;
    return tmp;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator&
IVector<T, C>::const_iterator::operator+=(difference_type n) noexcept {
    m_ptr += n;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator&
IVector<T, C>::const_iterator::operator-=(difference_type n) noexcept {
    m_ptr -= n;
    return *this;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator IVector<T, C>::const_iterator::operator+(difference_type n) const noexcept {
    return const_iterator(m_ptr + n);
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator IVector<T, C>::const_iterator::operator-(difference_type n) const noexcept {
    return const_iterator(m_ptr - n);
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator::difference_type IVector<T, C>::const_iterator::operator-(const const_iterator& other) const noexcept {
    return m_ptr - other.m_ptr;
}

template <typename T, usize C>
typename IVector<T, C>::const_iterator operator+(typename IVector<T, C>::const_iterator::difference_type n, typename IVector<T, C>::const_iterator it) noexcept {
    return it + n;
}

}

#endif
