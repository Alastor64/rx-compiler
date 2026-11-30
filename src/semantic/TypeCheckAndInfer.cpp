#include "TypeCheckAndInfer.hpp"
#include "Expr.hpp"
#include "SemanticTool.hpp"
#include "myErr.hpp"
void TypeCheckAndInfer::reset() {
    root = nullptr;
    expected.clear();
}
int TypeCheckAndInfer::visitEArray(ASTEArray *node) {
    if (node->elem.empty())
        throw MyErr("zero len array!");
    auto &exp = node->semanticType;
    exp = expected;
    for (auto i : node->elem) {
        expected = exp;
        if (i->accept(this))
            return 1;
        if (SemanticTool::TypeInfer(i->semanticType, exp))
            return 1;
    }
    return 0;
}