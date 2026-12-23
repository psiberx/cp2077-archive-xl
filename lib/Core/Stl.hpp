#pragma once

#include <tsl/hopscotch_map.h>
#include <tsl/hopscotch_set.h>

namespace Core
{
template<class T>
using Vector = std::vector<T>;

template<class T>
using Set = tsl::hopscotch_set<T>;

template<class T, class Compare = std::less<T>, class Allocator = std::allocator<T>>
using SortedSet = std::set<T, Compare, Allocator>;

template<class T, class U>
using Map = tsl::hopscotch_map<T, U>;

template<class T, class U>
using SortedMap = std::map<T, U>;

template<class T>
using SharedPtr = std::shared_ptr<T>;

template<class T>
using WeakPtr = std::weak_ptr<T>;

template<class T>
using UniquePtr = std::unique_ptr<T>;

template<typename T>
struct ShareFromThis : std::enable_shared_from_this<T>
{
    SharedPtr<T> ToShared()
    {
        return std::enable_shared_from_this<T>::shared_from_this();
    }

    WeakPtr<T> ToWeak()
    {
        return std::enable_shared_from_this<T>::weak_from_this();
    }
};

template<typename T, typename... Args>
auto MakeShared(Args&&... aArgs)
{
    return std::make_shared<T>(std::forward<Args>(aArgs)...);
}

template<typename T, typename... Args>
auto MakeUnique(Args&&... aArgs)
{
    return std::make_unique<T>(std::forward<Args>(aArgs)...);
}
}
