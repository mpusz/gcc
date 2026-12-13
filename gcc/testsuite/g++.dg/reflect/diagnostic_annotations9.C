// The std::meta::explain message comes first, and the trace of how the
// constraints were checked stays as it is without annotations, down to the
// failed atomic constraint.  When explained concepts nest, the innermost one
// explains.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string too_big ()
{
  return "'" + std::string (std::meta::display_string_of (^^T)) + "' is too big";
}

template<typename T>
consteval std::string outer_message () { return "outer message"; }

template<typename T>
concept Small [[=std::meta::explain{^^too_big}]] = sizeof (T) <= 4; // { dg-message "the expression 'sizeof \\(T\\) <= 4 \\\[with T = double\\\]' evaluated to 'false'" }

template<typename T>
concept Wrapper = Small<T>;

template<typename T>
concept Outer [[=std::meta::explain{^^outer_message}]] = Wrapper<T>;

template<Outer T>
void f (T) {} // { dg-message "'double' is too big" }

void
g ()
{
  f (1.0); // { dg-error "no matching function" }
  // { dg-bogus "outer message" "" { target *-*-* } 0 }
}
