
#include "Crate.hpp"
#include "MyDef.hpp"
#include "SemanticType.hpp"
int FuncMainCheck(ASTCrate *node) {
    if (!mapHave(node->_funcs, MAIN))
        return 1;
    auto &f = node->_funcs[MAIN];
    SemanticType u;
    u.setUnit();
    if (f->semanticType != u)
        return 1;
    if (f->haveGeneric)
        return 1;
    if (!f->_params.empty())
        return 1;
    return 0;
}