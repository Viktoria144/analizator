#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <string>
#include <vector>
#include <fstream>
#include "parser.h"
#include "hashtable.h"

class MeaningChecker {
private:
    std::ofstream& vvod;
    SyntaxNode* sint_tree;
    bool error_yes;
    bool warning_yes;
    HashTable table_per;
    void pr_prog(SyntaxNode* uzel);
    void pr_ob(SyntaxNode* uzel);
    void pr_one_ob(SyntaxNode* uzel);
    void pr_sp_per(SyntaxNode* uzel, const std::string& tip);
    void pr_op(SyntaxNode* uzel);
    void pr_one_op(SyntaxNode* uzel);
    void pr_ravno(SyntaxNode* uzel);
    void pr_repeat(SyntaxNode* uzel);
    std::string pr_prim(SyntaxNode* uzel, std::string& postfiks);
    std::string pr_prost_prim(SyntaxNode* uzel, std::string& postfiks);
    std::string pr_ysl(SyntaxNode* uzel, std::string& postfiks);
    bool pr_ob_per(const std::string& name, int str, int poz);
    bool pr_type(const std::string& type1, const std::string& type2, int str, int poz, const std::string& kontekst);
    void error(const std::string& text, int str, int poz);
    void warning(const std::string& text, int str, int poz);
    void obhod_tree(SyntaxNode* uzel);

public:
    MeaningChecker(SyntaxNode* derevo, std::ofstream& vvod);
    ~MeaningChecker();
    bool pr();
    void table_simvol();
    void post();
};

#endif