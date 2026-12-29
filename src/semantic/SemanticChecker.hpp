#pragma once
#include "BranchLink.hpp"
#include "ConstValueErase.hpp"
#include "ConstValueShrink.hpp"
#include "Crate.hpp"
#include "EStructCheckAndShrink.hpp"
#include "ImplShrink.hpp"
#include "LiteralShrink.hpp"
#include "MethodSheink.hpp"
#include "NameCollect.hpp"
#include "PathShrink.hpp"
#include "SelfEraseAndTypeArgsCheck.hpp"
#include "StructDeriveCheck.hpp"
#include "StructSizeCheck.hpp"
#include "TypeCheckAndInfer.hpp"
#include "TypeShrink.hpp"
class SemanticChecker {
  public:
    // struct derive check(no class)
    ASTCrate *root;
    // turn impls' type into string
    ImplShrink IS;
    // turn crate's structs and their fields,constants,methods(vector) into map
    NameCollect NC;
    // turn methods' func(pathseg) into string
    MethodShrink MS;
    // replace Self(do not handle self) with ture type name,Check all generic
    // args num
    SelfEraseAndTypeArgsCheck SEATAC;
    // calculate out all literal
    LiteralShrink LS;

    // calculate all constantItem,get its _value and semanticType,remove its
    // value and type
    ConstValueShrink CVS;

    // calculate all constvalue(seems only arrytype use it)
    ConstValueErase CVE;

    // turn all ASTType into SemanticType
    TypeShrink TS;
    // check struct's derive
    StructDeriveCheck SDC;

    // replace all EStruct's path with string
    EStructCheckAndShrink ESCAS;
    // turn all EPath into SemanticPath
    PathShrink PS;
    // link return and func / break,continue and loop,while;
    BranchLink BL;
    // type check and infer
    TypeCheckAndInfer TCAI;
    // check struct size
    StructSizeCheck SSC;
    // 1:fail 0:pass
    int SemanticCheck(ASTCrate *ast);
};