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
    SemanticType &push();
    void pop();
    void reset();
    int visitEArray(ASTEArray *) override;
    int visitERepeat(ASTERepeat *) override;
    int visitLet(ASTLet *) override;
    int visitBlock(ASTBlock *) override;
    int visitFuncDef(ASTFuncDef *) override;
    int visitELiteral(ASTELiteral *) override;
    int visitEBranch(ASTEBranch *) override;
    int visitEWhile(ASTEWhile *) override;
    int visitEPath(ASTEPath *) override;
    int visitEUnit(ASTEUnit *) override;
    int visitEIf(ASTEIf *) override;
    int visitEStruct(ASTEStruct *) override;
    int visitOBinary(ASTOBinary *) override;
    int weakInt(const SemanticType &actual);
    int weakBool(const SemanticType &actual);
    int weakBasic(const SemanticType &actual, int type);
    int oneANDErase(SemanticType &t);
};