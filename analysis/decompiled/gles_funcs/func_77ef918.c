uint64_t fcn.077ef918(int64_t arg1,int64_t arg2,int64_t arg3)

{
    ulong *puVar1;
    int64_t iVar2;
    uint32_t uVar3;
    uint64_t uVar4;
    int64_t iVar5;
    int64_t iVar6;
    int64_t iVar7;
    int64_t iVar8;
    ulong uVar9;
    int64_t iVar10;
    int iVar11;
    uint64_t uVar12;
    uint64_t uVar13;
    uint32_t *puVar14;
    int64_t extraout_x8;
    int *piVar15;
    int64_t *extraout_x10;
    int64_t iVar16;
    int64_t iVar17;
    uint64_t uVar18;
    int *piVar19;
    int64_t *piVar20;
    int *piVar21;
    int64_t *piVar22;
    int64_t iVar23;
    int *piVar24;
    int64_t *piVar25;
    uchar auVar26 [16];
    uchar auVar27 [12];
    int64_t var_20h;
    int64_t var_18h;
    int64_t var_10h;
    int32_t var_8h;
    int64_t iStack_a0;
    int64_t iStack_98;
    int64_t iStack_90;
    int iStack_88;
    int64_t iStack_80;
    int64_t iStack_78;
    int64_t iStack_70;
    int iStack_68;
    int64_t var_20h_2;
    
    iStack_80 = 0;
    iStack_78 = 0;
    iStack_68 = 0;
    iStack_70 = 0;
    func_0x077fd670(&iStack_80,arg2,arg2 + arg3 * 8,arg3);
    iVar6 = iStack_70;
    iVar5 = iStack_78;
    iVar10 = iStack_80;
    iStack_78 = 0;
    iStack_70 = 0;
    iStack_80 = 0;
    iVar11 = *(arg1 + 0x318) + 1;
    iStack_a0 = iVar10;
    iStack_98 = iVar5;
    *(arg1 + 0x318) = iVar11;
    iStack_90 = iVar6;
    iStack_88 = iVar11;
    iStack_68 = iVar11;
    iVar7 = func_0x000484ad(0x79f6388,*0x79f6388);
    iVar23 = tpidr_el0;
    uVar3 = *(iVar23 + iVar7);
    uVar18 = uVar3;
    if (uVar3 == 0) {
        if (*(arg1 + 0xda0) == '\0') {
            if (*(arg1 + 0xd70) != *(arg1 + 0xd78)) {
                puVar14 = *(arg1 + 0xd78) + -4;
                uVar3 = *puVar14;
                *(arg1 + 0xd78) = puVar14;
                piVar22 = *(arg1 + 0xd58) + uVar3 * 0x20;
                if (*piVar22 != 0) {
                    piVar22[1] = *piVar22;
                    /*_ZdlPv*/operator delete(void*)();
                    *piVar22 = 0;
                    piVar22[1] = 0;
                    piVar22[2] = 0;
                }
                *piVar22 = iVar10;
                piVar22[1] = iVar5;
                uVar18 = uVar3 + 1;
                piVar22[2] = iVar6;
                *(piVar22 + 3) = iVar11;
                goto code_r0x077efbe4;
            }
            func_0x077fd7a0(extraout_x10,&iStack_a0);
            uVar18 = *(arg1 + 0xd60) - *(arg1 + 0xd58) >> 5;
        }
        else {
            func_0x077fd7a0(arg1 + 0xd88,&iStack_a0);
            uVar18 = (*(arg1 + 0xd90) - *(arg1 + 0xd88) >> 5) + 0x3fffffff;
        }
        if (iStack_a0 != 0) {
            /*_ZdlPv*/operator delete(void*)();
        }
    }
    else {
        *(iVar23 + iVar7) = 0;
        piVar22 = *(arg1 + 0xd60);
        piVar25 = *(arg1 + 0xd58);
        *(arg1 + 0xda0) = 1;
        uVar12 = piVar22 - piVar25 >> 5;
        uVar4 = uVar18 - uVar12;
        if (uVar12 <= uVar18 && uVar4 != 0) {
            if (*(arg1 + 0xd68) - piVar22 >> 5 < uVar4) {
                uVar13 = *(arg1 + 0xd68) - piVar25;
                uVar12 = uVar13 >> 4;
                if (uVar12 <= uVar18) {
                    uVar12 = uVar18;
                }
                if (0x7fffffffffffffdf < uVar13) {
                    uVar12 = 0x7ffffffffffffff;
                }
                if (uVar12 >> 0x3b != 0) {
                    uVar9 = func_0x07791748();
                    iVar23 = iStack_a0;
                    if (iStack_a0 != 0) goto code_r0x077efc60;
                    while (iStack_80 == 0) {
                        func_0x078451e4(uVar9);
                        iVar23 = extraout_x8;
code_r0x077efc60:
                        /*_ZdlPv*/operator delete(void*)(iVar23);
                    }
                    iStack_78 = iStack_80;
                    /*_ZdlPv*/operator delete(void*)();
                    auVar26 = func_0x078451e4(uVar9);
                    uVar18 = auVar26._0_8_;
                    iVar11 = auVar26._8_4_;
                    uVar3 = iVar11 + 0xc0000000;
                    if (uVar3 < 0xbfffffff) {
                        if (*(uVar18 + 0xd90) - *(uVar18 + 0xd88) >> 5 <= uVar3) goto code_r0x077efe10;
                        iVar23 = *(uVar18 + 0xd88) + uVar3 * 0x20;
                    }
                    else {
                        if ((iVar11 == 0) || (*(uVar18 + 0xd60) - *(uVar18 + 0xd58) >> 5 < (auVar26._8_8_ & 0xffffffff))
                           ) goto code_r0x077efe10;
                        iVar23 = *(uVar18 + 0xd58) + (iVar11 - 1) * 0x20;
                    }
                    if ((((iVar23 != 0) && (iVar11 != 0)) && (*(uVar18 + 0xda0) == '\0')) &&
                       ((auVar26._8_8_ & 0xffffffff) <= *(uVar18 + 0xd60) - *(uVar18 + 0xd58) >> 5)) {
                        piVar19 = *(uVar18 + 0xd78);
                        if (piVar19 < *(uVar18 + 0xd80)) {
                            piVar24 = piVar19 + 1;
                            *piVar19 = iVar11 + -1;
                        }
                        else {
                            puVar1 = uVar18 + 0xd70;
                            piVar21 = *puVar1;
                            iVar23 = piVar19 - piVar21 >> 2;
                            uVar4 = iVar23 + 1;
                            if (uVar4 >> 0x3e != 0) {
                                func_0x07792048(puVar1);
code_r0x077efe40:
                                auVar27 = func_0x07791748();
                                *(auVar27._0_8_ + 0xdf8) = auVar27._8_4_;
                                return auVar27._0_8_;
                            }
                            uVar13 = *(uVar18 + 0xd80) - piVar21;
                            uVar12 = uVar13 >> 1;
                            if (uVar12 <= uVar4) {
                                uVar12 = uVar4;
                            }
                            if (0x7ffffffffffffffb < uVar13) {
                                uVar12 = 0x3fffffffffffffff;
                            }
                            if (uVar12 == 0) {
                                iVar10 = 0;
                            }
                            else {
                                if (uVar12 >> 0x3e != 0) goto code_r0x077efe40;
                                iVar10 = /*_Znwm*/operator new(unsigned long)(uVar12 << 2);
                            }
                            piVar15 = iVar10 + iVar23 * 4;
                            piVar24 = piVar15 + 1;
                            *piVar15 = iVar11 + -1;
                            if (piVar19 != piVar21) {
                                do {
                                    piVar19 = piVar19 + -1;
                                    piVar15 = piVar15 + -1;
                                    *piVar15 = *piVar19;
                                } while (piVar19 != piVar21);
                                piVar19 = *puVar1;
                            }
                            *(uVar18 + 0xd70) = piVar15;
                            *(uVar18 + 0xd78) = piVar24;
                            *(uVar18 + 0xd80) = iVar10 + uVar12 * 4;
                            if (piVar19 != NULL) {
                                /*_ZdlPv*/operator delete(void*)(piVar19);
                            }
                        }
                        *(uVar18 + 0xd78) = piVar24;
                    }
code_r0x077efe10:
                    if (*(uVar18 + 0xdf8) == iVar11) {
                        *(uVar18 + 0xdf8) = 0;
                    }
                    return uVar18;
                }
                iVar8 = /*_Znwm*/operator new(unsigned long)(uVar12 << 5);
                iVar23 = iVar8 + (piVar22 - piVar25);
                iVar7 = iVar23;
                if ((uVar4 & 0x7ffffffffffffff) != 0) {
                    func_0x078497a0(iVar23,0,uVar4 * 0x20);
                    iVar7 = iVar23 + uVar4 * 0x20;
                }
                iVar8 = iVar8 + uVar12 * 0x20;
                if (piVar22 == piVar25) {
                    *(arg1 + 0xd58) = iVar23;
                    *(arg1 + 0xd60) = iVar7;
                    *(arg1 + 0xd68) = iVar8;
                }
                else {
                    iVar16 = 0;
                    do {
                        iVar2 = iVar23 + iVar16;
                        iVar17 = iVar16 + -0x20;
                        *(iVar2 + -0x20) = *(piVar22 + iVar16 + -0x20);
                        *(iVar2 + -0x18) = *(piVar22 + iVar16 + -0x18);
                        *(iVar2 + -0x10) = *(piVar22 + iVar16 + -0x10);
                        *(piVar22 + iVar16 + -0x20) = 0;
                        *(piVar22 + iVar16 + -0x18) = 0;
                        *(piVar22 + iVar16 + -0x10) = 0;
                        *(iVar2 + -8) = *(piVar22 + iVar16 + -8);
                        iVar16 = iVar17;
                    } while (piVar22 + iVar17 != piVar25);
                    piVar22 = *(arg1 + 0xd58);
                    piVar25 = *(arg1 + 0xd60);
                    *(arg1 + 0xd58) = iVar23 + iVar17;
                    *(arg1 + 0xd60) = iVar7;
                    *(arg1 + 0xd68) = iVar8;
                    if (piVar25 != piVar22) {
                        do {
                            piVar20 = piVar25 + -4;
                            if (*piVar20 != 0) {
                                piVar25[-3] = *piVar20;
                                /*_ZdlPv*/operator delete(void*)();
                            }
                            piVar25 = piVar20;
                        } while (piVar20 != piVar22);
                    }
                }
                if (piVar22 != NULL) {
                    /*_ZdlPv*/operator delete(void*)(piVar22);
                }
            }
            else {
                if ((uVar4 & 0x7ffffffffffffff) != 0) {
                    func_0x078497a0(piVar22,0,uVar4 * 0x20);
                    piVar22 = piVar22 + uVar4 * 4;
                }
                *(arg1 + 0xd60) = piVar22;
            }
        }
        piVar22 = *extraout_x10 + (uVar3 - 1) * 0x20;
        if (*piVar22 != 0) {
            piVar22[1] = *piVar22;
            /*_ZdlPv*/operator delete(void*)();
            *piVar22 = 0;
            piVar22[1] = 0;
            piVar22[2] = 0;
        }
        *piVar22 = iVar10;
        piVar22[1] = iVar5;
        piVar22[2] = iVar6;
        *(piVar22 + 3) = iVar11;
    }
code_r0x077efbe4:
    if (iStack_80 != 0) {
        iStack_78 = iStack_80;
        /*_ZdlPv*/operator delete(void*)();
    }
    return uVar18 & 0xffffffff;
}

| ?== x86 `e asm.arch`  strcmp two strings


uint64_t 