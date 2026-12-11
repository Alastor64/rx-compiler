#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "Expr.hpp"
#include "SemanticType.hpp"
#include <type_traits>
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
    int visitOShift(ASTOShift *) override;
    int visitOAssign(ASTOAssign *) override;
    int binaryCheck(const string &op, SemanticType lt, SemanticType rt,
                    SemanticType &t, bool ifAssign);
    int visitOCast(ASTOCast *) override;
    int visitOUnary(ASTOUnary *) override;
    int visitOField(ASTOField *) override;
    int visitOCall(ASTOCall *) override;
    int visitOIndex(ASTOIndex *) override;
    int visitOMethod(ASTOMethod *) override;
    int weakInt(const SemanticType &actual);
    int weakBool(const SemanticType &actual);
    int weakBasic(const SemanticType &actual, int type);
    int oneANDErase(SemanticType &t);
};