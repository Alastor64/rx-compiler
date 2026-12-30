#include "SemanticPath.hpp"
#include "AST.hpp"
#include "Block.hpp"
#include "Constant.hpp"
#include "FuncDef.hpp"
#include "MyDef.hpp"
#include "Param.hpp"
#include "SelfParam.hpp"
#include "SemanticPlace.hpp"
#include "SemanticType.hpp"
#include "Struct.hpp"
#include "myErr.hpp"
#include <string>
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
    innerFunc.type = SPFInner::UNDEF;
    innerFunc.holder.clear();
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
int SemanticPath::setInner(const string &name) {
    type = FUNC;
    return func.setInner(name);
}
int SemanticPath::setInner(const SemanticType &t, const string &name) {
    if (t.type != SemanticType::NORMAL || t.layers.empty())
        return 1;
    type = FUNC;
    return func.setInner(t, name);
}
int SPFunc::setInner(const string &name) {
    type = INNER;
    auto &t = innerFunc.type;
    if (name == GET_I32)
        t = SPFInner::G32;
    else if (name == PRINT_I32)
        t = SPFInner::P32;
    else if (name == PRINTLN_I32)
        t = SPFInner::PL32;
    else
        return 1;
    return 0;
}
int SPFunc::setInner(const SemanticType &t, const string &name) {
    type = INNER;
    auto &it = innerFunc.type;
    auto &ih = innerFunc.holder;
    ih = t;
    if (name == CLONE) {
        it = SPFInner::CLONE;
        return !ih.cloneable();
    }
    auto &L = ih.outter();
    if (name == "new") {
        it = SPFInner::NEW;
        if (L.ref.empty()) {
            if (L.type == SemanticType::Layer::VEC)
                return 0;
            return 1;
        } else {
            if (L.ref.back() == SemanticType::Layer::BOX)
                return 0;
            return 1;
        }
    }
    if (name == "len") {
        it = SPFInner::LEN;
        if (!L.ref.empty())
            return 1;
        if (L.type == SemanticType::Layer::ARRAY ||
            L.type == SemanticType::Layer::VEC)
            return 0;
        return 1;
    }
    if (!L.ref.empty())
        return 1;
    if (L.type != SemanticType::Layer::VEC)
        return 1;
    if (name == "push")
        it = SPFInner::PUSH;
    else if (name == "is_empty")
        it = SPFInner::IS_EMPTY;
    else if (name == "remove")
        it = SPFInner::REMOVE;
    else
        return 1;
    return 0;
}
int SPFunc::getRetAndArgs(SemanticType &t, vector<SemanticType> &argt,
                          SemanticType &self) {
    self.clear();
    argt.clear();
    t.clear();
    if (type == SPFunc::NORMAL) {
        t = func->semanticType;
        if (func->self)
            self = func->self->semanticType;
        for (auto &i : func->paramsName) {
            argt.push_back(func->_params[i]->semanticType);
        }
    } else if (type == SPFunc::INNER) {
        auto &pt = innerFunc.holder;
        auto apt = pt, ampt = pt;
        if (!pt.layers.empty()) {
            apt.outter().ref.push_back(SemanticType::Layer::AND);
            ampt.outter().ref.push_back(SemanticType::Layer::ANDMUT);
        }
        auto &inner = innerFunc;
        switch (inner.type) {
        case SPFInner::NEW:
            if (!pt.outter().ref.empty() &&
                pt.outter().ref.back() == SemanticType::Layer::BOX) {
                argt.push_back(pt);
                argt.back().outter().ref.pop_back();
            }
            t = inner.holder;
            break;
        case SPFInner::CLONE:
            t = inner.holder;
            self = apt;
            break;
        case SPFInner::G32:
            t.setType(SemanticType::Layer::I32);
            break;
        case SPFInner::P32:
        case SPFInner::PL32:
            t.setUnit();
            argt.push_back(SemanticType::undef());
            argt.back().setType(SemanticType::Layer::I32);
            break;
        case SPFInner::PUSH:
            t.setUnit();
            self = ampt;
            argt.push_back(pt);
            argt.back().layers.pop_back();
            break;
        case SPFInner::IS_EMPTY:
            t.setBool();
            self = apt;
            break;
        case SPFInner::REMOVE:
            t = inner.holder;
            t.layers.pop_back();
            self = ampt;
            argt.push_back(SemanticType::undef());
            argt.back().setType(SemanticType::Layer::USIZE);
            break;
        case SPFInner::LEN:
            t.setType(SemanticType::Layer::USIZE);
            self = apt;
            break;
        default:
            throw MyErr("unknown innerfunc type");
        }
    } else
        throw MyErr("unknown func type");
    return 0;
}
SemanticPlace SemanticPath::getPlace() const {
    switch (type) {
    case FUNC:
        return {0, 0, 0};
    case OBJECT:
        switch (object.type) {
        case SPObject::CONST:
            return {0, 0, 0};
        case SPObject::LET:
            return {1, object.let->if_mut, 0};
        case SPObject::PARAM:
            return {1, object.param->if_mut, 0};
        case SPObject::SELF:
            return {1, object.self->if_mut, 0};
        default:
            throw MyErr("SPlace err");
        }
        break;
    default:
        throw MyErr("SPlace err");
    }
}