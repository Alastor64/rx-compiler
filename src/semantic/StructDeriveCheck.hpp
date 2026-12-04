#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "Struct.hpp"
// bool StructMultiDeriveCheck(ASTStruct *);
// bool StructMultiDeriveCheck(ASTCrate *);
class StructDeriveCheck : public ASTvisitor {
  public:
    int visitStruct(ASTStruct *) override;
};