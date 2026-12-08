/*
 * Copyright 2026 Ingemar Hedvall
 * SPDX-License-Identifier: MIT
 */
%option reentrant bison-bridge noyywrap nounput noinput nodefault
%option extra-type="void*"

%{
#include <cerrno>
#include <cstdlib>
#include <cstring>

#include "formula_parser.hpp"
%}

HEX_NUMBER  0[xX]([[:xdigit:]]+)(\.[[:xdigit:]]*)?([pP][+-]?[0-9]+)?
DEC_NUMBER ([0-9]+(\.[0-9]*)?|\.[0-9]+)([eE][+-]?[0-9]+)?
IDENTIFIER [[:alpha:]_][[:alnum:]_]*

%%

[ \t\r\n]+                  ;
{HEX_NUMBER}|{DEC_NUMBER} {
  errno = 0;
  yylval->number = std::strtod(yytext, nullptr);
  if (errno == ERANGE) {
    return INVALID;
  }
  return NUMBER;
}
{IDENTIFIER} {
  yylval->identifier = static_cast<char*>(std::malloc(yyleng + 1));
  if (yylval->identifier == nullptr) {
    return INVALID;
  }
  std::memcpy(yylval->identifier, yytext, yyleng);
  yylval->identifier[yyleng] = '\0';
  return IDENTIFIER;
}
"||"                         return OROR;
"&&"                         return ANDAND;
"=="                         return EQUAL;
"!="                         return NOT_EQUAL;
"<="                         return LESS_EQUAL;
">="                         return GREATER_EQUAL;
"<<"                         return SHIFT_LEFT;
">>"                         return SHIFT_RIGHT;
[()+*/%<>&|^!~?,:-]         return yytext[0];
.                            return INVALID;

%%