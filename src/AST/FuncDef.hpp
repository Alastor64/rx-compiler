#pragma once
#include "AST.hpp"
#include "Block.hpp"
#include "Expr.hpp"
#include "Param.hpp"
#include "SelfParam.hpp"
#include "Type.hpp"
#include <vector>
class ASTFuncDef : public ASTnode {
  public:
    bool haveGeneric;
    std::string name;
    ASTSelfParam *self;
    vector<ASTParam *> params;
    map<string, ASTParam *> _params;
    vector<string> paramsName;
    ASTType *ret;
    ASTBlock *block;
    vector<ASTEBranch *> bindReturns; // not a children ,do not visit/delete it!
    ASTFuncDef(Span p);
    virtual ~ASTFuncDef();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
