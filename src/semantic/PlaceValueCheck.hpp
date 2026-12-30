#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
class PlaceValueCheck : public ASTvisitor {
  public:
    ASTCrate *root;
    void reset();
    int visitChildren(ASTnode *) override;
    int visitCrate(ASTCrate *) override;
    int visitOUnary(ASTOUnary *) override;
    int visitOAssign(ASTOAssign *) override;
    int visitOIndex(ASTOIndex *) override;
    int visitOField(ASTOField *) override;
    int visitOMethod(ASTOMethod *) override;
    int visitELiteral(ASTELiteral *) override;
    int visitEPath(ASTEPath *) override;
};