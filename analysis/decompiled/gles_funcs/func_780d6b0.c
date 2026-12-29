void fcn.0780d6b0(int64_t arg1,int64_t arg2)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    int iVar4;
    int iVar5;
    int64_t *piVar6;
    uint64_t uVar7;
    int64_t iVar8;
    ulong uVar9;
    ulong uVar10;
    ulong uVar11;
    ulong uVar12;
    ulong uVar13;
    ulong uVar14;
    ulong uVar15;
    ulong uVar16;
    ulong uVar17;
    unkbyte5 Stack_c8;
    unkbyte3 Stack_c3;
    ushort uStack_a4;
    uchar uStack_a2;
    int64_t var_8h;
    
    uVar11 = *(arg2 + 0x28);
    uVar9 = *(arg2 + 0x20);
    uVar13 = *(arg2 + 0x30);
    piVar1 = arg1 + 0x2b0;
    uVar17 = *(arg2 + 0x45);
    uVar16 = *(arg2 + 0x3d);
    iVar8 = tpidr_el0;
    Stack_c8 = *(arg2 + 0x38);
    uVar15 = *(arg2 + 8);
    uVar14 = *arg2;
    uVar12 = *(arg2 + 0x18);
    uVar10 = *(arg2 + 0x10);
    Stack_c3 = uVar16;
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
                    if (iVar4 == 0) goto code_r0x0780d7b0;
                }
                else {
                    iVar4 = 0;
                }
                iVar5 = iVar5 + -1;
                Yield();
            } while (iVar5 != 0);
            if (iVar4 != 2) goto code_r0x0780d7a0;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780d7a0:
                iVar5 = func_0x07844d50(2,piVar1);
            } while (iVar5 != 0);
code_r0x0780d7b0:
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
    uVar7 = iVar8 + 0x70;
    if (piVar6[1] < uVar7) {
        piVar6 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar6;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar6;
        iVar8 = piVar6[2];
        uVar7 = iVar8 + 0x70;
    }
    piVar6[2] = uVar7;
    puVar2 = *piVar6 + iVar8;
    puVar2[6] = uVar12;
    puVar2[5] = uVar10;
    puVar2[8] = uVar11;
    puVar2[7] = uVar9;
    *(puVar2 + 0x65) = uStack_a4;
    *(puVar2 + 1) = 0x70;
    *(puVar2 + 0xd) = 0x70;
    puVar2[10] = CONCAT35(Stack_c3,Stack_c8);
    puVar2[9] = uVar13;
    *(puVar2 + 0x5d) = uVar17;
    *(puVar2 + 0x55) = uVar16;
    puVar2[2] = arg1;
    puVar2[4] = uVar15;
    puVar2[3] = uVar14;
    *(puVar2 + 0x67) = uStack_a2;
    *puVar2 = 0x7816448;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    