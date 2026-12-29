ulong fcn.0780f1d0(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    int64_t iVar1;
    uint64_t uVar2;
    ulong uVar3;
    
    iVar1 = /*SDL_ThreadID*/SDL_ThreadID();
    if (iVar1 == *(arg1 + 0x328)) {
code_r0x0780f230:
                uVar3 = (**(**(arg1 + 0x260) + 0x160))
                          (*(arg1 + 0x260),arg2 & 0xffffffff,arg3 & 0xffffffff,arg4,arg5 & 0xffffffff);
        return uVar3;
    }
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x650);
    if (*0x8b01158 == 0) {
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
    }
    else {
        uVar2 = func_0x07807cb4();
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
        if ((uVar2 & 1) != 0) goto code_r0x0780f230;
    }
    return 0;
}

| ?== x86 `e asm.arch`  strcmp two strings

int 