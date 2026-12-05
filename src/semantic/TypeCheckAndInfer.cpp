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
        if (!tmp.ifArray())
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
        expects.push_back(SemanticType::undef());
        for (auto i : node->elem) {
            if (i->accept(this))
                return 1;
            if (SemanticTool::TypeMerge(i->semanticType, tmp))
                return 1;
        }
        expects.pop_back();
    }
    if (tmp.type != SemanticType::NEVER) {
        tmp.layers.push_back(SemanticType::Layer(SemanticType::Layer::ARRAY));
        tmp.outter().len = node->elem.size();
    }
    tmp.intdefaut();
    return 0;
}
int TypeCheckAndInfer::visitERepeat(ASTERepeat *node) {
    auto &tmp = node->semanticType;
    tmp = expect();
    if (tmp.type != SemanticType::UNDEF) {
        if (!tmp.ifArray())
            return 1;
        if (tmp.outter().len != node->_len)
            return 1;
        tmp.layers.pop_back();
        expects.push_back(tmp);
        if (node->elem->accept(this))
            return 1;
        expects.pop_back();
        if (!SemanticTool::TypeConvertable(node->elem->semanticType, tmp))
            return 1;
    } else {
        expects.push_back(SemanticType::undef());
        if (node->elem->accept(this))
            return 1;
        expects.pop_back();
        if (SemanticTool::TypeMerge(node->elem->semanticType, tmp))
            return 1;
    }
    if (tmp.type != SemanticType::NEVER) {
        tmp.layers.push_back(SemanticType::Layer(SemanticType::Layer::ARRAY));
        tmp.outter().len = node->_len;
    }
    tmp.intdefaut();
    return 0;
}