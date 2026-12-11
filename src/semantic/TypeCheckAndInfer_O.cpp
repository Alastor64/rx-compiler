#include "Block.hpp"
#include "Expr.hpp"
#include "FuncDef.hpp"
#include "MyDef.hpp"
#include "SemanticPath.hpp"
#include "SemanticTool.hpp"
#include "SemanticType.hpp"
#include "TypeCheckAndInfer.hpp"
#include "TypeShrink.hpp"
#include "myErr.hpp"
#include <vector>
int TypeCheckAndInfer::weakInt(const SemanticType &actual) {
    return weakBasic(actual, SemanticType::Layer::INT);
}
int TypeCheckAndInfer::weakBool(const SemanticType &actual) {
    return weakBasic(actual, SemanticType::Layer::BOOL);
}
int TypeCheckAndInfer::weakBasic(const SemanticType &actual, int type) {
    if (actual.type != SemanticType::NORMAL)
        return 0;
    auto &l = actual.layers;
    if (l.size() != 1)
        return 0;
    auto &L = l.front();
    if (!L.ref.empty()) {
        if (L.ref.size() > 1)
            return 0;
        if (L.ref.front() != SemanticType::Layer::AND)
            return 0;
    }
    if (type == SemanticType::Layer::INT) {
        return L.ifint();
    } else {
        return L.type == type;
    }
}
int TypeCheckAndInfer::oneANDErase(SemanticType &t) {
    if (t.type != SemanticType::NORMAL)
        return 1;
    if (t.outter().ref.empty())
        return 0;
    if (t.outter().ref.back() != SemanticType::Layer::AND)
        return 1;
    t.outter().ref.pop_back();
    return 0;
}

int TypeCheckAndInfer::binaryCheck(const string &op, SemanticType lt,
                                   SemanticType rt, SemanticType &t,
                                   bool ifAssign = 0) {
    static const vector<string> Erase = {"+", "-", "*", "/",  "%",
                                         "&", "|", "^", "<<", ">>"},
                                op1 = {"+", "-", "*", "/", "%"},
                                op2 = {"&", "|", "^"}, op3 = {"&&", "||"},
                                op4 = {"==", "!="},
                                op5 = {"<", ">", "<=", ">="},
                                op6 = {"<<", ">>"};
    for (auto &i : Erase) {
        if (op == i) {
            if (!ifAssign && oneANDErase(lt))
                return 1;
            if (oneANDErase(rt))
                return 1;
        }
    }
    for (auto &i : op1) {
        if (op == i) {
            if (!lt.ifInt() || !rt.ifInt())
                return 1;
            if (lt != rt)
                return 1;
            t = lt;
        }
    }
    for (auto &i : op2) {
        if (op == i) {
            if (!(lt.ifInt() || lt.ifBool()) || !(rt.ifInt() || rt.ifBool()))
                return 1;
            if (lt != rt)
                return 1;
            t = lt;
        }
    }
    for (auto &i : op3) {
        if (op == i) {
            if (!lt.ifBool() || !rt.ifBool())
                return 1;
            t.setBool();
        }
    }
    for (auto &i : op4) {
        if (op == i) {
            if (lt.type != SemanticType::NORMAL ||
                rt.type != SemanticType::NORMAL)
                return 1;
            if (!lt.partialEqable() || !rt.partialEqable())
                return 1;
            if (lt != rt)
                return 1;
            t.setBool();
        }
    }
    for (auto &i : op5) {
        if (op == i) {
            if (lt.type != SemanticType::NORMAL ||
                rt.type != SemanticType::NORMAL)
                return 1;
            auto &lr = lt.outter().ref, &rr = rt.outter().ref;
            bool first = 1;
            while (!lr.empty() && !rr.empty()) {
                if (lr.back() == SemanticType::Layer::BOX ||
                    rr.back() == SemanticType::Layer::BOX)
                    return 1;
                if (lr.back() != rr.back()) {
                    if (!first)
                        return 1;
                    if (lr.back() == SemanticType::Layer::ANDMUT &&
                        rr.back() == SemanticType::Layer::AND)
                        return 1;
                }
                lr.pop_back();
                rr.pop_back();
                first = 0;
            }
            if (!lr.empty() || !rr.empty())
                return 1;
            if (!(lt.ifInt() || lt.ifBool()) || !(rt.ifInt() || rt.ifBool()))
                return 1;
            if (lt != rt)
                return 1;
            t.setBool();
        }
    }
    for (auto &i : op6) {
        if (op == i) {
            if (!lt.ifInt() || !rt.ifInt())
                return 1;
            t = lt;
        }
    }
    return 0;
}
int TypeCheckAndInfer::visitOBinary(ASTOBinary *node) {
    auto &op = node->op;
    auto &left = node->left;
    auto &right = node->right;
    auto &t = node->semanticType;
    push();
    if (left->accept(this) || right->accept(this))
        return 1;
    pop();
    if (binaryCheck(op, left->semanticType, right->semanticType, t))
        return 1;
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOShift(ASTOShift *node) {
    auto &left = node->base;
    auto &op = node->op;
    auto &right = node->expo;
    auto &t = node->semanticType;
    push();
    if (left->accept(this) || right->accept(this))
        return 1;
    pop();
    if (binaryCheck(op, left->semanticType, right->semanticType, t))
        return 1;
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOAssign(ASTOAssign *node) {
    auto &op = node->op;
    auto &left = node->place;
    auto &right = node->value;
    auto &t = node->semanticType;
    push();
    if (left->accept(this))
        return 1;
    pop();
    auto lt = left->semanticType;
    if (op == "=") {
        push() = lt;
        if (right->accept(this))
            return 1;
        pop();
    } else {
        push();
        if (right->accept(this))
            return 1;
        pop();
        if (binaryCheck(op.substr(0, op.length() - 1), left->semanticType,
                        right->semanticType, t, 1))
            return 1;
    }
    t.setUnit();
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOCast(ASTOCast *node) {
    push();
    if (node->value->accept(this)) {
        return 1;
    }
    pop();
    auto &t = node->semanticType;
    if (!t.ifInt())
        return 1;
    auto &vt = node->value->semanticType;
    if (!vt.ifInt() && !vt.ifBool())
        return 1;
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOUnary(ASTOUnary *node) {
    push();
    if (node->inner->accept(this))
        return 1;
    pop();
    auto &op = node->op;
    auto it = node->inner->semanticType;
    auto &t = node->semanticType;
    if (it.type != SemanticType::NORMAL)
        return 1;
    if (op == "-" || op == "!")
        if (oneANDErase(it))
            return 1;
    if (op == "-") {
        if (!it.ifInt())
            return 1;
        if (it.outter().unsign())
            return 1;
        t = it;
    }
    if (op == "!") {
        if (!it.ifInt() && !it.ifBool())
            return 1;
        t = it;
    }
    if (op == "*") {
        if (it.outter().ref.empty())
            return 1;
        it.outter().ref.pop_back();
        t = it;
    }
    if (op == "&" || op == "&mut") {
        t = it;
        t.outter().ref.push_back(node->if_mut ? SemanticType::Layer::ANDMUT
                                              : SemanticType::Layer::AND);
    }
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOField(ASTOField *node) {
    push();
    if (node->owner->accept(this))
        return 1;
    pop();
    auto ot = node->owner->semanticType;
    if (ot.type != SemanticType::NORMAL)
        return 1;
    if (ot.outter().type != SemanticType::Layer::STRUCT)
        return 1;
    auto s = ot.outter()._struct;
    if (!mapHave(s->_fields, node->id))
        return 1;
    node->semanticType = s->_fields[node->id]->semanticType;
    if (!SemanticTool::TypeSatisfy(node->semanticType, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOCall(ASTOCall *node) {
    auto &p = node->_func->semanticPath;
    if (p.type != SemanticPath::FUNC)
        return 1;
    auto &t = node->semanticType;
    auto &func = p.func;
    vector<SemanticType> argt;
    SemanticType pre;
    if (func.getRetAndArgs(t, argt, pre))
        return 1;
    if (!pre.empty()) {
        argt.insert(argt.begin(), pre);
    }
    if (t.type == SemanticType::UNDEF)
        throw MyErr("OCall semantictype unknown");
    if (argt.size() != node->args.size())
        return 1;
    for (int i = 0; i < argt.size(); i++) {
        push() = argt.at(i);
        if (node->args.at(i)->accept(this))
            return 1;
        pop();
    }
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOMethod(ASTOMethod *node) {
    push();
    if (node->owner->accept(this))
        return 1;
    pop();
    auto ot = node->owner->semanticType;
    if (ot.type != SemanticType::NORMAL)
        return 1;
    auto &t = node->semanticType;
    auto &name = node->id;
    SemanticType ft;
    auto &func = node->_func;
    ft.clear();
    auto &otf = ot.outter().ref;
    SemanticType tmpt;
    // deal with all inner clone
    int flag = 1;
    if (name == CLONE) {
        while (1) {
            if (!otf.empty()) {
                int R = otf.back();
                tmpt = ot;
                tmpt.outter().ref.pop_back();
                if (tmpt.ifStruct()) {
                    auto F = tmpt.outter()._struct;
                    if (mapHave(F->_methods, name)) {
                        auto &M = F->_methods[name];
                        if (M->self && M->self->semanticType == ot) {
                            break;
                        }
                    }
                }
                if (R == SemanticType::Layer::AND) {
                    if (tmpt.cloneable()) {
                        t = ft = tmpt;
                        func.setInner(ft, name);
                        flag = 0;
                        break;
                    }
                }
            } else {
                if (ot.ifStruct()) {
                    tmpt = ot;
                    tmpt.outter().ref.push_back(SemanticType::Layer::AND);
                    auto F = ot.outter()._struct;
                    if (mapHave(F->_methods, name)) {
                        auto &M = F->_methods[name];
                        if (M->self && (M->self->semanticType == ot ||
                                        M->self->semanticType == tmpt)) {
                            break;
                        }
                    }
                }
            }
            if (ot.cloneable()) {
                flag = 0;
                t = ft = ot;
                func.setInner(ft, name);
                break;
            }
            if (otf.empty())
                break;
            else
                otf.pop_back();
        }
    }
    if (flag) {
        while (!otf.empty())
            otf.pop_back();
        if (ot.ifStruct()) {
            auto F = ot.outter()._struct;
            if (!mapHave(F->_methods, name))
                return 1;
            node->_func.setFunc(F->_methods[name]);
        } else if (node->_func.setInner(ot, name))
            return 1;
        ft = ot;
        vector<SemanticType> argt;
        SemanticType S;
        S.clear();
        if (node->_func.getRetAndArgs(t, argt, S))
            return 1;
        if (S.empty())
            return 1;

        auto aft = ft, amft = ft;
        aft.outter().ref.push_back(SemanticType::Layer::AND);
        amft.outter().ref.push_back(SemanticType::Layer::ANDMUT);
        if (ft != S && aft != S && amft != S)
            return 1;

        if (node->args.size() != argt.size())
            return 1;
        for (int i = 0; i < argt.size(); i++) {
            push() = argt.at(i);
            if (node->args.at(i)->accept(this))
                return 1;
            pop();
        }
    } else {
        if (!node->args.empty())
            return 1;
    }
    if (!SemanticTool::TypeSatisfy(t, expect()))
        return 1;
    return 0;
}
int TypeCheckAndInfer::visitOIndex(ASTOIndex *node) {
    push();
    if (node->array->accept(this))
        return 1;
    pop();
    SemanticType t = node->array->semanticType;
    if (t.type != SemanticType::NORMAL)
        return 1;
    while (!t.outter().ref.empty())
        t.outter().ref.pop_back();
    if (t.ifArray() || t.outter().type == SemanticType::Layer::VEC) {
        t.layers.pop_back();
        node->semanticType = t;
        push().setType(SemanticType::Layer::USIZE);
        if (node->index->accept(this))
            return 1;
        pop();
    } else
        return 1;
    if (!SemanticTool::TypeSatisfy(node->semanticType, expect()))
        return 1;
    return 0;
}