// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#include <functional>
#include <type_traits>

template <template <class...> class>
struct TemplateProbe {
};

template <class T, template <class...> class Templ>
struct IsSpecialization : std::false_type {
};

template <class... T, template <class...> class Templ>
struct IsSpecialization<Templ<T...>, Templ> : std::true_type {
};

static_assert(IsSpecialization<std::function<void()>, std::function>::value);
static_assert(IsSpecialization<std::function<int(int)>, std::function>::value);
static_assert(!IsSpecialization<int, std::function>::value);

int main() {
    TemplateProbe<std::function> probe;
    (void)probe;
    std::function<int(int)> f = [](int x) { return x * 2; };
    return f(21) == 42 ? 0 : 1;
}
