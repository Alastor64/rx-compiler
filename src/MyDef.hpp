#pragma once
#include <Token.h>
#include <any>
#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>
typedef std::vector<std::unique_ptr<antlr4::Token>> Tokens;
using std::any;
using std::any_cast;
using std::map;
using std::size_t;
using std::string;
using std::swap;
using std::vector;
class Void {
    virtual ~Void() {}
};
const vector<Void *> nullvecptr = vector<Void *>(0);

template <typename T, typename U>
int mapHave(const map<T, U> &mp, const T &key) {
    return mp.find(key) != mp.end();
}
template <typename T, typename U>
int mapVecHave(const map<T, vector<U>> &mp, const T &key) {
    return mp.find(key) != mp.end() && !mp.find(key)->second.empty();
}
template <typename T> void vecDel(vector<T *> &vec) {
    for (auto i : vec) {
        delete i;
    }
    vec.clear();
}
const string GET_I32 = "get_i32";
const string PRINT_I32 = "print_i32";
const string PRINTLN_I32 = "println_i32";
const string CLONE = "clone";
const string MAIN = "main";
class Layout {
  public:
    int size;
    int align;
    Layout() { size = align = 0; }
    Layout(int s, int a) {
        size = s;
        align = a;
    }
};
const Layout VecSize = Layout(12, 4);
const Layout BoxSize = Layout(4, 4);