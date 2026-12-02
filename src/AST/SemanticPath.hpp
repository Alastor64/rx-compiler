#pragma once
#include "Block.hpp"
#include "Constant.hpp"
#include "FuncDef.hpp"
#include "Param.hpp"
#include "SelfParam.hpp"
#include "SemanticType.hpp"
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
        P32,  // for these three,holder should be nullptr
        PL32, //
    };
    int type;
    SemanticType *holder;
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
    ASTConstant *con;
    ASTLet *let;
    ASTParam *param;
    ASTSelfParam *self;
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
    SemanticType getType();
};
