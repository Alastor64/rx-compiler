#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "SemanticPath.hpp"
#include <vector>
class PathShrink : public ASTvisitor {
  public:
    enum {
        MAKE_NONE,
        MAKE_OBJ,
        MAKE_FUNC,
    };
    ASTCrate *root;
    using MAP = map<string, vector<SemanticPath>>;
    MAP obj, func;
    int state;
    void reset();
    template <typename T>
    static int addMap(const map<string, T *> &mp, MAP &target) {
        for (auto &i : mp) {
            target[i.first].push_back(SemanticPath());
            if (target[i.first].back().setAST(i.second))
                return 1;
        }
        return 0;
    }
    template <typename T>
    static int delMap(const map<string, T *> &mp, MAP &target) {
        for (auto i : mp) {
            if (target[i.first].empty())
                return 1;
            target[i.first].pop_back();
        }
        return 0;
    }
    template <typename T>
    static int addSingle(const string &name, T *node, MAP &target) {
        target[name].push_back(SemanticPath());
        if (target[name].back().setAST(node))
            return 1;
        return 0;
    }
    static int delSingle(const string &name, MAP &target) {
        if (target[name].empty())
            return 1;
        target[name].pop_back();
        return 0;
    }
    int visitCrate(ASTCrate *) override;
    int visitFuncDef(ASTFuncDef *) override;
    int visitEPath(ASTEPath *) override;
};