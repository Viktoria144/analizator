#include <iostream>
#include <fstream>
#include "lexer.h"
#include "hashtable.h"
#include "parser.h"
#include "semantic.h"

std::string type_t(TokenType tip) {
    std::string opisaniyeTipa;
    switch (tip) {
    case TokenType::KEYWORD:
        opisaniyeTipa = "KEYWORD";
        break;
    case TokenType::IDENTIFIER:
        opisaniyeTipa = "ID";
        break;
    case TokenType::CONSTANT:
        opisaniyeTipa = "CONST";
        break;
    case TokenType::OPERATOR:
        opisaniyeTipa = "OPERATOR";
        break;
    case TokenType::SEPARATOR:
        opisaniyeTipa = "SEPARATOR";
        break;
    case TokenType::UNKNOWN:
        opisaniyeTipa = "UNKNOWN";
        break;
    case TokenType::END_OF_FILE:
        opisaniyeTipa = "EOF";
        break;
    default:
        opisaniyeTipa = "UNKNOWN";
        break;
    }
    return opisaniyeTipa;
}

int main() {
    const std::string input_file = "input.txt";
    const std::string output_file = "output.txt";
    std::ofstream ochistitFayl(output_file);
    Lexer token_scan(input_file);
    HashTable mas_t;
    std::ofstream vivod(output_file, std::ios::app);
    if (!vivod.is_open())
    {
        std::cerr << "Could not open output file!";
        return 1;
    }
    vivod << "LEXICAL ANALYSIS RESULTS:\n\n";
    bool lex_error = false;
    int kol_t = 0;
    while (token_scan.dostypni_token())
    {
        Token token = token_scan.sled_token();
        kol_t++;
        if (token.type == TokenType::END_OF_FILE)
        {
            break;
        }
        std::string str_type = type_t(token.type);
        vivod << str_type << ": " << token.zn << std::endl;
        if (token.type == TokenType::UNKNOWN)
        {
            vivod << "LEXICAL ERROR at line " << token.line << ", pos " << token.pos << ": Invalid lexeme '" << token.zn << "'" << std::endl;
            lex_error = true;
        }
        else
        {
            VarData inf;
            inf.id = token.zn;
            switch (token.type) {
            case TokenType::KEYWORD:
                inf.type = "KEYWORD";
                break;
            case TokenType::IDENTIFIER:
                inf.type = "ID";
                break;
            case TokenType::CONSTANT:
                inf.type = "CONST";
                break;
            case TokenType::OPERATOR:
                inf.type = "OPERATOR";
                break;
            case TokenType::SEPARATOR:
                inf.type = "SEPARATOR";
                break;
            default:
                inf.type = "UNKNOWN";
                break;
            }
            inf.lineNum = token.line;
            inf.kol_pos = token.pos;
            mas_t.dobavit_zapis(inf);
        }
    }
    vivod << std::endl << "HASH TABLE:" << std::endl;
    vivod.close();
    mas_t.zap_file(output_file);
    vivod.open(output_file, std::ios::app);
    if (!vivod.is_open())
    {
        std::cerr << "Could not open output file for syntax analysis!" << std::endl;
        return 1;
    }
    if (!lex_error)
    {
        Lexer parse_scan(input_file);
        SyntaxAnalyzer parser(parse_scan, vivod);
        bool sint_ok = parser.analyzeSyntax();
        if (sint_ok)
        {
            MeaningChecker semantic(parser.getSyntaxTree(), vivod);
            semantic.pr();
        }
    }
    else
    {
        vivod << "\nSkipping syntax and semantic analysis due to lexical errors\n";
    }
    vivod.close();

    return 0;
}