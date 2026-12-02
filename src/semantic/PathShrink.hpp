#pragma once
#include "ASTvisitor.hpp"
#include "Crate.hpp"
#include "SemanticPath.hpp"
#include <vector>
class PathShrink : public ASTvisitor {
  public:
    ASTCrate *root;
    using MAP = map<string, vector<SemanticPath>>;
    MAP obj, func;
    void reset();
    template <typename T>
    int addMap(const map<string, T *> &mp, const MAP &target) {
        for (auto &i : mp) {
            target[i.first].push_back(SemanticPath());
            if (target[i.first].back().setConst(i.second))
                return 1;
        }
        return 0;
    }
    int visitCrate(ASTCrate *) override;
    // int visitFuncDef(ASTFuncDef *) override;
    // int visitEPath(ASTEPath *) override;
};