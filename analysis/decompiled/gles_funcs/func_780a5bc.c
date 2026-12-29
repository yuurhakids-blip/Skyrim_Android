int fcn.0780a5bc(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    ulong *puVar1;
    char cVar2;
    int iVar3;
    int iVar4;
    int64_t *piVar5;
    uint64_t uVar6;
    int *piVar7;
    int64_t iVar8;
    int iVar9;
    int64_t var_bp_18h;
    ushort uStack_68;
    uchar uStack_66;
    ushort uStack_64;
    uchar uStack_62;
    int8_t var_2h;
    
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x488);
    if (*(arg1 + 0x4b8) == *(arg1 + 0x4c0)) {
        iVar9 = *(arg1 + 0x4b0);
        *(arg1 + 0x4b0) = iVar9 + 1;
    }
    else {
        piVar7 = *(arg1 + 0x4c0) + -4;
        iVar9 = *piVar7;
        *(arg1 + 0x4c0) = piVar7;
    }
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x488);
    piVar7 = arg1 + 0x2b0;
    iVar8 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar8) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar2 = *(arg1 + 0x268);
    }
    else {
        iVar4 = func_0x07844bc0(0,1,piVar7);
        if (iVar4 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar4 = 0x40;
            do {
                if (*piVar7 == 0) {
                    iVar3 = func_0x07844bc0(0,1,piVar7);
                    if (iVar3 == 0) goto code_r0x0780a6f0;
                }
                else {
                    iVar3 = 0;
                }
                iVar4 = iVar4 + -1;
                Yield();
            } while (iVar4 != 0);
            if (iVar3 != 2) goto code_r0x0780a6e0;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar7,0x80,2,0,0,0);
code_r0x0780a6e0:
                iVar4 = func_0x07844d50(2,piVar7);
            } while (iVar4 != 0);
code_r0x0780a6f0:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar8;
        *(arg1 + 0x2c4) = 1;
        cVar2 = *(arg1 + 0x268);
    }
    if (cVar2 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar5 = *(arg1 + 0x2d0);
    iVar8 = piVar5[2];
    uVar6 = iVar8 + 0x30;
    if (piVar5[1] < uVar6) {
        piVar5 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar5;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar5;
        iVar8 = piVar5[2];
        uVar6 = iVar8 + 0x30;
    }
    piVar5[2] = uVar6;
    puVar1 = *piVar5 + iVar8;
    *(puVar1 + 0x1d) = uStack_64;
    *(puVar1 + 0x24) = arg4 & 1;
    *(puVar1 + 0x1f) = uStack_62;
    *(puVar1 + 0x27) = uStack_66;
    *(puVar1 + 1) = 0x30;
    *(puVar1 + 5) = 0x30;
    puVar1[2] = arg1;
    *(puVar1 + 3) = iVar9;
    *(puVar1 + 0x1c) = arg2;
    *(puVar1 + 4) = arg3;
    *(puVar1 + 0x25) = uStack_68;
    *puVar1 = 0x7815a8c;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    