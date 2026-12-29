#include "StructSizeCheck.hpp"
#include "ChildrenTool.hpp"
#include "Crate.hpp"
#include "MyDef.hpp"
#include "SemanticType.hpp"
#include "Struct.hpp"
#include "myErr.hpp"
#include <utility>
void StructSizeCheck::reset() {
    root = nullptr;
    inStk.clear();
}
int StructSizeCheck::visitCrate(ASTCrate *node) {
    root = node;
    return ChildrenTool::visitMap(node->_structs, this);
}
int StructSizeCheck::visitStruct(ASTStruct *node) {
    auto L = node->layout;
    Layout tmp;
    if (L.align)
        return 0;
    if (inStk[node])
        return 1;
    inStk[node] = 1;
    L.align = 1;
    for (auto &[name, i] : node->_fields) {
        if (getLayout(i->semanticType, tmp))
            return 1;
        node->offset[name] = (L.size + tmp.align - 1) / tmp.align * tmp.align;
        L.size = node->offset[name] + tmp.size;
        L.align = std::max(L.align, tmp.align);
    }
    L.size = (L.size + L.align - 1) / L.align * L.align;
    node->layout = L;
    inStk[node] = 0;
    return 0;
}
int StructSizeCheck::getLayout(const SemanticType &t, Layout &res) {
    if (t.type != SemanticType::NORMAL)
        throw MyErr("invalid use of getLayout in SSC");
    unsigned int num = 1;
    Layout &L = res;
    for (int i = t.layers.size() - 1; i >= 0; i--) {
        auto &l = t.layers.at(i);
        if (!l.ref.empty()) {
            if (l.ref.back() == SemanticType::Layer::BOX)
                L = BoxSize;
            else
                L = Layout(4, 4);
            break;
        }
        if (l.type == SemanticType::Layer::STRUCT) {
            if (l._struct->accept(this))
                return 1;
            L = l._struct->layout;
            break;
        }
        if (l.type == SemanticType::Layer::VEC) {
            L = VecSize;
            break;
        }
        if (l.type == SemanticType::Layer::ARRAY) {
            num *= l.len;
            continue;
        }
        switch (l.type) {
        case SemanticType::Layer::I32:
        case SemanticType::Layer::U32:
        case SemanticType::Layer::ISIZE:
        case SemanticType::Layer::USIZE:
            L = Layout(4, 4);
            break;
        case SemanticType::Layer::BOOL:
            L = Layout(1, 1);
            break;
        case SemanticType::Layer::UNIT:
            L = Layout(0, 1);
            break;
        default:
            throw MyErr("invalid layer in SSC");
        }
    }
    if (!L.align)
        throw MyErr("unknown layout in SSC");
    L.size *= num;
    return 0;
}