#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "Expr.hpp"
#include "SemanticType.hpp"
#include <vector>
// incomplete
class TypeCheckAndInfer : public ASTvisitor {
  public:
    ASTCrate *root;
    vector<SemanticType> expects;
    const SemanticType &expect();
    void reset();
    int visitEArray(ASTEArray *) override;
    int visitERepeat(ASTERepeat *) override;
    int visitLet(ASTLet *) override;
    int visitBlock(ASTBlock *) override;
    int visitFuncDef(ASTFuncDef *) override;
    int visitELiteral(ASTELiteral *) override;
    int visitEBranch(ASTEBranch *) override;
    int visitEWhile(ASTEWhile *) override;
    // int visitEPath(ASTEPath *) override;
    // int LUB(SemanticType &exp, const vector<SemanticType> &a);
};