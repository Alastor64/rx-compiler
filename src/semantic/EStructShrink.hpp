#pragma once
#include "ASTvisitor.hpp"
class EStructShrink : public ASTvisitor {
  public:
    int visitEStruct(ASTEStruct *) override;
};