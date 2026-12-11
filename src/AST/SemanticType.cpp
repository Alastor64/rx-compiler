#include "SemanticType.hpp"
#include "Crate.hpp"
#include "Expr.hpp"
#include "Struct.hpp"
#include "myErr.hpp"
SemanticType::Layer::Layer() {
    len = 0;
    type = UNDEF;
    _struct = nullptr;
}
SemanticType::Layer::Layer(int _type) : Layer() { type = _type; }
int SemanticType::Layer::generate(string s, ASTCrate *root, Layer &res) {
    res = Layer();
    if (root->_structs.find(s) != root->_structs.end()) {
        res.type = STRUCT;
        res._struct = root->_structs.find(s)->second;
    } else {
        if (s == "bool") {
            res.type = BOOL;
        } else if (s == "Vec") {
            res.type = VEC;
        } else if (s == "Box") {
            res.type = BOX;
            throw MyErr("Banned use");
        } else if (s == "") {
            res.type = UNIT;
        } else if (getIntType(s) != ERRMARK) {
            res.type = getIntType(s);
        } else
            return 1;
    }
    return 0;
}
SemanticType::Layer::Layer(string s, ASTCrate *root) {
    if (generate(s, root, *this))
        throw MyErr("unknown layer");
}
void SemanticType::clear() {
    layers.clear();
    type = UNDEF;
}
void SemanticType::setNormal() { type = NORMAL; }
void SemanticType::setNever() {
    type = NEVER;
    layers.clear();
}
bool SemanticType::operator==(const SemanticType &x) const {
    return layers == x.layers && type == x.type;
}
bool SemanticType::operator!=(const SemanticType &x) const {
    return !((*this) == x);
}
bool SemanticType::Layer::operator==(const Layer &x) const {
    if (type != x.type)
        return 0;
    if (ref != x.ref)
        return 0;
    if (len != x.len)
        return 0;
    if (type == STRUCT && _struct != x._struct)
        return 0;
    return 1;
}
bool SemanticType::Layer::operator!=(const Layer &x) const {
    return !((*this) == x);
}
SemanticType::Layer &SemanticType::outter() { return layers.back(); }
const SemanticType::Layer &SemanticType::outter() const {
    return layers.back();
}
int SemanticType::Layer::unsign() const { return type == U32 || type == USIZE; }
int SemanticType::Layer::ifint() const {
    return type == INT || type == U32 || type == USIZE || type == I32 ||
           type == ISIZE;
}
void SemanticType::setBool() {
    layers.clear();
    setNormal();
    layers.push_back(Layer(SemanticType::Layer::BOOL));
}
void SemanticType::setUnit() { setType(SemanticType::Layer::UNIT); }
void SemanticType::setStruct(ASTStruct *node) {
    layers.clear();
    setNormal();
    layers.push_back(Layer(SemanticType::Layer::STRUCT));
    layers.back()._struct = node;
}
void SemanticType::setType(int t) {
    layers.clear();
    setNormal();
    layers.push_back(Layer(t));
}
void SemanticType::setInt() {
    layers.clear();
    setNormal();
    layers.push_back(Layer(SemanticType::Layer::INT));
}
bool SemanticType::empty() { return type == UNDEF && layers.empty(); }
int SemanticType::setType(string s, ASTCrate *root) {
    layers.clear();
    setNormal();
    static Layer tmp;
    if (Layer::generate(s, root, tmp))
        return 1;
    layers.push_back(tmp);
    return 0;
}
const SemanticType &SemanticType::undef() {
    static const SemanticType tmp = [] {
        SemanticType value;
        value.clear();
        return value;
    }();
    return tmp;
}
SemanticType::SemanticType() { type = UNDEF; }
bool SemanticType::ifStruct() const {
    return type == NORMAL && layers.size() == 1 && layers.front().ref.empty() &&
           layers.front().type == SemanticType::Layer::STRUCT;
}
bool SemanticType::ifInt() const {
    return type == NORMAL && layers.size() == 1 && layers.front().ref.empty() &&
           layers.front().ifint();
}
bool SemanticType::ifBool() const {
    return type == NORMAL && layers.size() == 1 && layers.front().ref.empty() &&
           layers.front().type == SemanticType::Layer::BOOL;
}
bool SemanticType::ifArray() const {
    return type == NORMAL && !layers.empty() && outter().ref.empty() &&
           outter().type == SemanticType::Layer::ARRAY;
}
bool SemanticType::cloneable() {
    if (type != NORMAL)
        throw MyErr("illegal use of cloneable");
    return cloneable(int(layers.size()) - 1, int(layers.back().ref.size()) - 1);
}
bool SemanticType::cloneable(int li, int ri) {
    if (li < 0)
        throw MyErr("can not decide cloneable");
    auto &L = layers.at(li);
    int _ri = -1;
    if (li > 0)
        _ri = int(layers.at(li - 1).ref.size()) - 1;
    if (ri < 0) {
        if (L.type == SemanticType::Layer::STRUCT)
            return L._struct->derive.clone();
        if (L.type == SemanticType::Layer::INT)
            throw MyErr("invalid use of cloneable");
        if (L.ifint() || L.type == SemanticType::Layer::BOOL)
            return 1;
        if (L.type == SemanticType::Layer::UNIT)
            return 0;
        if (L.type == SemanticType::Layer::VEC ||
            L.type == SemanticType::Layer::ARRAY)
            return cloneable(li - 1, _ri);
        throw MyErr("unknown layer type");
    } else {
        auto &R = L.ref.at(ri);
        if (R == SemanticType::Layer::AND)
            return 1;
        if (R == SemanticType::Layer::ANDMUT)
            return 0;
        if (R == SemanticType::Layer::BOX)
            return cloneable(li, ri - 1);
        throw MyErr("unknown ref type");
    }
}
bool SemanticType::partialEqable() {
    if (type != NORMAL)
        throw MyErr("illegal use of PartialEqable");
    return partialEqable(int(layers.size()) - 1);
}
bool SemanticType::partialEqable(int li) {
    if (li < 0)
        throw MyErr("can not decide PartialEqable");
    auto &L = layers.at(li);
    if (L.type == SemanticType::Layer::STRUCT)
        return L._struct->derive.partial_eq();
    if (L.type == SemanticType::Layer::INT)
        throw MyErr("invalid use of PartialEqable");
    if (L.type == SemanticType::Layer::UNIT)
        return 0;
    if (L.ifint() || L.type == SemanticType::Layer::BOOL)
        return 1;
    if (L.type == SemanticType::Layer::VEC ||
        L.type == SemanticType::Layer::ARRAY)
        return partialEqable(li - 1);
    throw MyErr("unknown layer type");
}
bool SemanticType::eqable() {
    if (type != NORMAL)
        throw MyErr("illegal use of eqable");
    return eqable(int(layers.size()) - 1);
}
bool SemanticType::eqable(int li) {
    if (li < 0)
        throw MyErr("can not decide eqable");
    auto &L = layers.at(li);
    if (L.type == SemanticType::Layer::STRUCT)
        return L._struct->derive.eq();
    if (L.type == SemanticType::Layer::INT)
        throw MyErr("invalid use of eqable");
    if (L.type == SemanticType::Layer::UNIT)
        return 0;
    if (L.ifint() || L.type == SemanticType::Layer::BOOL)
        return 1;
    if (L.type == SemanticType::Layer::VEC ||
        L.type == SemanticType::Layer::ARRAY)
        return eqable(li - 1);
    throw MyErr("unknown layer type");
}
bool SemanticType::copyable() {
    if (type != NORMAL)
        throw MyErr("illegal use of copyable");
    return copyable(int(layers.size()) - 1, int(layers.back().ref.size()) - 1);
}
bool SemanticType::copyable(int li, int ri) {
    if (li < 0)
        throw MyErr("can not decide copyable");
    auto &L = layers.at(li);
    int _ri = -1;
    if (li > 0)
        _ri = int(layers.at(li - 1).ref.size()) - 1;
    if (ri < 0) {
        if (L.type == SemanticType::Layer::STRUCT)
            return L._struct->derive.copy();
        if (L.type == SemanticType::Layer::INT)
            throw MyErr("invalid use of copyable");
        if (L.ifint() || L.type == SemanticType::Layer::BOOL ||
            L.type == SemanticType::Layer::UNIT)
            return 1;
        if (L.type == SemanticType::Layer::VEC)
            return 0;
        if (L.type == SemanticType::Layer::ARRAY)
            return copyable(li - 1, _ri);
        throw MyErr("unknown layer type");
    } else {
        auto &R = L.ref.at(ri);
        if (R == SemanticType::Layer::AND)
            return 1;
        if (R == SemanticType::Layer::ANDMUT)
            return 0;
        if (R == SemanticType::Layer::BOX)
            return 0;
        throw MyErr("unknown ref type");
    }
}
// int SemanticType::intdefault() {
//     if (type == UNDEF)
//         throw MyErr("illegal use of intdefault");
//     if (type != NORMAL)
//         return 0;
//     int res = 0;
//     for (auto &i : layers) {
//         if (i.type == SemanticType::Layer::INT) {
//             i.type = SemanticType::Layer::I32;
//             res++;
//         }
//     }
//     if (res > 1)
//         throw MyErr("multi int");
//     return res;
// }