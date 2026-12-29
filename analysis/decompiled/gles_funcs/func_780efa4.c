int fcn.0780efa4(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    ulong *puVar1;
    char cVar2;
    int64_t iVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int64_t iVar7;
    int64_t *piVar8;
    uint64_t uVar9;
    uint32_t uVar10;
    int *piVar11;
    uint64_t uVar12;
    uint32_t uVar13;
    int iStack_bc;
    uint32_t uStack_b8;
    uint32_t uStack_b4;
    ulong uStack_b0;
    int *apiStack_a8 [8];
    int aiStack_64 [5];
    
    if (arg3 == 0) {
        iStack_bc = 0;
    }
    else {
        func_0x07815c4c(arg1,0);
        func_0x07815c4c(arg1,0);
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x560);
        if (*(arg1 + 0x590) == *(arg1 + 0x598)) {
            iVar6 = *(arg1 + 0x588);
            *(arg1 + 0x588) = iVar6 + 1;
        }
        else {
            piVar11 = *(arg1 + 0x598) + -4;
            iVar6 = *piVar11;
            *(arg1 + 0x598) = piVar11;
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x560);
        aiStack_64[0] = 0;
        iStack_bc = iVar6;
        