#include "RegisterAllocator.h"
#include <algorithm>

// PS/CSC/23/0292 - Yassin Alhassan: RegisterAllocator Implementation

RegisterAllocator::RegisterAllocator(TargetABI abi) : abi(abi) {
    scratchPool = {
        "%r10", "%r11", "%rbx", "%r12", "%r13", "%r14", "%r15"
    };
    inUse.assign(scratchPool.size(), false);
}

std::string RegisterAllocator::allocate(const std::string& varName) {
    if (!varName.empty()) {
        auto it = varToReg.find(varName);
        if (it != varToReg.end()) {
            return it->second;
        }
    }

    for (size_t i = 0; i < scratchPool.size(); ++i) {
        if (!inUse[i]) {
            inUse[i] = true;
            std::string reg = scratchPool[i];
            if (!varName.empty()) {
                bind(reg, varName);
            }
            return reg;
        }
    }

    // Fallback spill register when all scratch registers are occupied
    return "%rax";
}

void RegisterAllocator::free(const std::string& reg) {
    for (size_t i = 0; i < scratchPool.size(); ++i) {
        if (scratchPool[i] == reg) {
            inUse[i] = false;
            auto it = regToVar.find(reg);
            if (it != regToVar.end()) {
                varToReg.erase(it->second);
                regToVar.erase(it);
            }
            return;
        }
    }
}

void RegisterAllocator::freeAll() {
    std::fill(inUse.begin(), inUse.end(), false);
    varToReg.clear();
    regToVar.clear();
}

bool RegisterAllocator::isAllocated(const std::string& reg) const {
    for (size_t i = 0; i < scratchPool.size(); ++i) {
        if (scratchPool[i] == reg) {
            return inUse[i];
        }
    }
    return false;
}

std::string RegisterAllocator::getRegisterFor(const std::string& varName) const {
    auto it = varToReg.find(varName);
    if (it != varToReg.end()) {
        return it->second;
    }
    return "";
}

void RegisterAllocator::bind(const std::string& reg, const std::string& varName) {
    auto prevVarIt = regToVar.find(reg);
    if (prevVarIt != regToVar.end()) {
        varToReg.erase(prevVarIt->second);
    }
    varToReg[varName] = reg;
    regToVar[reg] = varName;
}

void RegisterAllocator::unbindVariable(const std::string& varName) {
    auto it = varToReg.find(varName);
    if (it != varToReg.end()) {
        regToVar.erase(it->second);
        varToReg.erase(it);
    }
}

std::string RegisterAllocator::getArgRegister(size_t index) const {
    if (abi == TargetABI::WIN64) {
        static const std::vector<std::string> winArgs = {"%rcx", "%rdx", "%r8", "%r9"};
        if (index < winArgs.size()) {
            return winArgs[index];
        }
        return "";
    } else {
        static const std::vector<std::string> sysvArgs = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
        if (index < sysvArgs.size()) {
            return sysvArgs[index];
        }
        return "";
    }
}

size_t RegisterAllocator::getMaxArgRegisters() const {
    return (abi == TargetABI::WIN64) ? 4 : 6;
}

int RegisterAllocator::getShadowSpaceSize() const {
    return (abi == TargetABI::WIN64) ? 32 : 0;
}
