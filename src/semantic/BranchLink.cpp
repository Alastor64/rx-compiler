#include "BranchLink.hpp"
#include "AST.hpp"
#include "Block.hpp"
#include "Expr.hpp"
#include "FuncDef.hpp"
#include "myErr.hpp"
void BranchLink::reset() {
    brks.clear();
    rets.clear();
    results.clear();
    push();
}
void BranchLink::push() { results.push_back(0); }
void BranchLink::pop() {
    if (results.empty())
        throw MyErr("results fail in BL");
    results.pop_back();
}
void BranchLink::update(ASTExpr *x) {
    if (results.empty())
        throw MyErr("results fail in BL");
    results.back() = results.back() || x->if_diverging;
}
// int BranchLink::visitBlock(ASTBlock *node) {
//     push();
//     auto &tmp = node->if_diverging;
//     for (auto i : node->statement) {
//         if (i->accept(this))
//             return 1;
//         bool res;
//         if (i->kind == ASTStatement::EXPR)
//             res = i->expr->if_diverging;
//         else
//             res = i->let->expr->if_diverging;
//         tmp = tmp || res;
//     }
//     if (node->tail) {
//         if (node->tail->accept(this))
//             return 1;
//         tmp = tmp || node->tail->if_diverging;
//     }
//     pop();
//     update(node);
//     return 0;
// }
int BranchLink::visitEBranch(ASTEBranch *node) {
    push();
    if (node->value)
        if (node->value->accept(this))
            return 1;
    if (node->kind == ASTEBranch::RETURN) {
        rets.push_back(node);
    } else {
        brks.push_back(node);
    }
    node->if_diverging = 1;
    pop();
    update(node);
    return 0;
}
int BranchLink::visitEWhile(ASTEWhile *node) {
    push();
    if (node->condition) {
        if (node->kind != ASTEWhile::WHILE)
            throw MyErr("why loop has cond?");
        int num = brks.size();
        if (node->condition->accept(this))
            return 1;
        if (brks.size() != num)
            return 1;
    }
    int size = brks.size();
    if (node->block->accept(this))
        return 1;
    auto &tmp = node->if_diverging;
    node->bindBreaks.clear();
    node->bindBreaks.assign(brks.begin() + size, brks.end());
    brks.resize(size);
    for (auto &i : node->bindBreaks) {
        i->bindLoop = node;
    }
    if (node->kind == ASTEWhile::WHILE) {
        if (!node->condition)
            throw MyErr("why while has no cond?");
        tmp = node->condition->if_diverging;
        for (auto &i : node->bindBreaks) {
            if (i->kind == ASTEBranch::BREAK && i->value) {
                return 1;
            }
        }
    } else {
        int cnt = 0;
        int flag = 1;
        for (auto &i : node->bindBreaks) {
            if (i->kind == ASTEBranch::BREAK) {
                cnt++;
                if (!i->value || !i->value->if_diverging)
                    flag = 0;
            }
        }
        if (!cnt || flag)
            tmp = 1;
        else
            tmp = 0;
    }
    pop();
    update(node);
    return 0;
}
int BranchLink::visitFuncDef(ASTFuncDef *node) {
    if (!rets.empty() || !brks.empty())
        throw MyErr("BL state failed");
    if (node->block->accept(this))
        return 1;
    if (!brks.empty())
        return 1;
    node->bindReturns.clear();
    swap(node->bindReturns, rets);
    for (auto &i : node->bindReturns) {
        i->bindFunc = node;
    }
    return 0;
}
int BranchLink::visitEIf(ASTEIf *node) {
    push();
    if (node->condition->accept(this))
        return 1;
    node->if_diverging = node->condition->if_diverging;
    if (node->truestat->accept(this))
        return 1;
    if (node->falsestat) {
        if (node->falsestat->accept(this))
            return 1;
        if (node->truestat->if_diverging && node->falsestat->if_diverging)
            node->if_diverging = 1;
    }
    pop();
    update(node);
    return 0;
}
int BranchLink::visitChildren(ASTnode *node) {
    if (auto tmp = dynamic_cast<ASTExpr *>(node)) {
        push();
        if (tmp->visitChildren(this))
            return 1;
        tmp->if_diverging = results.back();
        pop();
        update(tmp);
        return 0;
    } else
        return node->visitChildren(this);
}