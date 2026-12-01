// RUN: %clang_cc1 -std=c23 -verify %s

[[clang::overloadable, clang::enable_if(x > 0, "positive")]]
void select(int x);

[[clang::overloadable, clang::enable_if(x <= 0, "nonpositive")]]
void select(int x);

void use_select(void) {
  select(1);
  select(0);
}

[[clang::overloadable, clang::enable_if(x > 0, "positive only")]]
void positive_only(int x); // expected-note {{candidate disabled: positive only}}

void use_positive_only(void) {
  positive_only(0); // expected-error {{no matching function for call to 'positive_only'}}
}

[[clang::overloadable, clang::enable_if(x == 1, "one")]]
void redecl(int x);
[[clang::overloadable, clang::enable_if(x == 1, "one again")]]
void redecl(int x) {}

void use_redecl(void) {
  redecl(1);
}

[[_Clang::overloadable, _Clang::__enable_if__(x == 7, "seven")]]
void alternate_spelling(int x);

void use_alternate_spelling(void) {
  alternate_spelling(7);
}

[[clang::overloadable, clang::enable_if(x > 0, "positive")]]
void first_declarator(int x), second_declarator(int x);

void use_multiple_declarators(void) {
  first_declarator(1);
  second_declarator(1);
}

[[clang::overloadable, clang::enable_if(x > 0, "positive")]]
void defined(int x) {}

void use_definition(void) {
  defined(1);
}

[[clang::enable_if(missing, "bad")]] void bad_lookup(int x); // expected-error {{use of undeclared identifier 'missing'}}
[[clang::enable_if(1)]] void bad_arity(int x); // expected-error {{'clang::enable_if' attribute requires exactly 2 arguments}}
[[clang::enable_if(1, "not a function")]] int variable; // expected-warning {{'clang::enable_if' attribute only applies to functions}}

void trailing(int x) [[clang::enable_if(1, "not at the beginning of a declaration")]]; // expected-error {{'clang::enable_if' attribute cannot be applied to types}}
