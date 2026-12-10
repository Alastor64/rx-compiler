#include "MethodSheink.hpp"
#include "Expr.hpp"
#include "Path.hpp"
int MethodShrink::visitOMethod(ASTOMethod *node) {
    if (node->func->args.empty()) {
        node->id = node->func->id;
        delete node->func;
        node->func = nullptr;
        return node->visitChildren(this);
    } else
        return 1;
}
int MethodShrink::visitOCall(ASTOCall *node) {
    if (node->func) {
        if ((node->_func = dynamic_cast<ASTEPath *>(node->func))) {
            node->func = nullptr;
        } else
            return 1;
    }
    return node->visitChildren(this);
}