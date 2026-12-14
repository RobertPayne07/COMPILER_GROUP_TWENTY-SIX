#ifndef DEAD_CODE_ELIMINATOR_H
#define DEAD_CODE_ELIMINATOR_H

#include "IRInstruction.h"
#include <vector>

// PS/CSC/23/0294 - Jeremiah Adongo Ayinbila: Dead Code and Unreachable Code Elimination Pass

struct DeadCodeStats {
    int unreachableRemoved = 0;
    int deadAssignmentsRemoved = 0;
    int unusedLabelsRemoved = 0;
};

class DeadCodeEliminator {
private:
    static bool isPureComputation(IROp op);
    static std::vector<IRInstruction> removeUnreachableCode(const std::vector<IRInstruction>& instructions,
                                                            DeadCodeStats& stats);
    static std::vector<IRInstruction> removeUnusedLabels(const std::vector<IRInstruction>& instructions,
                                                         DeadCodeStats& stats);
    static std::vector<IRInstruction> removeDeadAssignments(const std::vector<IRInstruction>& instructions,
                                                            DeadCodeStats& stats);

public:
    static std::vector<IRInstruction> run(const std::vector<IRInstruction>& instructions,
                                          DeadCodeStats& stats);
};

#endif // DEAD_CODE_ELIMINATOR_H
