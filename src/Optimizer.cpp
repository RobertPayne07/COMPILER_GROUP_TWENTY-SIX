#include "Optimizer.h"
#include <iomanip>

// PS/CSC/23/0297 - Isaac Seyram Benson: Optimizer Implementation

double OptimizationReport::getIRReductionPercent() const {
    if (irInstructionsBefore <= 0) return 0.0;
    return 100.0 * static_cast<double>(irInstructionsBefore - irInstructionsAfter)
                 / static_cast<double>(irInstructionsBefore);
}

double OptimizationReport::getAsmReductionPercent() const {
    if (peepholeStats.instructionsBefore <= 0) return 0.0;
    return 100.0 * static_cast<double>(peepholeStats.instructionsBefore - peepholeStats.instructionsAfter)
                 / static_cast<double>(peepholeStats.instructionsBefore);
}

void OptimizationReport::print(std::ostream& out) const {
    out << "========================================================\n";
    out << "             PHASE 5: OPTIMIZATION REPORT               \n";
    out << "========================================================\n";
    out << "IR Optimization Passes Run:     " << iterationsRun << "\n";
    out << "IR Instructions (Unoptimized):  " << irInstructionsBefore << "\n";
    out << "IR Instructions (Optimized):    " << irInstructionsAfter << "\n";
    out << "IR Size Reduction:              " << std::fixed << std::setprecision(1)
        << getIRReductionPercent() << "%\n";
    out << "Basic Blocks (Before -> After): " << basicBlocksBefore << " -> " << basicBlocksAfter << "\n";
    out << "--------------------------------------------------------\n";
    out << "Constant Expressions Folded:    " << constantStats.expressionsFolded << "\n";
    out << "Constants Propagated:           " << constantStats.constantsPropagated << "\n";
    out << "Constant Branches Simplified:   " << constantStats.branchesSimplified << "\n";
    out << "Algebraic Identities Applied:   " << algebraicStats.identitiesSimplified << "\n";
    out << "Strength Reductions Applied:    " << algebraicStats.strengthReductions << "\n";
    out << "Redundant Copies Eliminated:    " << algebraicStats.redundantCopiesRemoved << "\n";
    out << "Unreachable Insts Removed:      " << deadCodeStats.unreachableRemoved << "\n";
    out << "Dead Assignments Removed:       " << deadCodeStats.deadAssignmentsRemoved << "\n";
    out << "Unused Labels Removed:          " << deadCodeStats.unusedLabelsRemoved << "\n";

    if (peepholeStats.instructionsBefore > 0) {
        out << "--------------------------------------------------------\n";
        out << "Assembly Insts (Before Peep):   " << peepholeStats.instructionsBefore << "\n";
        out << "Assembly Insts (After Peep):    " << peepholeStats.instructionsAfter << "\n";
        out << "Peephole Moves Removed:         " << peepholeStats.redundantMovesRemoved << "\n";
        out << "Peephole Jumps Removed:         " << peepholeStats.redundantJumpsRemoved << "\n";
        out << "Peephole Asm Reduction:         " << std::fixed << std::setprecision(1)
            << getAsmReductionPercent() << "%\n";
    }
    out << "========================================================\n";
}

Optimizer::Optimizer(int maxIterations) : maxIterations(maxIterations) {}

IRProgram Optimizer::optimizeIR(const IRProgram& inputIR) {
    report = OptimizationReport();
    std::vector<IRInstruction> current = inputIR.getInstructions();
    report.irInstructionsBefore = static_cast<int>(current.size());

    ControlFlowGraph cfgBefore;
    cfgBefore.build(current);
    report.basicBlocksBefore = cfgBefore.getBlockCount();

    for (int iter = 0; iter < maxIterations; ++iter) {
        size_t prevSize = current.size();
        int prevFolded = report.constantStats.expressionsFolded;
        int prevProp = report.constantStats.constantsPropagated;
        int prevAlg = report.algebraicStats.identitiesSimplified + report.algebraicStats.strengthReductions;
        int prevDead = report.deadCodeStats.deadAssignmentsRemoved + report.deadCodeStats.unreachableRemoved;

        current = ConstantFolder::run(current, report.constantStats);
        current = AlgebraicOptimizer::run(current, report.algebraicStats);
        current = DeadCodeEliminator::run(current, report.deadCodeStats);
        report.iterationsRun++;

        int curAlg = report.algebraicStats.identitiesSimplified + report.algebraicStats.strengthReductions;
        int curDead = report.deadCodeStats.deadAssignmentsRemoved + report.deadCodeStats.unreachableRemoved;

        bool changed = (current.size() != prevSize) ||
                       (report.constantStats.expressionsFolded != prevFolded) ||
                       (report.constantStats.constantsPropagated != prevProp) ||
                       (curAlg != prevAlg) ||
                       (curDead != prevDead);

        if (!changed) {
            break;
        }
    }

    report.irInstructionsAfter = static_cast<int>(current.size());

    ControlFlowGraph cfgAfter;
    cfgAfter.build(current);
    report.basicBlocksAfter = cfgAfter.getBlockCount();

    IRProgram optimized;
    for (const auto& inst : current) {
        optimized.addInstruction(inst);
    }
    return optimized;
}

std::string Optimizer::optimizeAssembly(const std::string& rawAssembly) {
    return PeepholeOptimizer::optimize(rawAssembly, report.peepholeStats);
}
