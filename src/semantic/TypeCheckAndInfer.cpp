#include "TypeCheckAndInfer.hpp"
#include "Expr.hpp"
#include "SemanticTool.hpp"
#include "SemanticType.hpp"
#include "myErr.hpp"
void TypeCheckAndInfer::reset() {
    root = nullptr;
    expects.clear();
}
const SemanticType &TypeCheckAndInfer::expect() {
    if (expects.empty())
        throw MyErr("empty expcet in TCAI");
    return expects.back();
}
// int TypeCheckAndInfer::LUB(SemanticType &exp, const vector<SemanticType> &a)
// {}
int TypeCheckAndInfer::visitEArray(ASTEArray *node) {
    if (node->elem.empty())
        throw MyErr("zero len array!");
    auto &tmp = node->semanticType;
    tmp = expect();
    if (tmp.type != SemanticType::UNDEF) {
        if (tmp.type != SemanticType::NORMAL)
            throw MyErr("why never in TCAI");
        if (!tmp.outter().ref.empty())
            return 1;
        if (tmp.outter().type != SemanticType::Layer::ARRAY)
            return 1;
        if (tmp.outter().len != node->elem.size())
            return 1;
        tmp.layers.pop_back();
        expects.push_back(tmp);
        for (auto i : node->elem) {
            if (i->accept(this))
                return 1;
            if (!SemanticTool::TypeConvertable(i->semanticType, tmp))
                return 1;
        }
        expects.pop_back();
    } else {
        for (auto i : node->elem) {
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
    tmp.intdefaut();
    return 0;
}
