#include "ConstantFolder.h"
#include <unordered_map>
#include <cctype>
#include <cstdlib>

// PS/CSC/23/0292 - Yassin Alhassan: ConstantFolder Implementation

bool ConstantFolder::parseIntLiteral(const std::string& operand, long long& outVal) {
    if (operand == "true") {
        outVal = 1;
        return true;
    }
    if (operand == "false") {
        outVal = 0;
        return true;
    }
    if (operand.empty()) return false;

    size_t idx = 0;
    if (operand[0] == '-' || operand[0] == '+') {
        if (operand.size() == 1) return false;
        idx = 1;
    }
    for (; idx < operand.size(); ++idx) {
        if (!std::isdigit(static_cast<unsigned char>(operand[idx]))) {
            return false;
        }
    }

    try {
        outVal = std::stoll(operand);
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<IRInstruction> ConstantFolder::run(const std::vector<IRInstruction>& instructions,
                                               ConstantFoldStats& stats) {
    std::vector<IRInstruction> output;
    output.reserve(instructions.size());

    // Local basic-block constant table (reset at labels, function boundaries, and calls)
    std::unordered_map<std::string, long long> constMap;

    auto trySubstitute = [&](std::string& operand) {
        auto it = constMap.find(operand);
        if (it != constMap.end()) {
            operand = std::to_string(it->second);
            stats.constantsPropagated++;
        }
    };

    for (const auto& orig : instructions) {
        IRInstruction inst = orig;

        // Reset local constant tracking at control-flow merge points or side-effecting calls
        if (inst.op == IROp::LABEL || inst.op == IROp::FUNC_BEGIN || inst.op == IROp::FUNC_END) {
            constMap.clear();
            output.push_back(inst);
            continue;
        }

        if (inst.op == IROp::GOTO) {
            constMap.clear();
            output.push_back(inst);
            continue;
        }

        if (inst.op == IROp::READ) {
            constMap.erase(inst.arg1);
            output.push_back(inst);
            continue;
        }

        if (inst.op == IROp::CALL) {
            // Function calls may mutate globals; conservatively clear tracked constants
            constMap.clear();
            output.push_back(inst);
            continue;
        }

        // Propagate known constants into source operands
        if (inst.op == IROp::ASSIGN || inst.op == IROp::NEG || inst.op == IROp::LOGICAL_NOT ||
            inst.op == IROp::PARAM || inst.op == IROp::RETURN || inst.op == IROp::PRINT ||
            inst.op == IROp::IF_FALSE_GOTO || inst.op == IROp::IF_TRUE_GOTO) {
            if (!inst.arg1.empty()) {
                trySubstitute(inst.arg1);
            }
        } else {
            if (!inst.arg1.empty()) trySubstitute(inst.arg1);
            if (!inst.arg2.empty()) trySubstitute(inst.arg2);
        }

        // Simplify constant conditional branches
        if (inst.op == IROp::IF_FALSE_GOTO || inst.op == IROp::IF_TRUE_GOTO) {
            long long condVal = 0;
            if (parseIntLiteral(inst.arg1, condVal)) {
                bool jumpTaken = (inst.op == IROp::IF_FALSE_GOTO) ? (condVal == 0) : (condVal != 0);
                stats.branchesSimplified++;
                if (jumpTaken) {
                    output.emplace_back(IROp::GOTO, inst.result, "", "", inst.line);
                }
                // If jump is never taken, omit the branch instruction completely
                continue;
            }
            output.push_back(inst);
            continue;
        }

        // Track direct constant assignments
        if (inst.op == IROp::ASSIGN) {
            long long val = 0;
            if (parseIntLiteral(inst.arg1, val)) {
                constMap[inst.result] = val;
            } else {
                constMap.erase(inst.result);
            }
            output.push_back(inst);
            continue;
        }

        // Fold unary constant expressions
        if (inst.op == IROp::NEG || inst.op == IROp::LOGICAL_NOT) {
            long long val = 0;
            if (parseIntLiteral(inst.arg1, val)) {
                long long folded = (inst.op == IROp::NEG) ? (-val) : (val == 0 ? 1 : 0);
                constMap[inst.result] = folded;
                stats.expressionsFolded++;
                output.emplace_back(IROp::ASSIGN, inst.result, std::to_string(folded), "", inst.line);
                continue;
            }
            constMap.erase(inst.result);
            output.push_back(inst);
            continue;
        }

        // Fold binary constant expressions
        long long lhs = 0, rhs = 0;
        if (!inst.arg1.empty() && !inst.arg2.empty() &&
            parseIntLiteral(inst.arg1, lhs) && parseIntLiteral(inst.arg2, rhs)) {
            bool canFold = true;
            long long folded = 0;

            switch (inst.op) {
                case IROp::ADD: folded = lhs + rhs; break;
                case IROp::SUB: folded = lhs - rhs; break;
                case IROp::MUL: folded = lhs * rhs; break;
                case IROp::DIV:
                    if (rhs != 0) folded = lhs / rhs;
                    else canFold = false;
                    break;
                case IROp::MOD:
                    if (rhs != 0) folded = lhs % rhs;
                    else canFold = false;
                    break;
                case IROp::EQ:          folded = (lhs == rhs) ? 1 : 0; break;
                case IROp::NEQ:         folded = (lhs != rhs) ? 1 : 0; break;
                case IROp::LT:          folded = (lhs < rhs)  ? 1 : 0; break;
                case IROp::LTE:         folded = (lhs <= rhs) ? 1 : 0; break;
                case IROp::GT:          folded = (lhs > rhs)  ? 1 : 0; break;
                case IROp::GTE:         folded = (lhs >= rhs) ? 1 : 0; break;
                case IROp::LOGICAL_AND: folded = (lhs != 0 && rhs != 0) ? 1 : 0; break;
                case IROp::LOGICAL_OR:  folded = (lhs != 0 || rhs != 0) ? 1 : 0; break;
                default:
                    canFold = false;
                    break;
            }

            if (canFold) {
                constMap[inst.result] = folded;
                stats.expressionsFolded++;
                output.emplace_back(IROp::ASSIGN, inst.result, std::to_string(folded), "", inst.line);
                continue;
            }
        }

        if (!inst.result.empty()) {
            constMap.erase(inst.result);
        }
        output.push_back(inst);
    }

    return output;
}
