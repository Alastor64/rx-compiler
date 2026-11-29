#include "TypeCheckAndInfer.hpp"
#include "Expr.hpp"
#include "myErr.hpp"
void TypeCheckAndInfer::reset() {
    root = nullptr;
    expected.clear();
}
int TypeCheckAndInfer::visitEArray(ASTEArray *node) {
    if (node->elem.empty())
        throw MyErr("zero len array!");
    for (auto i : node->elem) {
    }
    return 0;
}