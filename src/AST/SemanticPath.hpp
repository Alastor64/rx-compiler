#pragma once
#include "MyClasses.hpp"
#include "SemanticPlace.hpp"
#include "SemanticType.hpp"
#include <vector>
class SPFInner {
  public:
    enum {
        UNDEF,
        NEW,
        CLONE,
        LEN,
        PUSH,
        IS_EMPTY,
        REMOVE,
        G32,  //
        P32,  // for these three,holder should be UNDEF
        PL32, //
    };
    int type;
    SemanticType holder;
    SPFInner();
};
class SPFunc {
  public:
    enum {
        UNDEF,
        NORMAL,
        INNER,
    };
    int type;
    ASTFuncDef *func;
    SPFInner innerFunc;
    int setFunc(ASTFuncDef *node);
    int setInner(const string &name);
    int setInner(const SemanticType &t, const string &name);
    int getRetAndArgs(SemanticType &ret, vector<SemanticType> &args,
                      SemanticType &self);
    SPFunc();
};
class SPObject {
  public:
    enum {
        UNDEF,
        CONST,
        LET,
        PARAM,
        SELF,
    };
    int type;
    ASTConstant *con;
    ASTLet *let;
    ASTParam *param;
    ASTSelfParam *self;
    SPObject();
    int setConst(ASTConstant *node);
    int setParam(ASTParam *node);
    int setSelf(ASTSelfParam *node);
    int setLet(ASTLet *node);
};
class SemanticPath {
  public:
    enum {
        UNDEF,
        FUNC,
        OBJECT,
    };
    int type;
    SPFunc func;
    SPObject object;
    SemanticPath();
    int setConst(ASTConstant *node);
    int setFunc(ASTFuncDef *node);
    int setParam(ASTParam *node);
    int setSelf(ASTSelfParam *node);
    int setLet(ASTLet *node);
    int setAST(ASTnode *node);
    int setInner(const string &name);
    int setInner(const SemanticType &t, const string &name);
    SemanticPlace getPlace() const;
    // SemanticType getType();
};
