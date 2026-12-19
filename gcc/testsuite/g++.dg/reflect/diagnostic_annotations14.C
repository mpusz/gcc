// A dependent specialization, like the class of a member template named in a
// candidate's signature, keeps its spelling: its std::meta::display_as
// function is not called.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string name () { return "S<" + std::to_string (T::value) + ">"; }

template<int N>
struct [[=std::meta::display_as{^^name}]] S { // { dg-bogus "while evaluating" }
  static constexpr int value = N;
  template<typename U> requires (sizeof (U) > 100) void g (U) {}
};

void
f ()
{
  S<1>{}.g (1); // { dg-error "no matching function for call to 'S<1>::g\\(int\\)'" }
}
