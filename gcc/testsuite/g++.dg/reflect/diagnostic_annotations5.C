// std::meta::display_as changes diagnostics only: the program sees the
// declared name through std::meta::display_string_of.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>
#include <string_view>

template<typename T>
consteval std::string pretty ()
{
  return "Pretty";
}

struct [[=std::meta::display_as{^^pretty}]] Widget { };

static_assert (std::meta::display_string_of (^^Widget) == std::string_view ("Widget"));

void
g ()
{
  Widget w = 1; // { dg-error "type 'Pretty' requested" }
}
