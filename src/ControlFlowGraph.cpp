#include "ControlFlowGraph.h"
#include <unordered_set>
#include <algorithm>

// PS/CSC/23/0291 - Ernest Amoako Agyemang: ControlFlowGraph Implementation

bool ControlFlowGraph::isJumpOrTerminator(IROp op) {
    return op == IROp::GOTO ||
           op == IROp::IF_FALSE_GOTO ||
           op == IROp::IF_TRUE_GOTO ||
           op == IROp::RETURN ||
           op == IROp::FUNC_END;
}

void ControlFlowGraph::addEdge(int fromId, int toId) {
    if (fromId < 0 || toId < 0 ||
        static_cast<size_t>(fromId) >= blocks.size() ||
        static_cast<size_t>(toId) >= blocks.size()) {
        return;
    }

    auto& succs = blocks[fromId].successors;
    if (std::find(succs.begin(), succs.end(), toId) == succs.end()) {
        succs.push_back(toId);
    }

    auto& preds = blocks[toId].predecessors;
    if (std::find(preds.begin(), preds.end(), fromId) == preds.end()) {
        preds.push_back(fromId);
    }
}

void ControlFlowGraph::build(const std::vector<IRInstruction>& instructions) {
    blocks.clear();
    labelToBlockId.clear();

    if (instructions.empty()) return;

    // Step 1: Identify basic block leader indices
    std::unordered_set<size_t> leaders;
    leaders.insert(0);

    for (size_t i = 0; i < instructions.size(); ++i) {
        IROp op = instructions[i].op;
        if (op == IROp::LABEL || op == IROp::FUNC_BEGIN) {
            leaders.insert(i);
        }
        if (isJumpOrTerminator(op) && i + 1 < instructions.size()) {
            leaders.insert(i + 1);
        }
    }

    // Step 2: Partition instructions into basic blocks
    int currentBlockId = -1;
    for (size_t i = 0; i < instructions.size(); ++i) {
        if (leaders.count(i) > 0) {
            currentBlockId = static_cast<int>(blocks.size());
            std::string blkLabel = "BB" + std::to_string(currentBlockId);
            if (instructions[i].op == IROp::LABEL || instructions[i].op == IROp::FUNC_BEGIN) {
                blkLabel = instructions[i].result;
                labelToBlockId[instructions[i].result] = currentBlockId;
            }
            blocks.emplace_back(currentBlockId, blkLabel);
        }
        blocks[currentBlockId].instructions.push_back(instructions[i]);
    }

    // Step 3: Connect CFG edges between blocks
    for (size_t b = 0; b < blocks.size(); ++b) {
        if (blocks[b].instructions.empty()) continue;

        const IRInstruction& lastInst = blocks[b].instructions.back();
        if (lastInst.op == IROp::GOTO) {
            auto it = labelToBlockId.find(lastInst.result);
            if (it != labelToBlockId.end()) {
                addEdge(static_cast<int>(b), it->second);
            }
        } else if (lastInst.op == IROp::IF_FALSE_GOTO || lastInst.op == IROp::IF_TRUE_GOTO) {
            auto it = labelToBlockId.find(lastInst.result);
            if (it != labelToBlockId.end()) {
                addEdge(static_cast<int>(b), it->second);
            }
            if (b + 1 < blocks.size()) {
                addEdge(static_cast<int>(b), static_cast<int>(b + 1));
            }
        } else if (lastInst.op == IROp::RETURN || lastInst.op == IROp::FUNC_END) {
            // Terminates current function path; no fall-through edge
        } else {
            // Fall through unless next block starts a new function
            if (b + 1 < blocks.size() &&
                !blocks[b + 1].instructions.empty() &&
                blocks[b + 1].instructions.front().op != IROp::FUNC_BEGIN) {
                addEdge(static_cast<int>(b), static_cast<int>(b + 1));
            }
        }
    }
}

size_t ControlFlowGraph::getEdgeCount() const {
    size_t count = 0;
    for (const auto& blk : blocks) {
        count += blk.successors.size();
    }
    return count;
}

void ControlFlowGraph::dump(std::ostream& out) const {
    out << "--- Control Flow Graph (" << blocks.size()
        << " Basic Blocks, " << getEdgeCount() << " Edges) ---\n";
    for (const auto& blk : blocks) {
        out << "[Block " << blk.id << " : " << blk.label << "]  Succs: {";
        for (size_t i = 0; i < blk.successors.size(); ++i) {
            out << blk.successors[i] << (i + 1 < blk.successors.size() ? ", " : "");
        }
        out << "}\n";
        for (const auto& inst : blk.instructions) {
            out << "    " << inst.toString() << "\n";
        }
    }
}
