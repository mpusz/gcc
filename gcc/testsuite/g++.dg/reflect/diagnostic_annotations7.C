// std::meta::explain also explains a concept whose requires-expression or
// substitution fails.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string no_foo ()
{
  return "no foo() in " + std::string (std::meta::display_string_of (^^T));
}

template<typename T>
concept HasFoo [[=std::meta::explain{^^no_foo}]] = requires (T t) { t.foo (); };

template<typename T>
concept HasBar [[=std::meta::explain{^^no_foo}]] = sizeof (typename T::bar) > 0; // { dg-error "is not a class, struct, or union type" }

template<HasFoo T> void f (T) {}
template<HasBar T> void h (T) {}

void
g ()
{
  f (1); // { dg-error "no matching function" }
  h (1); // { dg-error "no matching function" }
  // { dg-message "no foo\\(\\) in int" "" { target *-*-* } 0 }
}
