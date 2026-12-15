#include "Parser.h"
#include "IRProgram.h"
#include "CodeGenerator.h"
#include "ControlFlowGraph.h"
#include "ConstantFolder.h"
#include "AlgebraicOptimizer.h"
#include "DeadCodeEliminator.h"
#include "PeepholeOptimizer.h"
#include "Optimizer.h"
#include <iostream>
#include <cassert>
#include <sstream>
#include <string>

// PS/CSC/23/0303 - Jonathan Armah Mensah: Unit & Regression Test Suite for Phase 5 (Optimizer)

void testControlFlowGraphConstruction() {
    std::string code = "int maxVal(int a, int b) {\n"
                       "  if (a > b) { return a; }\n"
                       "  else { return b; }\n"
                       "}";
    Parser parser = Parser::fromSource(code);
    auto program = parser.parseProgram();
    assert(!parser.hasErrors());

    SemanticAnalyzer analyzer;
    assert(analyzer.analyze(program.get()));

    IRProgram ir = IRGenerator::generate(program.get());
    ControlFlowGraph cfg;
    cfg.build(ir.getInstructions());

    assert(cfg.getBlockCount() >= 3);
    assert(cfg.getEdgeCount() >= 2);

    std::ostringstream ss;
    cfg.dump(ss);
    assert(ss.str().find("Control Flow Graph") != std::string::npos);

    std::cout << "[PASS] testControlFlowGraphConstruction\n";
}

void testConstantFoldingAndPropagation() {
    std::string code = "int f() {\n"
                       "  int a = 10 + 20 * 3;\n"
                       "  int b = a - 20;\n"
                       "  return b;\n"
                       "}";
    Parser parser = Parser::fromSource(code);
    auto program = parser.parseProgram();
    assert(!parser.hasErrors());

    IRProgram ir = IRGenerator::generate(program.get());
    ConstantFoldStats stats;
    auto folded = ConstantFolder::run(ir.getInstructions(), stats);

    assert(stats.expressionsFolded >= 2);
    assert(stats.constantsPropagated >= 1);

    // Final return should directly return constant 50
    bool foundRet50 = false;
    for (const auto& inst : folded) {
        if (inst.op == IROp::RETURN && inst.arg1 == "50") {
            foundRet50 = true;
        }
    }
    assert(foundRet50);

    std::cout << "[PASS] testConstantFoldingAndPropagation\n";
}

void testAlgebraicIdentitiesAndStrengthReduction() {
    std::vector<IRInstruction> insts;
    insts.emplace_back(IROp::FUNC_BEGIN, "alg", "", "", 1);
    insts.emplace_back(IROp::ADD, "t0", "x", "0", 2);
    insts.emplace_back(IROp::MUL, "t1", "t0", "1", 3);
    insts.emplace_back(IROp::MUL, "t2", "t1", "2", 4);
    insts.emplace_back(IROp::MUL, "t3", "x", "0", 5);
    insts.emplace_back(IROp::ASSIGN, "y", "y", "", 6);
    insts.emplace_back(IROp::RETURN, "", "t2", "", 7);
    insts.emplace_back(IROp::FUNC_END, "alg", "", "", 8);

    AlgebraicOptStats stats;
    auto optimized = AlgebraicOptimizer::run(insts, stats);

    assert(stats.identitiesSimplified >= 3);
    assert(stats.strengthReductions >= 1);
    assert(stats.redundantCopiesRemoved >= 1);

    // Verify x * 2 was strength-reduced to ADD t2 = t1 + t1
    bool foundStrengthRed = false;
    for (const auto& inst : optimized) {
        if (inst.op == IROp::ADD && inst.result == "t2" && inst.arg1 == "t1" && inst.arg2 == "t1") {
            foundStrengthRed = true;
        }
    }
    assert(foundStrengthRed);

    std::cout << "[PASS] testAlgebraicIdentitiesAndStrengthReduction\n";
}

void testDeadCodeAndUnreachableElimination() {
    std::string code = "int compute(int x) {\n"
                       "  int unused1 = 100 * 5;\n"
                       "  int unused2 = unused1 + 12;\n"
                       "  int used = x + 1;\n"
                       "  return used;\n"
                       "  int neverReached = 99;\n"
                       "}";
    Parser parser = Parser::fromSource(code);
    auto program = parser.parseProgram();
    assert(!parser.hasErrors());

    IRProgram ir = IRGenerator::generate(program.get());
    DeadCodeStats stats;
    auto cleaned = DeadCodeEliminator::run(ir.getInstructions(), stats);

    assert(stats.unreachableRemoved >= 1);
    assert(stats.deadAssignmentsRemoved >= 2);
    assert(cleaned.size() < ir.getInstructions().size());

    std::cout << "[PASS] testDeadCodeAndUnreachableElimination\n";
}

void testPeepholeAssemblyOptimization() {
    std::string sampleAsm =
        ".section .text\n"
        "main:\n"
        "    movq %r10, -8(%rbp)\n"
        "    movq -8(%rbp), %r10\n"
        "    movq %rax, %rax\n"
        "    addq $0, %r10\n"
        "    jmp .Lret_main\n"
        ".Lret_main:\n"
        "    ret\n";

    PeepholeStats stats;
    std::string optimized = PeepholeOptimizer::optimize(sampleAsm, stats);

    assert(stats.redundantMovesRemoved >= 2);
    assert(stats.redundantJumpsRemoved == 1);
    assert(stats.noOpArithRemoved == 1);
    assert(stats.instructionsAfter < stats.instructionsBefore);
    assert(optimized.find("jmp .Lret_main") == std::string::npos);

    std::cout << "[PASS] testPeepholeAssemblyOptimization\n";
}

void testFullEndToEndOptimizationPipeline() {
    std::string code = "int calc(int x) {\n"
                       "  int c = (5 + 5) * 2;\n"
                       "  int dead = 777 * 888;\n"
                       "  int y = (x * 1 + 0) * 2 + c;\n"
                       "  return y;\n"
                       "}\n"
                       "void main() {\n"
                       "  int res = calc(15);\n"
                       "  print(res);\n"
                       "}";
    Parser parser = Parser::fromSource(code);
    auto program = parser.parseProgram();
    assert(!parser.hasErrors());

    SemanticAnalyzer analyzer;
    assert(analyzer.analyze(program.get()));

    IRProgram unoptIR = IRGenerator::generate(program.get());
    Optimizer optimizer;
    IRProgram optIR = optimizer.optimizeIR(unoptIR);

    assert(optIR.getInstructions().size() < unoptIR.getInstructions().size());

    CodeGenerator codegen(TargetABI::WIN64);
    codegen.generate(optIR, program.get());
    std::string rawAsm = codegen.getAssembly();
    std::string optAsm = optimizer.optimizeAssembly(rawAsm);

    const auto& report = optimizer.getReport();
    assert(report.getIRReductionPercent() > 0.0);
    assert(report.peepholeStats.instructionsAfter <= report.peepholeStats.instructionsBefore);
    assert(optAsm.find("main:") != std::string::npos);
    assert(optAsm.find("calc:") != std::string::npos);

    std::cout << "[PASS] testFullEndToEndOptimizationPipeline\n";
}

int main() {
    std::cout << "========================================================\n";
    std::cout << "          RUNNING PHASE 5 OPTIMIZER TEST SUITE          \n";
    std::cout << "========================================================\n";
    testControlFlowGraphConstruction();
    testConstantFoldingAndPropagation();
    testAlgebraicIdentitiesAndStrengthReduction();
    testDeadCodeAndUnreachableElimination();
    testPeepholeAssemblyOptimization();
    testFullEndToEndOptimizationPipeline();
    std::cout << "========================================================\n";
    std::cout << "All Phase 5 Optimizer tests passed successfully!\n";
    std::cout << "========================================================\n";
    return 0;
}
