#ifndef PEEPHOLE_OPTIMIZER_H
#define PEEPHOLE_OPTIMIZER_H

#include <string>
#include <vector>

// PS/CSC/23/0295 - Judah Fiifi Tawiah: Peephole x86-64 Assembly Optimizer

struct PeepholeStats {
    int redundantMovesRemoved = 0;
    int redundantJumpsRemoved = 0;
    int noOpArithRemoved = 0;
    int instructionsBefore = 0;
    int instructionsAfter = 0;
};

class PeepholeOptimizer {
private:
    static std::string trim(const std::string& s);
    static bool isCommentOrBlank(const std::string& trimmed);
    static bool isInstructionLine(const std::string& trimmed);
    static bool parseMovq(const std::string& trimmed, std::string& src, std::string& dst);
    static bool parseJmp(const std::string& trimmed, std::string& target);

public:
    static std::string optimize(const std::string& assemblyCode, PeepholeStats& stats);
};

#endif // PEEPHOLE_OPTIMIZER_H
