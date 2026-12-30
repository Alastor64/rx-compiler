#include "PlaceValueCheck.hpp"
#include "AST.hpp"
#include "Crate.hpp"
#include "Expr.hpp"
#include "SemanticType.hpp"
void PlaceValueCheck::reset() { root = nullptr; }
int PlaceValueCheck::visitCrate(ASTCrate *node) {
    root = node;
    return visitChildren(node);
}
int PlaceValueCheck::visitChildren(ASTnode *node) {
    if (auto tmp = dynamic_cast<ASTExpr *>(node)) {
        tmp->semanticPlace = {0, 0, 0};
    }
    return node->visitChildren(this);
}
int PlaceValueCheck::visitELiteral(ASTELiteral *node) { return 1; }
int PlaceValueCheck::visitEPath(ASTEPath *node) { return 1; }
int PlaceValueCheck::visitOUnary(ASTOUnary *node) {
    if (visitChildren(node))
        return 1;
    auto &SP = node->semanticPlace;
    const auto &sp = node->inner->semanticPlace;
    if (node->op == "&" && node->if_mut) {
        if (sp.place && !sp.mut)
            return 1;
    }
    if (node->op == "*") {
        int t = node->inner->semanticType.outter().ref.back();
        SP.place = 1;
        if (sp.place)
            SP.andpass = sp.andpass;
        if (t == SemanticType::Layer::AND)
            SP.andpass = 1;
        if (t == SemanticType::Layer::BOX) {
            if (sp.place && !sp.mut)
                SP.mut = 0;
            else
                SP.mut = 1;
        } else
            SP.mut = 1;
        if (SP.andpass)
            SP.mut = 0;
    }
    return 0;
}
int PlaceValueCheck::visitOAssign(ASTOAssign *node) {
    if (visitChildren(node))
        return 1;
    const auto &sp = node->place->semanticPlace;
    if (!sp.place || !sp.mut)
        return 1;
    return 0;
}
int PlaceValueCheck::visitOIndex(ASTOIndex *node) {
    if (node->visitChildren(this))
        return 1;
    auto &SP = node->semanticPlace;
    const auto &sp = node->array->semanticPlace;
    if (sp.place)
        SP = sp;
    else
        SP = {1, 1, 0};
    if (node->array->semanticType.outter().type == SemanticType::Layer::VEC)
        SP.andpass = 1;
    return 0;
}