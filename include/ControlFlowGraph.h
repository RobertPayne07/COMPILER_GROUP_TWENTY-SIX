#ifndef CONTROL_FLOW_GRAPH_H
#define CONTROL_FLOW_GRAPH_H

#include "IRInstruction.h"
#include <string>
#include <vector>
#include <unordered_map>
#include <ostream>

// PS/CSC/23/0291 - Ernest Amoako Agyemang: Basic Block Partitioner and Control Flow Graph (CFG)

struct BasicBlock {
    int id;
    std::string label;
    std::vector<IRInstruction> instructions;
    std::vector<int> successors;
    std::vector<int> predecessors;

    explicit BasicBlock(int id, std::string label = "")
        : id(id), label(std::move(label)) {}
};

class ControlFlowGraph {
private:
    std::vector<BasicBlock> blocks;
    std::unordered_map<std::string, int> labelToBlockId;

    static bool isJumpOrTerminator(IROp op);
    void addEdge(int fromId, int toId);

public:
    ControlFlowGraph() = default;

    void build(const std::vector<IRInstruction>& instructions);
    const std::vector<BasicBlock>& getBlocks() const { return blocks; }
    size_t getBlockCount() const { return blocks.size(); }
    size_t getEdgeCount() const;
    void dump(std::ostream& out) const;
};

#endif // CONTROL_FLOW_GRAPH_H
