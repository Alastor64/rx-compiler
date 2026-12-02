#include "SemanticPath.hpp"
#include "AST.hpp"
#include "Block.hpp"
#include "Constant.hpp"
#include "FuncDef.hpp"
#include "Param.hpp"
#include "SelfParam.hpp"
SemanticPath::SemanticPath() { type = UNDEF; }
SPObject::SPObject() {
    type = UNDEF;
    con = nullptr;
    let = nullptr;
    param = nullptr;
    self = nullptr;
}
SPFunc::SPFunc() {
    type = UNDEF;
    func = nullptr;
}
SPFInner::SPFInner() { type = UNDEF; }
int SemanticPath::setConst(ASTConstant *node) {
    type = OBJECT;
    return object.setConst(node);
}
int SemanticPath::setLet(ASTLet *node) {
    type = OBJECT;
    return object.setLet(node);
}
int SemanticPath::setParam(ASTParam *node) {
    type = OBJECT;
    return object.setParam(node);
}
int SemanticPath::setSelf(ASTSelfParam *node) {
    type = OBJECT;
    return object.setSelf(node);
}
int SPObject::setConst(ASTConstant *node) {
    type = CONST;
    con = node;
    return 0;
}
int SPObject::setLet(ASTLet *node) {
    type = LET;
    let = node;
    return 0;
}
int SPObject::setParam(ASTParam *node) {
    type = PARAM;
    param = node;
    return 0;
}
int SPObject::setSelf(ASTSelfParam *node) {
    type = SELF;
    self = node;
    return 0;
}
int SemanticPath::setFunc(ASTFuncDef *node) {
    type = FUNC;
    return func.setFunc(node);
}
int SPFunc::setFunc(ASTFuncDef *node) {
    type = NORMAL;
    func = node;
    return 0;
}
int SemanticPath::setAST(ASTnode *node) {
    if (auto val = dynamic_cast<ASTFuncDef *>(node)) {
        return setFunc(val);
    } else if (auto val = dynamic_cast<ASTConstant *>(node)) {
        return setConst(val);
    } else if (auto val = dynamic_cast<ASTLet *>(node)) {
        return setLet(val);
    } else if (auto val = dynamic_cast<ASTParam *>(node)) {
        return setParam(val);
    } else if (auto val = dynamic_cast<ASTSelfParam *>(node)) {
        return setSelf(val);
    } else
        return 1;
}