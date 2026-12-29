uint64_t fcn.0781107c(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    int iVar4;
    int iVar5;
    int64_t iVar6;
    uint64_t uVar7;
    int64_t *piVar8;
    int64_t iVar9;
    int64_t iVar10;
    int64_t var_bp_18h;
    int64_t iStack_68;
    int64_t iStack_60;
    uint uStack_58;
    uint uStack_54;
    int *piStack_50;
    int64_t iStack_48;
    ulong uStack_28;
    int64_t var_bp_10h;
    int64_t var_bp_8h;
    
    uStack_58 = arg3;
    uStack_54 = arg4;
    iStack_68 = arg1;
    iStack_60 = arg2;
    iVar6 = /*SDL_ThreadID*/SDL_ThreadID();
    if (iVar6 == *(arg1 + 0x328)) {
                uVar7 = (**(**(arg1 + 0x260) + 0x1d0))(*(arg1 + 0x260),arg2,arg3 & 0xffffffff,arg4 & 0xffffffff);
        return uVar7;
    }
    if (*(arg1 + 0x8c) != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        func_0x07812c48(arg1 + 0xb8);
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
    }
    piVar1 = arg1 + 0x2b0;
    uStack_28 = 0;
    iVar6 = tpidr_el0;
    piStack_50 = piVar1;
    if (*(arg1 + 0x2b8) == iVar6) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar3 = *(arg1 + 0x268);
    }
    else {
        iVar5 = func_0x07844bc0(0,1,piVar1);
        if (iVar5 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar5 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar4 = func_0x07844bc0(0,1,piVar1);
                    if (iVar4 == 0) goto code_r0x078111f4;
                }
                else {
                    iVar4 = 0;
                }
                iVar5 = iVar5 + -1;
                Yield();
            } while (iVar5 != 0);
            if (iVar4 == 2) goto code_r0x078111c4;
            while (iVar5 = func_0x07844d50(2,piVar1), iVar5 != 0) {
code_r0x078111c4:
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
            }
code_r0x078111f4:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar6;
        *(arg1 + 0x2c4) = 1;
        cVar3 = *(arg1 + 0x268);
    }
    if (cVar3 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar8 = *(arg1 + 0x2d0);
    iVar6 = piVar8[2];
    uVar7 = iVar6 + 0x30;
    if (piVar8[1] < uVar7) {
        piVar8 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar8;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar8;
        iVar6 = piVar8[2];
        uVar7 = iVar6 + 0x30;
    }
    piVar8[2] = uVar7;
    puVar2 = *piVar8 + iVar6;
    puVar2[2] = &uStack_28 + 4;
    puVar2[3] = &iStack_68;
    puVar2[4] = &uStack_28;
    *(puVar2 + 1) = 0x30;
    *(puVar2 + 5) = 0x30;
    *puVar2 = 0x78170cc;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    