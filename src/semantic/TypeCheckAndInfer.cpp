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
    // tmp.intdefault();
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
        if (node->_len > 1 && !tmp.copyable())
            return 1;
        tmp.layers.push_back(SemanticType::Layer(SemanticType::Layer::ARRAY));
        tmp.outter().len = node->_len;
    }
    // tmp.intdefault();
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
    // node->semanticType.intdefault();
    return 0;
}
int TypeCheckAndInfer::visitBlock(ASTBlock *node) {
    for (auto &i : node->statement) {
        if (i->kind == ASTStatement::EXPR) {
            expects.push_back(SemanticType::undef());
            if (!i->if_semi)
                expects.back().setType(SemanticType::Layer::UNIT);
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
int TypeCheckAndInfer::visitFuncDef(ASTFuncDef *node) {
    expects.push_back(node->semanticType);
    if (node->block->accept(this))
        return 1;
    expects.pop_back();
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
int TypeCheckAndInfer::visitELiteral(ASTELiteral *node) {
    if (node->semanticType.outter().type == SemanticType::Layer::INT) {
        if (expect().ifInt()) {
            node->semanticType = expect();
        } else {
            node->semanticType.setType(SemanticType::Layer::I32);
        }
    }
    if (!SemanticTool::TypeSatisfy(node->semanticType, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitEBranch(ASTEBranch *node) {
    node->semanticType.setNever();
    SemanticType exp;
    if (node->kind == ASTEBranch::RETURN) {
        if (!node->bindFunc)
            throw MyErr("no bindFunc");
        exp = node->bindFunc->semanticType;
    } else {
        if (!node->bindLoop)
            throw MyErr("no bindLoop");
        if (node->kind == ASTEBranch::BREAK)
            exp = node->bindLoop->semanticType;
        else
            exp.setUnit();
    }
    SemanticType tmp;
    tmp.setType(SemanticType::Layer::UNIT);
    if (node->value) {
        expects.push_back(exp);
        if (node->value->accept(this))
            return 1;
        expects.pop_back();
        tmp = node->value->semanticType;
    }
    if (exp.type != SemanticType::UNDEF)
        if (!SemanticTool::TypeSatisfy(tmp, exp))
            return 1;
    return 0;
}
int TypeCheckAndInfer::visitEWhile(ASTEWhile *node) {
    if (node->kind == ASTEWhile::WHILE) {
        expects.push_back(SemanticType::undef());
        expects.back().setBool();
        if (node->condition->accept(this))
            return 1;
        expects.pop_back();

        node->semanticType.setUnit();

        expects.push_back(SemanticType::undef());
        expects.back().setUnit();
        if (node->block->accept(this))
            return 1;
        expects.pop_back();

        if (node->condition->semanticType.type == SemanticType::NEVER)
            node->semanticType.setNever();
    } else {
        node->semanticType = expect();
        expects.push_back(SemanticType::undef());
        expects.back().setUnit();
        if (node->block->accept(this))
            return 1;
        expects.pop_back();

        if (node->if_diverging) {
            node->semanticType.setNever();
        } else {
            if (expect().type == SemanticType::UNDEF) {
                for (auto &i : node->bindBreaks) {
                    if (i->kind == ASTEBranch::BREAK) {
                        SemanticType actual;
                        if (i->value)
                            actual = i->value->semanticType;
                        else
                            actual.setUnit();
                        if (SemanticTool::TypeMerge(actual, node->semanticType))
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}
int TypeCheckAndInfer::visitEPath(ASTEPath *node) {
    auto &p = node->semanticPath;
    auto &t = node->semanticType;
    if (p.type == SemanticPath::OBJECT) {
        auto &obj = p.object;
        switch (obj.type) {
        case SPObject::CONST:
            t = obj.con->semanticType;
            break;
        case SPObject::LET:
            t = obj.let->semanticType;
            break;
        case SPObject::PARAM:
            t = obj.param->semanticType;
            break;
        case SPObject::SELF:
            t = obj.self->semanticType;
            break;
        default:
            throw MyErr("unknown obj type");
        }
    } else {
        auto &func = p.func;
        if (func.type == SPFunc::NORMAL) {
            t = func.func->semanticType;
        } else if (func.type == SPFunc::INNER) {
            auto &inner = func.innerFunc;
            switch (inner.type) {
            case SPFInner::NEW:
            case SPFInner::CLONE:
                t = inner.holder;
                break;
            case SPFInner::G32:
                t.setType(SemanticType::Layer::I32);
                break;
            case SPFInner::P32:
            case SPFInner::PL32:
            case SPFInner::PUSH:
                t.setUnit();
                break;
            case SPFInner::IS_EMPTY:
                t.setBool();
                break;
            case SPFInner::REMOVE:
                t = inner.holder;
                t.layers.pop_back();
                break;
            case SPFInner::LEN:
                t.setType(SemanticType::Layer::USIZE);
                break;
            default:
                throw MyErr("unknown innerfunc type");
            }
        } else
            throw MyErr("unknown func type");
    }
    if (t.type == SemanticType::UNDEF)
        throw MyErr("EPath semantictype unknown");
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitEUnit(ASTEUnit *node) {
    node->semanticType.setUnit();
    if (!SemanticTool::TypeSatisfy(node->semanticType, expect()))
        return 1;
    return 0;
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
int TypeCheckAndInfer::visitEIf(ASTEIf *node) {
    push().setBool();
    if (node->condition->accept(this))
        return 1;
    pop();
    if (node->truestat->accept(this))
        return 1;
    if (node->falsestat && node->falsestat->accept(this))
        return 1;
    if (node->if_diverging) {
        node->semanticType.setNever();
    } else {
        if (!node->falsestat)
            node->semanticType.setUnit();
        else {
            if (expect().type != SemanticType::UNDEF) {
                node->semanticType = expect();
            } else {
                node->semanticType = node->truestat->semanticType;
                if (SemanticTool::TypeMerge(node->falsestat->semanticType,
                                            node->semanticType))
                    return 1;
            }
        }
    }
    if (!SemanticTool::TypeSatisfy(node->semanticType, expect()))
        return 1;
    return 0;
}