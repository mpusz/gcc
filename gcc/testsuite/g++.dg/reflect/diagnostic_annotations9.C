// The std::meta::explain message comes first, whatever its depth.  When
// explained concepts nest, the innermost one explains.  When the messages
// cover every failure, they replace the details of how the constraints were
// checked; a failure that no message covers keeps them.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection -fconcepts-diagnostics-depth=3" }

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
concept Small [[=std::meta::explain{^^too_big}]] = sizeof (T) <= 4;
// { dg-bogus "the expression 'sizeof \\(T\\) <= 4 \\\[with T = double\\\]' evaluated to 'false'" "" { target *-*-* } .-1 }
// { dg-message "the expression 'sizeof \\(T\\) <= 4 \\\[with T = long double\\\]' evaluated to 'false'" "" { target *-*-* } .-2 }

template<typename T>
concept Wrapper = Small<T>;

template<typename T>
concept Outer [[=std::meta::explain{^^outer_message}]] = Wrapper<T>;

template<Outer T>
void f (T) {} // { dg-message "'double' is too big" }

// Huge is not explained, so a failure of both keeps the trace.
template<typename T>
concept Huge = sizeof (T) > 16; // { dg-message "the expression 'sizeof \\(T\\) > 16 \\\[with T = long double\\\]' evaluated to 'false'" }

template<typename T>
  requires Small<T> || Huge<T>
void h (T) {} // { dg-message "'long double' is too big" }

void
g ()
{
  f (1.0); // { dg-error "no matching function" }
  h (1.0L); // { dg-error "no matching function" }
  // { dg-bogus "outer message" "" { target *-*-* } 0 }
}
