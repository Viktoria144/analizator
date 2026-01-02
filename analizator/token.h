#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum class TokenType {
    KEYWORD,
    IDENTIFIER,
    CONSTANT,
    OPERATOR,
    SEPARATOR,
    UNKNOWN,
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string zn;
    int line;
    int pos;
    Token(TokenType t = TokenType::UNKNOWN, const std::string& v = "", int l = 0, int p = 0) : type(t), zn(v), line(l), pos(p) { }
};

#endif