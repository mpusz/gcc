// Experimental std::meta::explain and std::meta::display_as annotations.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

#if __cpp_diagnostic_annotations != 202612L
#error "__cpp_diagnostic_annotations"
#endif

template<typename T>
consteval std::string small_message ()
{
  return "'" + std::string (std::meta::display_string_of (^^T))
	 + "' takes " + std::to_string (sizeof (T)) + " bytes";
}

template<typename T>
concept Small [[=std::meta::explain{^^small_message}]] = sizeof (T) <= 4;

template<Small T> void f (T) {}

template<typename T>
consteval std::string box_name ()
{
  return "box of "
	 + std::string (std::meta::display_string_of
			  (dealias (^^typename T::value_type)));
}

template<typename V>
struct [[=std::meta::display_as{^^box_name}]] Box { using value_type = V; };

void
g ()
{
  f (1.0); // { dg-error "no matching function" }
  // { dg-message "'double' takes 8 bytes" "" { target *-*-* } 20 }
  Box<int> b = 42; // { dg-error "type 'box of int' requested" }
}
