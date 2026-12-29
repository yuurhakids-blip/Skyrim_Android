uint64_t fcn.077ec470(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6)

{
    uint *puVar1;
    uint uVar2;
    uint8_t uVar3;
    uint64_t uVar4;
    int iVar5;
    uint32_t uVar6;
    uint32_t uVar7;
    uint32_t uVar8;
    uint uVar9;
    ulong *puVar10;
    int64_t iVar11;
    ulong *puVar12;
    ulong uVar13;
    int64_t iVar14;
    uint *puVar15;
    ulong *puVar16;
    ulong *puVar17;
    uint64_t uVar18;
    uint64_t uVar19;
    uint *puVar20;
    uint *puVar21;
    uint64_t uVar22;
    uint64_t uVar23;
    ulong uVar24;
    uint *puVar25;
    ulong uVar26;
    uchar auVar27 [16];
    int32_t var_ch;
    int64_t var_8h;
    int32_t var_ch_2;
    int64_t var_8h_2;
    
    iVar5 = arg2;
    uVar8 = iVar5 + 0xc0000000;
    if (uVar8 < 0xbfffffff) {
        if (*(arg1 + 0xd40) - *(arg1 + 0xd38) >> 6 <= uVar8) {
            return arg1;
        }
        puVar1 = *(arg1 + 0xd38) + uVar8 * 0x40;
    }
    else {
        if (iVar5 == 0) {
            return arg1;
        }
        if (*(arg1 + 0xd10) - *(arg1 + 0xd08) >> 6 < (arg2 & 0xffffffffU)) {
            return arg1;
        }
        puVar1 = *(arg1 + 0xd08) + (iVar5 - 1) * 0x40;
    }
    if (puVar1 == NULL) {
        return arg1;
    }
    if (*(puVar1 + 10) == '\0') {
        return arg1;
    }
    uVar8 = arg5;
    if (uVar8 == 0) {
        return arg1;
    }
    if (puVar1[1] < uVar8 + arg3) {
        return arg1;
    }
    uVar22 = arg5 & 0xffffffff;
    uVar23 = arg3 & 0xffffffff;
    if (*(puVar1 + 10) != 0) {
        if ((arg6 & 1U) != 0) {
            *(arg1 + 0x204) = *(arg1 + 0x204) + 1;
            uVar4 = func_0x077fbd10(arg1,puVar1);
            arg3 = uVar23;
            arg5 = uVar22;
            if ((uVar4 & 1) == 0) {
                if (*(puVar1 + 4) == *(puVar1 + 6)) {
                    /*glFinish*/glFinish();
                }
                else {
                    uVar22 = *(*(puVar1 + 4) + 8);
                    if (*(arg1 + 0x2e0) < uVar22) {
                        puVar17 = *(arg1 + 0x308);
                        do {
                            if (*(arg1 + 0x300) == puVar17) {
                                /*glFinish*/glFinish();
                                break;
                            }
                            /*glClientWaitSync*/glClientWaitSync((*(arg1 + 0x300))[1],1,1000000000);
                            *(arg1 + 0x2e0) = **(arg1 + 0x300);
                            /*glDeleteSync*/glDeleteSync((*(arg1 + 0x300))[1]);
                            puVar16 = *(arg1 + 0x300);
                            puVar10 = *(arg1 + 0x308);
                            puVar12 = puVar16 + 2;
                            puVar17 = puVar16;
                            if (puVar12 != puVar10) {
                                uVar4 = puVar10 + (-0x20 - puVar16);
                                if ((((0x20f < uVar4) &&
                                     (uVar18 = uVar4 & 0xfffffffffffffff0, puVar16 + 3 <= puVar16 + 3 + uVar18)) &&
                                    (puVar16 + 1 <= puVar16 + 1 + uVar18)) &&
                                   ((puVar16 <= puVar16 + uVar18 && (puVar12 <= puVar12 + uVar18)))) {
                                    uVar4 = (uVar4 >> 4) + 1;
                                    uVar19 = uVar4 & 0x1ffffffffffffffc;
                                    puVar17 = puVar16 + uVar19 * 2;
                                    puVar12 = puVar12 + uVar19 * 2;
                                    puVar16 = puVar16 + 4;
                                    uVar18 = uVar19;
                                    do {
                                        uVar18 = uVar18 - 4;
                                        puVar16[-4] = puVar16[-2];
                                        puVar16[-3] = puVar16[-1];
                                        puVar16[-2] = *puVar16;
                                        puVar16[-1] = puVar16[1];
                                        *puVar16 = puVar16[2];
                                        puVar16[1] = puVar16[3];
                                        puVar16[2] = puVar16[4];
                                        puVar16[3] = puVar16[5];
                                        puVar16 = puVar16 + 8;
                                    } while (uVar18 != 0);
                                    if (uVar4 == uVar19) goto code_r0x077ec5ac;
                                }
                                do {
                                    *puVar17 = *puVar12;
                                    puVar16 = puVar12 + 1;
                                    puVar12 = puVar12 + 2;
                                    puVar17[1] = *puVar16;
                                    puVar17 = puVar17 + 2;
                                } while (puVar12 != puVar10);
                            }
code_r0x077ec5ac:
                            *(arg1 + 0x308) = puVar17;
                        } while (*(arg1 + 0x2e0) < uVar22);
                    }
                    puVar20 = *(puVar1 + 4);
                    uVar9 = *puVar20;
                    uVar13 = *(puVar20 + 4);
                    iVar14 = *(puVar1 + 6) - (puVar20 + 6);
                    if (iVar14 != 0) {
                        func_0x078495d0(puVar20,puVar20 + 6,iVar14);
                    }
                    puVar20 = puVar20 + iVar14;
                    uVar26 = *(puVar1 + 10);
                    *(puVar1 + 6) = puVar20;
                    uVar2 = *puVar1;
                    uVar24 = *(arg1 + 0x2d8);
                    if (puVar20 < *(puVar1 + 8)) {
                        *puVar20 = uVar2;
                        *(puVar20 + 2) = uVar24;
                        *(puVar20 + 4) = uVar26;
                        puVar25 = puVar20 + 6;
                    }
                    else {
                        puVar21 = *(puVar1 + 4);
                        iVar14 = puVar20 - puVar21 >> 3;
                        uVar22 = iVar14 * -0x5555555555555555 + 1;
                        if (0xaaaaaaaaaaaaaaa < uVar22) {
                            func_0x07792048();
code_r0x077ec9f0:
                            uVar7 = arg4;
                            auVar27 = func_0x07791748();
                            iVar14 = auVar27._0_8_;
                            uVar6 = auVar27._8_4_;
                            uVar8 = uVar6 - 1 & 0xff;
                            if ((0x1b < uVar8) || ((uVar23 & 1) == 0)) {
                                return uVar8 < 0x1c;
                            }
                            if ((uVar7 & 0xff) == 2) {
                                return 0;
                            }
                            uVar23 = func_0x07817288(auVar27._8_8_ & 0xffffffff);
                            if ((uVar23 & 1) == 0) {
                                if (0x18 < (uVar6 & 0xff)) {
                                    return 1;
                                }
                                uVar8 = 1 << (uVar6 & 0x1f);
                                if ((uVar8 & 0x1800e00) == 0) {
                                    if ((uVar8 & 0x38000) == 0) {
                                        if ((1 << (uVar6 & 0x1f) & 0x1c0000U) == 0) {
                                            return 1;
                                        }
                                        uVar3 = *(iVar14 + 0x46fe);
                                    }
                                    else {
                                        uVar3 = *(iVar14 + 0x46fe) | *(iVar14 + 0x46ff);
                                    }
                                    return uVar3 != 0;
                                }
                            }
                            return 0;
                        }
                        iVar11 = *(puVar1 + 8) - puVar21 >> 3;
                        uVar4 = iVar11 * 0x5555555555555556;
                        if (uVar4 <= uVar22) {
                            uVar4 = uVar22;
                        }
                        if (0x555555555555554 < iVar11 * -0x5555555555555555) {
                            uVar4 = 0xaaaaaaaaaaaaaaa;
                        }
                        if (uVar4 == 0) {
                            iVar11 = 0;
                        }
                        else {
                            if (0xaaaaaaaaaaaaaaa < uVar4) goto code_r0x077ec9f0;
                            iVar11 = /*_Znwm*/operator new(unsigned long)(uVar4 * 0x18);
                        }
                        puVar15 = iVar11 + iVar14 * 8;
                        *(puVar15 + 2) = uVar24;
                        *(puVar15 + 4) = uVar26;
                        puVar25 = puVar15 + 6;
                        *puVar15 = uVar2;
                        if (puVar20 != puVar21) {
                            do {
                                puVar17 = puVar20 + -2;
                                uVar24 = *(puVar20 + -4);
                                uVar26 = *(puVar20 + -6);
                                puVar20 = puVar20 + -6;
                                *(puVar15 + -2) = *puVar17;
                                *(puVar15 + -4) = uVar24;
                                *(puVar15 + -6) = uVar26;
                                puVar15 = puVar15 + -6;
                            } while (puVar20 != puVar21);
                            puVar20 = *(puVar1 + 4);
                        }
                        *(puVar1 + 4) = puVar15;
                        *(puVar1 + 6) = puVar25;
                        *(puVar1 + 8) = iVar11 + uVar4 * 0x18;
                        if (puVar20 != NULL) {
                            /*_ZdlPv*/operator delete(void*)(puVar20);
                        }
                    }
                    *(puVar1 + 6) = puVar25;
                    *puVar1 = uVar9;
                    *(puVar1 + 10) = uVar13;
                }
                *(arg1 + 0x20c) = *(arg1 + 0x20c) + 1;
            }
        }
        uVar23 = func_0x07849610(*(puVar1 + 10) + (arg3 & 0xffffffffU),arg4,arg5 & 0xffffffffU);
        *(arg1 + 0x210) = *(arg1 + 0x210) + (arg5 & 0xffffffffU);
        return uVar23;
    }
    if ((arg6 & 1U) == 0) {
        /*glBindBuffer*/glBindBuffer(0x8f37,*puVar1);
        if ((arg6 >> 1 & 1) == 0) goto code_r0x077ec7e0;
    }
    else {
        *(arg1 + 0x200) = *(arg1 + 0x200) + 1;
        uVar4 = func_0x077fbd10(arg1,puVar1);
        if ((uVar4 & 1) == 0) {
            /*glBindBuffer*/glBindBuffer(0x8f37,*puVar1);
            uVar23 = puVar1[1];
            uVar9 = 0x88e4;
            if (*(puVar1 + 9) != '\0') {
                uVar9 = 0x88e8;
            }
            if ((arg3 == 0) && (puVar1[1] == uVar8)) {
                uVar23 = uVar22;
            }
            else {
                arg4 = 0;
            }
                    uVar23 = (**0x79f7400)(0x8f37,uVar23,arg4,uVar9);
            return uVar23;
        }
        /*glBindBuffer*/glBindBuffer(0x8f37,*puVar1);
    }
    iVar14 = /*glMapBufferRange*/glMapBufferRange(0x8f37,uVar23,uVar22,0x26);
    if (iVar14 != 0) {
        func_0x07849610(iVar14,arg4,uVar22);
                uVar23 = (**0x79f7440)(0x8f37);
        return uVar23;
    }
code_r0x077ec7e0:
            uVar23 = (**0x79f7528)(0x8f37,uVar23,uVar22,arg4);
    return uVar23;
}

ERROR: Cannot find basic block
ERROR: Cannot find basic block


uint64_t 