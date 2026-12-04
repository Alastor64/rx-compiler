#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "SemanticType.hpp"
#include <vector>
// incomplete
class TypeCheckAndInfer : public ASTvisitor {
  public:
    ASTCrate *root;
    SemanticType expected;
    void reset();
    int visitEArray(ASTEArray *) override;
};