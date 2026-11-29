#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "SemanticType.hpp"
#include <vector>
class TypeCheckAndInfer : public ASTvisitor {
  public:
    ASTCrate *root;
    vector<SemanticType> expected;
    void reset();
    int visitEArray(ASTEArray *) override;
};