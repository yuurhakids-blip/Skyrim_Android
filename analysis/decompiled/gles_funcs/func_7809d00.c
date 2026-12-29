void fcn.07809d00(int64_t arg1,int64_t arg2,int64_t arg3)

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
    ulong uStack_110;
    ulong uStack_108;
    ulong uStack_100;
    ulong uStack_f8;
    ulong uStack_f0;
    ulong uStack_e8;
    ulong uStack_e0;
    ulong uStack_d8;
    ulong uStack_d0;
    ulong uStack_c8;
    ulong uStack_c0;
    ulong uStack_b8;
    
    uStack_108 = 0;
    uStack_110 = 0;
    uStack_f8 = 0;
    uStack_100 = 0;
    uStack_e8 = 0;
    uStack_f0 = 0;
    uStack_d8 = 0;
    uStack_e0 = 0;
    uStack_c8 = 0;
    uStack_d0 = 0;
    uStack_b8 = 0;
    uStack_c0 = 0;
    if (arg3 != 0) {
        uStack_e8 = *(arg3 + 0x28);
        uStack_f0 = *(arg3 + 0x20);
        uStack_d8 = *(arg3 + 0x38);
        uStack_e0 = *(arg3 + 0x30);
        uStack_c8 = *(arg3 + 0x48);
        uStack_d0 = *(arg3 + 0x40);
        uStack_b8 = *(arg3 + 0x58);
        uStack_c0 = *(arg3 + 0x50);
        uStack_108 = *(arg3 + 8);
        uStack_110 = *arg3;
        uStack_f8 = *(arg3 + 0x18);
        uStack_100 = *(arg3 + 0x10);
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
                    if (iVar4 == 0) goto code_r0x07809e1c;
                }
                else {
                    iVar4 = 0;
                }
                iVar5 = iVar5 + -1;
                Yield();
            } while (iVar5 != 0);
            if (iVar4 != 2) goto code_r0x07809e0c;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x07809e0c:
                iVar5 = func_0x07844d50(2,piVar1);
            } while (iVar5 != 0);
code_r0x07809e1c:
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
    uVar7 = iVar8 + 0x90;
    if (piVar6[1] < uVar7) {
        piVar6 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar6;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar6;
        iVar8 = piVar6[2];
        uVar7 = iVar8 + 0x90;
    }
    piVar6[2] = uVar7;
    puVar2 = *piVar6 + iVar8;
    *(puVar2 + 0x44) = uStack_e8;
    *(puVar2 + 0x3c) = uStack_f0;
    *(puVar2 + 0x54) = uStack_d8;
    *(puVar2 + 0x4c) = uStack_e0;
    *(puVar2 + 1) = 0x90;
    *(puVar2 + 0x10) = 0x90;
    *(puVar2 + 100) = uStack_c8;
    *(puVar2 + 0x5c) = uStack_d0;
    *(puVar2 + 0x74) = uStack_b8;
    *(puVar2 + 0x6c) = uStack_c0;
    puVar2[2] = arg1;
    *(puVar2 + 3) = arg2;
    *(puVar2 + 0x24) = uStack_108;
    *(puVar2 + 0x1c) = uStack_110;
    *(puVar2 + 0x34) = uStack_f8;
    *(puVar2 + 0x2c) = uStack_100;
    *puVar2 = 0x78154e4;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    