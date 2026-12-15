// A display_as function that is ill-formed for the type leaves the type
// spelled as declared, and the program is ill-formed: the error is reported
// with its cause once the diagnostic that needed the text is complete.
// { dg-do compile { target c++26 } }
// { dg-additional-options "-freflection" }

#include <meta>
#include <string>

template<typename T>
consteval std::string box_name ()
{
  return std::string (T::no_such_member); // { dg-error "'no_such_member' is not a member of 'Box<int>'" }
}

template<typename V>
struct [[=std::meta::display_as{^^box_name}]] Box { }; // { dg-message "while evaluating 'box_name<Box<int> >\\(\\)' for the 'std::meta::display_as' annotation of 'struct Box<int>'" }

void
g ()
{
  Box<int> b = 42; // { dg-error "type 'Box<int>' requested" }
  Box<int> c = 43; // { dg-error "type 'Box<int>' requested" }
}
