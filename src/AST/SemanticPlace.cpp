#include "SemanticPlace.hpp"
SemanticPlace::SemanticPlace() { place = mut = andpass = 0; }
SemanticPlace::SemanticPlace(bool p, bool m, bool a)
    : place(p), mut(m), andpass(a) {}