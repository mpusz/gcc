// A display_as function that is ill-formed for the type leaves the type
// spelled as declared, and its errors are not reported.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string box_name ()
{
  return std::string (T::no_such_member);
}

template<typename V>
struct [[=std::meta::display_as{^^box_name}]] Box { };

void
g ()
{
  Box<int> b = 42; // { dg-error "type 'Box<int>' requested" }
  // { dg-bogus "no_such_member" "" { target *-*-* } 0 }
}
