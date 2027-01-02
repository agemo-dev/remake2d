#ifndef REMAKE2D_RESSOURCE_TPP_
#define REMAKE2D_RESSOURCE_TPP_

namespace rmk {

template<typename T, void(*F)(T*)>
Resource<T, F>::Resource(T* d) {
    reset(d);
}

template<typename T, void(*F)(T*)>
void Resource<T, F>::reset(T* d) {
    if (d == m_data.get()) return;

    if (d) m_data.reset(d, F);
    else   m_data.reset();
}

} // namespace rmk
#endif
