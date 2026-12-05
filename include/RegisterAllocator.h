#ifndef REGISTER_ALLOCATOR_H
#define REGISTER_ALLOCATOR_H

#include <string>
#include <vector>
#include <unordered_map>

// PS/CSC/23/0292 - Yassin Alhassan: Register Allocator and Descriptor Table

enum class TargetABI {
    WIN64,
    SYSV64
};

class RegisterAllocator {
private:
    TargetABI abi;
    std::vector<std::string> scratchPool;
    std::vector<bool> inUse;
    std::unordered_map<std::string, std::string> varToReg;
    std::unordered_map<std::string, std::string> regToVar;

public:
    explicit RegisterAllocator(TargetABI abi = TargetABI::WIN64);

    std::string allocate(const std::string& varName = "");
    void free(const std::string& reg);
    void freeAll();

    bool isAllocated(const std::string& reg) const;
    std::string getRegisterFor(const std::string& varName) const;
    void bind(const std::string& reg, const std::string& varName);
    void unbindVariable(const std::string& varName);

    std::string getArgRegister(size_t index) const;
    size_t getMaxArgRegisters() const;
    int getShadowSpaceSize() const;
    TargetABI getABI() const { return abi; }
};

#endif // REGISTER_ALLOCATOR_H
