#include "PathShrink.hpp"
#include "Crate.hpp"
#include "SemanticPath.hpp"
void PathShrink::reset() {
    root = nullptr;
    obj.clear();
    func.clear();
}
int PathShrink::visitCrate(ASTCrate *node) {
    root = node;
    if (addMap(node->_consts, obj))
        return 1;
    if (addMap(node->_funcs, func))
        return 1;
    return visitChildren(node);
}