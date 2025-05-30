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

#ifndef __STUB_H__
#define __STUB_H__

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <map>
#include <sys/mman.h>
#include <unistd.h>

#define FUNC_ADDR(className, funcName) (&className::funcName)
#define VALGRIND_CACHE_FLUSH(addr, size)
#define CACHEFLUSH(addr, size) __builtin___clear_cache(addr, addr + size);VALGRIND_CACHE_FLUSH(addr, size)

#if defined(__aarch64__) || defined(_M_ARM64)
    #define CODESIZE 16U
    #define ADR_X9_IMM0 0x58000040 //地址加载指令
    #define BR_X0 0xd61f0000 //寄存器跳转指令
    // ldr x9 0x
    // br x9
    // save stub addr, +8
    // flush addr 
    #define REPLACE_FUNC(t, funcAddr, stubFuncAddr)\
    do { \
        ((uint32_t*)funcAddr)[0] = ADR_X9_IMM0 | 9;\
        ((uint32_t*)funcAddr)[1] = BR_X0 | (9 << 5);\
        *(long long *)(funcAddr + 8) = (long long)stubFuncAddr;\
        CACHEFLUSH((char *)funcAddr, CODESIZE);\
    } while(0)
#elif defined(__arm__) || defined(_M_ARM)
    #define CODESIZE 8U
    // ldr pc, [pc, #-4]
    #define REPLACE_FUNC(t, funcAddr, stubFuncAddr)\
    do { \
        if ((uintptr_t)funcAddr & 0x1) { \
            char *alignedFuncAddr = (char *)((uintptr_t)funcAddr & ~0x1);\
            *(uint16_t *)&alignedFuncAddr[0] = 0xf8df; \
            *(uint16_t *)&alignedFuncAddr[2] = 0xf000; \
            *(uint16_t *)&alignedFuncAddr[4] = (uint16_t)((uintptr_t)stubFuncAddr & 0xffff);\
            *(uint16_t *)&alignedFuncAddr[6] = (uint16_t)((uintptr_t)stubFuncAddr >> 16);\
        } else { \
            ((uint32_t*)funcAddr)[0] = 0xe51ff004;\
            ((uint32_t*)funcAddr)[1] = (uint32_t)stubFuncAddr;\
        } \
        CACHEFLUSH((char *)funcAddr, CODESIZE);\
        } while(0)
#endif

namespace OHOS::Rosen {
struct FuncAddrStub {
    unsigned char *funcAddr;
    unsigned char codeBuf[CODESIZE];
};

class FuncStub {
public:
    FuncStub()
    {
        addrPageSize = sysconf(_SC_PAGE_SIZE);
        if (addrPageSize < 0) {
            addrPageSize = 4096;
        }
    }
    ~FuncStub()
    {
        Clear();
    }

    template<typename T, typename S>
    void SetStubFunc(T addr, S stubAddr)
    {
        unsigned char *funcAddr = HandleInputAddr(addr);
        unsigned char *stubFuncAddr = HandleInputAddr(stubAddr);
        struct FuncAddrStub *addrStub = new FuncAddrStub;

        Reset(funcAddr);
        addrStub->funcAddr = funcAddr;
        std::memcpy(addrStub->codeBuf, funcAddr, CODESIZE);

        if (-1 == mprotect(GetPageStart(addrStub->funcAddr), addrPageSize * 2, PROT_READ | PROT_WRITE | PROT_EXEC)) {
            throw("stub set memory protect to rwx faild");
        }

        REPLACE_FUNC(this, funcAddr, stubFuncAddr);

        if (-1 == mprotect(GetPageStart(addrStub->funcAddr), addrPageSize * 2, PROT_READ | PROT_EXEC)) {
            throw("stub set memory protect to rx failed");
        }
        funcAddrMap.insert(std::pair<unsigned char*,FuncAddrStub*>(funcAddr, addrStub));
        return;
    }

private:
    template<typename T>
    unsigned char *HandleInputAddr(T addr)
    {
        union {
            T addrIn;
            unsigned char *addrOut;
        } addrTrans;

        addrTrans.addrIn = addr;
        return addrTrans.addrOut;
    }

    void *GetPageStart(unsigned char* addr)
    {
        return (void *)((unsigned long)addr & ~(addrPageSize - 1));
    }

    template<typename T>
    void Reset(T addr)
    {
        unsigned char *funcAddr = HandleInputAddr(addr);
        std::map<unsigned char*, FuncAddrStub*>::iterator iter = funcAddrMap.find(funcAddr);
        if (iter == funcAddrMap.end()) {
            return;
        }

        struct FuncAddrStub *addrStub;
        addrStub = iter->second;
        if (-1 == mprotect(GetPageStart(addrStub->funcAddr), addrPageSize * 2, PROT_READ | PROT_WRITE | PROT_EXEC)) {
            throw(" Reset memory protect to rwx faild");
        }

        std::memcpy(addrStub->funcAddr, addrStub->codeBuf, CODESIZE);
        CACHEFLUSH((char *)addrStub->funcAddr, CODESIZE);

        if (-1 == mprotect(GetPageStart(addrStub->funcAddr), addrPageSize * 2, PROT_READ | PROT_EXEC)) {
            throw("Reset memory protect to rx failed");
        }
        funcAddrMap.erase(iter);
        delete addrStub;
        return;
    }

    void Clear()
    {
        std::map<unsigned char*, FuncAddrStub*>::iterator iter;
        struct FuncAddrStub *addrStub;
        for(iter=funcAddrMap.begin(); iter != funcAddrMap.end(); iter++) {
            addrStub = iter->second;
            if (0 == mprotect(GetPageStart(addrStub->funcAddr), addrPageSize * 2, PROT_READ | PROT_WRITE | PROT_EXEC)) {
                std::memcpy(addrStub->funcAddr, addrStub->codeBuf, CODESIZE);
                CACHEFLUSH((char *)addrStub->funcAddr, CODESIZE);
                mprotect(GetPageStart(addrStub->funcAddr), addrPageSize * 2, PROT_READ | PROT_EXEC);
            }
            iter->second  = NULL;
            delete addrStub;
        }
        return;
    }

    long addrPageSize;
    std::map<unsigned char*, FuncAddrStub*> funcAddrMap;
};
}
#endif