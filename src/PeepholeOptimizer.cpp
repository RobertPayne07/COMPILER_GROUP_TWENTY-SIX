#include "PeepholeOptimizer.h"
#include <sstream>
#include <cctype>

// PS/CSC/23/0295 - Judah Fiifi Tawiah: PeepholeOptimizer Implementation

std::string PeepholeOptimizer::trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

bool PeepholeOptimizer::isCommentOrBlank(const std::string& trimmed) {
    return trimmed.empty() || trimmed[0] == '#';
}

bool PeepholeOptimizer::isInstructionLine(const std::string& trimmed) {
    if (trimmed.empty()) return false;
    if (trimmed[0] == '#' || trimmed[0] == '.') return false;
    if (trimmed.back() == ':') return false;
    return true;
}

bool PeepholeOptimizer::parseMovq(const std::string& trimmed, std::string& src, std::string& dst) {
    if (trimmed.rfind("movq ", 0) != 0) return false;
    std::string rest = trim(trimmed.substr(5));
    size_t comma = rest.find(',');
    if (comma == std::string::npos) return false;
    src = trim(rest.substr(0, comma));
    dst = trim(rest.substr(comma + 1));
    return !src.empty() && !dst.empty();
}

bool PeepholeOptimizer::parseJmp(const std::string& trimmed, std::string& target) {
    if (trimmed.rfind("jmp ", 0) != 0) return false;
    target = trim(trimmed.substr(4));
    return !target.empty();
}

std::string PeepholeOptimizer::optimize(const std::string& assemblyCode, PeepholeStats& stats) {
    std::vector<std::string> lines;
    std::istringstream iss(assemblyCode);
    std::string line;
    while (std::getline(iss, line)) {
        lines.push_back(line);
    }

    stats.instructionsBefore = 0;
    for (const auto& l : lines) {
        if (isInstructionLine(trim(l))) {
            stats.instructionsBefore++;
        }
    }

    std::vector<bool> keep(lines.size(), true);

    auto findNextSignificant = [&](size_t startIdx) -> size_t {
        size_t j = startIdx + 1;
        while (j < lines.size()) {
            if (!keep[j]) {
                ++j;
                continue;
            }
            std::string t = trim(lines[j]);
            if (!isCommentOrBlank(t)) {
                return j;
            }
            ++j;
        }
        return lines.size();
    };

    for (size_t i = 0; i < lines.size(); ++i) {
        if (!keep[i]) continue;
        std::string cur = trim(lines[i]);
        if (!isInstructionLine(cur)) continue;

        // Pattern 1: Self-move (movq %reg, %reg)
        std::string src1, dst1;
        if (parseMovq(cur, src1, dst1)) {
            if (src1 == dst1) {
                keep[i] = false;
                stats.redundantMovesRemoved++;
                continue;
            }

            // Pattern 2: Redundant store followed immediately by load into same register
            //   movq %r10, -8(%rbp)
            //   movq -8(%rbp), %r10   <-- redundant
            size_t nextIdx = findNextSignificant(i);
            if (nextIdx < lines.size()) {
                std::string nextTrimmed = trim(lines[nextIdx]);
                std::string src2, dst2;
                if (parseMovq(nextTrimmed, src2, dst2)) {
                    if (src1 == dst2 && dst1 == src2) {
                        keep[nextIdx] = false;
                        stats.redundantMovesRemoved++;
                        continue;
                    }
                }
            }
        }

        // Pattern 3: Jump to the immediately following label
        //   jmp .Lret_main
        //   .Lret_main:
        std::string jmpTarget;
        if (parseJmp(cur, jmpTarget)) {
            size_t nextIdx = findNextSignificant(i);
            if (nextIdx < lines.size()) {
                std::string nextTrimmed = trim(lines[nextIdx]);
                if (nextTrimmed == jmpTarget + ":") {
                    keep[i] = false;
                    stats.redundantJumpsRemoved++;
                    continue;
                }
            }
        }

        // Pattern 4: No-op arithmetic (addq $0, ... or subq $0, ...)
        if (cur.rfind("addq $0,", 0) == 0 || cur.rfind("subq $0,", 0) == 0) {
            keep[i] = false;
            stats.noOpArithRemoved++;
            continue;
        }
    }

    std::ostringstream out;
    stats.instructionsAfter = 0;
    for (size_t i = 0; i < lines.size(); ++i) {
        if (!keep[i]) continue;
        if (isInstructionLine(trim(lines[i]))) {
            stats.instructionsAfter++;
        }
        out << lines[i] << "\n";
    }

    return out.str();
}
