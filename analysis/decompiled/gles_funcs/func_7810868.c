void fcn.07810868(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int64_t *piVar7;
    ulong in_x7;
    int64_t iVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    int64_t iVar11;
    uint32_t uVar12;
    ushort uStack_6c;
    uchar uStack_6a;
    
    cVar3 = *(arg1 + 0x8c);
    uVar10 = arg3 & 0xffffffff;
    if (cVar3 != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        func_0x07816bfc(arg1);
    }
    uVar12 = arg2 & 0xff;
    iVar6 = arg3;
    if (uVar12 < 3) {
        if (uVar12 == 1) goto code_r0x07810910;
        if (uVar12 == 2) {
            uVar10 = iVar6 << 1;
            goto code_r0x07810910;
        }
    }
    else {
        if (uVar12 == 3) {
            uVar10 = iVar6 + 1;
            goto code_r0x07810910;
        }
        if (uVar12 == 4) {
            uVar10 = iVar6 * 3;
            goto code_r0x07810910;
        }
    }
    uVar10 = iVar6 + 2;
code_r0x07810910:
    piVar1 = arg1 + 0x2b0;
    iVar8 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar8) {
        iVar4 = *(arg1 + 0x2c4) + 1;
    }
    else {
        iVar4 = func_0x07844bc0(0,1,piVar1);
        if (iVar4 != 0) {
            uVar12 = cVar3 != '\0';
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar4 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar5 = func_0x07844bc0(0,1,piVar1);
                    if (iVar5 == 0) goto code_r0x078109e0;
                }
                else {
                    iVar5 = 0;
                }
                iVar4 = iVar4 + -1;
                Yield();
            } while (iVar4 != 0);
            if (iVar5 != 2) goto code_r0x078109ac;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0,in_x7,uVar12);
code_r0x078109ac:
                iVar4 = func_0x07844d50(2,piVar1);
            } while (iVar4 != 0);
code_r0x078109e0:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        iVar4 = 1;
        *(arg1 + 0x2b8) = iVar8;
    }
    *(arg1 + 0x2c4) = iVar4;
    if (*(arg1 + 0x268) != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    iVar11 = uVar10 * (arg5 & 0xffffffffU);
    piVar7 = *(arg1 + 0x2d0);
    iVar8 = piVar7[2];
    uVar10 = (iVar11 + 0xfU & 0xfffffffffffffff0) + 0x30;
    uVar9 = iVar8 + uVar10;
    if (piVar7[1] < uVar9) {
        uVar9 = uVar10;
        if (uVar10 < 0x100001) {
            uVar9 = 0x100000;
        }
        piVar7 = func_0x07812908(arg1 + 0x268,uVar9);
        *(*(arg1 + 0x2d0) + 0x30) = piVar7;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar7;
        iVar8 = piVar7[2];
        uVar9 = iVar8 + uVar10;
    }
    piVar7[2] = uVar9;
    puVar2 = *piVar7 + iVar8;
    *(puVar2 + 0x19) = uStack_6c;
    *(puVar2 + 5) = 0x30;
    puVar2[2] = arg1;
    *(puVar2 + 3) = arg2;
    *(puVar2 + 0x1b) = uStack_6a;
    *(puVar2 + 0x1c) = iVar6;
    *(puVar2 + 4) = arg5;
    *(puVar2 + 1) = uVar10;
    *puVar2 = 0x7817044;
    if (iVar11 != 0) {
        