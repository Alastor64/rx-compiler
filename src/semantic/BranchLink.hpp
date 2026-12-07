#pragma once
#include "ASTvisitor.hpp"
#include "Expr.hpp"
#include <vector>
class BranchLink : public ASTvisitor {
  public:
    void reset();
    vector<bool> results;
    void push();
    void pop();
    void update(ASTExpr *x);
    vector<ASTEBranch *> brks;
    vector<ASTEBranch *> rets;
    // int visitBlock(ASTBlock *) override;
    int visitEBranch(ASTEBranch *) override;
    int visitEWhile(ASTEWhile *) override;
    int visitFuncDef(ASTFuncDef *) override;
    int visitEIf(ASTEIf *) override;
    int visitChildren(ASTnode *) override;
};