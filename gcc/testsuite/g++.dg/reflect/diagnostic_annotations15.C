// The operand types of a binary operator that has no match are printed
// through std::meta::display_as too.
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

void
f ()
{
  S<1>{} + S<2>{}; // { dg-error "no match for 'operator\\+'.* \\(operand types are 'number 1' and 'number 2'\\)" }
}
