#include "lexer.h"
#include <cctype>
#include <iostream>

Lexer::Lexer(const std::string& imyaFayla) : poz(0), kol_str(0), kon(false) {
    file.open(imyaFayla);
    if (!file.is_open())
    {
        std::cerr << "Failed to open input file: " << imyaFayla << std::endl;
        kon = true;
    }
    else
    {
        std::getline(file, text);
        kol_str = 1;
    }
}

Lexer::~Lexer() {
    if (file.is_open())
    {
        file.close();
    }
}

char Lexer::sled_simvol() {
    if (poz >= text.length())
    {
        if (std::getline(file, text))
        {
            kol_str++;
            poz = 0;
            return '\n';
        }
        else
        {
            kon = true;
            return '\0';
        }
    }
    return text[poz++];
}

void Lexer::skip_spase() {
    while (!kon)
    {
        if (poz >= text.length())
        {
            if (!std::getline(file, text))
            {
                kon = true;
                return;
            }
            kol_str++;
            poz = 0;
            continue;
        }
        char simvol = text[poz];
        if (simvol == ' ' || simvol == '\t' || simvol == '\r')
        {
            poz++;
        }
        else
        {
            break;
        }
    }
}

void Lexer::skip_komm() {
    if (poz < text.length() && text[poz] == '{')
    {
        poz++;
        while (!kon) {
            if (poz >= text.length())
            {
                if (!std::getline(file, text))
                {
                    kon = true;
                    return;
                }
                kol_str++;
                poz = 0;
            }
            else
            {
                if (text[poz] == '}')
                {
                    poz++;
                    return;
                }
                poz++;
            }
        }
    }
}

bool Lexer::pr_kol_slov(const std::string& tekst) const {
    const std::string spisokKlyuchevykhSlov[] = { "procedure", "begin", "end", "var", "integer", "repeat", "until" };

    for (const auto& slovo : spisokKlyuchevykhSlov)
    {
        if (tekst == slovo)
        {
            return true;
        }
    }
    return false;
}

Token Lexer::ID() {
    std::string soderzhaniye;
    int nac = poz - 1;
    soderzhaniye += text[nac];
    while (poz < text.length())
    {
        char simvol = text[poz];
        if (std::isalnum(simvol) || simvol == '_')
        {
            soderzhaniye += simvol;
            poz++;
        }
        else
        {
            break;
        }
    }

    bool num_yes = false;
    size_t i = 0;
    while (i < soderzhaniye.length()) {
        if (std::isdigit(soderzhaniye[i]))
        {
            num_yes = true;
            break;
        }
        i++;
    }

    if (pr_kol_slov(soderzhaniye))
    {
        size_t pozSimvola = 0;
        while (pozSimvola < soderzhaniye.length()) {
            if (!std::isalpha(soderzhaniye[pozSimvola]))
            {
                return Token(TokenType::UNKNOWN, soderzhaniye, kol_str, nac + 1);
            }
            pozSimvola++;
        }
        return Token(TokenType::KEYWORD, soderzhaniye, kol_str, nac + 1);
    }

    if (num_yes)
    {
        return Token(TokenType::UNKNOWN, soderzhaniye, kol_str, nac + 1);
    }

    return Token(TokenType::IDENTIFIER, soderzhaniye, kol_str, nac + 1);
}

Token Lexer::Kol() {
    std::string soderzhaniye;
    int nac = poz - 1;
    soderzhaniye += text[nac];
    bool error = false;
    if (soderzhaniye == "0")
    {
    }
    else if (soderzhaniye == "0" && poz < text.length() && std::isdigit(text[poz]))
    {
        error = true;
    }
    while (poz < text.length() && !error)
    {
        char simvol = text[poz];
        if (std::isdigit(simvol))
        {
            soderzhaniye += simvol;
            poz++;
            if (soderzhaniye.length() >= 2 && soderzhaniye[0] == '0')
            {
                error = true;
            }
        }
        else if (std::isalpha(simvol) || simvol == '_')
        {
            error = true;
            soderzhaniye += simvol;
            poz++;
        }
        else
        {
            break;
        }
    }

    if (error)
    {
        return Token(TokenType::UNKNOWN, soderzhaniye, kol_str, nac + 1);
    }

    return Token(TokenType::CONSTANT, soderzhaniye, kol_str, nac + 1);
}

Token Lexer::Simvol() {
    std::string soderzhaniye;
    int nac = poz - 1;
    char pervyy = text[nac];
    soderzhaniye += pervyy;

    if (pervyy == ':' && poz < text.length() && text[poz] == '=')
    {
        soderzhaniye += '=';
        poz++;
        return Token(TokenType::OPERATOR, soderzhaniye, kol_str, nac + 1);
    }

    if (pervyy == '<' && poz < text.length() && text[poz] == '>')
    {
        soderzhaniye += '>';
        poz++;
        return Token(TokenType::OPERATOR, soderzhaniye, kol_str, nac + 1);
    }

    if (pervyy == ':')
    {
        return Token(TokenType::SEPARATOR, soderzhaniye, kol_str, nac + 1);
    }

    return Token(TokenType::OPERATOR, soderzhaniye, kol_str, nac + 1);
}

Token Lexer::razdelitel() {
    std::string soderzhaniye;
    int nac = poz - 1;
    soderzhaniye += text[nac];

    return Token(TokenType::SEPARATOR, soderzhaniye, kol_str, nac + 1);
}

Token Lexer::sled_token() {
    while (true)
    {
        skip_spase();
        if (kon)
        {
            return Token(TokenType::END_OF_FILE, "", kol_str, poz + 1);
        }
        if (poz < text.length() && text[poz] == '{')
        {
            skip_komm();
            continue;
        }
        char simvol = sled_simvol();
        if (simvol == '\0')
        {
            return Token(TokenType::END_OF_FILE, "", kol_str, poz + 1);
        }

        if (std::isalpha(simvol))
        {
            return ID();
        }
        else if (std::isdigit(simvol))
        {
            return Kol();
        }
        else if (simvol == ':' || simvol == '=' || simvol == '<' || simvol == '>' || simvol == '+' || simvol == '-')
        {
            return Simvol();
        }
        else if (simvol == ';' || simvol == ',' || simvol == '(' || simvol == ')')
        {
            return razdelitel();
        }
        else
        {
            std::string neizvestnayaStroka(1, simvol);
            return Token(TokenType::UNKNOWN, neizvestnayaStroka, kol_str, poz);
        }
    }
}

bool Lexer::dostypni_token() const {
    return !kon;
}