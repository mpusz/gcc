// The nearest public bases with an inherited std::meta::display_as give the
// text; if they give different texts, the class is spelled as declared.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string left_name () { return "left text"; }
template<typename T>
consteval std::string right_name () { return "right text"; }
template<typename T>
consteval std::string same_name () { return "same text"; }

struct [[=std::meta::display_as{^^left_name, true}]] left { };
struct [[=std::meta::display_as{^^right_name, true}]] right { };
struct [[=std::meta::display_as{^^same_name, true}]] same1 { };
struct [[=std::meta::display_as{^^same_name, true}]] same2 { };

struct both : left, right { };
struct agreed : same1, same2 { };
struct mid : right { };
struct nearer : mid, left { };
struct only_public : private left, right { };
struct v1 : virtual left { };
struct v2 : virtual left { };
struct diamond : v1, v2 { };

void
g ()
{
  both a = 1;        // { dg-error "type 'both' requested" }
  agreed b = 1;      // { dg-error "type 'same text' requested" }
  nearer c = 1;      // { dg-error "type 'left text' requested" }
  only_public d = 1; // { dg-error "type 'right text' requested" }
  diamond e = 1;     // { dg-error "type 'left text' requested" }
}
