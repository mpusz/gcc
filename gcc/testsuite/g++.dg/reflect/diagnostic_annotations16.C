// The elements of a pack in a parameter mapping are spelled by their
// std::meta::display_as annotation, like a single argument.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string name () { return "number " + std::to_string (T::value); }

template<int N>
struct [[=std::meta::display_as{^^name}]] S {
  static constexpr int value = N;
};

template<typename... Ts>
concept Two = sizeof... (Ts) >= 2; // { dg-message "the expression 'sizeof \\.\\.\\. \\(Ts \\.\\.\\.\\) >= 2 \\\[with Ts = \\{number 1\\}\\\]' evaluated to 'false'" }

template<typename... Ts> requires Two<Ts...> void f (Ts...) {}

void
g ()
{
  f (S<1>{}); // { dg-error "no matching function for call to 'f\\(number 1\\)'" }
}
