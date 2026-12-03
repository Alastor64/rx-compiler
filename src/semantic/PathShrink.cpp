#include "PathShrink.hpp"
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
    state = MAKE_NONE;
    obj.clear();
    func.clear();
}
int PathShrink::visitCrate(ASTCrate *node) {
    root = node;
    if (addMap(node->_consts, obj))
        return 1;
    if (addMap(node->_funcs, func))
        return 1;
    delMap(node->_funcs, func);
    delMap(node->_consts, obj);
    return visitChildren(node);
}
int PathShrink::visitFuncDef(ASTFuncDef *node) {
    if (node->self) {
        if (addSingle("self", node->self, obj))
            return 1;
    }
    if (addMap(node->_params, obj))
        return 1;
    int res = visitChildren(node);
    delMap(node->_params, obj);
    if (node->self) {
        if (delSingle("self", obj))
            return 1;
    }
    return res;
}
int PathShrink::visitEPath(ASTEPath *node) {
    if (state == MAKE_NONE)
        return 1;
    auto &path = node->path;
    auto &name = path.front()->id;
    if (node->preType.empty()) {
        MAP *tmp;
        if (state == MAKE_OBJ)
            tmp = &obj;
        else
            tmp = &func;
        auto &dic = *tmp;
        if (mapHave(dic, name)) {
            node->semanticPath = dic[name].back();
            // return 0;
        } else if (state == MAKE_FUNC &&
                   (name == GET_I32 || name == PRINT_I32 ||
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
            if (state == MAKE_OBJ) {
                if (!mapHave(target->_consts, name))
                    return 1;
                node->semanticPath.setAST(target->_consts[name]);
                // return 0;
            } else {
                if (mapHave(target->_methods, name)) {
                    node->semanticPath.setAST(target->_methods[name]);
                    // return 0;
                } else if (name == CLONE) {
                    node->semanticPath.setInner(tmp, name);

                } else
                    return 1;
            }
        } else
            return 1;
        // to do
    }
    vecDel(path);
    // throw MyErr("unexpected reach in PS");
    return 0;
}