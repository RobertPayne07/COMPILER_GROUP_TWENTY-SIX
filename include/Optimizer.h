#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include "IRProgram.h"
#include "ControlFlowGraph.h"
#include "ConstantFolder.h"
#include "AlgebraicOptimizer.h"
#include "DeadCodeEliminator.h"
#include "PeepholeOptimizer.h"
#include <string>
#include <ostream>

// PS/CSC/23/0297 - Isaac Seyram Benson: Optimizer Pass Pipeline Coordinator and Metrics Tracker

struct OptimizationReport {
    int irInstructionsBefore = 0;
    int irInstructionsAfter = 0;
    int iterationsRun = 0;
    size_t basicBlocksBefore = 0;
    size_t basicBlocksAfter = 0;

    ConstantFoldStats constantStats;
    AlgebraicOptStats algebraicStats;
    DeadCodeStats deadCodeStats;
    PeepholeStats peepholeStats;

    double getIRReductionPercent() const;
    double getAsmReductionPercent() const;
    void print(std::ostream& out) const;
};

class Optimizer {
private:
    OptimizationReport report;
    int maxIterations;

public:
    explicit Optimizer(int maxIterations = 5);

    IRProgram optimizeIR(const IRProgram& inputIR);
    std::string optimizeAssembly(const std::string& rawAssembly);

    const OptimizationReport& getReport() const { return report; }
};

#endif // OPTIMIZER_H
