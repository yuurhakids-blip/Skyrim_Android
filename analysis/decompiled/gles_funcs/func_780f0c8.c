int fcn.0780f0c8(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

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
    uint32_t uVar11;
    int *piVar12;
    uint64_t uVar13;
    int iVar14;
    uint32_t uVar15;
    int iStack_bc;
    uint32_t uStack_b8;
    uint32_t uStack_b4;
    ulong uStack_b0;
    int *apiStack_a8 [8];
    int aiStack_64 [5];
    
    iVar6 = arg2;
    uVar10 = arg4;
    if (iVar6 == 0) {
        iStack_bc = 0;
    }
    else {
        func_0x07815c4c(arg1,0);
        func_0x07815c4c(arg1,0);
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x560);
        if (*(arg1 + 0x590) == *(arg1 + 0x598)) {
            iVar14 = *(arg1 + 0x588);
            *(arg1 + 0x588) = iVar14 + 1;
        }
        else {
            piVar12 = *(arg1 + 0x598) + -4;
            iVar14 = *piVar12;
            *(arg1 + 0x598) = piVar12;
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x560);
        aiStack_64[0] = 0;
        iStack_bc = iVar14;
        