#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "MyDef.hpp"
#include "SemanticType.hpp"
#include "Struct.hpp"
class StructSizeCheck : public ASTvisitor {
  public:
    ASTCrate *root;
    map<ASTStruct *, bool> inStk;
    void reset();
    int visitCrate(ASTCrate *) override;
    int visitStruct(ASTStruct *) override;
    int getLayout(const SemanticType &t, Layout &res);
};