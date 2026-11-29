#include <cstdio>
#include <vector>
std::vector<int> f() {
    std::vector<int> tmp(20);
    return tmp;
}
struct zz {
    zz() { x = 7; }
    zz(zz &&_) {
        x = _.x;
        printf("abab\n");
    }
    int x;
};
int main() {
    zz a([] {
        zz t;
        t.x = 10;
        return t;
    }());
    printf("%d\n", a.x);
    return 0;
}