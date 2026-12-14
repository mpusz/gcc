// With -fno-diagnostics-explain, std::meta::explain messages are not given,
// and the details of how the constraints were checked are, as they are
// without annotations.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection -fno-diagnostics-explain -fconcepts-diagnostics-depth=3" }

#include <meta>
#include <string>

template<typename T>
consteval std::string too_big ()
{
  return "'" + std::string (std::meta::display_string_of (^^T)) + "' is too big";
}

template<typename T>
concept Small [[=std::meta::explain{^^too_big}]] = sizeof (T) <= 4;
// { dg-message "the expression 'sizeof \\(T\\) <= 4 \\\[with T = double\\\]' evaluated to 'false'" "" { target *-*-* } .-1 }

template<Small T>
void f (T) {}

void
g ()
{
  f (1.0); // { dg-error "no matching function" }
  // { dg-bogus "is too big" "" { target *-*-* } 0 }
}
