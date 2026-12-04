#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "MyDef.hpp"
#include "NameCollect.hpp"
#include "SemanticPath.hpp"
#include "myErr.hpp"
#include <vector>
class PathShrink : public ASTvisitor {
  public:
    // enum {
    //     MAKE_NONE,
    //     MAKE_OBJ,
    //     MAKE_FUNC,
    // };
    ASTCrate *root;
    using MAP = map<string, vector<SemanticPath>>;
    MAP symbol;
    // int state;
    void reset();
    template <typename T>
    static int addMap(const map<string, T *> &mp, MAP &target) {
        for (auto &i : mp) {
            if (addSingle(i.first, i.second, target))
                return 1;
        }
        return 0;
    }
    template <typename T>
    static int delMap(const map<string, T *> &mp, MAP &target) {
        for (auto i : mp) {
            if (delSingle(i.first, target))
                return 1;
        }
        return 0;
    }
    template <typename T>
    static int addSingle(const string &name, T *node, MAP &target) {
        target[name].push_back(SemanticPath());
        if (target[name].back().setAST(node))
            throw MyErr("symbol failed");
        return 0;
    }
    static int delSingle(const string &name, MAP &target) {
        if (!mapVecHave(target, name))
            throw MyErr("symbol failed");
        target[name].pop_back();
        return 0;
    }
    int visitCrate(ASTCrate *) override;
    int visitFuncDef(ASTFuncDef *) override;
    int visitEPath(ASTEPath *) override;
    int visitLet(ASTLet *) override;
    int visitBlock(ASTBlock *) override;
};