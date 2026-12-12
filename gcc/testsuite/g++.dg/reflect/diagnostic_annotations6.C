// The errors of a display_as function are dropped while a diagnostic is
// printed, but a program that uses the function itself is still rejected.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string show ()
{
  static_assert (sizeof (T) == 0, "boom");
  return "Pretty";
}

struct [[nodiscard]] [[=std::meta::display_as{^^show}]] Widget { int x; };
Widget make () { return {}; }

void
g ()
{
  make (); // { dg-warning "ignoring returned value of type 'Widget'" }
}

constexpr auto n = show<Widget> ().size (); // { dg-error "'consteval std::string show\\(\\) \\\[with T = Widget.*is ill-formed" }
