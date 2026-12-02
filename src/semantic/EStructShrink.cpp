#include "EStructShrink.hpp"
#include "Expr.hpp"
#include "Path.hpp"
int EStructShrink::visitEStruct(ASTEStruct *node) {
    auto &paths = node->path->path;
    if (paths.size() != 1)
        return 1;
    auto seg = paths.front();
    if (!seg->args.empty())
        return 1;
    node->name = seg->id;
    delete node->path;
    node->path = nullptr;
    return visitChildren(node);
}