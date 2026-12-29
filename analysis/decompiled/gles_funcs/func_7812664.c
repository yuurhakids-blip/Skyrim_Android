void fcn.07812664(int64_t arg1,int64_t arg2,int64_t arg3)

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
    ulong uStack_80;
    ulong uStack_78;
    ushort uStack_64;
    uchar uStack_62;
    int8_t var_12h;
    int64_t var_10h;
    
    uStack_80 = 0;
    uStack_78 = 0;
    if (arg3 != 0) {
        uStack_78 = *(arg3 + 8);
        uStack_80 = *arg3;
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
                    if (iVar4 == 0) goto code_r0x0781276c;
                }
                else {
                    iVar4 = 0;
                }
                iVar5 = iVar5 + -1;
                Yield();
            } while (iVar5 != 0);
            if (iVar4 != 2) goto code_r0x0781275c;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0781275c:
                iVar5 = func_0x07844d50(2,piVar1);
            } while (iVar5 != 0);
code_r0x0781276c:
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
    uVar7 = iVar8 + 0x40;
    if (piVar6[1] < uVar7) {
        piVar6 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar6;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar6;
        iVar8 = piVar6[2];
        uVar7 = iVar8 + 0x40;
    }
    piVar6[2] = uVar7;
    puVar2 = *piVar6 + iVar8;
    *(puVar2 + 0x2d) = uStack_64;
    *(puVar2 + 1) = 0x40;
    *(puVar2 + 6) = 0x40;
    puVar2[3] = uStack_78;
    puVar2[2] = uStack_80;
    puVar2[4] = arg1;
    *(puVar2 + 5) = arg2;
    *(puVar2 + 0x2c) = arg3 != 0;
    *(puVar2 + 0x2f) = uStack_62;
    *puVar2 = 0x78171b4;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    