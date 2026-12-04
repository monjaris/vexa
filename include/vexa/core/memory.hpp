#pragma once
#include "config.hpp"
VX_NAMESPACE_BEGIN(vexa)
inline VX_NAMESPACE_BEGIN(mem)


template<typename T>
constexpr T* address(T& obj) {
    return __builtin_addressof(obj);
}
// overlad for non-const
template<typename T>
constexpr T* address(const T& obj) {
    return __builtin_addressof(obj);
}



template<typename T>
constexpr RmLvRef<T>&& move(T&& value) {
    return VX_CAST<RmLvRef<T>&&>(value);
}


template<typename T>
constexpr T&& forward(RmLvRef<T>& value) {
    return VX_CAST<T&&>(value);
}
// must overload
template<typename T>
constexpr T&& forward(RmLvRef<T>&& value)
{
    static_assert(!is_lv_ref<T>);
    return VX_CAST<T&&>(value);
}




template<class T>
class Uptr
{
    T* m_ptr;

public:
    Uptr() = default;
    explicit Uptr(T* ptr): m_ptr(ptr) {}

    ~Uptr() { delete m_ptr; }

    // delete copy
    Uptr(const Uptr&) = delete;
    Uptr& operator= (const Uptr&) = delete;

    // move ownership
    Uptr(Uptr&& other): m_ptr(other.m_ptr) {
        other.m_ptr = nullptr;
    }

    // delete and move ownership
    Uptr& operator= (Uptr&& other) {
        if (this != &other) {
            this->reset(other.m_ptr);
            other.m_ptr = nullptr;
        }
        return *this;
    }

    static Uptr Alloc() {
        return Uptr(new T{});
    }

    template<class... Args>
    requires (sizeof...(Args) > 0)
    static Uptr Alloc(Args&&... args) {
        return Uptr(new T{forward<Args>(args)...});
    }

    void reset(T* new_ptr = nullptr) {
        T* old_ptr = m_ptr;
        m_ptr = new_ptr;
        delete old_ptr;
    }

    bool isNull() {
        return !m_ptr;
    }

    const T* get() const { return m_ptr; }
    T* get() { return m_ptr; }

    const T* operator-> () const { return m_ptr; }
    T* operator-> () { return m_ptr; }

    const T& operator* () const { return *m_ptr; }
    T& operator* () { return *m_ptr; }
};



template<class T>
class VX_NODISCARD Ref
{
    const T* const m_data = nullptr;

public:
    explicit Ref(T& data): m_data(&data) {}

    VX_NODISCARD const T& get() const { return *m_data; }
};



template<class T>
class VX_NODISCARD RefMut
{
    T* const m_data = nullptr;

public:
    explicit RefMut(T& object): m_data(&object) {}

    const T& getConst() const {
        return *m_data;
    }

    T& get() {
        return *m_data;
    }

    T* operator-> () {
        return m_data;
    }
};



VX_NAMESPACE_END(mem)
VX_NAMESPACE_END(vexa)
