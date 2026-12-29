void fcn.07810414(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    int64_t iVar4;
    int iVar5;
    int iVar6;
    int64_t *piVar7;
    uint64_t uVar8;
    int64_t iVar9;
    uint64_t uVar10;
    int64_t var_bp_18h;
    ushort uStack_64;
    uchar uStack_62;
    int8_t var_2h;
    
    piVar1 = arg1 + 0x2b0;
    iVar9 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar9) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar3 = *(arg1 + 0x268);
    }
    else {
        iVar6 = func_0x07844bc0(0,1,piVar1);
        if (iVar6 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar6 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar5 = func_0x07844bc0(0,1,piVar1);
                    if (iVar5 == 0) goto code_r0x07810514;
                }
                else {
                    iVar5 = 0;
                }
                iVar6 = iVar6 + -1;
                Yield();
            } while (iVar6 != 0);
            if (iVar5 != 2) goto code_r0x07810504;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x07810504:
                iVar6 = func_0x07844d50(2,piVar1);
            } while (iVar6 != 0);
code_r0x07810514:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar9;
        *(arg1 + 0x2c4) = 1;
        cVar3 = *(arg1 + 0x268);
    }
    if (cVar3 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    iVar4 = (arg5 & 0xffffffffU) * 4;
    piVar7 = *(arg1 + 0x2d0);
    iVar9 = piVar7[2];
    uVar8 = (iVar4 + 0xfU & 0x7fffffff0) + 0x30;
    uVar10 = iVar9 + uVar8;
    if (piVar7[1] < uVar10) {
        uVar10 = uVar8;
        if (uVar8 < 0x100001) {
            uVar10 = 0x100000;
        }
        piVar7 = func_0x07812908(arg1 + 0x268,uVar10);
        *(*(arg1 + 0x2d0) + 0x30) = piVar7;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar7;
        iVar9 = piVar7[2];
        uVar10 = iVar9 + uVar8;
    }
    piVar7[2] = uVar10;
    puVar2 = *piVar7 + iVar9;
    *(puVar2 + 0x19) = uStack_64;
    *(puVar2 + 5) = 0x30;
    puVar2[2] = arg1;
    *(puVar2 + 3) = arg2;
    *(puVar2 + 0x1b) = uStack_62;
    *(puVar2 + 0x1c) = arg3;
    *(puVar2 + 4) = arg5;
    *(puVar2 + 1) = uVar8;
    *puVar2 = 0x7816bd4;
    if (arg5 != 0) {
        