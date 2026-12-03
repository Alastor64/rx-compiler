#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "MyClasses.hpp"
#include "SelfParam.hpp"
#include "SemanticType.hpp"
#include "Struct.hpp"
#include "Type.hpp"
class TypeShrink : public ASTvisitor {
  public:
    ASTCrate *root;
    SemanticType result;
    string holderStruct;
    int pushSeg(ASTPathSeg *seg);
    void reset();
    int visitCrate(ASTCrate *) override;
    int shrink(ASTType *&, SemanticType &);
    int visitTPath(ASTTPath *) override;
    int visitEPath(ASTEPath *) override;
    int visitTArray(ASTTArray *) override;
    int visitTUnit(ASTTUnit *) override;
    int visitTRef(ASTTRef *) override;
    int visitParam(ASTParam *) override;
    int visitFuncDef(ASTFuncDef *) override;
    int visitLet(ASTLet *) override;
    int visitSField(ASTSField *) override;
    int visitOCast(ASTOCast *) override;
    int visitSelfParam(ASTSelfParam *) override;
    int visitStruct(ASTStruct *) override;
};