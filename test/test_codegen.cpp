#include "Parser.h"
#include "IRProgram.h"
#include "AsmEmitter.h"
#include "RegisterAllocator.h"
#include "StackFrame.h"
#include "CodeGenMemory.h"
#include "CodeGenArith.h"
#include "CodeGenBranch.h"
#include "CodeGenFunc.h"
#include "CodeGenerator.h"
#include <iostream>
#include <cassert>
#include <string>

// PS/CSC/23/0303 - Jonathan Armah Mensah: Unit & Regression Test Suite for Phase 4 (Code Generation)

void testAsmEmitterAndDataSegment() {
    AsmEmitter emitter;
    emitter.addGlobal("counter", "42");
    std::string lbl1 = emitter.addStringLiteral("\"Hello\"");
    std::string lbl2 = emitter.addStringLiteral("\"Hello\"");
    assert(lbl1 == lbl2); // String deduplication verified

    emitter.emitLabel("main");
    emitter.emitText("xorq %rax, %rax");
    emitter.emitText("ret");

    std::string asmOut = emitter.buildAssembly();
    assert(asmOut.find(".section .data") != std::string::npos);
    assert(asmOut.find("counter:") != std::string::npos);
    assert(asmOut.find(".quad 42") != std::string::npos);
    assert(asmOut.find(".asciz \"Hello\"") != std::string::npos);
    assert(asmOut.find(".globl main") != std::string::npos);
    assert(emitter.getInstructionCount() == 2);

    std::cout << "[PASS] testAsmEmitterAndDataSegment\n";
}

void testRegisterAllocatorAndABI() {
    RegisterAllocator winAlloc(TargetABI::WIN64);
    assert(winAlloc.getArgRegister(0) == "%rcx");
    assert(winAlloc.getArgRegister(1) == "%rdx");
    assert(winAlloc.getShadowSpaceSize() == 32);

    RegisterAllocator sysvAlloc(TargetABI::SYSV64);
    assert(sysvAlloc.getArgRegister(0) == "%rdi");
    assert(sysvAlloc.getArgRegister(1) == "%rsi");
    assert(sysvAlloc.getShadowSpaceSize() == 0);

    std::string r1 = winAlloc.allocate("t0");
    std::string r2 = winAlloc.allocate("t1");
    assert(r1 != r2);
    assert(winAlloc.getRegisterFor("t0") == r1);
    winAlloc.free(r1);
    assert(!winAlloc.isAllocated(r1));

    std::cout << "[PASS] testRegisterAllocatorAndABI\n";
}

void testStackFrameAlignment() {
    StackFrame frame;
    frame.registerGlobal("gVar");
    assert(frame.isGlobal("gVar"));

    frame.resetForFunction("compute");
    int offA = frame.allocateSlot("a");
    int offB = frame.allocateSlot("b");
    int offC = frame.allocateSlot("c");
    assert(offA == -8);
    assert(offB == -16);
    assert(offC == -24);

    assert(frame.getMemoryOperand("a") == "-8(%rbp)");
    assert(frame.getMemoryOperand("gVar") == "gVar(%rip)");

    int aligned = frame.getAlignedFrameSize(32);
    assert(aligned % 16 == 0);
    assert(aligned >= 24 + 32);

    std::cout << "[PASS] testStackFrameAlignment\n";
}

void testArithmeticAndLogicCodeGen() {
    std::string code = "int calc(int a, int b) {\n"
                       "  int sum = a + b;\n"
                       "  int prod = sum * 3;\n"
                       "  int quot = prod / 2;\n"
                       "  int rem = quot % 5;\n"
                       "  return -rem;\n"
                       "}";
    Parser parser = Parser::fromSource(code);
    auto program = parser.parseProgram();
    assert(!parser.hasErrors());

    SemanticAnalyzer analyzer;
    assert(analyzer.analyze(program.get()));

    IRProgram ir = IRGenerator::generate(program.get());
    CodeGenerator codegen(TargetABI::WIN64);
    codegen.generate(ir, program.get());

    std::string asmOut = codegen.getAssembly();
    assert(asmOut.find("calc:") != std::string::npos);
    assert(asmOut.find("addq") != std::string::npos);
    assert(asmOut.find("imulq") != std::string::npos);
    assert(asmOut.find("idivq") != std::string::npos);
    assert(asmOut.find("negq") != std::string::npos);
    assert(asmOut.find(".Lret_calc:") != std::string::npos);

    std::cout << "[PASS] testArithmeticAndLogicCodeGen\n";
}

void testControlFlowAndBranchesCodeGen() {
    std::string code = "int loopSum(int n) {\n"
                       "  int i = 0;\n"
                       "  int s = 0;\n"
                       "  while (i < n) {\n"
                       "    s = s + i;\n"
                       "    i = i + 1;\n"
                       "  }\n"
                       "  return s;\n"
                       "}";
    Parser parser = Parser::fromSource(code);
    auto program = parser.parseProgram();
    assert(!parser.hasErrors());

    SemanticAnalyzer analyzer;
    assert(analyzer.analyze(program.get()));

    IRProgram ir = IRGenerator::generate(program.get());
    CodeGenerator codegen(TargetABI::WIN64);
    codegen.generate(ir, program.get());

    std::string asmOut = codegen.getAssembly();
    assert(asmOut.find("cmpq") != std::string::npos);
    assert(asmOut.find("setl %al") != std::string::npos);
    assert(asmOut.find("je L") != std::string::npos);
    assert(asmOut.find("jmp L") != std::string::npos);

    std::cout << "[PASS] testControlFlowAndBranchesCodeGen\n";
}

void testEndToEndFunctionAndIOCodeGen() {
    std::string code = "int scale = 2;\n"
                       "int square(int x) { return x * x; }\n"
                       "void main() {\n"
                       "  int val = square(6) * scale;\n"
                       "  print(\"Result:\");\n"
                       "  print(val);\n"
                       "}";
    Parser parser = Parser::fromSource(code);
    auto program = parser.parseProgram();
    assert(!parser.hasErrors());

    SemanticAnalyzer analyzer;
    assert(analyzer.analyze(program.get()));

    IRProgram ir = IRGenerator::generate(program.get());
    CodeGenerator codegen(TargetABI::WIN64);
    codegen.generate(ir, program.get());

    std::string asmOut = codegen.getAssembly();
    assert(asmOut.find("scale:") != std::string::npos);
    assert(asmOut.find(".quad 2") != std::string::npos);
    assert(asmOut.find("square:") != std::string::npos);
    assert(asmOut.find("call square") != std::string::npos);
    assert(asmOut.find("call printf") != std::string::npos);
    assert(asmOut.find(".Lfmt_str") != std::string::npos);
    assert(asmOut.find(".Lfmt_int") != std::string::npos);
    assert(asmOut.find("main:") != std::string::npos);

    std::cout << "[PASS] testEndToEndFunctionAndIOCodeGen\n";
}

int main() {
    std::cout << "========================================================\n";
    std::cout << "         RUNNING PHASE 4 CODE GENERATION TEST SUITE     \n";
    std::cout << "========================================================\n";
    testAsmEmitterAndDataSegment();
    testRegisterAllocatorAndABI();
    testStackFrameAlignment();
    testArithmeticAndLogicCodeGen();
    testControlFlowAndBranchesCodeGen();
    testEndToEndFunctionAndIOCodeGen();
    std::cout << "========================================================\n";
    std::cout << "All Phase 4 Code Generation tests passed successfully!\n";
    std::cout << "========================================================\n";
    return 0;
}
