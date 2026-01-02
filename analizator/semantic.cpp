#include "semantic.h"
#include "parser.h"
#include <iostream>
#include <sstream>
#include <stack>
#include <algorithm>
#include <iomanip>

static int id_metki = 1;

static void del_metka() {
    id_metki = 1;
}

static std::string new_metka() {
    return "m" + std::to_string(id_metki++);
}

static std::string post_predstav(SyntaxNode* uzel) {
    if (!uzel)
    {
        return "";
    }

    if (uzel->nodeLabel == "Declarations")
    {
        if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == "DeclarationList")
        {
            return post_predstav(uzel->childNodes[1]);
        }
        return "";
    }
    else if (uzel->nodeLabel == "DeclarationList")
    {
        if (uzel->childNodes.size() >= 1 && uzel->childNodes[0]->nodeLabel == "SingleDeclaration")
        {
            std::string tekushchaya = post_predstav(uzel->childNodes[0]);
            std::string ost = "";
            if (uzel->childNodes.size() > 1) {
                ost = post_predstav(uzel->childNodes[1]);
            }
            if (!tekushchaya.empty() && !ost.empty())
            {
                return tekushchaya + "\n" + ost;
            }
            return tekushchaya + ost;
        }
        return "";
    }
    else if (uzel->nodeLabel == "SingleDeclaration")
    {
        if (uzel->childNodes.size() >= 1 && uzel->childNodes[0]->nodeLabel == "VariableList")
        {
            return post_predstav(uzel->childNodes[0]);
        }
        return "";
    }
    else if (uzel->nodeLabel == "VariableList")
    {
        if (uzel->childNodes.size() > 0 && uzel->childNodes[0]->nodeLabel == "Id")
        {
            std::string name = uzel->childNodes[0]->nodeToken.zn;
            std::string rezult = name + " integer";
            if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == ",")
            {
                std::string ost = post_predstav(uzel->childNodes[2]);
                if (!ost.empty())
                {
                    return rezult + "\n" + ost;
                }
            }
            return rezult;
        }
        return "";
    }
    if (uzel->nodeLabel == "SingleStatement")
    {
        if (uzel->childNodes.size() >= 4 && uzel->childNodes[0]->nodeLabel == "Id" && uzel->childNodes[1]->nodeToken.zn == ":=")
        {
            std::string peremennaya = uzel->childNodes[0]->nodeToken.zn;
            std::string virazheniye = post_predstav(uzel->childNodes[2]);
            return virazheniye + " " + peremennaya + " :=";
        }
        else if (uzel->childNodes.size() >= 5 && uzel->childNodes[0]->nodeLabel == "repeat")
        {
            std::string nac_metka = new_metka();
            std::string kon_metka = new_metka();
            std::string telo = "";
            if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == "StatementSequence")
            {
                telo = post_predstav(uzel->childNodes[1]);
            }
            std::string usloviye = "";
            if (uzel->childNodes.size() > 3 && uzel->childNodes[3]->nodeLabel == "Condition")
            {
                usloviye = post_predstav(uzel->childNodes[3]);
            }
            std::string rezult = nac_metka + " DEFL\n";
            if (!telo.empty())
            {
                rezult += telo + "\n";
            }
            if (!usloviye.empty())
            {
                rezult += usloviye + " " + kon_metka + " BF\n";
            }
            else
            {
                rezult += kon_metka + " BF\n";
            }
            rezult += nac_metka + " BRL\n";
            rezult += kon_metka + " DEFL";
            return rezult;
        }
    }
    else if (uzel->nodeLabel == "Expression")
    {
        if (uzel->childNodes.size() == 1)
        {
            return post_predstav(uzel->childNodes[0]);
        }
        else if (uzel->childNodes.size() >= 3)
        {
            std::string levaya = post_predstav(uzel->childNodes[0]);
            std::string pravaya = post_predstav(uzel->childNodes[2]);
            std::string operatsiya = uzel->childNodes[1]->nodeToken.zn;
            return levaya + " " + pravaya + " " + operatsiya;
        }
    }
    else if (uzel->nodeLabel == "SimpleExpression")
    {
        if (uzel->childNodes.size() == 1)
        {
            SyntaxNode* docherniy = uzel->childNodes[0];
            if (docherniy->nodeLabel == "Id" || docherniy->nodeLabel == "Const")
            {
                return docherniy->nodeToken.zn;
            }
        }
        else if (uzel->childNodes.size() == 3)
        {
            return post_predstav(uzel->childNodes[1]);
        }
    }
    else if (uzel->nodeLabel == "Condition")
    {
        if (uzel->childNodes.size() >= 3)
        {
            std::string levaya = post_predstav(uzel->childNodes[0]);
            std::string pravaya = post_predstav(uzel->childNodes[2]);
            std::string operatsiyaSravneniya = "";
            if (uzel->childNodes[1]->childNodes.size() > 0)
            {
                operatsiyaSravneniya = uzel->childNodes[1]->childNodes[0]->nodeToken.zn;
            }
            return levaya + " " + pravaya + " " + operatsiyaSravneniya;
        }
    }
    else if (uzel->nodeLabel == "StatementSequence")
    {
        if (uzel->childNodes.size() == 2)
        {
            std::string operator1 = post_predstav(uzel->childNodes[0]);
            std::string operator2 = post_predstav(uzel->childNodes[1]);
            if (!operator1.empty() && !operator2.empty())
            {
                return operator1 + "\n" + operator2;
            }
            else if (!operator1.empty())\
            {
                return operator1;
            }
            else if (!operator2.empty())
            {
                return operator2;
            }
        }
        else if (uzel->childNodes.size() == 1 && uzel->childNodes[0]->nodeLabel == "EP")
        {
            return "";
        }
    }
    else if (uzel->nodeLabel == "StatementBlock")
    {
        if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == "StatementSequence")
        {
            return post_predstav(uzel->childNodes[1]);
        }
    }
    else if (uzel->nodeLabel == "Program")
    {
        del_metka();
        std::string obyavleniya = "";
        std::string operatsii = "";

        if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == "Declarations")
        {
            obyavleniya = post_predstav(uzel->childNodes[1]);
        }
        if (uzel->childNodes.size() > 2 && uzel->childNodes[2]->nodeLabel == "StatementBlock")
        {
            operatsii = post_predstav(uzel->childNodes[2]);
        }

        if (!obyavleniya.empty() && !operatsii.empty())
        {
            return obyavleniya + "\n" + operatsii;
        }
        else if (!obyavleniya.empty())
        {
            return obyavleniya;
        }
        else {
            return operatsii;
        }
    }
    std::string rezult;
    for (auto docherniy : uzel->childNodes)
    {
        std::string strokaDlyaDochernego = post_predstav(docherniy);
        if (!strokaDlyaDochernego.empty())
        {
            if (!rezult.empty())
            {
                rezult += "\n";
            }
            rezult += strokaDlyaDochernego;
        }
    }
    return rezult;
}

static std::string post_vivod(const std::string& postfiks)
{
    if (postfiks.empty())
    {
        return "";
    }
    std::vector<std::string> stroki;
    std::istringstream potokStrok(postfiks);
    std::string stroka;
    while (std::getline(potokStrok, stroka))
    {
        if (!stroka.empty())
        {
            stroki.push_back(stroka);
        }
    }
    std::string rezult;
    for (size_t idx = 0; idx < stroki.size(); idx++)
    {
        if (!rezult.empty())
        {
            rezult += "\n";
        }
        rezult += stroki[idx];
    }
    return rezult;
}

MeaningChecker::MeaningChecker(SyntaxNode* derevo, std::ofstream& vvod) : sint_tree(derevo), vvod(vvod), error_yes(false), warning_yes(false) { }

MeaningChecker::~MeaningChecker() { }

void MeaningChecker::error(const std::string& text, int str, int poz) {
    vvod << "SEMANTIC ERROR at line " << str << ", pos " << poz << ": " << text << std::endl;
    error_yes = true;
}

void MeaningChecker::warning(const std::string& text, int str, int poz) {
    vvod << "SEMANTIC WARNING at line " << str << ", pos " << poz << ": " << text << std::endl;
    warning_yes = true;
}

bool MeaningChecker::pr_ob_per(const std::string& name, int str, int poz) {
    if (!table_per.key_yes(name))
    {
        error("Undeclared variable '" + name + "'", str, poz);
        return false;
    }
    return true;
}

bool MeaningChecker::pr_type(const std::string& type1, const std::string& type2, int str, int poz, const std::string& kontekst) {
    if (type1 != "unknown" && type2 != "unknown" && type1 != type2)
    {
        error("Type mismatch in " + kontekst + ". Types '" + type1 + "' and '" + type2 + "' are incompatible", str, poz);
        return false;
    }
    return true;
}

std::string MeaningChecker::pr_prim(SyntaxNode* uzel, std::string& postfiks) {
    if (!uzel || uzel->nodeLabel != "Expression")
    {
        postfiks = "";
        return "unknown";
    }
    if (uzel->childNodes.size() == 1)
    {
        return pr_prost_prim(uzel->childNodes[0], postfiks);
    }
    if (uzel->childNodes.size() >= 3)
    {
        std::string l_post, r_post;
        std::string l_type = pr_prost_prim(uzel->childNodes[0], l_post);
        std::string r_type = pr_prim(uzel->childNodes[2], r_post);
        if (uzel->childNodes[1]->nodeToken.zn == "+" || uzel->childNodes[1]->nodeToken.zn == "-")
        {
            std::string operatsiya = uzel->childNodes[1]->nodeToken.zn;
            if (l_type != "unknown" && r_type != "unknown")
            {
                pr_type(l_type, r_type,
                    uzel->childNodes[1]->nodeToken.line,
                    uzel->childNodes[1]->nodeToken.pos,
                    "arithmetic operation '" + operatsiya + "'");
            }
            postfiks = l_post + " " + r_post + " " + operatsiya;
            if (l_type != "unknown" && r_type != "unknown")
            {
                return l_type;
            }
            return "unknown";
        }
    }
    postfiks = "";
    return "unknown";
}

std::string MeaningChecker::pr_prost_prim(SyntaxNode* uzel, std::string& postfiks) {
    if (!uzel || uzel->nodeLabel != "SimpleExpression")
    {
        postfiks = "";
        return "unknown";
    }
    if (uzel->childNodes.size() == 1)
    {
        SyntaxNode* docherniy = uzel->childNodes[0];
        if (docherniy->nodeLabel == "Id")
        {
            std::string name = docherniy->nodeToken.zn;
            postfiks = name;
            if (pr_ob_per(name, docherniy->nodeToken.line, docherniy->nodeToken.pos))
            {
                VarData* inf = table_per.search(name);
                if (inf) return inf->type;
            }
            return "unknown";
        }
        else if (docherniy->nodeLabel == "Const")
        {
            std::string znacheniyeKonstanty = docherniy->nodeToken.zn;
            postfiks = znacheniyeKonstanty;
            if (!znacheniyeKonstanty.empty())
            {
                return "integer";
            }
            return "unknown";
        }
    }
    else if (uzel->childNodes.size() == 3 && uzel->childNodes[0]->nodeLabel == "(" && uzel->childNodes[2]->nodeLabel == ")")
    {
        return pr_prim(uzel->childNodes[1], postfiks);
    }
    postfiks = "";
    return "unknown";
}

void MeaningChecker::pr_ravno(SyntaxNode* uzel) {
    if (uzel->childNodes.size() < 4)
    {
        return;
    }
    SyntaxNode* uzelIdentifikatora = uzel->childNodes[0];
    if (uzelIdentifikatora->nodeLabel != "Id")
    {
        return;
    }
    std::string name = uzelIdentifikatora->nodeToken.zn;
    int str = uzelIdentifikatora->nodeToken.line;
    int poz = uzelIdentifikatora->nodeToken.pos;
    if (!pr_ob_per(name, str, poz))
    {
        return;
    }
    SyntaxNode* uzelVirazheniya = uzel->childNodes[2];
    if (uzelVirazheniya->nodeLabel != "Expression")
    {
        return;
    }
    std::string postfiksVirazheniya;
    std::string tipVirazheniya = pr_prim(uzelVirazheniya, postfiksVirazheniya);
    VarData* inf = table_per.search(name);
    if (inf)
    {
        std::string tipPeremennoy = inf->type;
        if (tipVirazheniya != "unknown")
        {
            pr_type(tipPeremennoy, tipVirazheniya, str, poz, "assignment");
        }
        inf->flag = true;
    }
}

void MeaningChecker::pr_repeat(SyntaxNode* uzel) {
    if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == "StatementSequence")
    {
        pr_op(uzel->childNodes[1]);
    }
    if (uzel->childNodes.size() > 3 && uzel->childNodes[3]->nodeLabel == "Condition")
    {
        std::string postfiksUsloviya;
        pr_ysl(uzel->childNodes[3], postfiksUsloviya);
    }
}

std::string MeaningChecker::pr_ysl(SyntaxNode* uzel, std::string& postfiks) {
    if (!uzel || uzel->nodeLabel != "Condition" || uzel->childNodes.size() < 3)
    {
        postfiks = "";
        return "unknown";
    }
    std::string l_post, r_post;
    std::string l_type = pr_prim(uzel->childNodes[0], l_post);
    std::string r_type = pr_prim(uzel->childNodes[2], r_post);
    SyntaxNode* uzelOperatoraSravneniya = uzel->childNodes[1];
    if (uzelOperatoraSravneniya->childNodes.size() > 0)
    {
        std::string operatsiyaSravneniya = uzelOperatoraSravneniya->childNodes[0]->nodeToken.zn;
        if (l_type != "unknown" && r_type != "unknown")
        {
            pr_type(l_type, r_type, uzelOperatoraSravneniya->childNodes[0]->nodeToken.line, uzelOperatoraSravneniya->childNodes[0]->nodeToken.pos, "condition '" + operatsiyaSravneniya + "'");
        }
        postfiks = l_post + " " + r_post + " " + operatsiyaSravneniya;
    }
    return "boolean";
}

void MeaningChecker::pr_one_op(SyntaxNode* uzel) {
    if (!uzel || uzel->nodeLabel != "SingleStatement")
    {
        return;
    }
    if (uzel->childNodes.size() > 0)
    {
        SyntaxNode* pervyyDocherniy = uzel->childNodes[0];
        if (pervyyDocherniy->nodeLabel == "Id")
        {
            pr_ravno(uzel);
        }
        else if (pervyyDocherniy->nodeLabel == "repeat")
        {
            pr_repeat(uzel);
        }
    }
}

void MeaningChecker::pr_op(SyntaxNode* uzel) {
    if (!uzel || uzel->nodeLabel != "StatementSequence")
    {
        return;
    }
    if (uzel->childNodes.size() == 1 && uzel->childNodes[0]->nodeLabel == "EP")
    {
        return;
    }
    if (uzel->childNodes.size() >= 2)
    {
        pr_one_op(uzel->childNodes[0]);
        pr_op(uzel->childNodes[1]);
    }
}

void MeaningChecker::pr_sp_per(SyntaxNode* uzel, const std::string& tip) {
    if (!uzel || uzel->nodeLabel != "VariableList")
    {
        return;
    }
    if (uzel->childNodes.size() > 0)
    {
        SyntaxNode* pervyyDocherniy = uzel->childNodes[0];
        if (pervyyDocherniy->nodeLabel == "Id")
        {
            std::string name = pervyyDocherniy->nodeToken.zn;
            int str = pervyyDocherniy->nodeToken.line;
            int poz = pervyyDocherniy->nodeToken.pos;
            if (table_per.key_yes(name))
            {
                error("Duplicate declaration of variable '" + name + "'", str, poz);
            }
            else
            {
                table_per.dobavit_zapis(name, tip, str, poz);
            }
            if (uzel->childNodes.size() > 2 && uzel->childNodes[1]->nodeLabel == ",")
            {
                pr_sp_per(uzel->childNodes[2], tip);
            }
        }
    }
}

void MeaningChecker::pr_one_ob(SyntaxNode* uzel) {
    if (!uzel || uzel->nodeLabel != "SingleDeclaration")
    {
        return;
    }
    std::string tip = "integer";
    if (uzel->childNodes.size() > 0 && uzel->childNodes[0]->nodeLabel == "VariableList")
    {
        pr_sp_per(uzel->childNodes[0], tip);
    }
}

void MeaningChecker::pr_ob(SyntaxNode* uzel) {
    if (!uzel || uzel->nodeLabel != "Declarations")
    {
        return;
    }
    if (uzel->childNodes.size() == 1 && uzel->childNodes[0]->nodeLabel == "EP")
    {
        return;
    }
    if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == "DeclarationList")
    {
        SyntaxNode* spisokObyavleniy = uzel->childNodes[1];
        while (spisokObyavleniy && spisokObyavleniy->childNodes.size() > 0)
        {
            if (spisokObyavleniy->childNodes[0]->nodeLabel == "SingleDeclaration")
            {
                pr_one_ob(spisokObyavleniy->childNodes[0]);
            }
            if (spisokObyavleniy->childNodes.size() > 1)
            {
                spisokObyavleniy = spisokObyavleniy->childNodes[1];
            }
            else
            {
                break;
            }
        }
    }
}

void MeaningChecker::pr_prog(SyntaxNode* uzel) {
    if (!uzel || uzel->nodeLabel != "Program")
    {
        return;
    }
    if (uzel->childNodes.size() > 1 && uzel->childNodes[1]->nodeLabel == "Declarations")
    {
        pr_ob(uzel->childNodes[1]);
    }
    if (uzel->childNodes.size() > 2 && uzel->childNodes[2]->nodeLabel == "StatementBlock")
    {
        SyntaxNode* sostavnoyOperator = uzel->childNodes[2];
        if (sostavnoyOperator->childNodes.size() > 1 && sostavnoyOperator->childNodes[1]->nodeLabel == "StatementSequence")
        {
            pr_op(sostavnoyOperator->childNodes[1]);
        }
    }
}

void MeaningChecker::obhod_tree(SyntaxNode* uzel) {
    if (!uzel)
    {
        return;
    }
    if (uzel->nodeLabel == "Program")
    {
        pr_prog(uzel);
    }
    for (auto docherniy : uzel->childNodes)
    {
        obhod_tree(docherniy);
    }
}

void MeaningChecker::table_simvol() {
    vvod << "\nSYMBOL TABLE:\n";
    vvod << "Name | Type | Line | pos | Initialized\n";
    for (auto it = table_per.nac(); it.no_ravno(table_per.kon()); it.perehod_sl())
    {
        const VarData& peremennaya = it.dannie();
        vvod << peremennaya.id << " | " << peremennaya.type << " | " << peremennaya.lineNum << " | " << peremennaya.kol_pos << " | " << (peremennaya.flag ? "yes" : "no") << std::endl;
    }
}

void MeaningChecker::post() {
    vvod << "\n\nPOSTFIX NOTATION:\n";
    if (!sint_tree)
    {
        vvod << "(empty)" << std::endl;
        return;
    }
    std::string ploh_post = post_predstav(sint_tree);
    std::string hor_post = post_vivod(ploh_post);
    if (!hor_post.empty())
    {
        vvod << hor_post << std::endl;
    }
    else
    {
        vvod << "(empty)" << std::endl;
    }
}

bool MeaningChecker::pr() {
    vvod << "\n\nSEMANTIC ANALYSIS RESULTS:\n\n";
    error_yes = false;
    warning_yes = false;
    table_per.del_all();
    if (sint_tree)
    {
        obhod_tree(sint_tree);
    }
    for (auto it = table_per.nac(); it.no_ravno(table_per.kon()); it.perehod_sl())
    {
        const VarData& peremennaya = it.dannie();
        if (!peremennaya.flag)
        {
            warning("Variable '" + peremennaya.id + "' is declared but never initialized", peremennaya.lineNum, peremennaya.kol_pos);
        }
    }
    if (!error_yes)
    {
        vvod << "Semantic analysis completed successfully";
        if (warning_yes)
        {
            vvod << " with warnings";
        }
        vvod << "!\n";
    }
    else
    {
        vvod << "\nSemantic analysis completed with errors";
        if (warning_yes)
        {
            vvod << " and warnings";
        }
        vvod << ".\n";
    }
    table_simvol();
    post();

    return !error_yes;
}