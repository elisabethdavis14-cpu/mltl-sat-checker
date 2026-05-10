#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum TokenType{
    TOK_LP,
    TOK_RP,
    TOK_LB,
    TOK_RB,
    TOK_COMMA,
    TOK_INT,
    TOK_P,
    TOK_LNOT,
    TOK_LAND,
    TOK_LOR,
    TOK_RA,
    TOK_LRA,
    TOK_U,
    TOK_R,
    TOK_G,
    TOK_F,
    TOK_TRUE,
    TOK_FALSE,
};

struct Token{
    TokenType type;
    int n;
};

std::vector<Token> lexer(const std::string& line);

#endif