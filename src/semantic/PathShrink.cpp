#include "PathShrink.hpp"
#include "Block.hpp"
#include "Crate.hpp"
#include "Expr.hpp"
#include "FuncDef.hpp"
#include "MyDef.hpp"
#include "Path.hpp"
#include "SemanticPath.hpp"
#include "SemanticType.hpp"
#include "myErr.hpp"
void PathShrink::reset() {
    root = nullptr;
    // state = MAKE_NONE;
    symbol.clear();
}
int PathShrink::visitCrate(ASTCrate *node) {
    root = node;
    if (addMap(node->_consts, symbol))
        return 1;
    if (addMap(node->_funcs, symbol))
        return 1;
    int res = visitChildren(node);
    if (delMap(node->_funcs, symbol))
        return 1;
    if (delMap(node->_consts, symbol))
        return 1;
    return res;
}
int PathShrink::visitFuncDef(ASTFuncDef *node) {
    if (node->self) {
        if (addSingle("self", node->self, symbol))
            return 1;
    }
    if (addMap(node->_params, symbol))
        return 1;
    int res = visitChildren(node);
    if (delMap(node->_params, symbol))
        return 1;
    if (node->self) {
        if (delSingle("self", symbol))
            return 1;
    }
    return res;
}
int PathShrink::visitEPath(ASTEPath *node) {
    // if (state == MAKE_NONE)
    //     return 1;

    auto &path = node->path;
    if (path.size() != 1)
        throw MyErr("unexpected path size in PS");
    auto &name = path.front()->id;
    if (node->preType.empty()) {
        if (mapVecHave(symbol, name)) {
            node->semanticPath = symbol[name].back();
            // return 0;
        } else if ((name == GET_I32 || name == PRINT_I32 ||
                    name == PRINTLN_I32)) {
            auto &val = node->semanticPath;
            val.type = SemanticPath::FUNC;
            val.func.type = SPFunc::INNER;
            int t;
            if (name == GET_I32)
                t = SPFInner::G32;
            if (name == PRINT_I32)
                t = SPFInner::P32;
            if (name == PRINTLN_I32)
                t = SPFInner::PL32;
            val.func.innerFunc.type = t;
        } else
            return 1;
    } else {
        auto &tmp = node->preType;
        if (tmp.ifStruct()) {
            auto &target = tmp.layers.front()._struct;
            if (!target)
                return 1;
            if (mapHave(target->_consts, name)) {
                if (node->semanticPath.setAST(target->_consts[name]))
                    return 1;
            } else if (mapHave(target->_methods, name)) {
                if (node->semanticPath.setAST(target->_methods[name]))
                    return 1;
            } else {
                if (node->semanticPath.setInner(tmp, name))
                    return 1;
            }
        } else {
            if (node->semanticPath.setInner(tmp, name))
                return 1;
        }
    }
    // if (state == MAKE_FUNC) {
    //     if (node->semanticPath.type != SemanticPath::FUNC)
    //         return 1;
    // }
    // if (state == MAKE_OBJ) {
    //     if (node->semanticPath.type != SemanticPath::OBJECT)
    //         return 1;
    // }
    vecDel(path);
    // throw MyErr("unexpected reach in PS");
    return 0;
}
int PathShrink::visitLet(ASTLet *node) {
    if (node->expr->accept(this))
        return 1;
    if (addSingle(node->id, node, symbol))
        return 1;
    return 0;
}
int PathShrink::visitBlock(ASTBlock *node) {
    for (auto i : node->statement) {
        if (i->accept(this))
            return 1;
    }
    if (node->tail)
        if (node->tail->accept(this))
            return 1;
    for (auto i : node->statement) {
        if (i->kind == ASTStatement::LET) {
            auto &name = i->let->id;
            if (delSingle(name, symbol))
                return 1;
        }
    }
    return 0;
}