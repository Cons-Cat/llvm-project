// RUN: %clang_cc1 -std=c++11 -verify %s
// RUN: %clang_cc1 -std=c++23 -verify %s

[[clang::enable_if(x > 0, "positive")]] void select(int x); // expected-note {{candidate function not viable: requires single argument 'x', but no arguments were provided}}
[[clang::enable_if(x <= 0, "nonpositive")]] void select(int x); // expected-note {{candidate function not viable: requires single argument 'x', but no arguments were provided}}

void use_select() {
  select(1);
  select(0);
  select(-1);
  select(); // expected-error {{no matching function for call to 'select'}}
}

[[clang::enable_if(x == 1, "one")]] void redecl(int x);
[[clang::enable_if(x == 1, "one again")]] void redecl(int x) {}

void use_redecl() {
  redecl(1);
}

[[_Clang::__enable_if__(x == 7, "seven")]] void alternate_spelling(int x);

void use_alternate_spelling() {
  alternate_spelling(7);
}

[[clang::enable_if(x > 0, "positive"),
  clang::enable_if(x < 10, "single digit")]]
void multiple_attributes(int x);

void use_multiple_attributes() {
  multiple_attributes(1);
}

[[clang::enable_if(x > 0, "positive")]]
void first_declarator(int x), second_declarator(int x);

void use_multiple_declarators() {
  first_declarator(1);
  second_declarator(1);
}

template <typename T>
[[clang::enable_if(sizeof(T) > 1, "wide type")]] void function_template(T);

void use_function_template() {
  function_template(1);
}

[[clang::enable_if(x > 0, "positive")]] void defined(int x) {}

void use_definition() {
  defined(1);
}

void use_block_scope_declaration() {
  [[clang::enable_if(x > 0, "positive")]] void local(int x);
  local(1);
}

[[clang::enable_if(x == 1, "one")]] void overload(int x); // expected-note {{candidate disabled: one}}
[[clang::enable_if(x == 2, "two")]] void overload(int x); // expected-note {{candidate disabled: two}}

void use_overload() {
  overload(1);
  overload(2);
  overload(3); // expected-error {{no matching function for call to 'overload'}}
}

struct Member {
  [[clang::enable_if(x != 0, "nonzero")]] void f(int x); // expected-note {{candidate disabled: nonzero}}
};

struct DefinedMember {
  [[clang::enable_if(x > 0, "positive")]] void f(int x) {}
};

void use_member(Member &m) {
  m.f(1);
  m.f(0); // expected-error {{no matching member function for call to 'f'}}
}

void use_defined_member(DefinedMember &m) {
  m.f(1);
}

[[clang::enable_if(missing > 0, "bad")]] void bad_lookup(int x); // expected-error {{use of undeclared identifier 'missing'}}
[[clang::enable_if(true)]] void bad_arity(int x); // expected-error {{'clang::enable_if' attribute requires exactly 2 arguments}}
[[clang::enable_if(true, "not a function")]] int variable; // expected-warning {{'clang::enable_if' attribute only applies to functions}}

void trailing(int x) [[clang::enable_if(true, "not at the beginning of a declaration")]]; // expected-error {{'clang::enable_if' attribute cannot be applied to types}}
