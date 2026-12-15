// An explain function that is not a constant expression gives no message, so
// the constraint trace is printed, and the program is ill-formed: the
// failure is reported with its cause after the diagnostic that needed it.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string throws () { throw 1; }

template<typename T>
concept Big [[=std::meta::explain{^^throws}]] = sizeof (T) > 100; // { dg-error "uncaught exception" }
// { dg-message "while evaluating 'throws<int>\\(\\)' for the 'std::meta::explain' annotation of" "" { target *-*-* } .-1 }
// { dg-message "evaluated to 'false'" "" { target *-*-* } .-2 }

template<Big T> void f (T) {}

void
g ()
{
  f (1); // { dg-error "no matching function" }
}
