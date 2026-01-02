#include "parser.h"
#include <iostream>
#include <sstream>

SyntaxAnalyzer::SyntaxAnalyzer(Lexer& skan, std::ofstream& vivod) : skan(skan), vivod(vivod), yes_error(false), koren(nullptr) {
    token = skan.sled_token();
}

SyntaxAnalyzer::~SyntaxAnalyzer() {
    if (koren)
    {
        delete koren;
    }
}

void SyntaxAnalyzer::sled_token() {
    if (token.type != TokenType::END_OF_FILE)
    {
        token = skan.sled_token();
    }
}

bool SyntaxAnalyzer::pr_token(TokenType ozhidayemyyTip, const std::string& ozhidayemoyeZnacheniye) {
    return token.type == ozhidayemyyTip && (ozhidayemoyeZnacheniye.empty() || token.zn == ozhidayemoyeZnacheniye);
}

void SyntaxAnalyzer::sl_token(TokenType ozhidayemyyTip, const std::string& ozhidayemoyeZnacheniye) {
    if (pr_token(ozhidayemyyTip, ozhidayemoyeZnacheniye))
    {
        sled_token();
    }
    else
    {
        std::stringstream soobshcheniyeObOshibke;
        soobshcheniyeObOshibke << "Expected ";
        if (!ozhidayemoyeZnacheniye.empty())
        {
            soobshcheniyeObOshibke << "'" << ozhidayemoyeZnacheniye << "'";
        }
        else
        {
            switch (ozhidayemyyTip) {
            case TokenType::KEYWORD:
                soobshcheniyeObOshibke << "keyword";
                break;
            case TokenType::IDENTIFIER:
                soobshcheniyeObOshibke << "identifier";
                break;
            case TokenType::CONSTANT:
                soobshcheniyeObOshibke << "constant";
                break;
            case TokenType::OPERATOR:
                soobshcheniyeObOshibke << "operator";
                break;
            case TokenType::SEPARATOR:
                soobshcheniyeObOshibke << "separator";
                break;
            case TokenType::UNKNOWN:
                soobshcheniyeObOshibke << "unknown token";
                break;
            case TokenType::END_OF_FILE:
                soobshcheniyeObOshibke << "end of file";
                break;
            default:
                soobshcheniyeObOshibke << "token";
                break;
            }
        }
        soobshcheniyeObOshibke << ", but found '" << token.zn << "'";
        error(soobshcheniyeObOshibke.str());
    }
}

void SyntaxAnalyzer::error(const std::string& soobshcheniye) {
    vivod << "SYNTAX ERROR at line " << token.line << ", pos " << token.pos << ": " << soobshcheniye << std::endl;
    yes_error = true;
}

bool SyntaxAnalyzer::analyzeSyntax() {
    vivod << "\n\nSYNTAX ANALYSIS RESULTS:\n\n";
    koren = razbor();
    if (token.type != TokenType::END_OF_FILE && !yes_error)
    {
        error("Unexpected tokens after program end: '" + token.zn + "'");
    }
    if (!yes_error)
    {
        vivod << "Syntax analysis completed successfully!\n";
        vivod << "\nPARSE TREE:\n";
        vivod_dereva(koren, 0);
    }
    else 
    {
        vivod << "\nSyntax analysis completed with errors.\n";
    }

    return !yes_error;
}

SyntaxNode* SyntaxAnalyzer::razbor() {
    SyntaxNode* uzel = new SyntaxNode("Program");
    uzel->appendChild(razbor_nac());
    uzel->appendChild(razbor_ob());
    uzel->appendChild(razbor_op());

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_nac() {
    SyntaxNode* uzel = new SyntaxNode("ProgramHeader");
    if (pr_token(TokenType::KEYWORD, "procedure"))
    {
        uzel->appendChild(new SyntaxNode("procedure", token));
        sled_token();
    }
    else
    {
        error("Expected 'procedure'");
        uzel->appendChild(new SyntaxNode("procedure"));
        return uzel;
    }
    uzel->appendChild(razbor_ima());
    if (pr_token(TokenType::SEPARATOR, ";"))
    {
        uzel->appendChild(new SyntaxNode(";", token));
        sled_token();
    }
    else
    {
        error("Expected ';' after program name");
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_ima() {
    SyntaxNode* uzel = new SyntaxNode("ProgramName");
    if (token.type == TokenType::IDENTIFIER)
    {
        uzel->appendChild(new SyntaxNode("Id", token));
        sled_token();
    }
    else
    {
        error("Expected program name identifier");
        uzel->appendChild(new SyntaxNode("Id"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_ob() {
    SyntaxNode* uzel = new SyntaxNode("Declarations");
    if (pr_token(TokenType::KEYWORD, "var"))
    {
        uzel->appendChild(new SyntaxNode("var", token));
        sled_token();
        Token sochranennyyToken = token;
        SyntaxNode* uzelSpiskaObyavleniy = razbor_sp_ob();
        uzel->appendChild(uzelSpiskaObyavleniy);
        if (uzelSpiskaObyavleniy->childNodes.size() == 1 && uzelSpiskaObyavleniy->childNodes[0]->nodeLabel == "EP" && pr_token(TokenType::KEYWORD, "begin"))
        {
            error("Expected variable declarations after 'var'");
        }
    }
    else
    {
        uzel->appendChild(new SyntaxNode("EP"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_sp_ob() {
    SyntaxNode* uzel = new SyntaxNode("DeclarationList");

    if (token.type == TokenType::IDENTIFIER)
    {
        uzel->appendChild(razbor_one_ob());
        uzel->appendChild(razbor_sp_ob());
    }
    else
    {
        uzel->appendChild(new SyntaxNode("EP"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_one_ob() {
    SyntaxNode* uzel = new SyntaxNode("SingleDeclaration");
    uzel->appendChild(razbor_sp_per());
    if (pr_token(TokenType::SEPARATOR, ":"))
    {
        uzel->appendChild(new SyntaxNode(":", token));
        sled_token();
    }
    else
    {
        error("Expected ':' after variable list");
    }
    uzel->appendChild(razbor_tipov());
    if (pr_token(TokenType::SEPARATOR, ";"))
    {
        uzel->appendChild(new SyntaxNode(";", token));
        sled_token();
    }
    else
    {
        error("Expected ';' after type declaration");
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_sp_per() {
    SyntaxNode* uzel = new SyntaxNode("VariableList");

    if (token.type == TokenType::IDENTIFIER)
    {
        uzel->appendChild(new SyntaxNode("Id", token));
        sled_token();
        if (pr_token(TokenType::SEPARATOR, ","))
        {
            uzel->appendChild(new SyntaxNode(",", token));
            sled_token();
            uzel->appendChild(razbor_sp_per());
        }
        else
        {
            uzel->appendChild(new SyntaxNode("EP"));
        }
    }
    else
    {
        error("Expected identifier in variable list");
        uzel->appendChild(new SyntaxNode("Id"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_tipov() {
    SyntaxNode* uzel = new SyntaxNode("DataType");
    if (pr_token(TokenType::KEYWORD, "integer"))
    {
        uzel->appendChild(new SyntaxNode("integer", token));
        sled_token();
    }
    else
    {
        error("Expected 'integer' type");
        uzel->appendChild(new SyntaxNode("integer"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_op() {
    SyntaxNode* uzel = new SyntaxNode("StatementBlock");
    if (pr_token(TokenType::KEYWORD, "begin"))
    {
        uzel->appendChild(new SyntaxNode("begin", token));
        sled_token();
    }
    else
    {
        error("Expected 'begin'");
        uzel->appendChild(new SyntaxNode("begin"));
    }
    uzel->appendChild(razbor_posl_op());
    if (pr_token(TokenType::KEYWORD, "end"))
    {
        uzel->appendChild(new SyntaxNode("end", token));
        sled_token();
    }
    else
    {
        error("Expected 'end'");
        uzel->appendChild(new SyntaxNode("end"));
    }
    if (pr_token(TokenType::SEPARATOR, ";"))
    {
        uzel->appendChild(new SyntaxNode(";", token));
        sled_token();
    }
    else
    {
        error("Expected ';' after end");
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_posl_op() {
    SyntaxNode* uzel = new SyntaxNode("StatementSequence");
    if (token.type == TokenType::IDENTIFIER || pr_token(TokenType::KEYWORD, "repeat"))
    {
        uzel->appendChild(razbor_one_op());
        uzel->appendChild(razbor_posl_op());
    }
    else
    {
        uzel->appendChild(new SyntaxNode("EP"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_one_op() {
    SyntaxNode* uzel = new SyntaxNode("SingleStatement");
    if (token.type == TokenType::IDENTIFIER)
    {
        uzel->appendChild(new SyntaxNode("Id", token));
        sled_token();
        if (pr_token(TokenType::OPERATOR, ":="))
        {
            uzel->appendChild(new SyntaxNode(":=", token));
            sled_token();
        }
        else
        {
            error("Expected ':='");
            uzel->appendChild(new SyntaxNode(":="));
        }
        uzel->appendChild(razbor_prim());
        if (pr_token(TokenType::SEPARATOR, ";"))
        {
            uzel->appendChild(new SyntaxNode(";", token));
            sled_token();
        }
        else
        {
            error("Expected ';' after expression");
        }
    }
    else if (pr_token(TokenType::KEYWORD, "repeat"))
    {
        uzel->appendChild(new SyntaxNode("repeat", token));
        sled_token();
        SyntaxNode* uzelPosledovatelnostiOperatorov = razbor_posl_op();
        uzel->appendChild(uzelPosledovatelnostiOperatorov);
        if (uzelPosledovatelnostiOperatorov->childNodes.empty() || (uzelPosledovatelnostiOperatorov->childNodes[0] && uzelPosledovatelnostiOperatorov->childNodes[0]->nodeLabel == "EP"))
        {
            error(" Expected variable declarations after 'repeat'");
        }

        if (pr_token(TokenType::KEYWORD, "until"))
        {
            uzel->appendChild(new SyntaxNode("until", token));
            sled_token();
        }
        else
        {
            error("Expected 'until'");
            uzel->appendChild(new SyntaxNode("until"));
        }
        uzel->appendChild(razbor_ysl());

        if (pr_token(TokenType::SEPARATOR, ";"))
        {
            uzel->appendChild(new SyntaxNode(";", token));
            sled_token();
        }
        else
        {
            error("Expected ';' after condition");
        }
    }
    else
    {
        error("Expected identifier or 'repeat'");
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_prim() {
    SyntaxNode* uzel = new SyntaxNode("Expression");
    uzel->appendChild(razbor_prost_prim());
    if (pr_token(TokenType::OPERATOR, "+") || pr_token(TokenType::OPERATOR, "-"))
    {
        uzel->appendChild(new SyntaxNode(token.zn, token));
        sled_token();
        uzel->appendChild(razbor_prim());
    }
    else
    {
        uzel->appendChild(new SyntaxNode("EP"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_prost_prim() {
    SyntaxNode* uzel = new SyntaxNode("SimpleExpression");
    if (token.type == TokenType::IDENTIFIER)
    {
        uzel->appendChild(new SyntaxNode("Id", token));
        sled_token();
    }
    else if (token.type == TokenType::CONSTANT)
    {
        uzel->appendChild(new SyntaxNode("Const", token));
        sled_token();
    }
    else if (pr_token(TokenType::SEPARATOR, "("))
    {
        uzel->appendChild(new SyntaxNode("(", token));
        sled_token();
        uzel->appendChild(razbor_prim());
        if (pr_token(TokenType::SEPARATOR, ")"))
        {
            uzel->appendChild(new SyntaxNode(")", token));
            sled_token();
        }
        else
        {
            error("Expected ')'");
            uzel->appendChild(new SyntaxNode(")"));
        }
    }
    else
    {
        error("Expected identifier, constant, or '('");
        uzel->appendChild(new SyntaxNode("Id"));
    }

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_ysl() {
    SyntaxNode* uzel = new SyntaxNode("Condition");
    uzel->appendChild(razbor_prim());
    uzel->appendChild(razbor_sravn());
    uzel->appendChild(razbor_prim());

    return uzel;
}

SyntaxNode* SyntaxAnalyzer::razbor_sravn() {
    SyntaxNode* uzel = new SyntaxNode("ComparisonOperator");
    if (pr_token(TokenType::OPERATOR, "=") || pr_token(TokenType::OPERATOR, "<>") || pr_token(TokenType::OPERATOR, ">") || pr_token(TokenType::OPERATOR, "<"))
    {
        uzel->appendChild(new SyntaxNode(token.zn, token));
        sled_token();
    }
    else
    {
        error("Expected comparison operator (=, <>, >, <)");
        uzel->appendChild(new SyntaxNode("="));
    }

    return uzel;
}

void SyntaxAnalyzer::displayTree(SyntaxNode* koren) {
}

void SyntaxAnalyzer::vivod_dereva(SyntaxNode* uzel, int glubina, const std::string& prefiks) {
    if (!uzel) {
        return;
    }
    if (uzel->nodeLabel == "EP")
    {
        return;
    }

    for (int i = 0; i < glubina; i++)
    {
        vivod << "  ";
    }
    vivod << uzel->nodeLabel;
    if (!uzel->nodeToken.zn.empty() && uzel->nodeToken.line > 0)
    {
        vivod << " (" << uzel->nodeToken.zn << ")";
        vivod << " [line: " << uzel->nodeToken.line << "]";
    }
    vivod << std::endl;
    for (size_t idx = 0; idx < uzel->childNodes.size(); ++idx)
    {
        if (uzel->childNodes[idx] && uzel->childNodes[idx]->nodeLabel != "EP")
        {
            vivod_dereva(uzel->childNodes[idx], glubina + 1);
        }
    }
}