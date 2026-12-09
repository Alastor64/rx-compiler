#include "StructDeriveCheck.hpp"
#include "Crate.hpp"
#include "Struct.hpp"
// bool StructMultiDeriveCheck(ASTStruct *ast) { return ast->derive.err(); }
// bool StructMultiDeriveCheck(ASTCrate *ast) {
//     for (auto i : ast->structs) {
//         if (StructMultiDeriveCheck(i))
//             return 1;
//     }
//     return 0;
// }
int StructDeriveCheck::visitStruct(ASTStruct *node) {
    auto &d = node->derive;
    if (d.err())
        return 1;
    if (d.clone()) {
        for (auto &i : node->_fields) {
            if (!i.second->semanticType.cloneable())
                return 1;
        }
    }
    if (d.copy()) {
        if (!d.clone())
            return 1;
        for (auto &i : node->_fields) {
            if (!i.second->semanticType.copyable())
                return 1;
        }
    }
    if (d.partial_eq()) {
        for (auto &i : node->_fields) {
            if (!i.second->semanticType.partialEqable())
                return 1;
        }
    }
    if (d.eq()) {
        if (!d.partial_eq())
            return 1;
        for (auto &i : node->_fields) {
            if (!i.second->semanticType.eqable())
                return 1;
        }
    }
    return 0;
}