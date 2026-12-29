void fcn.0780bec0(int64_t arg1,int64_t arg2,int64_t arg3)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    int iVar4;
    int iVar5;
    int64_t *piVar6;
    uint64_t uVar7;
    int64_t iVar8;
    int64_t var_18h;
    
    iVar5 = arg3;
    if (*(arg1 + 0x8c) != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        if (arg2 < 0x14) {
            *(arg1 + (arg2 & 0xffffffffU) * 4 + 0xf4) = iVar5;
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
    }
    if (1 < iVar5 + 1U) {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x5a8);
        if ((arg3 & 0xffffffffU) <= *(arg1 + 0x78) - *(arg1 + 0x70)) {
            *(*(arg1 + 0x70) + (iVar5 - 1)) = 1;
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
    }
    piVar1 = arg1 + 0x2b0;
    iVar8 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar8) {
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
                    if (iVar4 == 0) goto code_r0x0780c014;
                }
                else {
                    iVar4 = 0;
                }
                iVar5 = iVar5 + -1;
                Yield();
            } while (iVar5 != 0);
            if (iVar4 != 2) goto code_r0x0780c004;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780c004:
                iVar5 = func_0x07844d50(2,piVar1);
            } while (iVar5 != 0);
code_r0x0780c014:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar8;
        *(arg1 + 0x2c4) = 1;
        cVar3 = *(arg1 + 0x268);
    }
    if (cVar3 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar6 = *(arg1 + 0x2d0);
    iVar8 = piVar6[2];
    uVar7 = iVar8 + 0x30;
    if (piVar6[1] < uVar7) {
        piVar6 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar6;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar6;
        iVar8 = piVar6[2];
        uVar7 = iVar8 + 0x30;
    }
    piVar6[2] = uVar7;
    puVar2 = *piVar6 + iVar8;
    puVar2[2] = arg1;
    puVar2[3] = arg2 & 0xffffffffU | arg3 << 0x20;
    *(puVar2 + 1) = 0x30;
    *(puVar2 + 4) = 0x30;
    *puVar2 = 0x78162dc;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    