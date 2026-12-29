void fcn.0780fa94(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    int64_t iVar4;
    uint8_t uVar5;
    uint64_t uVar6;
    uint32_t uVar7;
    int iVar8;
    int iVar9;
    uint64_t uVar10;
    ulong uVar11;
    int64_t *piVar12;
    uint uVar13;
    int64_t iVar14;
    int64_t iVar15;
    uint64_t in_x4;
    int64_t iVar16;
    uint32_t uVar17;
    uint64_t uVar18;
    unkbyte9 Var19;
    int64_t var_bp_18h;
    ushort uStack_114;
    uchar uStack_112;
    uint8_t uStack_a8;
    unkbyte7 Stack_a7;
    uchar uStack_a0;
    unkbyte7 Stack_9f;
    uint64_t uStack_98;
    uint32_t uStack_90;
    uint64_t uStack_88;
    uint64_t uStack_80;
    uint64_t uStack_78;
    unkbyte7 Stack_70;
    uchar uStack_69;
    unkbyte7 Stack_68;
    int64_t var_bp_10h;
    int8_t var_2h;
    
    iVar16 = 0x31e61;
    if (arg2 != 0) {
        iVar16 = arg2;
    }
    iVar14 = arg3;
    iVar15 = arg4;
    uVar10 = func_0x07849790(iVar16);
    if (0xffffffffffffffef < uVar10) {
        uVar11 = func_0x077dde90(&uStack_88);
        uVar13 = iVar14;
        while ((uStack_88 & 1) == 0) {
            func_0x078451e4(uVar11);
            /*_ZdlPv*/operator delete(void*)(uStack_98);
            uVar13 = iVar14;
        }
        /*_ZdlPv*/operator delete(void*)(uStack_78);
        Var19 = func_0x078451e4(uVar11);
        iVar14 = Var19;
        piVar1 = iVar14 + 0x2b0;
        iVar16 = tpidr_el0;
        if (*(iVar14 + 0x2b8) == iVar16) {
            *(iVar14 + 0x2c4) = *(iVar14 + 0x2c4) + 1;
            cVar3 = *(iVar14 + 0x268);
        }
        else {
            iVar9 = func_0x07844bc0(0,1,piVar1);
            if (iVar9 != 0) {
                func_0x07844ea0(1,iVar14 + 0x2c0);
                iVar9 = 0x40;
                do {
                    if (*piVar1 == 0) {
                        iVar8 = func_0x07844bc0(0,1,piVar1);
                        if (iVar8 == 0) goto code_r0x0780ffac;
                    }
                    else {
                        iVar8 = 0;
                    }
                    iVar9 = iVar9 + -1;
                    Yield();
                } while (iVar9 != 0);
                if (iVar8 != 2) goto code_r0x0780ff9c;
                do {
                    /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780ff9c:
                    iVar9 = func_0x07844d50(2,piVar1);
                } while (iVar9 != 0);
code_r0x0780ffac:
                func_0x07844ea0(0xffffffff,iVar14 + 0x2c0);
            }
            *(iVar14 + 0x2b8) = iVar16;
            *(iVar14 + 0x2c4) = 1;
            cVar3 = *(iVar14 + 0x268);
        }
        if (cVar3 != '\0') {
            func_0x078139e8(iVar14 + 0x268);
        }
        piVar12 = *(iVar14 + 0x2d0);
        iVar4 = (in_x4 & 0xffffffff) * 0x10;
        iVar16 = piVar12[2];
        uVar10 = iVar4 + 0x30;
        uVar18 = iVar16 + uVar10;
        if (piVar12[1] < uVar18) {
            uVar18 = uVar10;
            if (uVar10 < 0x100001) {
                uVar18 = 0x100000;
            }
            piVar12 = func_0x07812908(iVar14 + 0x268,uVar18);
            *(*(iVar14 + 0x2d0) + 0x30) = piVar12;
            *(*(iVar14 + 0x2d0) + 0x28) = 1;
            *(iVar14 + 0x2d0) = piVar12;
            iVar16 = piVar12[2];
            uVar18 = iVar16 + uVar10;
        }
        piVar12[2] = uVar18;
        puVar2 = *piVar12 + iVar16;
        *(puVar2 + 0x19) = uStack_114;
        *(puVar2 + 5) = 0x30;
        *(puVar2 + 2) = Var19;
        *(puVar2 + 0x1b) = uStack_112;
        *(puVar2 + 0x1c) = uVar13;
        *(puVar2 + 4) = in_x4;
        *(puVar2 + 1) = uVar10;
        *puVar2 = 0x7816b84;
        if (in_x4 != 0) {
            