void fcn.0780a8a0(int64_t arg1,int64_t arg2)

{
    ulong *puVar1;
    char cVar2;
    int iVar3;
    int iVar4;
    int64_t *piVar5;
    uint64_t uVar6;
    int64_t iVar7;
    int64_t iVar8;
    uint64_t uVar9;
    int *piVar10;
    uint64_t uVar11;
    int *piVar12;
    int *piVar13;
    int *piVar14;
    
    piVar12 = arg1 + 0x2b0;
    iVar8 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar8) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar2 = *(arg1 + 0x268);
    }
    else {
        iVar4 = func_0x07844bc0(0,1,piVar12);
        if (iVar4 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar4 = 0x40;
            do {
                if (*piVar12 == 0) {
                    iVar3 = func_0x07844bc0(0,1,piVar12);
                    if (iVar3 == 0) goto code_r0x0780a98c;
                }
                else {
                    iVar3 = 0;
                }
                iVar4 = iVar4 + -1;
                Yield();
            } while (iVar4 != 0);
            if (iVar3 != 2) goto code_r0x0780a97c;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar12,0x80,2,0,0,0);
code_r0x0780a97c:
                iVar4 = func_0x07844d50(2,piVar12);
            } while (iVar4 != 0);
code_r0x0780a98c:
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
    puVar1[2] = arg1;
    puVar1[3] = arg2 & 0xffffffff;
    *(puVar1 + 1) = 0x30;
    *(puVar1 + 4) = 0x30;
    *puVar1 = 0x7815c08;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    