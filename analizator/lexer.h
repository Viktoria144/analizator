#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <string>
#include <fstream>

class Lexer {
private:
    std::ifstream file;
    std::string text;
    int poz;
    int kol_str;
    bool kon;

    char sled_simvol();
    void skip_spase();
    void skip_komm();
    bool pr_kol_slov(const std::string& tekst) const;
    Token ID();
    Token Kol();
    Token Simvol();
    Token razdelitel();

public:
    Lexer(const std::string& imyaFayla);
    ~Lexer();

    Token sled_token();
    bool dostypni_token() const;
};

#endif