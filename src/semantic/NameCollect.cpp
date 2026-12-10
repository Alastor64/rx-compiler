#include "NameCollect.hpp"
#include "Crate.hpp"
#include "FuncDef.hpp"
#include "Impl.hpp"
#include "MyDef.hpp"
#include "SemanticTool.hpp"
#include "Struct.hpp"
typename NameCollect::MP NameCollect::tmp;
int NameCollect::visitCrate(ASTCrate *node) {
    root = node;
    bool res = 0;
    tmp.clear();
    string x;
    if (collect(tmp, node->structs, node->_structs))
        return 1;
    for (auto i : node->_structs) {
        if (SemanticTool::if_basic(i.first))
            return 1;
    }
    tmp.clear();
    if (collect(tmp, node->funcs, node->_funcs))
        return 1;
    if (collect(tmp, node->consts, node->_consts))
        return 1;
    tmp.clear();
    if (mapHave(root->_funcs, GET_I32) || mapHave(root->_funcs, PRINT_I32) ||
        mapHave(root->_funcs, PRINTLN_I32))
        return 1;
    if (mapHave(root->_consts, GET_I32) || mapHave(root->_consts, PRINT_I32) ||
        mapHave(root->_consts, PRINTLN_I32))
        return 1;
    for (auto &i : node->_funcs) {
        if (i.second->accept(this))
            return 1;
    }
    while (!node->impls.empty()) {
        auto i = node->impls.back();
        if (i->accept(this))
            return 1;
        delete i;
        node->impls.pop_back();
    }
    for (auto i : node->_structs) {
        if (i.second->accept(this))
            return 1;
    }

    return 0;
}
int NameCollect::visitStruct(ASTStruct *node) {
    tmp.clear();
    if (collect(tmp, node->fields, node->_fields))
        return 1;
    tmp.clear();
    for (auto &i : node->_methods)
        if (i.second->accept(this))
            return 1;
    return 0;
}
int NameCollect::visitFuncDef(ASTFuncDef *node) {
    node->paramsName.clear();
    for (auto &i : node->params)
        node->paramsName.push_back(i->name);
    tmp.clear();
    if (collect(tmp, node->params, node->_params))
        return 1;
    if (mapHave(node->_params, string("self")))
        return 1;
    tmp.clear();
    return 0;
}
int NameCollect::visitImpl(ASTImpl *node) {
    if (root->_structs.find(node->id) == root->_structs.end())
        return 1;
    ASTStruct *t = root->_structs[node->id];
    if (collectImpl(node->funcs, t->_methods, t->_consts))
        return 1;
    if (collectImpl(node->consts, t->_consts, t->_methods))
        return 1;
    return 0;
}