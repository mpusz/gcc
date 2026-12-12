// A template that a std::meta::display_as function instantiates with errors
// is reported when the program uses it later, whether it is a function, a
// class or a variable template.  The display_as function runs here only for a
// warning, so whether the program compiles must not depend on the warning.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
constexpr int fn () { static_assert (sizeof (T) == 0); return 1; } // { dg-bogus "static assertion" }

template<typename T>
struct cls { static_assert (sizeof (T) == 0); static constexpr int v = 1; }; // { dg-bogus "static assertion" }

template<typename T>
constexpr int var = [] { static_assert (sizeof (T) == 0); return 1; } (); // { dg-bogus "static assertion" }

template<typename T>
consteval std::string show ()
{
  (void) fn<T> ();
  (void) cls<T>::v;
  (void) var<T>;
  return "Pretty";
}

struct [[nodiscard]] [[=std::meta::display_as{^^show}]] Widget { int x; };

Widget make () { return {}; }

void
g ()
{
  make (); // { dg-warning "ignoring returned value" }
}

int a = fn<Widget> (); // { dg-error "'constexpr int fn\\(\\) \\\[with T = Widget\\\]' is ill-formed; its errors were not shown" }
cls<Widget> b; // { dg-error "'cls<Widget>' is ill-formed; its errors were not shown" }
int c = var<Widget>; // { dg-error "'var<Widget>' is ill-formed; its errors were not shown" }
