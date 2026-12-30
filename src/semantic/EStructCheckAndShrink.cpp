#include "EStructCheckAndShrink.hpp"
#include "Crate.hpp"
#include "Expr.hpp"
#include "MyDef.hpp"
#include "Path.hpp"
void EStructCheckAndShrink::reset() {
    root = nullptr;
    tmp.clear();
}
int EStructCheckAndShrink::visitCrate(ASTCrate *node) {
    root = node;
    return node->visitChildren(this);
}
int EStructCheckAndShrink::visitEStruct(ASTEStruct *node) {
    auto &paths = node->path->path;
    if (paths.size() != 1)
        return 1;
    auto seg = paths.front();
    if (!seg->args.empty())
        return 1;
    auto &name = seg->id;
    if (!mapHave(root->_structs, name))
        return 1;
    node->semanticPlace.place = 0;
    node->_struct = root->_structs[name];
    delete node->path;
    node->path = nullptr;
    tmp.clear();
    for (auto &i : node->member) {
        if (!mapHave(node->_struct->_fields, i->id))
            return 1;
        if (mapHave(tmp, i->id))
            return 1;
        i->semanticType = node->_struct->_fields[i->id]->semanticType;
        tmp[i->id] = 1;
    }
    for (auto &i : node->_struct->_fields) {
        if (!mapHave(tmp, i.first))
            return 1;
    }
    return visitChildren(node);
}