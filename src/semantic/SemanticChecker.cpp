#include "SemanticChecker.hpp"
#include "AST.hpp"
#include "Crate.hpp"
#include "FuncMainCheck.hpp"
#include "ImplShrink.hpp"
#include "StructDeriveCheck.hpp"
int SemanticChecker::SemanticCheck(ASTCrate *ast) {
    root = ast;
    IS.reset();
    SEATAC.reset();
    CVS.reset();
    TS.reset();
    TCAI.reset();
    PS.reset();
    BL.reset();
    ESCAS.reset();
    SSC.reset();
    return /*StructMultiDeriveCheck(ast) ||*/
        IS.visit(ast) || NC.visit(ast) || MS.visit(ast) || SEATAC.visit(ast) ||
        LS.visit(ast) || CVS.visit(ast) || CVE.visit(ast) || TS.visit(ast) ||
        SDC.visit(ast) || ESCAS.visit(ast) || PS.visit(ast) || BL.visit(ast) ||
        TCAI.visit(ast) || SSC.visit(ast) || FuncMainCheck(ast);
}