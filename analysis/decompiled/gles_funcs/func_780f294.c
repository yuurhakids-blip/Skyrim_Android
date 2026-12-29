int fcn.0780f294(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    ulong *puVar1;
    char cVar2;
    int64_t iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int64_t iVar7;
    uint64_t uVar8;
    int64_t *piVar9;
    uint32_t uVar10;
    int *piVar11;
    uint64_t uVar12;
    int iVar13;
    uint32_t uVar14;
    int iStack_bc;
    uint32_t uStack_b8;
    uint32_t uStack_b4;
    ulong uStack_b0;
    int *apiStack_a8 [8];
    int aiStack_64 [5];
    
    iVar7 = /*SDL_ThreadID*/SDL_ThreadID();
    if (iVar7 != *(arg1 + 0x328)) {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x650);
        if (*0x8b01158 == 0) {
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
        }
        else {
            uVar8 = func_0x07807cb4();
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
            if ((uVar8 & 1) != 0) goto code_r0x0780f2f4;
        }
        return 0;
    }
code_r0x0780f2f4:
    iVar4 = (**(**(arg1 + 0x260) + 0x160))
                      (*(arg1 + 0x260),arg2 & 0xffffffff,arg3 & 0xffffffff,arg4,arg5 & 0xffffffff);
    if (iVar4 == 0) {
        iStack_bc = 0;
    }
    else {
        func_0x07815c4c(arg1,0);
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x560);
        if (*(arg1 + 0x590) == *(arg1 + 0x598)) {
            iVar13 = *(arg1 + 0x588);
            *(arg1 + 0x588) = iVar13 + 1;
        }
        else {
            piVar11 = *(arg1 + 0x598) + -4;
            iVar13 = *piVar11;
            *(arg1 + 0x598) = piVar11;
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x560);
        aiStack_64[0] = 0;
        iStack_bc = iVar13;
        