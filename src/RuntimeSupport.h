#pragma once
#include <windows.h>
#include <array>
#include <cstdint>
#include <filesystem>
#include <limits>
#include <mutex>
#include <string>

namespace er {
inline constexpr uintptr_t NetSlot=0x3d61ee0,NetVft=0x29cfeb8,DbVft=0x29cec68,ItemVft=0x29cee88;
inline constexpr uintptr_t GameManSlot=0x3d709a8,MenuOnlineFlag=0x458fb9c,MenuOnlineEpoch=0x458fba0;
template<class T>bool Read(uintptr_t address,T& value)noexcept{
    if(address<0x10000||address>std::numeric_limits<uintptr_t>::max()-sizeof(T))return false;
    SIZE_T n{};return ReadProcessMemory(GetCurrentProcess(),reinterpret_cast<const void*>(address),&value,sizeof(T),&n)&&n==sizeof(T);
}
bool ReadPlayerBlock(uintptr_t worldSlot,uint32_t map,std::array<float,3>& position)noexcept;
bool ExactExecutable();
bool HasAntiCheat()noexcept;
bool Offline(uintptr_t base)noexcept;

enum class Retirement { requested, skipped, inaccessible };
// Called on the database update thread after checking ownership and identity.
// If any flag changed since the read, leave the item for a later pass.
inline Retirement RequestRetirement(uintptr_t address,uint32_t expected)noexcept{
    static_assert(sizeof(LONG)==sizeof(uint32_t));
    if(expected&0x1f)return Retirement::skipped;
    if(address<0x10000||address%alignof(LONG))return Retirement::inaccessible;
    __try{
        const auto previous=InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(address),
            static_cast<LONG>(expected|4u),static_cast<LONG>(expected));
        return static_cast<uint32_t>(previous)==expected?Retirement::requested:Retirement::skipped;
    }__except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION||GetExceptionCode()==EXCEPTION_IN_PAGE_ERROR
             ?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH){
        return Retirement::inaccessible;
    }
}

class LogFile{
    HANDLE file=INVALID_HANDLE_VALUE;std::mutex mutex;
public:
    bool Open(const std::filesystem::path&);
    void Write(const char*,const std::string&)noexcept;
};
}
