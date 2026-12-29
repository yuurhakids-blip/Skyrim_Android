uint fcn.0780f11c(int64_t arg1,int64_t arg2,int64_t arg3)

{
    uint uVar1;
    int64_t iVar2;
    uint64_t uVar3;
    
    iVar2 = /*SDL_ThreadID*/SDL_ThreadID();
    if (iVar2 == *(arg1 + 0x328)) {
code_r0x0780f170:
        uVar1 = (**(**(arg1 + 0x260) + 0x158))(*(arg1 + 0x260),arg2 & 0xffffffff,arg3);
        func_0x07815c4c(arg1,0);
    }
    else {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x650);
        if (*0x8b01158 == 0) {
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
        }
        else {
            uVar3 = func_0x07807cb4();
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
            if ((uVar3 & 1) != 0) goto code_r0x0780f170;
        }
        uVar1 = 0;
    }
    return uVar1;
}

| ?== x86 `e asm.arch`  strcmp two strings

ulong 