// A template that a std::meta::display_as function instantiates with errors
// makes the program ill-formed even when the function runs only for a
// warning: the first error is reported, in its instantiation context.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
struct cls { static_assert (sizeof (T) == 0, "boom"); static constexpr int v = 1; }; // { dg-error "static assertion failed: boom" }

template<typename T>
consteval std::string show ()
{
  (void) cls<T>::v;
  return "Pretty";
}

struct [[nodiscard]] [[=std::meta::display_as{^^show}]] Widget { int x; }; // { dg-message "while evaluating 'show<Widget>\\(\\)'" }

Widget make () { return {}; }

void
g ()
{
  make (); // { dg-warning "ignoring returned value" }
}
