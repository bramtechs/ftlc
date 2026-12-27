// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#include <functional>
#include <type_traits>

template <template <class...> class>
struct TemplateProbe {
};

template <template <class...> class TT, class... A>
struct Rebind {
    using type = TT<A...>;
};

using ReboundFunction = Rebind<std::function, int(int)>::type;
static_assert(std::is_same_v<ReboundFunction, std::function<int(int)>>);

namespace Hiding {
template <class...>
struct function {
};
using Type = Rebind<function, int>::type;
static_assert(std::is_same_v<Type, function<int>>);
TemplateProbe<function> probe;
}

template <class T, template <class...> class Templ>
struct IsSpecialization : std::false_type {
};

template <class... T, template <class...> class Templ>
struct IsSpecialization<Templ<T...>, Templ> : std::true_type {
};

static_assert(IsSpecialization<std::function<void()>, std::function>::value);
static_assert(IsSpecialization<std::function<int(int)>, std::function>::value);
static_assert(!IsSpecialization<int, std::function>::value);

int twice(int x) {
    return x * 2;
}

int main() {
    TemplateProbe<std::function> probe;
    (void)probe;
    std::function lambda = [](int x) { return x * 2; };
    std::function pointer = &twice;
    std::function copy = lambda;
    ReboundFunction rebound = [](int x) { return x * 2; };
    static_assert(std::is_same_v<decltype(lambda), std::function<int(int)>>);
    static_assert(std::is_same_v<decltype(pointer), std::function<int(int)>>);
    static_assert(std::is_same_v<decltype(copy), std::function<int(int)>>);
    return lambda(21) == 42 && pointer(21) == 42 && copy(21) == 42 && rebound(21) == 42 ? 0 : 1;
}
