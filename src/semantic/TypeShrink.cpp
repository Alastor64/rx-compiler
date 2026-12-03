#include "TypeShrink.hpp"
#include "Crate.hpp"
#include "Expr.hpp"
#include "FuncDef.hpp"
#include "MyClasses.hpp"
#include "MyDef.hpp"
#include "Param.hpp"
#include "Path.hpp"
#include "SelfParam.hpp"
#include "SemanticType.hpp"
#include "Struct.hpp"
#include "Type.hpp"
#include "myErr.hpp"
void TypeShrink::reset() {
    root = nullptr;
    result.clear();
    holderStruct = "";
}
int TypeShrink::visitCrate(ASTCrate *node) {
    root = node;
    return node->visitChildren(this);
}
int TypeShrink::visitStruct(ASTStruct *node) {
    if (!holderStruct.empty())
        throw MyErr("unexpected error in TS vis Struct");
    holderStruct = node->name;
    int res = node->visitChildren(this);
    holderStruct = "";
    return res;
}
int TypeShrink::shrink(ASTType *&node, SemanticType &res) {
    if (!node)
        return 0;
    if (!result.empty())
        throw MyErr("unempty result when TS");
    if (node->accept(this))
        return 1;
    res.clear();
    swap(res, result);
    res.setNormal();
    delete node;
    node = nullptr;
    return 0;
}
int TypeShrink::visitTUnit(ASTTUnit *node) {
    if (!result.layers.empty())
        throw MyErr("Unit not innest");
    result.setType(SemanticType::Layer::UNIT);
    return 0;
}
int TypeShrink::visitTArray(ASTTArray *node) {
    if (node->elem->accept(this))
        return 1;
    result.layers.push_back(SemanticType::Layer(SemanticType::Layer::ARRAY));
    result.outter().len = node->_len;
    return 0;
}
int TypeShrink::visitTRef(ASTTRef *node) {
    if (node->inner->accept(this))
        return 1;
    result.outter().ref.push_back(node->if_mut ? SemanticType::Layer::ANDMUT
                                               : SemanticType::Layer::AND);
    return 0;
}
int TypeShrink::pushSeg(ASTPathSeg *seg) {
    if (seg->id == "Box" && !mapHave(root->_structs, seg->id)) {
        if (seg->args.front()->accept(this))
            return 1;
        result.outter().ref.push_back(SemanticType::Layer::BOX);
    } else {
        SemanticType::Layer tmp;
        if (SemanticType::Layer::generate(seg->id, root, tmp))
            return 1;
        if (!seg->args.empty()) {
            if (seg->args.front()->accept(this))
                return 1;
        }
        result.layers.push_back(tmp);
    }
    return 0;
}
int TypeShrink::visitTPath(ASTTPath *node) {
    if (node->path.size() == 1) {
        if (pushSeg(node->path.front()))
            return 1;
        return 0;
    }
    return 1;
}
int TypeShrink::visitEPath(ASTEPath *node) {
    if (node->path.size() == 1) {
        return 0;
    } else if (node->path.size() == 2) {
        if (!result.empty())
            throw MyErr("unempty result when TS");
        if (pushSeg(node->path.front()))
            return 1;
        result.setNormal();
        swap(result, node->preType);
        result.clear();
        swap(node->path.front(), node->path.back());
        delete node->path.back();
        node->path.pop_back();
        return 0;
    }
    return 1;
}
int TypeShrink::visitParam(ASTParam *node) {
    if (shrink(node->type, node->semanticType))
        return 1;
    return node->visitChildren(this);
}
int TypeShrink::visitLet(ASTLet *node) {
    if (!node->undef) {
        if (node->type && shrink(node->type, node->semanticType))
            return 1;
    } else {
        node->undef = 0;
        node->semanticType = SemanticType::undef();
    }
    return node->visitChildren(this);
}
int TypeShrink::visitOCast(ASTOCast *node) {
    if (shrink(node->type, node->semanticType))
        return 1;
    return node->visitChildren(this);
}
int TypeShrink::visitSField(ASTSField *node) {
    if (shrink(node->type, node->semanticType))
        return 1;
    return node->visitChildren(this);
}
int TypeShrink::visitFuncDef(ASTFuncDef *node) {
    if (shrink(node->ret, node->semanticType))
        return 1;
    return node->visitChildren(this);
}
int TypeShrink::visitSelfParam(ASTSelfParam *node) {
    if (holderStruct.empty())
        return 1;
    if (node->semanticType.setType(holderStruct, root))
        return 1;
    if (node->if_and) {
        if (node->if_mut) {
            node->semanticType.outter().ref.push_back(
                SemanticType::Layer::ANDMUT);
        } else {
            node->semanticType.outter().ref.push_back(SemanticType::Layer::AND);
        }
        node->if_and = node->if_mut = 0;
    }
    return 0;
}