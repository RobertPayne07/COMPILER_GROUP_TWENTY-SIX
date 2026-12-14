#ifndef ALGEBRAIC_OPTIMIZER_H
#define ALGEBRAIC_OPTIMIZER_H

#include "IRInstruction.h"
#include <vector>

// PS/CSC/23/0293 - Mohammed Abdul Hamid: Algebraic Identities and Strength Reduction Pass

struct AlgebraicOptStats {
    int identitiesSimplified = 0;
    int strengthReductions = 0;
    int redundantCopiesRemoved = 0;
};

class AlgebraicOptimizer {
public:
    static std::vector<IRInstruction> run(const std::vector<IRInstruction>& instructions,
                                          AlgebraicOptStats& stats);
};

#endif // ALGEBRAIC_OPTIMIZER_H
