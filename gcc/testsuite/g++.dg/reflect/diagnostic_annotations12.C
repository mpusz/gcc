// A std::meta::explain or std::meta::display_as function that cannot be
// called with the annotated entity's template arguments, or whose result is
// not a range of char, makes the program ill-formed; each failure is
// reported once, with its cause.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T, typename U>
consteval std::string two () { return "two"; }

consteval std::string plain () { return "plain"; }

template<typename T>
consteval int number () { return 42; }

template<typename T>
concept A [[=std::meta::explain{^^two}]] = sizeof (T) > 100; // { dg-error "no matching function for call to 'two<int>\\(\\)'" }
// { dg-message "while evaluating 'two<int>\\(\\)' for the 'std::meta::explain' annotation" "" { target *-*-* } .-1 }

template<typename T>
concept B [[=std::meta::explain{^^plain}]] = sizeof (T) > 100; // { dg-error "'plain' is not a function template" }
// { dg-message "while evaluating the 'std::meta::explain' annotation" "" { target *-*-* } .-1 }

template<typename T>
struct [[=std::meta::display_as{^^number}]] N { }; // { dg-message "while evaluating 'number<N<int> >\\(\\)' for the 'std::meta::display_as' annotation" }

template<A T> void fa (T) {}
template<B T> void fb (T) {}

void
g ()
{
  fa (1); // { dg-error "no matching function" }
  fa (2); // { dg-error "no matching function" }
  fb (1); // { dg-error "no matching function" }
  N<int> n = 1; // { dg-error "type 'N<int>' requested" }
  // { dg-error "no matching function for call to 'define_static_string\\(int\\)'" "" { target *-*-* } .-1 }
  N<int> m = 2; // { dg-error "type 'N<int>' requested" }
}
