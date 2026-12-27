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

namespace UsingDeclaration {
using std::function;
TemplateProbe<function> probe;
}

namespace UsingDirective {
using namespace std;
TemplateProbe<function> probe;
}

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

int main() {
    TemplateProbe<std::function> probe;
    (void)probe;
    {
        using std::function;
        TemplateProbe<function> block_probe;
        (void)block_probe;
    }
    {
        using namespace std;
        TemplateProbe<function> block_probe;
        (void)block_probe;
    }
    std::function<int(int)> f = [](int x) { return x * 2; };
    ReboundFunction rebound = [](int x) { return x * 2; };
    return f(21) == 42 && rebound(21) == 42 ? 0 : 1;
}
