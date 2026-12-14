// -fno-diagnostics-display-as prints types as they are declared.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection -fno-diagnostics-display-as" }

#include <meta>
#include <string>

template<typename T>
consteval std::string box_name ()
{
  return "box";
}

template<typename V>
struct [[=std::meta::display_as{^^box_name}]] Box { };

void
g ()
{
  Box<int> b = 42; // { dg-error "type 'Box<int>' requested" }
}
