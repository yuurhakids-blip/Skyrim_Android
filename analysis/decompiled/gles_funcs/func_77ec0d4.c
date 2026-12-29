uint64_t fcn.077ec0d4(int64_t arg1,int64_t arg2)

{
    uint *puVar1;
    uint uVar2;
    uint8_t uVar3;
    uint64_t uVar4;
    uint64_t uVar5;
    int iVar6;
    uint32_t uVar7;
    uint64_t in_x2;
    uint32_t uVar8;
    ulong in_x3;
    uint32_t uVar9;
    uint64_t in_x4;
    uint32_t in_w5;
    uint uVar10;
    ulong *puVar11;
    int64_t iVar12;
    uint64_t uVar13;
    ulong *puVar14;
    ulong uVar15;
    uint *puVar16;
    int *piVar17;
    ulong *puVar18;
    uint64_t uVar19;
    ulong *puVar20;
    uint64_t uVar21;
    uint64_t uVar22;
    int *piVar23;
    uint *puVar24;
    uint *puVar25;
    int *piVar26;
    int64_t iVar27;
    int *piVar28;
    ulong uVar29;
    uint *puVar30;
    ulong uVar31;
    uchar auVar32 [12];
    uchar auVar33 [16];
    int32_t var_ch;
    int64_t var_bp_8h;
    int64_t iStack_58;
    int32_t var_ch_2;
    
    iVar6 = arg2;
    uVar9 = iVar6 + 0xc0000000;
    if (uVar9 < 0xbfffffff) {
        if (*(arg1 + 0xd40) - *(arg1 + 0xd38) >> 6 <= uVar9) {
            return arg1;
        }
        puVar1 = *(arg1 + 0xd38) + uVar9 * 0x40;
    }
    else {
        if (iVar6 == 0) {
            return arg1;
        }
        if (*(arg1 + 0xd10) - *(arg1 + 0xd08) >> 6 < (arg2 & 0xffffffffU)) {
            return arg1;
        }
        puVar1 = *(arg1 + 0xd08) + (iVar6 - 1) * 0x40;
    }
    if (puVar1 == NULL) {
        return arg1;
    }
    if (*(puVar1 + 10) == '\0') {
        return arg1;
    }
    if (*(puVar1 + 0xe) == '\0') {
        uVar10 = *puVar1;
    }
    else {
        uVar10 = puVar1[0xc];
        *(puVar1 + 0xe) = 0;
        puVar1[0xd] = 0;
        *puVar1 = uVar10;
    }
    iStack_58 = arg1;
    func_0x077fba5c(&iStack_58,uVar10);
    puVar24 = *(puVar1 + 4);
    puVar25 = *(puVar1 + 6);
    if (puVar24 != puVar25) {
        do {
            puVar30 = puVar24 + 6;
            func_0x077fba5c(&iStack_58,*puVar24);
            /*glDeleteBuffers*/glDeleteBuffers(1,puVar24);
            puVar24 = puVar30;
        } while (puVar30 != puVar25);
        puVar24 = *(puVar1 + 4);
    }
    *(puVar1 + 6) = puVar24;
    uVar4 = /*glDeleteBuffers*/glDeleteBuffers(1,puVar1);
    *(puVar1 + 10) = 0;
    *puVar1 = 0;
    if (((iVar6 == 0) || (*(arg1 + 0xd50) != '\0')) || (*(arg1 + 0xd10) - *(arg1 + 0xd08) >> 6 < (arg2 & 0xffffffffU)))
    goto code_r0x077ec2d8;
    piVar23 = *(arg1 + 0xd28);
    if (piVar23 < *(arg1 + 0xd30)) {
        piVar28 = piVar23 + 1;
        *piVar23 = iVar6 + -1;
    }
    else {
        puVar20 = arg1 + 0xd20;
        piVar26 = *puVar20;
        iVar27 = piVar23 - piVar26 >> 2;
        uVar4 = iVar27 + 1;
        if (uVar4 >> 0x3e != 0) {
            func_0x07792048(puVar20);
code_r0x077ec46c:
            auVar32 = func_0x07791748();
            uVar7 = auVar32._8_4_;
            uVar4 = auVar32._0_8_;
            uVar9 = uVar7 + 0xc0000000;
            if (uVar9 < 0xbfffffff) {
                if (*(uVar4 + 0xd40) - *(uVar4 + 0xd38) >> 6 <= uVar9) {
                    return uVar4;
                }
                puVar1 = *(uVar4 + 0xd38) + uVar9 * 0x40;
            }
            else {
                if (uVar7 == 0) {
                    return uVar4;
                }
                if (*(uVar4 + 0xd10) - *(uVar4 + 0xd08) >> 6 < uVar7) {
                    return uVar4;
                }
                puVar1 = *(uVar4 + 0xd08) + (uVar7 - 1) * 0x40;
            }
            if (puVar1 == NULL) {
                return uVar4;
            }
            if (*(puVar1 + 10) == '\0') {
                return uVar4;
            }
            uVar9 = in_x4;
            if (uVar9 == 0) {
                return uVar4;
            }
            if (puVar1[1] < uVar9 + in_x2) {
                return uVar4;
            }
            uVar13 = in_x4 & 0xffffffff;
            uVar19 = in_x2 & 0xffffffff;
            if (*(puVar1 + 10) != 0) {
                if ((in_w5 & 1) != 0) {
                    *(uVar4 + 0x204) = *(uVar4 + 0x204) + 1;
                    uVar5 = func_0x077fbd10(uVar4,puVar1);
                    in_x2 = uVar19;
                    in_x4 = uVar13;
                    if ((uVar5 & 1) == 0) {
                        if (*(puVar1 + 4) == *(puVar1 + 6)) {
                            /*glFinish*/glFinish();
                        }
                        else {
                            uVar13 = *(*(puVar1 + 4) + 8);
                            if (*(uVar4 + 0x2e0) < uVar13) {
                                puVar20 = *(uVar4 + 0x308);
                                do {
                                    if (*(uVar4 + 0x300) == puVar20) {
                                        /*glFinish*/glFinish();
                                        break;
                                    }
                                    /*glClientWaitSync*/glClientWaitSync((*(uVar4 + 0x300))[1],1,1000000000);
                                    *(uVar4 + 0x2e0) = **(uVar4 + 0x300);
                                    /*glDeleteSync*/glDeleteSync((*(uVar4 + 0x300))[1]);
                                    puVar18 = *(uVar4 + 0x300);
                                    puVar11 = *(uVar4 + 0x308);
                                    puVar14 = puVar18 + 2;
                                    puVar20 = puVar18;
                                    if (puVar14 != puVar11) {
                                        uVar5 = puVar11 + (-0x20 - puVar18);
                                        if (((0x20f < uVar5) &&
                                            (uVar21 = uVar5 & 0xfffffffffffffff0, puVar18 + 3 <= puVar18 + 3 + uVar21))
                                           && ((puVar18 + 1 <= puVar18 + 1 + uVar21 &&
                                               ((puVar18 <= puVar18 + uVar21 && (puVar14 <= puVar14 + uVar21)))))) {
                                            uVar5 = (uVar5 >> 4) + 1;
                                            uVar22 = uVar5 & 0x1ffffffffffffffc;
                                            puVar20 = puVar18 + uVar22 * 2;
                                            puVar14 = puVar14 + uVar22 * 2;
                                            puVar18 = puVar18 + 4;
                                            uVar21 = uVar22;
                                            do {
                                                uVar21 = uVar21 - 4;
                                                puVar18[-4] = puVar18[-2];
                                                puVar18[-3] = puVar18[-1];
                                                puVar18[-2] = *puVar18;
                                                puVar18[-1] = puVar18[1];
                                                *puVar18 = puVar18[2];
                                                puVar18[1] = puVar18[3];
                                                puVar18[2] = puVar18[4];
                                                puVar18[3] = puVar18[5];
                                                puVar18 = puVar18 + 8;
                                            } while (uVar21 != 0);
                                            if (uVar5 == uVar22) goto code_r0x077ec5ac;
                                        }
                                        do {
                                            *puVar20 = *puVar14;
                                            puVar18 = puVar14 + 1;
                                            puVar14 = puVar14 + 2;
                                            puVar20[1] = *puVar18;
                                            puVar20 = puVar20 + 2;
                                        } while (puVar14 != puVar11);
                                    }
code_r0x077ec5ac:
                                    *(uVar4 + 0x308) = puVar20;
                                } while (*(uVar4 + 0x2e0) < uVar13);
                            }
                            puVar24 = *(puVar1 + 4);
                            uVar10 = *puVar24;
                            uVar15 = *(puVar24 + 4);
                            iVar27 = *(puVar1 + 6) - (puVar24 + 6);
                            if (iVar27 != 0) {
                                func_0x078495d0(puVar24,puVar24 + 6,iVar27);
                            }
                            puVar24 = puVar24 + iVar27;
                            uVar31 = *(puVar1 + 10);
                            *(puVar1 + 6) = puVar24;
                            uVar2 = *puVar1;
                            uVar29 = *(uVar4 + 0x2d8);
                            if (puVar24 < *(puVar1 + 8)) {
                                *puVar24 = uVar2;
                                *(puVar24 + 2) = uVar29;
                                *(puVar24 + 4) = uVar31;
                                puVar30 = puVar24 + 6;
                            }
                            else {
                                puVar25 = *(puVar1 + 4);
                                iVar27 = puVar24 - puVar25 >> 3;
                                uVar13 = iVar27 * -0x5555555555555555 + 1;
                                if (0xaaaaaaaaaaaaaaa < uVar13) {
                                    func_0x07792048();
code_r0x077ec9f0:
                                    uVar8 = in_x3;
                                    auVar33 = func_0x07791748();
                                    iVar27 = auVar33._0_8_;
                                    uVar7 = auVar33._8_4_;
                                    uVar9 = uVar7 - 1 & 0xff;
                                    if ((0x1b < uVar9) || ((uVar19 & 1) == 0)) {
                                        return uVar9 < 0x1c;
                                    }
                                    if ((uVar8 & 0xff) == 2) {
                                        return 0;
                                    }
                                    uVar4 = func_0x07817288(auVar33._8_8_ & 0xffffffff);
                                    if ((uVar4 & 1) == 0) {
                                        if (0x18 < (uVar7 & 0xff)) {
                                            return 1;
                                        }
                                        uVar9 = 1 << (uVar7 & 0x1f);
                                        if ((uVar9 & 0x1800e00) == 0) {
                                            if ((uVar9 & 0x38000) == 0) {
                                                if ((1 << (uVar7 & 0x1f) & 0x1c0000U) == 0) {
                                                    return 1;
                                                }
                                                uVar3 = *(iVar27 + 0x46fe);
                                            }
                                            else {
                                                uVar3 = *(iVar27 + 0x46fe) | *(iVar27 + 0x46ff);
                                            }
                                            return uVar3 != 0;
                                        }
                                    }
                                    return 0;
                                }
                                iVar12 = *(puVar1 + 8) - puVar25 >> 3;
                                uVar5 = iVar12 * 0x5555555555555556;
                                if (uVar5 <= uVar13) {
                                    uVar5 = uVar13;
                                }
                                if (0x555555555555554 < iVar12 * -0x5555555555555555) {
                                    uVar5 = 0xaaaaaaaaaaaaaaa;
                                }
                                if (uVar5 == 0) {
                                    iVar12 = 0;
                                }
                                else {
                                    if (0xaaaaaaaaaaaaaaa < uVar5) goto code_r0x077ec9f0;
                                    iVar12 = /*_Znwm*/operator new(unsigned long)(uVar5 * 0x18);
                                }
                                puVar16 = iVar12 + iVar27 * 8;
                                *(puVar16 + 2) = uVar29;
                                *(puVar16 + 4) = uVar31;
                                puVar30 = puVar16 + 6;
                                *puVar16 = uVar2;
                                if (puVar24 != puVar25) {
                                    do {
                                        puVar20 = puVar24 + -2;
                                        uVar29 = *(puVar24 + -4);
                                        uVar31 = *(puVar24 + -6);
                                        puVar24 = puVar24 + -6;
                                        *(puVar16 + -2) = *puVar20;
                                        *(puVar16 + -4) = uVar29;
                                        *(puVar16 + -6) = uVar31;
                                        puVar16 = puVar16 + -6;
                                    } while (puVar24 != puVar25);
                                    puVar24 = *(puVar1 + 4);
                                }
                                *(puVar1 + 4) = puVar16;
                                *(puVar1 + 6) = puVar30;
                                *(puVar1 + 8) = iVar12 + uVar5 * 0x18;
                                if (puVar24 != NULL) {
                                    /*_ZdlPv*/operator delete(void*)(puVar24);
                                }
                            }
                            *(puVar1 + 6) = puVar30;
                            *puVar1 = uVar10;
                            *(puVar1 + 10) = uVar15;
                        }
                        *(uVar4 + 0x20c) = *(uVar4 + 0x20c) + 1;
                    }
                }
                uVar19 = func_0x07849610(*(puVar1 + 10) + (in_x2 & 0xffffffff),in_x3,in_x4 & 0xffffffff);
                *(uVar4 + 0x210) = *(uVar4 + 0x210) + (in_x4 & 0xffffffff);
                return uVar19;
            }
            if ((in_w5 & 1) == 0) {
                /*glBindBuffer*/glBindBuffer(0x8f37,*puVar1);
                if ((in_w5 >> 1 & 1) == 0) goto code_r0x077ec7e0;
            }
            else {
                *(uVar4 + 0x200) = *(uVar4 + 0x200) + 1;
                uVar4 = func_0x077fbd10(uVar4,puVar1);
                if ((uVar4 & 1) == 0) {
                    /*glBindBuffer*/glBindBuffer(0x8f37,*puVar1);
                    uVar4 = puVar1[1];
                    uVar10 = 0x88e4;
                    if (*(puVar1 + 9) != '\0') {
                        uVar10 = 0x88e8;
                    }
                    if ((in_x2 == 0) && (puVar1[1] == uVar9)) {
                        uVar4 = uVar13;
                    }
                    else {
                        in_x3 = 0;
                    }
                            uVar4 = (**0x79f7400)(0x8f37,uVar4,in_x3,uVar10);
                    return uVar4;
                }
                /*glBindBuffer*/glBindBuffer(0x8f37,*puVar1);
            }
            iVar27 = /*glMapBufferRange*/glMapBufferRange(0x8f37,uVar19,uVar13,0x26);
            if (iVar27 != 0) {
                func_0x07849610(iVar27,in_x3,uVar13);
                        uVar4 = (**0x79f7440)(0x8f37);
                return uVar4;
            }
code_r0x077ec7e0:
                    uVar4 = (**0x79f7528)(0x8f37,uVar19,uVar13,in_x3);
            return uVar4;
        }
        uVar13 = *(arg1 + 0xd30) - piVar26;
        uVar19 = uVar13 >> 1;
        if (uVar19 <= uVar4) {
            uVar19 = uVar4;
        }
        if (0x7ffffffffffffffb < uVar13) {
            uVar19 = 0x3fffffffffffffff;
        }
        if (uVar19 == 0) {
            uVar4 = 0;
        }
        else {
            if (uVar19 >> 0x3e != 0) goto code_r0x077ec46c;
            uVar4 = /*_Znwm*/operator new(unsigned long)(uVar19 << 2);
        }
        piVar17 = uVar4 + iVar27 * 4;
        piVar28 = piVar17 + 1;
        *piVar17 = iVar6 + -1;
        if (piVar23 != piVar26) {
            do {
                piVar23 = piVar23 + -1;
                piVar17 = piVar17 + -1;
                *piVar17 = *piVar23;
            } while (piVar23 != piVar26);
            piVar23 = *puVar20;
        }
        *(arg1 + 0xd20) = piVar17;
        *(arg1 + 0xd28) = piVar28;
        *(arg1 + 0xd30) = uVar4 + uVar19 * 4;
        if (piVar23 != NULL) {
            uVar4 = /*_ZdlPv*/operator delete(void*)(piVar23);
        }
    }
    *(arg1 + 0xd28) = piVar28;
code_r0x077ec2d8:
    if (*(arg1 + 0xe08) == iVar6) {
        *(arg1 + 0xe10) = 0;
        *(arg1 + 0xe08) = 0;
    }
    if (*(arg1 + 0xe14) == iVar6) {
        *(arg1 + 0xe14) = 0;
        *(arg1 + 0xe18) = 0;
    }
    if (*(arg1 + 0xe20) == iVar6) {
        *(arg1 + 0xe28) = 0;
        *(arg1 + 0xe20) = 0;
    }
    if (*(arg1 + 0xe2c) == iVar6) {
        *(arg1 + 0xe2c) = 0;
        *(arg1 + 0xe30) = 0;
    }
    if (*(arg1 + 0xe38) == iVar6) {
        *(arg1 + 0xe40) = 0;
        *(arg1 + 0xe38) = 0;
    }
    if (*(arg1 + 0xe44) == iVar6) {
        *(arg1 + 0xe44) = 0;
        *(arg1 + 0xe48) = 0;
    }
    if (*(arg1 + 0xe50) == iVar6) {
        *(arg1 + 0xe58) = 0;
        *(arg1 + 0xe50) = 0;
    }
    if (*(arg1 + 0xe5c) == iVar6) {
        *(arg1 + 0xe5c) = 0;
        *(arg1 + 0xe60) = 0;
    }
    if (*(arg1 + 0xe68) == iVar6) {
        *(arg1 + 0xe70) = 0;
        *(arg1 + 0xe68) = 0;
    }
    if (*(arg1 + 0xe74) == iVar6) {
        *(arg1 + 0xe74) = 0;
        *(arg1 + 0xe78) = 0;
    }
    if (*(arg1 + 0xe80) == iVar6) {
        *(arg1 + 0xe88) = 0;
        *(arg1 + 0xe80) = 0;
    }
    if (*(arg1 + 0xe8c) == iVar6) {
        *(arg1 + 0xe8c) = 0;
        *(arg1 + 0xe90) = 0;
    }
    if (*(arg1 + 0xe98) == iVar6) {
        *(arg1 + 0xea0) = 0;
        *(arg1 + 0xe98) = 0;
    }
    if (*(arg1 + 0xea4) == iVar6) {
        *(arg1 + 0xea4) = 0;
        *(arg1 + 0xea8) = 0;
    }
    if (*(arg1 + 0xeb0) == iVar6) {
        *(arg1 + 0xeb8) = 0;
        *(arg1 + 0xeb0) = 0;
    }
    if (*(arg1 + 0xebc) == iVar6) {
        *(arg1 + 0xebc) = 0;
        *(arg1 + 0xec0) = 0;
    }
    if (*(arg1 + 0xe00) == iVar6) {
        *(arg1 + 0xe00) = 0;
    }
    return uVar4;
}



uint64_t 