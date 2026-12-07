#include "TypeCheckAndInfer.hpp"
#include "Block.hpp"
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
            if (!SemanticTool::TypeSatisfy(i->semanticType, tmp))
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
    tmp.intdefault();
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
        if (!SemanticTool::TypeSatisfy(node->elem->semanticType, tmp))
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
    tmp.intdefault();
    return 0;
}
int TypeCheckAndInfer::visitLet(ASTLet *node) {
    expects.push_back(node->semanticType);
    if (node->expr->accept(this))
        return 1;
    expects.pop_back();
    if (!SemanticTool::TypeSatisfy(node->expr->semanticType,
                                   node->semanticType))
        return 1;
    if (node->semanticType.type == SemanticType::Layer::UNDEF)
        node->semanticType = node->expr->semanticType;
    node->semanticType.intdefault();
    return 0;
}
int TypeCheckAndInfer::visitBlock(ASTBlock *node) {
    for (auto &i : node->statement) {
        if (i->kind == ASTStatement::EXPR) {
            expects.push_back(SemanticType::undef());
        }
        if (i->accept(this))
            return 1;
        if (i->kind == ASTStatement::EXPR) {
            expects.pop_back();
        }
    }
    if (node->tail) {
        if (node->tail->accept(this))
            return 1;
        node->semanticType = node->tail->semanticType;
    } else {
        if (node->if_diverging)
            node->semanticType.setNever();
        else
            node->semanticType.setType(SemanticType::Layer::UNIT);
    }
    if (!SemanticTool::TypeSatisfy(node->semanticType, expect()))
        return 1;
    return 0;
}