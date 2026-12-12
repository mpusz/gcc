// An inherited std::meta::display_as spells the classes derived from the
// annotated one, through public bases only; an empty text keeps the class
// spelled as declared.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string unit_name ()
{
  if constexpr (requires { T::symbol; })
    return std::string ("unit ") + T::symbol;
  else
    return "";
}

struct [[=std::meta::display_as{^^unit_name, true}]] unit_base { };
struct [[=std::meta::display_as{^^unit_name}]] not_inherited { };

template<const char *S>
struct named : unit_base { static constexpr const char *symbol = S; };

constexpr char m_sym[] = "m";
struct metre final : named<m_sym> { };
struct hidden : private named<m_sym> { };
struct nameless : unit_base { };
struct other : not_inherited { static constexpr const char *symbol = "x"; };

void
g ()
{
  metre a = 1;    // { dg-error "type 'unit m' requested" }
  hidden b = 1;   // { dg-error "type 'hidden' requested" }
  nameless c = 1; // { dg-error "type 'nameless' requested" }
  other d = 1;    // { dg-error "type 'other' requested" }
}
