#include "TypeCheckAndInfer.hpp"
#include "Block.hpp"
#include "Expr.hpp"
#include "FuncDef.hpp"
#include "SemanticPath.hpp"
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
SemanticType &TypeCheckAndInfer::push() {
    expects.push_back(SemanticType::undef());
    return expects.back();
}
void TypeCheckAndInfer::pop() {
    if (expects.empty())
        throw MyErr("TCAI expects fail");
    expects.pop_back();
}
int TypeCheckAndInfer::visitLet(ASTLet *node) {
    push() = node->semanticType;
    if (node->expr->accept(this))
        return 1;
    pop();
    if (!SemanticTool::TypeSatisfy(node->expr->semanticType,
                                   node->semanticType))
        return 1;
    if (node->semanticType.type == SemanticType::Layer::UNDEF)
        node->semanticType = node->expr->semanticType;
    return 0;
}
int TypeCheckAndInfer::visitBlock(ASTBlock *node) {
    for (auto &i : node->statement) {
        if (i->kind == ASTStatement::EXPR) {
            if (!i->if_semi)
                push().setType(SemanticType::Layer::UNIT);
            else
                push();
        }
        if (i->accept(this))
            return 1;
        if (i->kind == ASTStatement::EXPR) {
            pop();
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
int TypeCheckAndInfer::visitFuncDef(ASTFuncDef *node) {
    push() = node->semanticType;
    if (node->block->accept(this))
        return 1;
    pop();
    if (!SemanticTool::TypeSatisfy(node->block->semanticType,
                                   node->semanticType))
        return 1;
    SemanticType tmp;
    for (auto &i : node->bindReturns) {
        if (i->value)
            tmp = i->value->semanticType;
        else
            tmp.setType(SemanticType::Layer::UNIT);
        if (!SemanticTool::TypeSatisfy(tmp, node->semanticType))
            return 1;
    }
    return 0;
}