#ifndef CONSTANT_FOLDER_H
#define CONSTANT_FOLDER_H

#include "IRInstruction.h"
#include <string>
#include <vector>

// PS/CSC/23/0292 - Yassin Alhassan: Constant Folding and Constant Propagation Pass

struct ConstantFoldStats {
    int expressionsFolded = 0;
    int constantsPropagated = 0;
    int branchesSimplified = 0;
};

class ConstantFolder {
private:
    static bool parseIntLiteral(const std::string& operand, long long& outVal);

public:
    static std::vector<IRInstruction> run(const std::vector<IRInstruction>& instructions,
                                          ConstantFoldStats& stats);
};

#endif // CONSTANT_FOLDER_H
