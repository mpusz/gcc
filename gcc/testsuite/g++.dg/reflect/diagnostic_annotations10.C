// A std::meta::display_as annotation also applies to the label under a
// caret that names the type of an operand.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection -fdiagnostics-show-caret -fdiagnostics-show-labels" }

#include <meta>
#include <string>

template<typename T>
consteval std::string pretty () { return "Pretty"; }

template<typename T>
struct [[=std::meta::display_as{^^pretty}]] box { T value; };

int f (int);

void
g ()
{
  f (box<int>{}); // { dg-error "cannot convert 'Pretty' to 'int'" }
}

/* { dg-begin-multiline-output "" }
   f (box<int>{});
      ^~~~~~~~~~
      |
      Pretty
   { dg-end-multiline-output "" } */
// { dg-prune-output "initializing argument" }
