#include "AlgebraicOptimizer.h"

// PS/CSC/23/0293 - Mohammed Abdul Hamid: AlgebraicOptimizer Implementation

std::vector<IRInstruction> AlgebraicOptimizer::run(const std::vector<IRInstruction>& instructions,
                                                   AlgebraicOptStats& stats) {
    std::vector<IRInstruction> output;
    output.reserve(instructions.size());

    for (const auto& inst : instructions) {
        // Remove no-op self-assignment: x = x
        if (inst.op == IROp::ASSIGN && inst.result == inst.arg1) {
            stats.redundantCopiesRemoved++;
            continue;
        }

        // Addition identities: x + 0 = x, 0 + x = x
        if (inst.op == IROp::ADD) {
            if (inst.arg2 == "0") {
                stats.identitiesSimplified++;
                if (inst.result != inst.arg1) {
                    output.emplace_back(IROp::ASSIGN, inst.result, inst.arg1, "", inst.line);
                }
                continue;
            }
            if (inst.arg1 == "0") {
                stats.identitiesSimplified++;
                if (inst.result != inst.arg2) {
                    output.emplace_back(IROp::ASSIGN, inst.result, inst.arg2, "", inst.line);
                }
                continue;
            }
        }

        // Subtraction identities: x - 0 = x, x - x = 0
        if (inst.op == IROp::SUB) {
            if (inst.arg2 == "0") {
                stats.identitiesSimplified++;
                if (inst.result != inst.arg1) {
                    output.emplace_back(IROp::ASSIGN, inst.result, inst.arg1, "", inst.line);
                }
                continue;
            }
            if (inst.arg1 == inst.arg2) {
                stats.identitiesSimplified++;
                output.emplace_back(IROp::ASSIGN, inst.result, "0", "", inst.line);
                continue;
            }
        }

        // Multiplication identities & strength reduction:
        // x * 0 = 0, x * 1 = x, x * 2 = x + x
        if (inst.op == IROp::MUL) {
            if (inst.arg1 == "0" || inst.arg2 == "0") {
                stats.identitiesSimplified++;
                output.emplace_back(IROp::ASSIGN, inst.result, "0", "", inst.line);
                continue;
            }
            if (inst.arg2 == "1") {
                stats.identitiesSimplified++;
                if (inst.result != inst.arg1) {
                    output.emplace_back(IROp::ASSIGN, inst.result, inst.arg1, "", inst.line);
                }
                continue;
            }
            if (inst.arg1 == "1") {
                stats.identitiesSimplified++;
                if (inst.result != inst.arg2) {
                    output.emplace_back(IROp::ASSIGN, inst.result, inst.arg2, "", inst.line);
                }
                continue;
            }
            if (inst.arg2 == "2") {
                stats.strengthReductions++;
                output.emplace_back(IROp::ADD, inst.result, inst.arg1, inst.arg1, inst.line);
                continue;
            }
            if (inst.arg1 == "2") {
                stats.strengthReductions++;
                output.emplace_back(IROp::ADD, inst.result, inst.arg2, inst.arg2, inst.line);
                continue;
            }
        }

        // Division identity: x / 1 = x
        if (inst.op == IROp::DIV && inst.arg2 == "1") {
            stats.identitiesSimplified++;
            if (inst.result != inst.arg1) {
                output.emplace_back(IROp::ASSIGN, inst.result, inst.arg1, "", inst.line);
            }
            continue;
        }

        // Modulo identity: x % 1 = 0
        if (inst.op == IROp::MOD && inst.arg2 == "1") {
            stats.identitiesSimplified++;
            output.emplace_back(IROp::ASSIGN, inst.result, "0", "", inst.line);
            continue;
        }

        output.push_back(inst);
    }

    return output;
}
