#pragma once
#include "MyClasses.hpp"
#include "MyDef.hpp"
#include <cfloat>
class SemanticType {
  public:
    class Layer {
      public:
        enum {
            ERRMARK = -1,
            UNDEF,
            VEC,
            STRUCT,
            UNIT,
            INT,
            BOOL,
            I32,
            U32,
            ISIZE,
            USIZE,
            ARRAY,
            BOX,
            AND,
            ANDMUT,
        };
        // the size of muts is the number of &
        // the value of muts is whether there's a mut in related &
        vector<int> ref; // head:inner tail:outter
        ASTStruct *_struct;
        int type;
        unsigned int len; // type!=ARRAY,len=0 type=ARRAY,len>0
        static int generate(string, ASTCrate *, Layer &);
        Layer(string, ASTCrate *);
        Layer();
        Layer(int);
        bool operator==(const Layer &) const;
        bool operator!=(const Layer &) const;
        static int getIntType(string s) {
            if (s == "i32")
                return I32;
            if (s == "u32")
                return U32;
            if (s == "isize")
                return ISIZE;
            if (s == "usize")
                return USIZE;
            return ERRMARK;
        }
        int unsign() const;
        int ifint() const;
    };
    enum {
        UNDEF,
        NEVER,
        NORMAL,
    };
    bool cloneable();
    bool cloneable(int li, int ri);
    bool copyable();
    bool copyable(int li, int ri);
    bool partialEqable();
    bool partialEqable(int li);
    bool eqable();
    bool eqable(int li);
    void setBool();
    void setUnit();
    void setInt();
    void setStruct(ASTStruct *node);
    void setType(int t);
    int setType(string, ASTCrate *);
    Layer &outter();
    const Layer &outter() const;
    void clear();
    void setNormal();
    void setNever();
    bool empty();
    bool ifStruct() const;
    bool ifArray() const;
    bool ifInt() const;
    bool ifBool() const;
    bool operator==(const SemanticType &) const;
    bool operator!=(const SemanticType &) const;
    static const SemanticType &undef();
    // int intdefault(); // ret if changed instead of err
    SemanticType();
    vector<Layer> layers; // head:inner tail:outter
    int type;
};