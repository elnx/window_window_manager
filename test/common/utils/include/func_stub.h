/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef OHOS_ROSEN_FUNC_STUB_H
#define OHOS_ROSEN_FUNC_STUB_H

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <map>
#include <sys/mman.h>
#include <unistd.h>

//General Macro Definitions
#define FUNC_ADDR(className, funcName) (&className::funcName)
#define VALGRIND_CACHE_FLUSH(addr, size)

// Architecture detection and related configurations
#if defined(__aarch64__) || defined(_M_ARM64)
    #define CODESIZE 16U
    #define ADR_X9_IMM0 0x58000040 //Address loading instructions
    #define BR_X0 0xd61f0000 //Register jump instructions
#elif defined(__arm__) || defined(_M_ARM)
    #define CODESIZE 8U
#endif

constexpr int32_t ADDR_PAGE_FOR_TWO = 2;
constexpr uint8_t IMMEDIATE_X9 = 9;
constexpr uint32_t BR_X9_MODE = (9 << 5);
constexpr size_t ONE_PAGE_SIZE = 4096;
constexpr size_t TWO_OFFSET = 2;
constexpr size_t FOUR_OFFSET = 4;
constexpr size_t SIX_OFFSET = 6;
constexpr uint64_t EIGHT_OFFSET = 8;
constexpr size_t SIXTEEN_OFFSET = 16;

namespace OHOS::Rosen {
// Type aliases
using BytePtr = unsigned char*;
using PageAddr = void*;

// Function address management
struct FuncAddrStub {
    BytePtr funcPtr;
    unsigned char codeBuf[CODESIZE];
};

// Memory management tools
class MemoryManager {
public:
    static size_t GetpageSize()
    {
        return sysconf(_SC_PAGE_SIZE) ? : ONE_PAGE_SIZE;
    }

    static PageAddr GetPageStart(BytePtr addr)
    {
        return reinterpret_cast<PageAddr>(reinterpret_cast<size_t>(addr) & ~(GetpageSize() - 1));
    }

    static bool ProtectMemory(PageAddr addr, size_t size, int prot)
    {
        return mprotect(addr, size, prot) == 0;
    }

    static void CacheFlush(char* addr, size_t size)
    {
        __builtin___clear_cache(addr, static_cast<char*>(addr) + size);
        VALGRIND_CACHE_FLUSH(addr, size);
    }
};

class FuncStub {
public:
    FuncStub() : pageSize_(MemoryManager::GetpageSize()) {}

    ~FuncStub()
    {
        Clear();
    }

    template<typename T, typename S>
    void SetStubFunc(T addr, S stubAddr)
    {
        BytePtr funcPtr = ConvertAddress(addr);
        BytePtr stubPtr = ConvertAddress(stubAddr);
        std::shared_ptr<FuncAddrStub> stubEntry = std::make_shared<FuncAddrStub>();

        Reset(funcPtr);
        stubEntry->funcPtr = funcPtr;
        memcpy_s(stubEntry->codeBuf, CODESIZE, funcPtr, CODESIZE);

        // Update memory permissions
        if (!MemoryManager::ProtectMemory(MemoryManager::GetPageStart(stubEntry->funcPtr), pageSize_ * ADDR_PAGE_FOR_TWO,
            PROT_READ | PROT_WRITE | PROT_EXEC)) {
            throw std::runtime_error("Failed to set RWX permissions");
        }

        ReplaceFunction(funcPtr, stubPtr);

        // Restore memory permissions
        if (!MemoryManager::ProtectMemory(MemoryManager::GetPageStart(stubEntry->funcPtr), pageSize_ * ADDR_PAGE_FOR_TWO,
            PROT_READ | PROT_EXEC)) {
            throw std::runtime_error("Failed to set RX permissions");
        }

        funcMap_.insert(std::pair<unsigned char*, std::shared_ptr<FuncAddrStub>>(funcPtr, stubEntry));
        return;
    }

private:
    template<typename T>
    unsigned char* ConvertAddress(T addr)
    {
        union {
            T addrIn;
            unsigned char* addrOut;
        } addrTrans;

        addrTrans.addrIn = addr;
        return addrTrans.addrOut;
    }

    // Schema-related substitution logic
    void ReplaceFunction(BytePtr funcPtr, BytePtr stubPtr)
    {
#if defined(__aarch64__) || defined(_M_ARM64)
        // _M_ARM64
        reinterpret_cast<uint32_t*>(funcPtr)[0] = ADR_X9_IMM0 | IMMEDIATE_X9;
        reinterpret_cast<uint32_t*>(funcPtr)[1] = BR_X0 | BR_X9_MODE;
        *reinterpret_cast<uint64_t*>(funcPtr + EIGHT_OFFSET) = reinterpret_cast<uint64_t>(stubPtr);
#elif defined(__arm__) || defined(_M_ARM)
        // ARM
        if ((reinterpret_cast<uintptr_t>(funcPtr) & 0x1) != 0) {
            BytePtr alignedPtr = reinterpret_cast<BytePtr>(reinterpret_cast<uintptr_t>(funcPtr) & ~0x1);
            *reinterpret_cast<uint16_t*>(alignedPtr) = 0xf8df;
            *reinterpret_cast<uint16_t*>(alignedPtr + TWO_OFFSET) = 0xf000;
            *reinterpret_cast<uint16_t*>(alignedPtr + FOUR_OFFSET) =
                static_cast<uint16_t>(reinterpret_cast<uintptr_t>(stubPtr) & 0xffff);
            *reinterpret_cast<uint16_t*>(alignedPtr + SIX_OFFSET) =
                static_cast<uint16_t>(reinterpret_cast<uintptr_t>(stubPtr) >> SIXTEEN_OFFSET);
        } else {
            reinterpret_cast<uint32_t*>(funcPtr)[0] = 0xe51ff004;
            reinterpret_cast<uint32_t*>(funcPtr)[1] = reinterpret_cast<uint32_t>(stubPtr);
        }
#endif
        MemoryManager::CacheFlush(reinterpret_cast<char*>(funcPtr), CODESIZE);
    }

    template<typename T>
    void Reset(T addr)
    {
        BytePtr funcPtr = ConvertAddress(addr);
        auto iter = funcMap_.find(funcPtr);
        if (iter == funcMap_.end()) {
            return;
        }

        auto stubEntry = std::make_shared<FuncAddrStub>();
        stubEntry = iter->second;
        // Restore the original code
        if (MemoryManager::ProtectMemory(MemoryManager::GetPageStart(stubEntry->funcPtr), pageSize_ * ADDR_PAGE_FOR_TWO,
            PROT_READ | PROT_WRITE | PROT_EXEC)) {
            memcpy_s(stubEntry->funcPtr, CODESIZE, stubEntry->codeBuf, CODESIZE);
            MemoryManager::CacheFlush(reinterpret_cast<char*>(stubEntry->funcPtr), CODESIZE);
            MemoryManager::ProtectMemory(MemoryManager::GetPageStart(stubEntry->funcPtr), pageSize_ * ADDR_PAGE_FOR_TWO,
                PROT_READ | PROT_EXEC);
        }
        funcMap_.erase(iter);
        return;
    }

    void Clear()
    {
        for (auto& [addr, entry] : funcMap_) {
            if (MemoryManager::ProtectMemory(MemoryManager::GetPageStart(entry->funcPtr), pageSize_ * ADDR_PAGE_FOR_TWO,
                PROT_READ | PROT_WRITE | PROT_EXEC)) {
                memcpy_s(entry->funcPtr, CODESIZE, entry->codeBuf, CODESIZE);
                MemoryManager::CacheFlush(reinterpret_cast<char*>(entry->funcPtr), CODESIZE);
                MemoryManager::ProtectMemory(MemoryManager::GetPageStart(entry->funcPtr), pageSize_ * ADDR_PAGE_FOR_TWO,
                    PROT_READ | PROT_EXEC);
            }
        }
        funcMap_.clear();
        return;
    }

    size_t pageSize_;
    std::map<BytePtr, std::shared_ptr<FuncAddrStub>> funcMap_;
};
}
#endif