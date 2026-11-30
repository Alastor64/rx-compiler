#include "TypeCheckAndInfer.hpp"
#include "Expr.hpp"
#include "SemanticTool.hpp"
#include "SemanticType.hpp"
#include "myErr.hpp"
void TypeCheckAndInfer::reset() {
    root = nullptr;
    expected.clear();
}
int TypeCheckAndInfer::visitEArray(ASTEArray *node) {
    if (node->elem.empty())
        throw MyErr("zero len array!");
    auto &tmp = node->semanticType;
    tmp = expected;
    if (tmp.type != SemanticType::UNDEF) {
        if (!tmp.outter().ref.empty())
            return 1;
        if (tmp.outter().type != SemanticType::Layer::ARRAY)
            return 1;
        if (tmp.outter().len != node->elem.size())
            return 1;
        tmp.layers.pop_back();
        for (auto i : node->elem) {
            expected = tmp;
            if (i->accept(this))
                return 1;
            if (SemanticTool::TypeInfer(i->semanticType, tmp))
                return 1;
        }
    } else {
        for (auto i : node->elem) {
            expected = SemanticType::undef();
            if (i->accept(this))
                return 1;
            if (SemanticTool::TypeMerge(i->semanticType, tmp))
                return 1;
        }
    }
    if (tmp.type != SemanticType::NEVER) {
        tmp.layers.push_back(SemanticType::Layer(SemanticType::Layer::ARRAY));
        tmp.outter().len = node->elem.size();
    }
    return 0;
}