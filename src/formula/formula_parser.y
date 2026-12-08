/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
%{
#include <cstdlib>

#include "formula_internal.h"

int yylex(YYSTYPE* value, void* scanner);
void yyerror(void* scanner, plot::formula_detail::ParseContext& context,
             const char* message);
%}

%define api.pure full
%define parse.error detailed
%parse-param { void* scanner }
%parse-param { plot::formula_detail::ParseContext& context }
%lex-param { void* scanner }

%union {
  double number;
  char* identifier;
  plot::formula_detail::Expression* expression;
}

%token <number> NUMBER
%token <identifier> IDENTIFIER
%token OROR ANDAND EQUAL NOT_EQUAL LESS_EQUAL GREATER_EQUAL SHIFT_LEFT SHIFT_RIGHT
%token INVALID

%type <expression> expression
%destructor { delete $$; } <expression>
%destructor { std::free($$); } <identifier>

%left OROR
%left ANDAND
%left '|'
%left '^'
%left '&'
%left EQUAL NOT_EQUAL
%left '<' LESS_EQUAL '>' GREATER_EQUAL
%left SHIFT_LEFT SHIFT_RIGHT
%left '+' '-'
%left '*' '/' '%'
%right UPLUS UMINUS '!' '~'
%right '?'

%%

input:
  expression {
    context.root.reset($1);
    $1 = nullptr;
  }
;

expression:
  NUMBER {
    $$ = plot::formula_detail::MakeNumber($1).release();
  }
| IDENTIFIER {
    auto result = plot::formula_detail::MakeIdentifier($1, context.error);
    std::free($1);
    $1 = nullptr;
    if (!result) {
      YYERROR;
    }
    $$ = result.release();
  }
| IDENTIFIER '(' expression ')' {
    auto argument = plot::formula_detail::ExpressionPtr($3);
    $3 = nullptr;
    auto result = plot::formula_detail::MakeFunction($1, std::move(argument),
                                                      context.error);
    std::free($1);
    $1 = nullptr;
    if (!result) {
      YYERROR;
    }
    $$ = result.release();
  }
| IDENTIFIER '(' expression ',' expression ')' {
    auto first = plot::formula_detail::ExpressionPtr($3);
    auto second = plot::formula_detail::ExpressionPtr($5);
    $3 = nullptr;
    $5 = nullptr;
    auto result = plot::formula_detail::MakeFunction(
        $1, std::move(first), std::move(second), context.error);
    std::free($1);
    $1 = nullptr;
    if (!result) {
      YYERROR;
    }
    $$ = result.release();
  }
| '(' expression ')' {
    $$ = $2;
    $2 = nullptr;
  }
| '+' expression %prec UPLUS {
    $$ = plot::formula_detail::MakeUnary(
        plot::formula_detail::UnaryOperator::kPlus,
        plot::formula_detail::ExpressionPtr($2)).release();
  }
| '-' expression %prec UMINUS {
    $$ = plot::formula_detail::MakeUnary(
        plot::formula_detail::UnaryOperator::kMinus,
        plot::formula_detail::ExpressionPtr($2)).release();
  }
| '!' expression {
    $$ = plot::formula_detail::MakeUnary(
        plot::formula_detail::UnaryOperator::kNot,
        plot::formula_detail::ExpressionPtr($2)).release();
  }
| '~' expression {
    $$ = plot::formula_detail::MakeUnary(
        plot::formula_detail::UnaryOperator::kBitwiseNot,
        plot::formula_detail::ExpressionPtr($2)).release();
  }
| expression '+' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kAdd,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '-' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kSubtract,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '*' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kMultiply,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '/' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kDivide,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '%' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kModulo,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '<' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kLess,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression LESS_EQUAL expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kLessEqual,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '>' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kGreater,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression GREATER_EQUAL expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kGreaterEqual,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression EQUAL expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kEqual,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression NOT_EQUAL expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kNotEqual,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '&' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kBitwiseAnd,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '|' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kBitwiseOr,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '^' expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kBitwiseXor,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression SHIFT_LEFT expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kShiftLeft,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression SHIFT_RIGHT expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kShiftRight,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression ANDAND expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kLogicalAnd,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression OROR expression {
    $$ = plot::formula_detail::MakeBinary(
        plot::formula_detail::BinaryOperator::kLogicalOr,
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3)).release();
  }
| expression '?' expression ':' expression {
    $$ = plot::formula_detail::MakeConditional(
        plot::formula_detail::ExpressionPtr($1),
        plot::formula_detail::ExpressionPtr($3),
        plot::formula_detail::ExpressionPtr($5)).release();
  }
;

%%

void yyerror(void* scanner, plot::formula_detail::ParseContext& context,
             const char* message) {
  (void)scanner;
  if (context.error.empty()) {
    context.error = message;
  }
}