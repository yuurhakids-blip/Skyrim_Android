uint32_t fcn.0780d970(int64_t arg1,int64_t arg2,int64_t arg3)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    int64_t iVar4;
    uint32_t uVar5;
    int iVar6;
    int iVar7;
    int64_t *piVar8;
    uint64_t uVar9;
    uint32_t *puVar10;
    int64_t iVar11;
    uint64_t uVar12;
    uint32_t uVar13;
    
    uVar5 = arg3;
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x518);
    if (*(arg1 + 0x548) == *(arg1 + 0x550)) {
        uVar13 = *(arg1 + 0x540);
        *(arg1 + 0x540) = uVar13 + 1;
    }
    else {
        puVar10 = *(arg1 + 0x550) + -4;
        uVar13 = *puVar10;
        *(arg1 + 0x550) = puVar10;
    }
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x518);
    piVar1 = arg1 + 0x2b0;
    iVar11 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar11) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar3 = *(arg1 + 0x268);
    }
    else {
        iVar7 = func_0x07844bc0(0,1,piVar1);
        if (iVar7 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar7 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar6 = func_0x07844bc0(0,1,piVar1);
                    if (iVar6 == 0) goto code_r0x0780da9c;
                }
                else {
                    iVar6 = 0;
                }
                iVar7 = iVar7 + -1;
                Yield();
            } while (iVar7 != 0);
            if (iVar6 != 2) goto code_r0x0780da8c;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780da8c:
                iVar7 = func_0x07844d50(2,piVar1);
            } while (iVar7 != 0);
code_r0x0780da9c:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar11;
        *(arg1 + 0x2c4) = 1;
        cVar3 = *(arg1 + 0x268);
    }
    if (cVar3 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar8 = *(arg1 + 0x2d0);
    iVar4 = (uVar5 & (uVar5 >> 0x1f ^ 0xffffffffU)) * 8;
    iVar11 = piVar8[2];
    uVar9 = (iVar4 + 0xfU & 0x7fffffff0) + 0x30;
    uVar12 = iVar11 + uVar9;
    if (piVar8[1] < uVar12) {
        uVar12 = uVar9;
        if (uVar9 < 0x100001) {
            uVar12 = 0x100000;
        }
        piVar8 = func_0x07812908(arg1 + 0x268,uVar12);
        *(*(arg1 + 0x2d0) + 0x30) = piVar8;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar8;
        iVar11 = piVar8[2];
        uVar12 = iVar11 + uVar9;
    }
    piVar8[2] = uVar12;
    puVar2 = *piVar8 + iVar11;
    puVar2[2] = arg1;
    puVar2[3] = uVar13 | arg3 << 0x20;
    *(puVar2 + 4) = 0x30;
    *(puVar2 + 1) = uVar9;
    *puVar2 = 0x7816464;
    if (0 < uVar5) {
        