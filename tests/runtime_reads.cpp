#include "RuntimeSupport.h"
#include <cstring>
#include <iostream>
#include <vector>

int main(){
    auto check=[](bool condition,const char* label){if(!condition){std::cerr<<label<<'\n';return false;}return true;};
    uint64_t value{};
    if(!check(!er::Read(0,value),"null read refused")
      ||!check(!er::Read(0x1000,value),"low address refused")
      ||!check(!er::Read(UINTPTR_MAX-3,value),"wrapped range refused"))return 1;
    // A synthetic player with only its current block populated, no physics chain.
    std::vector<uint8_t> world(0x1e508+sizeof(uintptr_t)),player(0x6d4);
    uintptr_t instance=reinterpret_cast<uintptr_t>(world.data());
    const auto slot=reinterpret_cast<uintptr_t>(&instance);
    const auto actor=reinterpret_cast<uintptr_t>(player.data());
    constexpr uint32_t map=0x1e020000;
    const std::array<float,3> local{39,115,-8};
    std::memcpy(world.data()+0x1e508,&actor,sizeof(actor));
    std::memcpy(player.data()+0x6c0,local.data(),sizeof(local));
    std::memcpy(player.data()+0x6d0,&map,sizeof(map));
    std::array<float,3> position{};
    if(!check(er::ReadPlayerBlock(slot,map,position)&&position==local,"current block position")
      ||!check(!er::ReadPlayerBlock(slot,0x3c292500,position),"different scene map refused"))return 1;
    for(float bad : {std::numeric_limits<float>::quiet_NaN(),1000001.f}){
        std::memcpy(player.data()+0x6c0,&bad,sizeof(bad));
        if(!check(!er::ReadPlayerBlock(slot,map,position)&&position==local,"invalid position refused"))return 1;
    }
    instance=UINTPTR_MAX;
    if(!check(!er::ReadPlayerBlock(slot,map,position),"wrapped world refused"))return 1;

    SYSTEM_INFO system{};GetSystemInfo(&system);
    auto memory=static_cast<uint8_t*>(VirtualAlloc(nullptr,system.dwPageSize*2,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    if(!memory)return 2;
    auto address=reinterpret_cast<uintptr_t>(memory);
    const uint64_t expected=0x123456789abcdef0;
    std::memcpy(memory,&expected,sizeof(expected));
    bool ok=check(er::Read(address,value)&&value==expected,"valid readable object");
    DWORD previous{};
    if(!VirtualProtect(memory+system.dwPageSize,system.dwPageSize,PAGE_NOACCESS,&previous)){VirtualFree(memory,0,MEM_RELEASE);return 2;}
    ok=check(!er::Read(address+system.dwPageSize,value),"inaccessible page refused")&&ok;
    ok=check(!er::Read(address+system.dwPageSize-4,value),"cross-page partial read refused")&&ok;
    using er::Retirement;
    ok=check(er::RequestRetirement(address+system.dwPageSize,0)==Retirement::inaccessible,"inaccessible flags")&&ok;
    VirtualFree(memory,0,MEM_RELEASE);
    ok=check(!er::Read(address,value),"released allocation refused")&&ok;
    volatile LONG flags{};
    const auto word=reinterpret_cast<uintptr_t>(&flags);
    for(uint32_t low=0;low<32;++low){
        const uint32_t before=0x80000120u|low;
        flags=static_cast<LONG>(before);
        const auto result=er::RequestRetirement(word,before);
        ok=check(result==(low?Retirement::skipped:Retirement::requested)
            &&static_cast<uint32_t>(flags)==(low?before:before|4u),"retirement eligibility and upper bits")&&ok;
    }
    for(LONG changed : {4,8,0x100}){
        flags=changed;
        ok=check(er::RequestRetirement(word,0)==Retirement::skipped&&flags==changed,"changed flags preserved")&&ok;
    }
    ok=check(er::RequestRetirement(word+1,0)==Retirement::inaccessible,"unaligned flags refused")&&ok;
    return ok?0:1;
}
