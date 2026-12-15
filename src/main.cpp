#include "Scanner.h"
#include "Parser.h"
#include "ASTPrinter.h"
#include "IRProgram.h"
#include "CodeGenerator.h"
#include "ControlFlowGraph.h"
#include "Optimizer.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>

// PS/CSC/23/0302 - Payne Vincent Robert: Main Compiler CLI Driver (Phases 1, 2, 3, 4, and 5)

void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " <source_file> [options]\n";
    std::cout << "Options:\n";
    std::cout << "  --scan        Run Phase 1 Scanner only (token stream)\n";
    std::cout << "  --parse       Run Phase 2 Parser (Abstract Syntax Tree)\n";
    std::cout << "  --check       Run Phase 3 Semantic Analysis (type & scope checks)\n";
    std::cout << "  --ir          Run Phase 3 IR Generator (Three-Address Code)\n";
    std::cout << "  --cfg         Print Phase 5 Control Flow Graph (Basic Blocks)\n";
    std::cout << "  --asm, -S     Run Phase 4 Code Generator (x86-64 Assembly) [default]\n";
    std::cout << "  -O, --opt     Enable Phase 5 IR + Peephole Assembly Optimization\n";
    std::cout << "  --benchmark   Compare unoptimized vs optimized IR and Assembly metrics\n";
    std::cout << "  -o <file>     Write generated assembly to <file>\n";
    std::cout << "  --win64       Target Windows x64 ABI [default on Windows]\n";
    std::cout << "  --sysv        Target Linux/macOS SysV x86-64 ABI\n";
    std::cout << "  --help, -h    Display this help message\n";
}

int runScanner(const std::string& filepath) {
    try {
        Scanner scanner = Scanner::fromFile(filepath);
        std::vector<Token> tokens = scanner.scanTokens();

        std::cout << "========================================================\n";
        std::cout << "                  SCANNER OUTPUT REPORT                 \n";
        std::cout << "========================================================\n";
        std::cout << std::left
                  << std::setw(6)  << "Line"
                  << std::setw(6)  << "Col"
                  << std::setw(20) << "Token Type"
                  << "Lexeme\n";
        std::cout << "--------------------------------------------------------\n";

        for (const auto& token : tokens) {
            std::cout << std::left
                      << std::setw(6)  << token.line
                      << std::setw(6)  << token.column
                      << std::setw(20) << tokenTypeToString(token.type)
                      << token.lexeme << "\n";
        }
        std::cout << "========================================================\n";
        std::cout << "Total Tokens: " << tokens.size() << "\n";

        if (scanner.hasErrors()) {
            std::cout << "\nErrors encountered during scanning:\n";
            scanner.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        std::cout << "Scanning completed successfully with 0 errors.\n";
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}

int runParser(const std::string& filepath) {
    try {
        std::cout << "========================================================\n";
        std::cout << "               PARSER OUTPUT: ABSTRACT SYNTAX TREE      \n";
        std::cout << "========================================================\n";

        Parser parser = Parser::fromFile(filepath);
        auto program = parser.parseProgram();

        if (parser.hasErrors()) {
            std::cout << "\nSyntax errors encountered during parsing:\n";
            parser.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        ASTPrinter printer(std::cout);
        printer.print(program.get());

        std::cout << "========================================================\n";
        std::cout << "Parsing completed successfully with 0 syntax errors!\n";
        std::cout << "========================================================\n";
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}

int runSemanticCheck(const std::string& filepath) {
    try {
        std::cout << "========================================================\n";
        std::cout << "             PHASE 3: SEMANTIC ANALYSIS REPORT          \n";
        std::cout << "========================================================\n";

        Parser parser = Parser::fromFile(filepath);
        auto program = parser.parseProgram();

        if (parser.hasErrors()) {
            std::cout << "\nSyntax errors detected; cannot perform semantic analysis:\n";
            parser.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        SemanticAnalyzer analyzer;
        bool success = analyzer.analyze(program.get());

        if (!success || analyzer.hasErrors()) {
            std::cout << "\nSemantic errors detected:\n";
            analyzer.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        std::cout << "Semantic analysis passed with 0 errors!\n";
        std::cout << "========================================================\n";
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}

int runIRGenerator(const std::string& filepath, bool enableOpt) {
    try {
        std::cout << "========================================================\n";
        std::cout << (enableOpt
            ? "       PHASE 5: OPTIMIZED THREE-ADDRESS CODE (TAC)      \n"
            : "       PHASE 3: THREE-ADDRESS CODE (TAC) GENERATION     \n");
        std::cout << "========================================================\n";

        Parser parser = Parser::fromFile(filepath);
        auto program = parser.parseProgram();

        if (parser.hasErrors()) {
            parser.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        SemanticAnalyzer analyzer;
        if (!analyzer.analyze(program.get())) {
            analyzer.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        IRProgram ir = IRGenerator::generate(program.get());
        if (enableOpt) {
            Optimizer optimizer;
            ir = optimizer.optimizeIR(ir);
            std::cout << "\n--- Optimized Three-Address Code ---\n\n";
            ir.dump(std::cout);
            optimizer.getReport().print(std::cout);
        } else {
            std::cout << "\n--- Generated Three-Address Code ---\n\n";
            ir.dump(std::cout);
            std::cout << "========================================================\n";
            std::cout << "Total IR Instructions: " << ir.getInstructions().size() << "\n";
            std::cout << "IR Generation completed successfully with 0 errors!\n";
            std::cout << "========================================================\n";
        }
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}

int runCFGViewer(const std::string& filepath, bool enableOpt) {
    try {
        Parser parser = Parser::fromFile(filepath);
        auto program = parser.parseProgram();
        if (parser.hasErrors()) {
            parser.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        SemanticAnalyzer analyzer;
        if (!analyzer.analyze(program.get())) {
            analyzer.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        IRProgram ir = IRGenerator::generate(program.get());
        if (enableOpt) {
            Optimizer optimizer;
            ir = optimizer.optimizeIR(ir);
        }

        ControlFlowGraph cfg;
        cfg.build(ir.getInstructions());
        cfg.dump(std::cout);
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}

int runBenchmark(const std::string& filepath, TargetABI abi) {
    try {
        Parser parser = Parser::fromFile(filepath);
        auto program = parser.parseProgram();
        if (parser.hasErrors()) {
            parser.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        SemanticAnalyzer analyzer;
        if (!analyzer.analyze(program.get())) {
            analyzer.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        IRProgram unoptIR = IRGenerator::generate(program.get());
        CodeGenerator unoptCG(abi);
        unoptCG.generate(unoptIR, program.get());
        int unoptAsmCount = unoptCG.getEmitter().getInstructionCount();

        Optimizer optimizer;
        IRProgram optIR = optimizer.optimizeIR(unoptIR);
        CodeGenerator optCG(abi);
        optCG.generate(optIR, program.get());
        std::string rawOptAsm = optCG.getAssembly();
        optimizer.optimizeAssembly(rawOptAsm);

        const auto& rep = optimizer.getReport();
        int finalAsmCount = rep.peepholeStats.instructionsAfter;
        double totalAsmReduction = (unoptAsmCount > 0)
            ? (100.0 * static_cast<double>(unoptAsmCount - finalAsmCount) / static_cast<double>(unoptAsmCount))
            : 0.0;

        rep.print(std::cout);
        std::cout << "END-TO-END COMPARISON (Unoptimized vs Full -O Pipeline):\n";
        std::cout << "  Unoptimized x86-64 Instructions: " << unoptAsmCount << "\n";
        std::cout << "  Optimized   x86-64 Instructions: " << finalAsmCount << "\n";
        std::cout << "  Total End-to-End Asm Reduction:  " << std::fixed << std::setprecision(1)
                  << totalAsmReduction << "%\n";
        std::cout << "========================================================\n";
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}

int runCodeGenerator(const std::string& filepath, const std::string& outputFile,
                     TargetABI abi, bool enableOpt) {
    try {
        std::cout << "========================================================\n";
        std::cout << (enableOpt
            ? "      PHASE 5: OPTIMIZED x86-64 ASSEMBLY GENERATION     \n"
            : "         PHASE 4: x86-64 ASSEMBLY CODE GENERATION       \n");
        std::cout << "========================================================\n";

        Parser parser = Parser::fromFile(filepath);
        auto program = parser.parseProgram();

        if (parser.hasErrors()) {
            std::cout << "\nSyntax errors detected; aborting code generation:\n";
            parser.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        SemanticAnalyzer analyzer;
        if (!analyzer.analyze(program.get())) {
            std::cout << "\nSemantic errors detected; aborting code generation:\n";
            analyzer.getErrorHandler().printAll(std::cerr);
            return 1;
        }

        IRProgram ir = IRGenerator::generate(program.get());
        Optimizer optimizer;
        if (enableOpt) {
            ir = optimizer.optimizeIR(ir);
        }

        CodeGenerator codegen(abi);
        codegen.generate(ir, program.get());
        std::string finalAsm = codegen.getAssembly();
        int finalAsmCount = codegen.getEmitter().getInstructionCount();

        if (enableOpt) {
            finalAsm = optimizer.optimizeAssembly(finalAsm);
            finalAsmCount = optimizer.getReport().peepholeStats.instructionsAfter;
        }

        if (!outputFile.empty()) {
            std::ofstream out(outputFile);
            if (!out.is_open()) {
                std::cerr << "Error: Could not write assembly output to '" << outputFile << "'.\n";
                return 1;
            }
            out << finalAsm;
            std::cout << "Target ABI:   " << (abi == TargetABI::WIN64 ? "Windows x64" : "SysV x86-64") << "\n";
            std::cout << "Optimization: " << (enableOpt ? "Enabled (-O)" : "Disabled") << "\n";
            std::cout << "Output File:  " << outputFile << "\n";
        } else {
            std::cout << "\n" << finalAsm << "\n";
        }

        if (enableOpt) {
            optimizer.getReport().print(std::cout);
        } else {
            std::cout << "========================================================\n";
            std::cout << "Total IR Instructions:       " << ir.getInstructions().size() << "\n";
            std::cout << "Total Assembly Instructions: " << finalAsmCount << "\n";
            std::cout << "Code generation completed successfully with 0 errors!\n";
            std::cout << "========================================================\n";
        }
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Fatal Error: " << ex.what() << "\n";
        return 1;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string filepath = "";
    std::string mode = "--asm";
    std::string outputFile = "";
    bool enableOpt = false;
#ifdef _WIN32
    TargetABI abi = TargetABI::WIN64;
#else
    TargetABI abi = TargetABI::SYSV64;
#endif

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        } else if (arg == "--scan" || arg == "--parse" || arg == "--check" ||
                   arg == "--ir" || arg == "--cfg" || arg == "--benchmark") {
            mode = arg;
        } else if (arg == "--asm" || arg == "-S") {
            mode = "--asm";
        } else if (arg == "-O" || arg == "--opt") {
            enableOpt = true;
        } else if (arg == "--win64") {
            abi = TargetABI::WIN64;
        } else if (arg == "--sysv") {
            abi = TargetABI::SYSV64;
        } else if (arg == "-o" && i + 1 < argc) {
            outputFile = argv[++i];
        } else if (filepath.empty()) {
            filepath = arg;
        }
    }

    if (filepath.empty()) {
        std::cerr << "Error: No input source file specified.\n";
        printUsage(argv[0]);
        return 1;
    }

    if (mode == "--scan") {
        return runScanner(filepath);
    } else if (mode == "--parse") {
        return runParser(filepath);
    } else if (mode == "--check") {
        return runSemanticCheck(filepath);
    } else if (mode == "--ir") {
        return runIRGenerator(filepath, enableOpt);
    } else if (mode == "--cfg") {
        return runCFGViewer(filepath, enableOpt);
    } else if (mode == "--benchmark") {
        return runBenchmark(filepath, abi);
    } else {
        return runCodeGenerator(filepath, outputFile, abi, enableOpt);
    }
}
