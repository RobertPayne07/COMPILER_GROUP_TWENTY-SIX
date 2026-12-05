#include "CodeGenerator.h"
#include "CodeGenMemory.h"
#include "CodeGenArith.h"
#include "CodeGenBranch.h"
#include "CodeGenFunc.h"

// PS/CSC/23/0301: CodeGenerator Implementation

CodeGenerator::CodeGenerator(TargetABI abi)
    : abi(abi), regAlloc(abi) {}

void CodeGenerator::collectFunctionParams(const ProgramAST* ast) {
    functionParams.clear();
    if (!ast) return;

    for (const auto& decl : ast->declarations) {
        if (auto func = dynamic_cast<const FunctionDeclAST*>(decl.get())) {
            std::vector<std::string> params;
            for (const auto& p : func->parameters) {
                params.push_back(p->paramName);
            }
            functionParams[func->functionName] = std::move(params);
        }
    }
}

void CodeGenerator::collectGlobals(const IRProgram& ir, const ProgramAST* ast) {
    const auto& insts = ir.getInstructions();

    // 1. Collect initialized globals emitted before the first FUNC_BEGIN
    for (const auto& inst : insts) {
        if (inst.op == IROp::FUNC_BEGIN) {
            break;
        }
        if (inst.op == IROp::ASSIGN && !inst.result.empty()) {
            std::string initVal = "0";
            if (CodeGenMemory::isIntegerLiteral(inst.arg1)) {
                initVal = inst.arg1;
            } else if (CodeGenMemory::isBoolLiteral(inst.arg1)) {
                initVal = (inst.arg1 == "true") ? "1" : "0";
            }
            emitter.addGlobal(inst.result, initVal);
            frame.registerGlobal(inst.result);
        }
    }

    // 2. Collect any uninitialized global variable declarations from AST
    if (ast) {
        for (const auto& decl : ast->declarations) {
            if (auto var = dynamic_cast<const VarDeclAST*>(decl.get())) {
                if (!emitter.hasGlobal(var->varName)) {
                    emitter.addGlobal(var->varName, "0");
                    frame.registerGlobal(var->varName);
                }
            }
        }
    }
}

void CodeGenerator::prescanFunctionLocals(const std::vector<IRInstruction>& insts,
                                          size_t startIdx,
                                          size_t endIdx,
                                          const std::string& funcName) {
    auto registerIfLocal = [this](const std::string& operand) {
        if (operand.empty()) return;
        if (CodeGenMemory::isLiteral(operand)) return;
        if (frame.isGlobal(operand)) return;
        frame.allocateSlot(operand);
    };

    // Reserve slots for formal parameters first
    auto paramIt = functionParams.find(funcName);
    if (paramIt != functionParams.end()) {
        for (const auto& pName : paramIt->second) {
            frame.allocateSlot(pName);
        }
    }

    // Reserve slots for all local variables and temporaries referenced in the function
    for (size_t i = startIdx + 1; i < endIdx; ++i) {
        const auto& inst = insts[i];
        switch (inst.op) {
            case IROp::LABEL:
            case IROp::GOTO:
            case IROp::FUNC_BEGIN:
            case IROp::FUNC_END:
                break;
            case IROp::CALL:
                registerIfLocal(inst.result);
                break;
            case IROp::IF_FALSE_GOTO:
            case IROp::IF_TRUE_GOTO:
            case IROp::PARAM:
            case IROp::RETURN:
            case IROp::PRINT:
            case IROp::READ:
                registerIfLocal(inst.arg1);
                break;
            default:
                registerIfLocal(inst.result);
                registerIfLocal(inst.arg1);
                registerIfLocal(inst.arg2);
                break;
        }
    }
}

void CodeGenerator::emitFunction(const std::vector<IRInstruction>& insts,
                                 size_t startIdx,
                                 size_t endIdx) {
    const std::string& funcName = insts[startIdx].result;
    frame.resetForFunction(funcName);
    regAlloc.freeAll();

    // Pass 1: allocate stack slots so prologue frame size is exact
    prescanFunctionLocals(insts, startIdx, endIdx, funcName);

    // Emit function label & prologue
    emitter.emitLabel(funcName);
    frame.emitPrologue(emitter, regAlloc.getShadowSpaceSize());

    // Store incoming arguments into parameter stack slots
    auto paramIt = functionParams.find(funcName);
    if (paramIt != functionParams.end()) {
        CodeGenFunc::emitParamSpills(paramIt->second, frame, regAlloc, emitter);
    }

    // Pass 2: lower every IR instruction inside the function body
    std::vector<std::string> pendingParams;
    for (size_t i = startIdx + 1; i < endIdx; ++i) {
        const auto& inst = insts[i];

        if (inst.op == IROp::ASSIGN) {
            CodeGenMemory::emitAssign(inst, frame, regAlloc, emitter);
        } else if (CodeGenArith::isArithOrLogicOp(inst.op)) {
            CodeGenArith::emit(inst, frame, regAlloc, emitter);
        } else if (CodeGenBranch::isBranchOrCompareOp(inst.op)) {
            CodeGenBranch::emit(inst, frame, regAlloc, emitter);
        } else if (inst.op == IROp::PARAM) {
            pendingParams.push_back(inst.arg1);
        } else if (inst.op == IROp::CALL) {
            CodeGenFunc::emitCall(inst, pendingParams, frame, regAlloc, emitter);
        } else if (inst.op == IROp::RETURN) {
            CodeGenFunc::emitReturn(inst, frame, emitter);
        } else if (inst.op == IROp::PRINT) {
            CodeGenFunc::emitPrint(inst, frame, regAlloc, emitter);
        } else if (inst.op == IROp::READ) {
            CodeGenFunc::emitRead(inst, frame, regAlloc, emitter);
        }
    }

    // Unified epilogue target for all return statements in this function
    emitter.emitLabel(".Lret_" + funcName);
    frame.emitEpilogue(emitter);
    emitter.emitBlankLine();
}

void CodeGenerator::generate(const IRProgram& ir, const ProgramAST* ast) {
    collectFunctionParams(ast);
    collectGlobals(ir, ast);

    const auto& insts = ir.getInstructions();
    size_t i = 0;

    while (i < insts.size()) {
        if (insts[i].op == IROp::FUNC_BEGIN) {
            size_t endIdx = i + 1;
            while (endIdx < insts.size() && insts[endIdx].op != IROp::FUNC_END) {
                endIdx++;
            }
            emitFunction(insts, i, endIdx);
            i = endIdx + 1;
        } else {
            i++;
        }
    }
}

std::string CodeGenerator::getAssembly() const {
    return emitter.buildAssembly();
}

bool CodeGenerator::writeToFile(const std::string& filepath) const {
    return emitter.writeToFile(filepath);
}
