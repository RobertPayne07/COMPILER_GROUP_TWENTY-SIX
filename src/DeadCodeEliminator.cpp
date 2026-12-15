#include "DeadCodeEliminator.h"
#include <unordered_set>

// PS/CSC/23/0294 - Jeremiah Adongo Ayinbila: DeadCodeEliminator Implementation

bool DeadCodeEliminator::isPureComputation(IROp op) {
    switch (op) {
        case IROp::ASSIGN:
        case IROp::ADD:
        case IROp::SUB:
        case IROp::MUL:
        case IROp::DIV:
        case IROp::MOD:
        case IROp::NEG:
        case IROp::EQ:
        case IROp::NEQ:
        case IROp::LT:
        case IROp::LTE:
        case IROp::GT:
        case IROp::GTE:
        case IROp::LOGICAL_AND:
        case IROp::LOGICAL_OR:
        case IROp::LOGICAL_NOT:
            return true;
        default:
            return false;
    }
}

std::vector<IRInstruction> DeadCodeEliminator::removeUnreachableCode(
    const std::vector<IRInstruction>& instructions,
    DeadCodeStats& stats) {

    std::vector<IRInstruction> output;
    output.reserve(instructions.size());

    bool unreachable = false;
    for (const auto& inst : instructions) {
        if (inst.op == IROp::LABEL || inst.op == IROp::FUNC_BEGIN || inst.op == IROp::FUNC_END) {
            unreachable = false;
            output.push_back(inst);
            continue;
        }

        if (unreachable) {
            stats.unreachableRemoved++;
            continue;
        }

        output.push_back(inst);

        if (inst.op == IROp::GOTO || inst.op == IROp::RETURN) {
            unreachable = true;
        }
    }

    return output;
}

std::vector<IRInstruction> DeadCodeEliminator::removeUnusedLabels(
    const std::vector<IRInstruction>& instructions,
    DeadCodeStats& stats) {

    std::unordered_set<std::string> referencedLabels;
    for (const auto& inst : instructions) {
        if (inst.op == IROp::GOTO || inst.op == IROp::IF_FALSE_GOTO || inst.op == IROp::IF_TRUE_GOTO) {
            referencedLabels.insert(inst.result);
        }
    }

    std::vector<IRInstruction> output;
    output.reserve(instructions.size());

    for (const auto& inst : instructions) {
        if (inst.op == IROp::LABEL && referencedLabels.find(inst.result) == referencedLabels.end()) {
            stats.unusedLabelsRemoved++;
            continue;
        }
        output.push_back(inst);
    }

    return output;
}

std::vector<IRInstruction> DeadCodeEliminator::removeDeadAssignments(
    const std::vector<IRInstruction>& instructions,
    DeadCodeStats& stats) {

    // Collect global variable names defined before the first FUNC_BEGIN
    std::unordered_set<std::string> globals;
    for (const auto& inst : instructions) {
        if (inst.op == IROp::FUNC_BEGIN) break;
        if (inst.op == IROp::ASSIGN && !inst.result.empty()) {
            globals.insert(inst.result);
        }
    }

    std::vector<IRInstruction> current = instructions;
    bool changed = true;

    while (changed) {
        changed = false;
        std::vector<IRInstruction> next;
        next.reserve(current.size());

        size_t i = 0;
        while (i < current.size()) {
            if (current[i].op != IROp::FUNC_BEGIN) {
                next.push_back(current[i]);
                ++i;
                continue;
            }

            // Locate function boundary [i .. endIdx]
            size_t endIdx = i + 1;
            while (endIdx < current.size() && current[endIdx].op != IROp::FUNC_END) {
                ++endIdx;
            }

            // Collect all variables/temps read inside this function
            std::unordered_set<std::string> usedVars;
            for (size_t k = i + 1; k < endIdx; ++k) {
                const auto& inst = current[k];
                if (inst.op == IROp::CALL) {
                    continue;
                }
                if (!inst.arg1.empty()) usedVars.insert(inst.arg1);
                if (!inst.arg2.empty()) usedVars.insert(inst.arg2);
            }

            next.push_back(current[i]); // FUNC_BEGIN
            for (size_t k = i + 1; k < endIdx; ++k) {
                const auto& inst = current[k];
                if (isPureComputation(inst.op) &&
                    !inst.result.empty() &&
                    globals.find(inst.result) == globals.end() &&
                    usedVars.find(inst.result) == usedVars.end()) {
                    stats.deadAssignmentsRemoved++;
                    changed = true;
                    continue;
                }
                next.push_back(inst);
            }

            if (endIdx < current.size()) {
                next.push_back(current[endIdx]); // FUNC_END
                i = endIdx + 1;
            } else {
                i = endIdx;
            }
        }

        current = std::move(next);
    }

    return current;
}

std::vector<IRInstruction> DeadCodeEliminator::run(const std::vector<IRInstruction>& instructions,
                                                   DeadCodeStats& stats) {
    auto pass1 = removeUnreachableCode(instructions, stats);
    auto pass2 = removeDeadAssignments(pass1, stats);
    auto pass3 = removeUnusedLabels(pass2, stats);
    return pass3;
}
