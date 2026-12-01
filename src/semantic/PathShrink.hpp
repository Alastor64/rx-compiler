#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
class PathShrink : public ASTvisitor {
  public:
    ASTCrate *root;
    void reset();
};