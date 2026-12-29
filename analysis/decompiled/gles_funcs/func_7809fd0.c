void fcn.07809fd0(float arg7,int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6)

{
    ulong *puVar1;
    uint32_t uVar2;
    int *piVar3;
    char cVar4;
    bool bVar5;
    uint32_t uVar6;
    bool bVar7;
    int iVar8;
    int iVar9;
    ulong *puVar10;
    int64_t *piVar11;
    uint uVar12;
    int64_t iVar13;
    ulong *puVar14;
    int64_t iVar15;
    uint64_t uVar16;
    int *piVar17;
    ulong *puVar18;
    ulong *puVar19;
    uint32_t uVar20;
    uint64_t uVar21;
    ulong *puVar22;
    uint64_t uVar23;
    uint32_t uVar24;
    uint uVar25;
    ulong uVar26;
    ulong uVar27;
    ulong uVar28;
    ulong uVar29;
    ulong uStack_a0;
    uint64_t uStack_98;
    ushort uStack_84;
    uchar uStack_82;
    ulong uStack_80;
    uint64_t uStack_78;
    int8_t var_22h;
    int64_t var_bp_20h;
    int64_t var_bp_18h;
    int64_t var_8h;
    
    uVar6 = arg2;
    uVar12 = arg4;
    uStack_a0 = 0;
    uStack_98 = 0;
    if (arg3 != 0) {
        uStack_98 = *(arg3 + 8);
        uStack_a0 = *arg3;
    }
    cVar4 = *(arg1 + 0x8c);
    bVar7 = arg5 != 0;
    bVar5 = 0 < arg6;
    uVar2 = 0;
    if (bVar7 && bVar5) {
        uVar2 = arg6;
    }
    if (cVar4 == '\0') {
        puVar10 = NULL;
    }
    else {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        func_0x07815504(arg1 + 0xb8);
        uVar21 = 0;
        piVar17 = arg1 + 0x168;
        uVar25 = 1;
        if (bVar7 && bVar5) {
            uVar25 = 2;
        }
        *(arg1 + 0x208) = *(arg1 + 0x200);
        do {
            uVar24 = 2;
            if (uVar21 != 4) {
                uVar24 = 4;
            }
            if (uVar21 < 4) {
                uVar24 = 1;
            }
            if ((uVar24 & uVar6) != 0) {
                piVar3 = piVar17;
                if (3 < uVar21) {
                    piVar3 = arg1 + 0x198;
                }
                if (*piVar3 != 0) {
                    uVar20 = uVar21;
                    uVar24 = 1 << (uVar20 & 0x1f);
                    if ((*(arg1 + 0x1a8) & uVar24) == 0) {
                        *(arg1 + 0x1a8) = *(arg1 + 0x1a8) | uVar24;
                        uVar24 = uVar20;
                        if (3 < uVar20) {
                            uVar24 = 4;
                        }
                        iVar15 = arg1 + uVar24 * 0xc;
                        uStack_80 = *(iVar15 + 0x168);
                        uStack_78 = CONCAT14(3 < uVar21,*(iVar15 + 0x170));
                        iVar9 = 0;
                        if (3 < uVar21) {
                            iVar9 = uVar20 - 3;
                        }
                        func_0x07814aa0(arg1 + 0xb8,&uStack_80,iVar9,uVar25,uVar21 & 0xffffffff,arg1 + 0x200);
                    }
                }
            }
            uVar21 = uVar21 + 1;
            piVar17 = piVar17 + 3;
        } while (uVar21 != 6);
        if (*(arg1 + 0x1a6) != '\0' || bVar7 && bVar5) {
            puVar10 = NULL;
        }
        else {
            puVar10 = /*_Znwm*/operator new(unsigned long)(0x10);
            uVar26 = *0x24a40;
            puVar22 = *(arg1 + 0x1c0);
            puVar18 = *(arg1 + 0x1c8);
            puVar10[1] = *0x24a48;
            *puVar10 = uVar26;
            if (puVar22 < puVar18) {
                puVar18 = puVar22 + 5;
                *puVar22 = puVar10;
                *(puVar22 + 1) = uVar6;
                *(puVar22 + 0x14) = uStack_98;
                *(puVar22 + 0xc) = uStack_a0;
                *(puVar22 + 0x1c) = arg7;
                *(puVar22 + 4) = uVar12;
            }
            else {
                puVar19 = *(arg1 + 0x1b8);
                iVar15 = puVar22 - puVar19 >> 3;
                uVar21 = iVar15 * -0x3333333333333333 + 1;
                if (0x666666666666666 < uVar21) {
                    func_0x07792048();
code_r0x0780a354:
                    func_0x07791748();
                    goto code_r0x0784acc0;
                }
                iVar13 = puVar18 - puVar19 >> 3;
                uVar16 = iVar13 * -0x6666666666666666;
                if (uVar16 <= uVar21) {
                    uVar16 = uVar21;
                }
                if (0x333333333333332 < iVar13 * -0x3333333333333333) {
                    uVar16 = 0x666666666666666;
                }
                if (uVar16 == 0) {
                    iVar13 = 0;
                }
                else {
                    if (0x666666666666666 < uVar16) goto code_r0x0780a354;
                    iVar13 = /*_Znwm*/operator new(unsigned long)(uVar16 * 0x28);
                }
                puVar14 = iVar13 + iVar15 * 8;
                puVar18 = puVar14 + 5;
                *puVar14 = puVar10;
                *(puVar14 + 1) = uVar6;
                *(puVar14 + 0x14) = uStack_98;
                *(puVar14 + 0xc) = uStack_a0;
                *(puVar14 + 0x1c) = arg7;
                *(puVar14 + 4) = uVar12;
                if (puVar22 != puVar19) {
                    do {
                        puVar1 = puVar22 + -1;
                        uVar27 = puVar22[-2];
                        uVar26 = puVar22[-3];
                        uVar29 = puVar22[-4];
                        uVar28 = puVar22[-5];
                        puVar22 = puVar22 + -5;
                        *(puVar14 + -1) = *puVar1;
                        puVar14[-2] = uVar27;
                        puVar14[-3] = uVar26;
                        puVar14[-4] = uVar29;
                        puVar14[-5] = uVar28;
                        puVar14 = puVar14 + -5;
                    } while (puVar22 != puVar19);
                    puVar22 = *(arg1 + 0x1b8);
                }
                *(arg1 + 0x1b8) = puVar14;
                *(arg1 + 0x1c0) = puVar18;
                *(arg1 + 0x1c8) = iVar13 + uVar16 * 0x28;
                if (puVar22 != NULL) {
                    /*_ZdlPv*/operator delete(void*)(puVar22);
                }
            }
            *(arg1 + 0x1c0) = puVar18;
        }
        func_0x07815610(arg1);
    }
    piVar17 = arg1 + 0x2b0;
    iVar15 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar15) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
    }
    else {
        iVar9 = func_0x07844bc0(0,1,piVar17);
        if (iVar9 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar9 = 0x40;
            do {
                if (*piVar17 == 0) {
                    iVar8 = func_0x07844bc0(0,1,piVar17);
                    if (iVar8 == 0) goto code_r0x0780a3b0;
                }
                else {
                    iVar8 = 0;
                }
                iVar9 = iVar9 + -1;
                Yield();
            } while (iVar9 != 0);
            if (iVar8 != 2) goto code_r0x0780a37c;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar17,0x80,2,0,0,0);
code_r0x0780a37c:
                iVar9 = func_0x07844d50(2,piVar17);
            } while (iVar9 != 0);
code_r0x0780a3b0:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar15;
        *(arg1 + 0x2c4) = 1;
    }
    if (*(arg1 + 0x268) != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar11 = *(arg1 + 0x2d0);
    uVar23 = -(uVar2 >> 0x1f) & 0xfffffff000000000 | uVar2 << 4;
    iVar15 = piVar11[2];
    uVar21 = uVar23 + 0x50;
    uStack_78 = uStack_98;
    uStack_80 = uStack_a0;
    uVar16 = iVar15 + uVar21;
    if (piVar11[1] < uVar16) {
        uVar16 = uVar21;
        if (uVar21 < 0x100001) {
            uVar16 = 0x100000;
        }
        piVar11 = func_0x07812908(arg1 + 0x268,uVar16);
        *(*(arg1 + 0x2d0) + 0x30) = piVar11;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar11;
        iVar15 = piVar11[2];
        uVar16 = iVar15 + uVar21;
    }
    piVar11[2] = uVar16;
    puVar22 = *piVar11 + iVar15;
    *(puVar22 + 0x39) = uStack_84;
    *(puVar22 + 7) = arg3 != 0;
    *(puVar22 + 8) = uVar12;
    *(puVar22 + 0x44) = uVar2;
    *(puVar22 + 9) = 0x50;
    *puVar22 = 0x78159f8;
    *(puVar22 + 2) = uVar6;
    puVar22[3] = puVar10;
    puVar22[4] = arg1;
    puVar22[6] = uStack_78;
    puVar22[5] = uStack_80;
    *(puVar22 + 0x3b) = uStack_82;
    *(puVar22 + 0x3c) = arg7;
    *(puVar22 + 1) = uVar21;
    if (bVar7 && bVar5) {
        