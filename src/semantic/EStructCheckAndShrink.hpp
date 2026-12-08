#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include <string>
class EStructCheckAndShrink : public ASTvisitor {
  public:
    ASTCrate *root;
    map<string, bool> tmp;
    void reset();
    int visitCrate(ASTCrate *) override;
    int visitEStruct(ASTEStruct *) override;
};