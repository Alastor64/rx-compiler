#include "Block.hpp"
#include "Expr.hpp"
#include "FuncDef.hpp"
#include "SemanticPath.hpp"
#include "SemanticTool.hpp"
#include "SemanticType.hpp"
#include "TypeCheckAndInfer.hpp"
#include "myErr.hpp"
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
        push() = tmp;
        for (auto i : node->elem) {
            if (i->accept(this))
                return 1;
            if (!SemanticTool::TypeSatisfy(i->semanticType, tmp))
                return 1;
        }
        pop();
    } else {
        push();
        for (auto i : node->elem) {
            if (i->accept(this))
                return 1;
            if (SemanticTool::TypeMerge(i->semanticType, tmp))
                return 1;
        }
        pop();
    }
    if (tmp.type != SemanticType::NEVER) {
        tmp.layers.push_back(SemanticType::Layer(SemanticType::Layer::ARRAY));
        tmp.outter().len = node->elem.size();
    }
    if (!SemanticTool::TypeSatisfy(tmp, expect()))
        return 1;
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
        push() = tmp;
        if (node->elem->accept(this))
            return 1;
        pop();
        if (!SemanticTool::TypeSatisfy(node->elem->semanticType, tmp))
            return 1;
    } else {
        push();
        if (node->elem->accept(this))
            return 1;
        pop();
        if (SemanticTool::TypeMerge(node->elem->semanticType, tmp))
            return 1;
    }
    if (tmp.type != SemanticType::NEVER) {
        if (node->_len > 1 && !tmp.copyable())
            return 1;
        tmp.layers.push_back(SemanticType::Layer(SemanticType::Layer::ARRAY));
        tmp.outter().len = node->_len;
    }
    if (!SemanticTool::TypeSatisfy(tmp, expect()))
        return 1;
    return 0;
}