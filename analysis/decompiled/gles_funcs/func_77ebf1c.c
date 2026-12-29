uint64_t fcn.077ebf1c(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    int64_t iVar1;
    uint *puVar2;
    uint uVar3;
    uint8_t uVar4;
    uint64_t uVar5;
    ulong uVar6;
    uint64_t uVar7;
    uint32_t uVar8;
    uint *puVar9;
    uchar *puVar10;
    uint32_t uVar11;
    uint32_t uVar12;
    uint64_t in_x4;
    uint32_t in_w5;
    uint uVar13;
    int64_t extraout_x8;
    ulong *puVar14;
    int64_t iVar15;
    uint64_t uVar16;
    ulong *puVar17;
    uint *puVar18;
    int *piVar19;
    ulong *puVar20;
    uint64_t uVar21;
    ulong *puVar22;
    uint64_t uVar23;
    int *piVar24;
    uint *puVar25;
    uint *puVar26;
    uint *puVar27;
    int *piVar28;
    int64_t iVar29;
    int *piVar30;
    ulong uVar31;
    ulong uVar32;
    uchar auVar33 [12];
    uchar auVar34 [16];
    int32_t var_ch;
    int64_t var_bp_8h;
    uint64_t uStack_108;
    uchar *puStack_100;
    ulong uStack_f8;
    unkbyte7 Stack_b0;
    uint uStack_a9;
    int64_t iStack_a0;
    int64_t iStack_98;
    int64_t iStack_90;
    ulong uStack_88;
    ulong uStack_80;
    uchar uStack_78;
    uint uStack_70;
    uint uStack_6c;
    uchar uStack_68;
    uchar uStack_67;
    uchar uStack_66;
    int64_t iStack_60;
    int64_t iStack_58;
    ulong uStack_50;
    uchar uStack_48;
    unkbyte7 Stack_47;
    uint uStack_40;
    uint uStack_3c;
    uchar uStack_38;
    uchar auStack_37 [7];
    int32_t var_ch_2;
    
    uStack_70 = 0;
    uStack_68 = arg2;
    uStack_6c = arg3;
    iStack_58 = 0;
    iStack_60 = 0;
    uStack_48 = 0;
    uStack_50 = 0;
    uStack_3c = 0;
    uStack_38 = 0;
    Stack_47 = 0;
    uStack_40 = 0;
    uStack_67 = arg4;
    uStack_66 = 1;
    if ((arg4 & 1U) != 0) {
        puVar9 = &uStack_70;
        puVar10 = &uStack_48;
        uVar5 = func_0x077fb4ac(arg1,arg3 & 0xffffffffU);
        iVar29 = iStack_60;
        if ((uVar5 & 1) != 0) {
            uStack_a9 = CONCAT13(uStack_66,CONCAT12(uStack_67,CONCAT11(uStack_68,uStack_6c._3_1_)));
            iStack_a0 = 0;
            iStack_98 = 0;
            uStack_40 = uStack_70;
            Stack_b0 = CONCAT44(uStack_6c,uStack_70);
            iVar15 = iStack_58 - iStack_60;
            iStack_90 = 0;
            if (iVar15 == 0) {
code_r0x077ec02c:
                uStack_80 = CONCAT44(uStack_3c,uStack_40);
                uStack_88 = CONCAT71(Stack_47,uStack_48);
                uStack_78 = uStack_38;
                uVar5 = func_0x077fb5a0(arg1 + 0xd08,&Stack_b0);
                if (iStack_a0 != 0) {
                    /*_ZdlPv*/operator delete(void*)();
                }
                if (iStack_60 != 0) {
                    iStack_58 = iStack_60;
                    /*_ZdlPv*/operator delete(void*)();
                }
                return uVar5 & 0xffffffff;
            }
            if ((iVar15 >> 3) * -0x5555555555555555 < 0xaaaaaaaaaaaaaab) {
                iStack_a0 = /*_Znwm*/operator new(unsigned long)(iVar15);
                iVar1 = iStack_a0 + iVar15;
                iStack_90 = iVar1;
                func_0x07849610(iStack_a0,iVar29,iVar15);
                iStack_98 = iVar1;
                goto code_r0x077ec02c;
            }
            uVar6 = func_0x07792048();
            iVar29 = iStack_a0;
            if (iStack_a0 != 0) goto code_r0x077ec0a0;
            while (iStack_60 == 0) {
                func_0x078451e4(uVar6);
                iVar29 = extraout_x8;
code_r0x077ec0a0:
                /*_ZdlPv*/operator delete(void*)(iVar29);
            }
            iStack_58 = iStack_60;
            /*_ZdlPv*/operator delete(void*)();
            auVar33 = func_0x078451e4(uVar6);
            uVar8 = auVar33._8_4_;
            uVar5 = auVar33._0_8_;
            uStack_f8 = 0x77ec0d4;
            uVar12 = uVar8 + 0xc0000000;
            if (uVar12 < 0xbfffffff) {
                if (*(uVar5 + 0xd40) - *(uVar5 + 0xd38) >> 6 <= uVar12) {
                    return uVar5;
                }
                puVar2 = *(uVar5 + 0xd38) + uVar12 * 0x40;
            }
            else {
                if (uVar8 == 0) {
                    return uVar5;
                }
                if (*(uVar5 + 0xd10) - *(uVar5 + 0xd08) >> 6 < uVar8) {
                    return uVar5;
                }
                puVar2 = *(uVar5 + 0xd08) + (uVar8 - 1) * 0x40;
            }
            if (puVar2 == NULL) {
                return uVar5;
            }
            if (*(puVar2 + 10) == '\0') {
                return uVar5;
            }
            if (*(puVar2 + 0xe) == '\0') {
                uVar13 = *puVar2;
            }
            else {
                uVar13 = puVar2[0xc];
                *(puVar2 + 0xe) = 0;
                puVar2[0xd] = 0;
                *puVar2 = uVar13;
            }
            uStack_108 = uVar5;
            puStack_100 = auStack_37 + 7;
            func_0x077fba5c(&uStack_108,uVar13);
            puVar25 = *(puVar2 + 4);
            puVar26 = *(puVar2 + 6);
            if (puVar25 != puVar26) {
                do {
                    puVar27 = puVar25 + 6;
                    func_0x077fba5c(&uStack_108,*puVar25);
                    /*glDeleteBuffers*/glDeleteBuffers(1,puVar25);
                    puVar25 = puVar27;
                } while (puVar27 != puVar26);
                puVar25 = *(puVar2 + 4);
            }
            *(puVar2 + 6) = puVar25;
            uVar7 = /*glDeleteBuffers*/glDeleteBuffers(1,puVar2);
            *(puVar2 + 10) = 0;
            *puVar2 = 0;
            if (((uVar8 == 0) || (*(uVar5 + 0xd50) != '\0')) || (*(uVar5 + 0xd10) - *(uVar5 + 0xd08) >> 6 < uVar8))
            goto code_r0x077ec2d8;
            piVar24 = *(uVar5 + 0xd28);
            if (piVar24 < *(uVar5 + 0xd30)) {
                piVar30 = piVar24 + 1;
                *piVar24 = uVar8 - 1;
            }
            else {
                puVar22 = uVar5 + 0xd20;
                piVar28 = *puVar22;
                iVar29 = piVar24 - piVar28 >> 2;
                uVar7 = iVar29 + 1;
                if (uVar7 >> 0x3e != 0) {
                    func_0x07792048(puVar22);
code_r0x077ec46c:
                    auVar33 = func_0x07791748();
                    uVar8 = auVar33._8_4_;
                    uVar5 = auVar33._0_8_;
                    uVar12 = uVar8 + 0xc0000000;
                    if (uVar12 < 0xbfffffff) {
                        if (*(uVar5 + 0xd40) - *(uVar5 + 0xd38) >> 6 <= uVar12) {
                            return uVar5;
                        }
                        puVar2 = *(uVar5 + 0xd38) + uVar12 * 0x40;
                    }
                    else {
                        if (uVar8 == 0) {
                            return uVar5;
                        }
                        if (*(uVar5 + 0xd10) - *(uVar5 + 0xd08) >> 6 < uVar8) {
                            return uVar5;
                        }
                        puVar2 = *(uVar5 + 0xd08) + (uVar8 - 1) * 0x40;
                    }
                    if (puVar2 == NULL) {
                        return uVar5;
                    }
                    if (*(puVar2 + 10) == '\0') {
                        return uVar5;
                    }
                    uVar12 = in_x4;
                    if (uVar12 == 0) {
                        return uVar5;
                    }
                    if (puVar2[1] < uVar12 + puVar9) {
                        return uVar5;
                    }
                    uVar7 = in_x4 & 0xffffffff;
                    puVar25 = puVar9 & 0xffffffff;
                    if (*(puVar2 + 10) != 0) {
                        if ((in_w5 & 1) != 0) {
                            *(uVar5 + 0x204) = *(uVar5 + 0x204) + 1;
                            uVar21 = func_0x077fbd10(uVar5,puVar2);
                            puVar9 = puVar25;
                            in_x4 = uVar7;
                            if ((uVar21 & 1) == 0) {
                                if (*(puVar2 + 4) == *(puVar2 + 6)) {
                                    /*glFinish*/glFinish();
                                }
                                else {
                                    uVar7 = *(*(puVar2 + 4) + 8);
                                    if (*(uVar5 + 0x2e0) < uVar7) {
                                        puVar22 = *(uVar5 + 0x308);
                                        do {
                                            if (*(uVar5 + 0x300) == puVar22) {
                                                /*glFinish*/glFinish();
                                                break;
                                            }
                                            /*glClientWaitSync*/glClientWaitSync((*(uVar5 + 0x300))[1],1,1000000000);
                                            *(uVar5 + 0x2e0) = **(uVar5 + 0x300);
                                            /*glDeleteSync*/glDeleteSync((*(uVar5 + 0x300))[1]);
                                            puVar20 = *(uVar5 + 0x300);
                                            puVar14 = *(uVar5 + 0x308);
                                            puVar17 = puVar20 + 2;
                                            puVar22 = puVar20;
                                            if (puVar17 != puVar14) {
                                                uVar21 = puVar14 + (-0x20 - puVar20);
                                                if (((0x20f < uVar21) &&
                                                    (uVar16 = uVar21 & 0xfffffffffffffff0,
                                                    puVar20 + 3 <= puVar20 + 3 + uVar16)) &&
                                                   ((puVar20 + 1 <= puVar20 + 1 + uVar16 &&
                                                    ((puVar20 <= puVar20 + uVar16 && (puVar17 <= puVar17 + uVar16))))))
                                                {
                                                    uVar21 = (uVar21 >> 4) + 1;
                                                    uVar23 = uVar21 & 0x1ffffffffffffffc;
                                                    puVar22 = puVar20 + uVar23 * 2;
                                                    puVar17 = puVar17 + uVar23 * 2;
                                                    puVar20 = puVar20 + 4;
                                                    uVar16 = uVar23;
                                                    do {
                                                        uVar16 = uVar16 - 4;
                                                        puVar20[-4] = puVar20[-2];
                                                        puVar20[-3] = puVar20[-1];
                                                        puVar20[-2] = *puVar20;
                                                        puVar20[-1] = puVar20[1];
                                                        *puVar20 = puVar20[2];
                                                        puVar20[1] = puVar20[3];
                                                        puVar20[2] = puVar20[4];
                                                        puVar20[3] = puVar20[5];
                                                        puVar20 = puVar20 + 8;
                                                    } while (uVar16 != 0);
                                                    if (uVar21 == uVar23) goto code_r0x077ec5ac;
                                                }
                                                do {
                                                    *puVar22 = *puVar17;
                                                    puVar20 = puVar17 + 1;
                                                    puVar17 = puVar17 + 2;
                                                    puVar22[1] = *puVar20;
                                                    puVar22 = puVar22 + 2;
                                                } while (puVar17 != puVar14);
                                            }
code_r0x077ec5ac:
                                            *(uVar5 + 0x308) = puVar22;
                                        } while (*(uVar5 + 0x2e0) < uVar7);
                                    }
                                    puVar26 = *(puVar2 + 4);
                                    uVar13 = *puVar26;
                                    uVar6 = *(puVar26 + 4);
                                    iVar29 = *(puVar2 + 6) - (puVar26 + 6);
                                    if (iVar29 != 0) {
                                        func_0x078495d0(puVar26,puVar26 + 6,iVar29);
                                    }
                                    puVar26 = puVar26 + iVar29;
                                    uVar32 = *(puVar2 + 10);
                                    *(puVar2 + 6) = puVar26;
                                    uVar3 = *puVar2;
                                    uVar31 = *(uVar5 + 0x2d8);
                                    if (puVar26 < *(puVar2 + 8)) {
                                        *puVar26 = uVar3;
                                        *(puVar26 + 2) = uVar31;
                                        *(puVar26 + 4) = uVar32;
                                        puVar25 = puVar26 + 6;
                                    }
                                    else {
                                        puVar27 = *(puVar2 + 4);
                                        iVar29 = puVar26 - puVar27 >> 3;
                                        uVar7 = iVar29 * -0x5555555555555555 + 1;
                                        if (0xaaaaaaaaaaaaaaa < uVar7) {
                                            func_0x07792048();
code_r0x077ec9f0:
                                            uVar11 = puVar10;
                                            auVar34 = func_0x07791748();
                                            iVar29 = auVar34._0_8_;
                                            uVar8 = auVar34._8_4_;
                                            uVar12 = uVar8 - 1 & 0xff;
                                            if ((0x1b < uVar12) || ((puVar25 & 1) == 0)) {
                                                return uVar12 < 0x1c;
                                            }
                                            if ((uVar11 & 0xff) == 2) {
                                                return 0;
                                            }
                                            uVar5 = func_0x07817288(auVar34._8_8_ & 0xffffffff);
                                            if ((uVar5 & 1) == 0) {
                                                if (0x18 < (uVar8 & 0xff)) {
                                                    return 1;
                                                }
                                                uVar12 = 1 << (uVar8 & 0x1f);
                                                if ((uVar12 & 0x1800e00) == 0) {
                                                    if ((uVar12 & 0x38000) == 0) {
                                                        if ((1 << (uVar8 & 0x1f) & 0x1c0000U) == 0) {
                                                            return 1;
                                                        }
                                                        uVar4 = *(iVar29 + 0x46fe);
                                                    }
                                                    else {
                                                        uVar4 = *(iVar29 + 0x46fe) | *(iVar29 + 0x46ff);
                                                    }
                                                    return uVar4 != 0;
                                                }
                                            }
                                            return 0;
                                        }
                                        iVar15 = *(puVar2 + 8) - puVar27 >> 3;
                                        uVar21 = iVar15 * 0x5555555555555556;
                                        if (uVar21 <= uVar7) {
                                            uVar21 = uVar7;
                                        }
                                        if (0x555555555555554 < iVar15 * -0x5555555555555555) {
                                            uVar21 = 0xaaaaaaaaaaaaaaa;
                                        }
                                        if (uVar21 == 0) {
                                            iVar15 = 0;
                                        }
                                        else {
                                            if (0xaaaaaaaaaaaaaaa < uVar21) goto code_r0x077ec9f0;
                                            iVar15 = /*_Znwm*/operator new(unsigned long)(uVar21 * 0x18);
                                        }
                                        puVar18 = iVar15 + iVar29 * 8;
                                        *(puVar18 + 2) = uVar31;
                                        *(puVar18 + 4) = uVar32;
                                        puVar25 = puVar18 + 6;
                                        *puVar18 = uVar3;
                                        if (puVar26 != puVar27) {
                                            do {
                                                puVar22 = puVar26 + -2;
                                                uVar31 = *(puVar26 + -4);
                                                uVar32 = *(puVar26 + -6);
                                                puVar26 = puVar26 + -6;
                                                *(puVar18 + -2) = *puVar22;
                                                *(puVar18 + -4) = uVar31;
                                                *(puVar18 + -6) = uVar32;
                                                puVar18 = puVar18 + -6;
                                            } while (puVar26 != puVar27);
                                            puVar26 = *(puVar2 + 4);
                                        }
                                        *(puVar2 + 4) = puVar18;
                                        *(puVar2 + 6) = puVar25;
                                        *(puVar2 + 8) = iVar15 + uVar21 * 0x18;
                                        if (puVar26 != NULL) {
                                            /*_ZdlPv*/operator delete(void*)(puVar26);
                                        }
                                    }
                                    *(puVar2 + 6) = puVar25;
                                    *puVar2 = uVar13;
                                    *(puVar2 + 10) = uVar6;
                                }
                                *(uVar5 + 0x20c) = *(uVar5 + 0x20c) + 1;
                            }
                        }
                        uVar7 = func_0x07849610(*(puVar2 + 10) + (puVar9 & 0xffffffff),puVar10,in_x4 & 0xffffffff);
                        *(uVar5 + 0x210) = *(uVar5 + 0x210) + (in_x4 & 0xffffffff);
                        return uVar7;
                    }
                    if ((in_w5 & 1) == 0) {
                        /*glBindBuffer*/glBindBuffer(0x8f37,*puVar2);
                        if ((in_w5 >> 1 & 1) == 0) goto code_r0x077ec7e0;
                    }
                    else {
                        *(uVar5 + 0x200) = *(uVar5 + 0x200) + 1;
                        uVar5 = func_0x077fbd10(uVar5,puVar2);
                        if ((uVar5 & 1) == 0) {
                            /*glBindBuffer*/glBindBuffer(0x8f37,*puVar2);
                            uVar5 = puVar2[1];
                            uVar13 = 0x88e4;
                            if (*(puVar2 + 9) != '\0') {
                                uVar13 = 0x88e8;
                            }
                            if ((puVar9 == 0) && (puVar2[1] == uVar12)) {
                                uVar5 = uVar7;
                            }
                            else {
                                puVar10 = NULL;
                            }
                            goto code_r0x0784b5c0;
                        }
                        /*glBindBuffer*/glBindBuffer(0x8f37,*puVar2);
                    }
                    iVar29 = /*glMapBufferRange*/glMapBufferRange(0x8f37,puVar25,uVar7,0x26);
                    if (iVar29 != 0) {
                        func_0x07849610(iVar29,puVar10,uVar7);
                                uVar5 = (**0x79f7440)(0x8f37);
                        return uVar5;
                    }
code_r0x077ec7e0:
                            uVar5 = (**0x79f7528)(0x8f37,puVar25,uVar7,puVar10);
                    return uVar5;
                }
                uVar16 = *(uVar5 + 0xd30) - piVar28;
                uVar21 = uVar16 >> 1;
                if (uVar21 <= uVar7) {
                    uVar21 = uVar7;
                }
                if (0x7ffffffffffffffb < uVar16) {
                    uVar21 = 0x3fffffffffffffff;
                }
                if (uVar21 == 0) {
                    uVar7 = 0;
                }
                else {
                    if (uVar21 >> 0x3e != 0) goto code_r0x077ec46c;
                    uVar7 = /*_Znwm*/operator new(unsigned long)(uVar21 << 2);
                }
                piVar19 = uVar7 + iVar29 * 4;
                piVar30 = piVar19 + 1;
                *piVar19 = uVar8 - 1;
                if (piVar24 != piVar28) {
                    do {
                        piVar24 = piVar24 + -1;
                        piVar19 = piVar19 + -1;
                        *piVar19 = *piVar24;
                    } while (piVar24 != piVar28);
                    piVar24 = *puVar22;
                }
                *(uVar5 + 0xd20) = piVar19;
                *(uVar5 + 0xd28) = piVar30;
                *(uVar5 + 0xd30) = uVar7 + uVar21 * 4;
                if (piVar24 != NULL) {
                    uVar7 = /*_ZdlPv*/operator delete(void*)(piVar24);
                }
            }
            *(uVar5 + 0xd28) = piVar30;
code_r0x077ec2d8:
            if (*(uVar5 + 0xe08) == uVar8) {
                *(uVar5 + 0xe10) = 0;
                *(uVar5 + 0xe08) = 0;
            }
            if (*(uVar5 + 0xe14) == uVar8) {
                *(uVar5 + 0xe14) = 0;
                *(uVar5 + 0xe18) = 0;
            }
            if (*(uVar5 + 0xe20) == uVar8) {
                *(uVar5 + 0xe28) = 0;
                *(uVar5 + 0xe20) = 0;
            }
            if (*(uVar5 + 0xe2c) == uVar8) {
                *(uVar5 + 0xe2c) = 0;
                *(uVar5 + 0xe30) = 0;
            }
            if (*(uVar5 + 0xe38) == uVar8) {
                *(uVar5 + 0xe40) = 0;
                *(uVar5 + 0xe38) = 0;
            }
            if (*(uVar5 + 0xe44) == uVar8) {
                *(uVar5 + 0xe44) = 0;
                *(uVar5 + 0xe48) = 0;
            }
            if (*(uVar5 + 0xe50) == uVar8) {
                *(uVar5 + 0xe58) = 0;
                *(uVar5 + 0xe50) = 0;
            }
            if (*(uVar5 + 0xe5c) == uVar8) {
                *(uVar5 + 0xe5c) = 0;
                *(uVar5 + 0xe60) = 0;
            }
            if (*(uVar5 + 0xe68) == uVar8) {
                *(uVar5 + 0xe70) = 0;
                *(uVar5 + 0xe68) = 0;
            }
            if (*(uVar5 + 0xe74) == uVar8) {
                *(uVar5 + 0xe74) = 0;
                *(uVar5 + 0xe78) = 0;
            }
            if (*(uVar5 + 0xe80) == uVar8) {
                *(uVar5 + 0xe88) = 0;
                *(uVar5 + 0xe80) = 0;
            }
            if (*(uVar5 + 0xe8c) == uVar8) {
                *(uVar5 + 0xe8c) = 0;
                *(uVar5 + 0xe90) = 0;
            }
            if (*(uVar5 + 0xe98) == uVar8) {
                *(uVar5 + 0xea0) = 0;
                *(uVar5 + 0xe98) = 0;
            }
            if (*(uVar5 + 0xea4) == uVar8) {
                *(uVar5 + 0xea4) = 0;
                *(uVar5 + 0xea8) = 0;
            }
            if (*(uVar5 + 0xeb0) == uVar8) {
                *(uVar5 + 0xeb8) = 0;
                *(uVar5 + 0xeb0) = 0;
            }
            if (*(uVar5 + 0xebc) == uVar8) {
                *(uVar5 + 0xebc) = 0;
                *(uVar5 + 0xec0) = 0;
            }
            if (*(uVar5 + 0xe00) == uVar8) {
                *(uVar5 + 0xe00) = 0;
            }
            return uVar7;
        }
    }
    /*glGenBuffers*/glGenBuffers(1,&uStack_70);
    /*glBindBuffer*/glBindBuffer(0x8f37,uStack_70);
    uVar13 = 0x88e8;
    if ((arg4 & 1U) == 0) {
        uVar13 = 0x88e4;
    }
    puVar10 = NULL;
    uVar5 = arg3 & 0xffffffffU;
code_r0x0784b5c0:
            uVar5 = (**0x79f7400)(0x8f37,uVar5,puVar10,uVar13);
    return uVar5;
}

| ?== x86 `e asm.arch`  strcmp two strings


uint64_t 