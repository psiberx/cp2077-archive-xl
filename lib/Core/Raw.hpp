#pragma once

#include "Core/Memory/AddressResolver.hpp"

namespace Core
{
class RawBase
{
public:
    constexpr RawBase() = default;

    static uintptr_t GetImageBase()
    {
        static const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
        return base;
    }
};

template<auto A, typename T>
class RawFunc {};

template<auto A, typename R, typename... Args>
class RawFunc<A, R (*)(Args...)> : public RawBase
{
public:
    using Type = R (*)(Args...);
    using Callable = Type;

    static constexpr auto target = A;

    constexpr RawFunc() = default;

    operator bool() const noexcept
    {
        return GetPtr() != nullptr;
    }

    [[nodiscard]] operator Callable() const
    {
        return GetPtr();
    }

    [[nodiscard]] Callable operator~() const
    {
        return GetOriginalPtr();
    }

    [[nodiscard]] Callable GetPtr() const noexcept
    {
        return reinterpret_cast<Callable>(GetAddress());
    }

    [[nodiscard]] Callable GetOriginalPtr() const noexcept
    {
        return reinterpret_cast<Callable>(GetOriginalAddress());
    }

    static uintptr_t GetAddress() noexcept
    {
        if (!original)
        {
            ResetAddress();
        }

        return address;
    }

    static uintptr_t GetOriginalAddress() noexcept
    {
        if (!original)
        {
            ResetAddress();
        }

        return original;
    }

    static void ResetAddress() noexcept
    {
        static_assert(std::is_integral_v<decltype(target)>, "Unsupported address type");

        if constexpr (sizeof(target) == sizeof(uintptr_t))
        {
            original = target ? target + GetImageBase() : 0;
        }
        else
        {
            original = AddressResolver::GetDefault().ResolveAddress(target);
        }

        address = original;
    }

    static void SetAddress(uintptr_t aAddress) noexcept
    {
        if (!original)
        {
            ResetAddress();
        }

        address = aAddress;
    }

    static auto Invoke(Args... aArgs)
    {
        return reinterpret_cast<Callable>(GetAddress())(std::forward<Args>(aArgs)...);
    }

    static auto InvokeOriginal(Args... aArgs)
    {
        return reinterpret_cast<Callable>(GetOriginalAddress())(std::forward<Args>(aArgs)...);
    }

private:
    static inline uintptr_t address = 0;
    static inline uintptr_t original = 0;
};

template<auto A, typename C, typename R, typename... Args>
class RawFunc<A, R (C::*)(Args...)> : public RawFunc<A, R (*)(C*, Args...)>
{
public:
    using Base = RawFunc<A, R (*)(C*, Args...)>;
    using Base::Base;
};

template<uintptr_t A, typename T>
class RawVFunc {};

template<uintptr_t A, typename C, typename R, typename... Args>
class RawVFunc<A, R (*)(C*, Args...)> : public RawBase
{
public:
    using Type = R (*)(C*, Args...);
    using Callable = Type;

    static constexpr uintptr_t offset = A;

    constexpr RawVFunc() = default;

    auto operator()(C* aContext, Args... aArgs) const
    {
        auto vft = *reinterpret_cast<uintptr_t*>(aContext);
        auto callable = *reinterpret_cast<Callable*>(vft + offset);
        return callable(aContext, std::forward<Args>(aArgs)...);
    }
};

template<auto A, typename C, typename R, typename... Args>
class RawVFunc<A, R (C::*)(Args...)> : public RawVFunc<A, R (*)(C*, Args...)>
{
public:
    using Base = RawVFunc<A, R (*)(C*, Args...)>;
    using Base::Base;
};

template<auto A, typename T>
class RawPtr : public RawBase
{
public:
    using Type = std::conditional_t<std::is_void_v<std::remove_pointer_t<T>>, void*, std::remove_pointer_t<T>>;
    using ConstType = std::add_const_t<Type>;

    static constexpr auto target = A;
    static constexpr bool indirect = std::is_pointer_v<T> && !std::is_void_v<std::remove_pointer_t<T>>;

    constexpr RawPtr() = default;

    operator bool() const noexcept
    {
        return GetPtr() != nullptr;
    }

    [[nodiscard]] operator Type&() const
    {
        if constexpr (indirect)
        {
            return **GetPtr();
        }
        else
        {
            return *GetPtr();
        }
    }

    [[nodiscard]] operator Type*() const
    {
        if constexpr (indirect)
        {
            return *GetPtr();
        }
        else
        {
            return GetPtr();
        }
    }

    [[nodiscard]] Type* operator->() const
    {
        if constexpr (indirect)
        {
            return *GetPtr();
        }
        else
        {
            return GetPtr();
        }
    }

    [[nodiscard]] T& operator[](size_t aIndex) const
    {
        return GetPtr()[aIndex];
    }

    RawPtr& operator=(T&& aRhs) const noexcept
    {
        *GetPtr() = aRhs;
        return *this;
    }

    [[nodiscard]] T* GetPtr() const noexcept
    {
        return reinterpret_cast<T*>(GetAddress());
    }

    [[nodiscard]] T& GetRef() const noexcept
    {
        return *reinterpret_cast<T*>(GetAddress());
    }

    static uintptr_t GetAddress() noexcept
    {
        static_assert(std::is_integral_v<decltype(target)>, "Unsupported address type");

        if constexpr (sizeof(target) == sizeof(uintptr_t))
        {
            static uintptr_t addr = target ? target + GetImageBase() : 0;
            return addr;
        }
        else
        {
            static uintptr_t addr = AddressResolver::GetDefault().ResolveAddress(target);
            return addr;
        }
    }

    static T* Get()
    {
        return reinterpret_cast<T*>(GetAddress());
    }

    static T& Ref()
    {
        return *reinterpret_cast<T*>(GetAddress());
    }

    static void Set(ConstType& aValue)
    {
        Ref() = aValue;
    }
};

template<uintptr_t A, typename T>
class OffsetPtr
{
public:
    using Type = T;
    using ValueType = std::conditional_t<std::is_void_v<std::remove_pointer_t<T>>, void*, std::remove_pointer_t<T>>;

    static constexpr uintptr_t offset = A;
    static constexpr bool indirect = std::is_pointer_v<T> && !std::is_void_v<std::remove_pointer_t<T>>;

    constexpr OffsetPtr(uintptr_t aBase)
        : address(aBase + offset)
    {
    }

    constexpr OffsetPtr(const void* aBase)
        : address(reinterpret_cast<uintptr_t>(aBase) + offset)
    {
    }

    [[nodiscard]] operator bool() const
    {
        if constexpr (std::is_same_v<ValueType, bool>)
        {
            return GetValuePtr() && *GetValuePtr();
        }
        else
        {
            return GetValuePtr();
        }
    }

    [[nodiscard]] operator ValueType&() const
    {
        return *GetValuePtr();
    }

    [[nodiscard]] operator ValueType*() const
    {
        return GetValuePtr();
    }

    [[nodiscard]] ValueType* operator->() const
    {
        return GetValuePtr();
    }

    OffsetPtr& operator=(Type&& aRhs) const noexcept
    {
        *GetPtr() = aRhs;
        return *this;
    }

    OffsetPtr& operator=(const Type& aRhs) const noexcept
    {
        *GetPtr() = aRhs;
        return *this;
    }

    [[nodiscard]] Type* GetPtr() const noexcept
    {
        return reinterpret_cast<Type*>(GetAddress());
    }

    [[nodiscard]] ValueType* GetValuePtr() const noexcept
    {
        if constexpr (indirect)
        {
            return *GetPtr();
        }
        else
        {
            return GetPtr();
        }
    }

    [[nodiscard]] uintptr_t GetAddress() const noexcept
    {
        return address;
    }

    static Type* Ptr(const void* aBase)
    {
        return OffsetPtr(aBase).GetPtr();
    }

    static Type& Ref(const void* aBase)
    {
        return *OffsetPtr(aBase).GetPtr();
    }

    static uintptr_t Addr(const void* aBase)
    {
        return reinterpret_cast<uintptr_t>(OffsetPtr(aBase).GetPtr());
    }

    static void Set(const void* aBase, const Type& aValue)
    {
        *OffsetPtr(aBase).GetPtr() = aValue;
    }

    static ValueType* ValuePtr(const void* aBase)
    {
        return OffsetPtr(aBase).GetValuePtr();
    }

    static ValueType& ValueRef(const void* aBase)
    {
        return *OffsetPtr(aBase).GetValuePtr();
    }

    static uintptr_t ValueAddr(const void* aBase)
    {
        return reinterpret_cast<uintptr_t>(OffsetPtr(aBase).GetValuePtr());
    }

    static void SetValue(const void* aBase, const ValueType& aValue)
    {
        *OffsetPtr(aBase).GetValuePtr() = aValue;
    }

    uintptr_t address;
};
}
