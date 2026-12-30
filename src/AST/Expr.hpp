#pragma once
#include "AST.hpp"
#include "MyClasses.hpp"
#include "SemanticPath.hpp"
#include "SemanticPlace.hpp"
#include "SemanticType.hpp"
#include <vector>

class ConstexprValue {
  public:
    ConstexprValue();
    unsigned int value;
    int overflow; // 是否溢出过（id只检查是否炸2^32-1，-号和constantItem根据类型严格检查是否溢出）
    // minus seems useless now,but we just reserve it
    int minus; // 是否做过-号运算
};
class ASTExpr : public ASTnode {
  public:
    ASTExpr(Span);
    SemanticPlace semanticPlace;
    bool if_diverging;
    // ConstexprValue constexprValue;
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *) override;
};

class ASTEUnit : public ASTExpr {
  public:
    using ASTExpr::ASTExpr;
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *) override;
};
class ASTEPath : public ASTExpr {
  public:
    vector<ASTPathSeg *> path;
    SemanticPath semanticPath;
    SemanticType preType;
    using ASTExpr::ASTExpr;
    virtual ~ASTEPath();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};

class ASTEIf : public ASTExpr {
  public:
    ASTEIf(Span);
    virtual ~ASTEIf();
    ASTExpr *condition;
    ASTBlock *truestat;
    ASTExpr *falsestat;
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// while loop(if condition=nullptr)
class ASTEWhile : public ASTExpr {
  public:
    enum Kind {
        WHILE,
        LOOP,
    };
    ASTEWhile(Span);
    virtual ~ASTEWhile();
    Kind kind;
    ASTExpr *condition;
    ASTBlock *block;
    vector<ASTEBranch *> bindBreaks; // not a children ,do not visit/delete it!
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
class ASTESField : public ASTnode {
  public:
    string id;
    ASTExpr *value;
    ASTESField(Span, const string &, ASTExpr *);
    virtual ~ASTESField() override;
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
class ASTEStruct : public ASTExpr {
  public:
    ASTEPath *path;
    ASTStruct *_struct; // not a children ,do not visit/delete it!
    vector<ASTESField *> member;
    ASTEStruct(Span);
    virtual ~ASTEStruct();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// int true false (unit)
class ASTELiteral : public ASTExpr {
  public:
    enum {
        INT,
        BOOL,
    };
    string int_text;
    int if_true;
    int type;
    unsigned int value;
    ASTELiteral(Span p);
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *) override;
};

// [,,,]
class ASTEArray : public ASTExpr {
  public:
    vector<ASTExpr *> elem;
    using ASTExpr::ASTExpr;
    virtual ~ASTEArray();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// [;]
class ASTERepeat : public ASTExpr {
  public:
    ASTExpr *elem;
    ASTExpr *len;
    unsigned int _len;
    ASTERepeat(Span p);
    virtual ~ASTERepeat();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// return continue break
class ASTEBranch : public ASTExpr {
  public:
    enum Kind {
        CONTINUE,
        BREAK,
        RETURN,
    };
    Kind kind;
    ASTExpr *value;
    ASTEWhile *bindLoop;  // not a children ,do not visit/delete it!
    ASTFuncDef *bindFunc; // not a children ,do not visit/delete it!
    ASTEBranch(Span);
    virtual ~ASTEBranch();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};

class ASTEOperator : public ASTExpr {
  public:
    using ASTExpr::ASTExpr;
    string op;
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *) override;
};

// + - * / && || & | ^ % < > <= >= == !=
class ASTOBinary : public ASTEOperator {
  public:
    ASTExpr *left;
    ASTExpr *right;
    ASTOBinary(Span);
    virtual ~ASTOBinary();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// - ! * & &mut &&mut(2 nodes) &&(2 nodes)
class ASTOUnary : public ASTEOperator {
  public:
    bool if_mut;
    ASTExpr *inner;
    ASTOUnary(Span);
    virtual ~ASTOUnary();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// ()
class ASTOCall : public ASTEOperator {
  public:
    ASTExpr *func;
    ASTEPath *_func;
    vector<ASTExpr *> args;
    ASTOCall(Span);
    virtual ~ASTOCall();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// []
class ASTOIndex : public ASTEOperator {
  public:
    ASTExpr *array;
    ASTExpr *index;
    ASTOIndex(Span);
    virtual ~ASTOIndex();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// .
class ASTOField : public ASTEOperator {
  public:
    ASTExpr *owner;
    string id;
    ASTOField(Span);
    virtual ~ASTOField();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// .()
class ASTOMethod : public ASTEOperator {
  public:
    ASTExpr *owner;
    ASTPathSeg *func;
    string id;
    vector<ASTExpr *> args;
    SPFunc _func;
    ASTOMethod(Span);
    virtual ~ASTOMethod();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// = += *= /= %= -= ^= |= &= <<= >>=
class ASTOAssign : public ASTEOperator {
  public:
    ASTExpr *place;
    ASTExpr *value;
    ASTOAssign(Span);
    virtual ~ASTOAssign();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// as
class ASTOCast : public ASTEOperator {
  public:
    ASTExpr *value;
    ASTType *type;
    ASTOCast(Span);
    virtual ~ASTOCast();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// << >>
class ASTOShift : public ASTEOperator {
  public:
    ASTExpr *base;
    ASTExpr *expo;
    ASTOShift(Span);
    virtual ~ASTOShift();
    virtual int accept(ASTvisitor *visitor) override;
    virtual int visitChildren(ASTvisitor *visitor) override;
};
// (expr) no new node
