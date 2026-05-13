#pragma once
#include <stdexcept>
#include <new>
#include <utility>

//  Dynamic_Array used instead of vectors. with the help of templates.
//  Custom resizable array replacing std::vector.
//  Does NOT require T to have a default constructor.
//  Uses raw memory + placement new / explicit destructor calls.

template<typename T>
class Dynamic_Array
{
private:
    unsigned char* m_raw;
    int  m_size;
    int m_capacity;

    T* ptr(int i)
    {
        return reinterpret_cast<T*>(m_raw + static_cast<size_t>(i) * sizeof(T));
    }
    const T* ptr(int i) const
    {
        return reinterpret_cast<const T*>(m_raw + static_cast<size_t>(i) * sizeof(T));
    }

    unsigned char* allocate_Raw(int cap)
    {
        return (cap > 0) ? static_cast<unsigned char*>(::operator new(static_cast<size_t>(cap) * sizeof(T))) : nullptr;
    }

    void grow()
    {
        int newCap = (m_capacity == 0) ? 4 : m_capacity * 2;
        unsigned char* newRaw = allocate_Raw(newCap);
        for (int i = 0; i < m_size; ++i)
        {
            ::new (static_cast<void*>(newRaw + static_cast<size_t>(i) * sizeof(T))) T(static_cast<T&&>(*ptr(i)));
            ptr(i)->~T();
        }
        ::operator delete(m_raw);
        m_raw = newRaw;
        m_capacity = newCap;
    }

    void destroy_All()
    {
        for (int i = 0; i < m_size; ++i) ptr(i)->~T();
        m_size = 0;
    }

public:
    Dynamic_Array() : m_raw(nullptr), m_size(0), m_capacity(0)
    {
    }

    explicit Dynamic_Array(int cap) : m_raw(allocate_Raw(cap > 0 ? cap : 0)), m_size(0), m_capacity(cap > 0 ? cap : 0)
    {
    }

    Dynamic_Array(const Dynamic_Array& o) : m_raw(nullptr), m_size(0), m_capacity(0)
    {
        *this = o;
    }

    Dynamic_Array& operator=(const Dynamic_Array& o)
    {
        if (this == &o)
        {
            return *this;
        }
        destroy_All();
        ::operator delete(m_raw);
        m_capacity = o.m_capacity;
        m_raw = allocate_Raw(m_capacity);
        m_size = 0;
        for (int i = 0; i < o.m_size; ++i)
        {
            ::new (static_cast<void*>(m_raw + static_cast<size_t>(i) * sizeof(T)))
                T(*o.ptr(i));
            ++m_size;
        }
        return *this;
    }

    ~Dynamic_Array()
    {
        destroy_All();
        ::operator delete(m_raw);
    }

    void push_back(const T& val)
    {
        if (m_size >= m_capacity)
        {
            grow();
        }
        ::new (static_cast<void*>(ptr(m_size))) T(val);
        ++m_size;
    }

    void pop_back()
    {
        if (m_size > 0)
        {
            ptr(m_size - 1)->~T(); --m_size;
        }
    }

    void remove_at(int idx)
    {
        if (idx < 0 || idx >= m_size)
        {
            return;
        }
        ptr(idx)->~T();
        for (int i = idx; i < m_size - 1; ++i)
        {
            ::new (static_cast<void*>(ptr(i))) T(static_cast<T&&>(*ptr(i + 1)));
            ptr(i + 1)->~T();
        }
        --m_size;
    }

    void clear()
    {
        destroy_All();
    }

    void reserve(int newCap)
    {
        if (newCap <= m_capacity)
        {
            return;
        }
        unsigned char* newRaw = allocate_Raw(newCap);
        for (int i = 0; i < m_size; ++i)
        {
            ::new (static_cast<void*>(newRaw + static_cast<size_t>(i) * sizeof(T)))
                T(static_cast<T&&>(*ptr(i)));
            ptr(i)->~T();
        }
        ::operator delete(m_raw);
        m_raw = newRaw;
        m_capacity = newCap;
    }

    T& operator[](int i)
    {
        return *ptr(i);
    }
    const T& operator[](int i) const
    {
        return *ptr(i);
    }
    //getter setter
    T& at(int i)
    {
        if (i < 0 || i >= m_size) throw std::out_of_range("Dynamic_Array::at");
        return *ptr(i);
    }

    T& back()
    {
        return *ptr(m_size - 1);
    }
    const T& back()  const
    {
        return *ptr(m_size - 1);
    }
    T& front()
    {
        return *ptr(0);
    }
    const T& front() const
    {
        return *ptr(0);
    }

    int  size() const
    {
        return m_size;
    }
    int  capacity() const
    {
        return m_capacity;
    }
    bool empty()    const
    {
        return m_size == 0;
    }

    // Operator overload: append another array (+=)
    Dynamic_Array& operator+=(const Dynamic_Array& o)
    {
        for (int i = 0; i < o.size(); ++i)
        {
            push_back(o[i]);
        }
        return *this;
    }

    T* begin()
    {
        return ptr(0);
    }
    T* end()
    {
        return ptr(m_size);
    }
    const T* begin()  const
    {
        return ptr(0);
    }
    const T* end() const
    {
        return ptr(m_size);
    }
};
