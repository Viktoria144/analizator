#ifndef PARSER_H
#define PARSER_H

#include "token.h"
#include "lexer.h"
#include <vector>
#include <string>
#include <fstream>

struct SyntaxNode {
    std::string nodeLabel;
    Token nodeToken;
    std::vector<SyntaxNode*> childNodes;
    SyntaxNode(const std::string& label) : nodeLabel(label) { }
    SyntaxNode(const std::string& label, const Token& tok) : nodeLabel(label), nodeToken(tok) { }

    ~SyntaxNode() {
        for (auto child : childNodes)
        {
            delete child;
        }
        childNodes.clear();
    }

    void appendChild(SyntaxNode* child) {
        childNodes.push_back(child);
    }
};

class SyntaxAnalyzer {
private:
    Lexer& skan;
    Token token;
    std::ofstream& vivod;
    bool yes_error;
    SyntaxNode* koren;
    void sled_token();
    void sl_token(TokenType ozhidayemyyTip, const std::string& ozhidayemoyeZnacheniye = "");
    void error(const std::string& soobshcheniye);
    bool pr_token(TokenType ozhidayemyyTip, const std::string& ozhidayemoyeZnacheniye = "");
    SyntaxNode* razbor();
    SyntaxNode* razbor_nac();
    SyntaxNode* razbor_ima();
    SyntaxNode* razbor_ob();
    SyntaxNode* razbor_sp_ob();
    SyntaxNode* razbor_one_ob();
    SyntaxNode* razbor_sp_per();
    SyntaxNode* razbor_tipov();
    SyntaxNode* razbor_op();
    SyntaxNode* razbor_posl_op();
    SyntaxNode* razbor_one_op();
    SyntaxNode* razbor_prim();
    SyntaxNode* razbor_prost_prim();
    SyntaxNode* razbor_ysl();
    SyntaxNode* razbor_sravn();
    void vivod_dereva(SyntaxNode* uzel, int glubina, const std::string& prefiks = "");

public:
    SyntaxAnalyzer(Lexer& lex, std::ofstream& out);
    ~SyntaxAnalyzer();
    bool analyzeSyntax();
    void displayTree(SyntaxNode* root);
    SyntaxNode* getSyntaxTree() const {
        return koren;
    }
};

#endif