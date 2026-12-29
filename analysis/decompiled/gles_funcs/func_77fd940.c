uint * fcn.077fd940(int64_t arg1,int64_t arg2)
{
    ulong *puVar1;
    ulong *puVar2;
    ulong *puVar3;
    uint uVar4;
    uint32_t uVar5;
    uchar uVar6;
    uint64_t uVar7;
    int64_t iVar8;
    uint32_t *puVar9;
    ulong uVar10;
    int64_t iVar11;
    uint *puVar12;
    uint64_t uVar13;
    ulong *puVar14;
    uint64_t uVar15;
    uint *puVar16;
    ulong *puVar17;
    ulong *puVar18;
    ulong *puVar19;
    ulong uVar20;
    ulong uVar21;
    ulong uVar22;
    ulong uVar23;
    ulong uVar24;
    uchar auVar25 [16];
    ulong uVar26;
    
    iVar8 = func_0x000484ad(0x79f6388,*0x79f6388);
    iVar11 = tpidr_el0;
    uVar5 = *(iVar11 + iVar8);
    puVar16 = uVar5;
    if (uVar5 == 0) {
        if (*(arg1 + 0x48) == '\0') {
            if (*(arg1 + 0x18) == *(arg1 + 0x20)) {
                func_0x077fe21c(arg1,arg2);
                puVar16 = (*(arg1 + 8) - *arg1 >> 3) * 0x1a1f58d1;
            }
            else {
                puVar9 = *(arg1 + 0x20) + -4;
                uVar5 = *puVar9;
                *(arg1 + 0x20) = puVar9;
                func_0x077fe02c(*arg1 + uVar5 * 0x188,arg2);
                puVar16 = uVar5 + 1;
            }
        }
        else {
            func_0x077fe21c(arg1 + 0x30,arg2);
            puVar16 = (*(arg1 + 0x38) - *(arg1 + 0x30) >> 3) * 0x1a1f58d1 + 0x3fffffff;
        }
    }
    else {
        *(iVar11 + iVar8) = 0;
        puVar18 = *arg1;
        puVar17 = *(arg1 + 8);
        *(arg1 + 0x48) = 1;
        iVar11 = puVar17 - puVar18 >> 3;
        uVar13 = puVar16 + iVar11 * -0x7d6343eb1a1f58d1;
        if (iVar11 * 0x7d6343eb1a1f58d1 <= puVar16 && uVar13 != 0) {
            if ((*(arg1 + 0x10) - puVar17 >> 3) * 0x7d6343eb1a1f58d1 < uVar13) {
                iVar11 = *(arg1 + 0x10) - puVar18 >> 3;
                puVar12 = iVar11 * -0x5397829cbc14e5e;
                if (puVar12 <= puVar16) {
                    puVar12 = puVar16;
                }
                if (0x5397829cbc14e4 < iVar11 * 0x7d6343eb1a1f58d1) {
                    puVar12 = 0xa72f05397829cb;
                }
                if (0xa72f05397829cb < puVar12) {
                    auVar25 = func_0x07791748();
code_r0x077fdd0c:
                    puVar12 = auVar25._8_8_;
                    puVar16 = auVar25._0_8_;
                    uVar6 = *(puVar12 + 1);
                    uVar4 = *puVar12;
                    *(puVar16 + 4) = 0;
                    *(puVar16 + 6) = 0;
                    *(puVar16 + 2) = 0;
                    *(puVar16 + 1) = uVar6;
                    *puVar16 = uVar4;
                    *(puVar16 + 2) = *(puVar12 + 2);
                    *(puVar16 + 4) = *(puVar12 + 4);
                    *(puVar16 + 6) = *(puVar12 + 6);
                    uVar4 = puVar12[8];
                    *(puVar12 + 4) = 0;
                    *(puVar12 + 6) = 0;
                    *(puVar12 + 2) = 0;
                    *(puVar16 + 0xc) = 0;
                    *(puVar16 + 0xe) = 0;
                    *(puVar16 + 10) = 0;
                    puVar16[8] = uVar4;
                    *(puVar16 + 10) = *(puVar12 + 10);
                    *(puVar16 + 0xc) = *(puVar12 + 0xc);
                    *(puVar16 + 0xe) = *(puVar12 + 0xe);
                    uVar23 = *(puVar12 + 0x20);
                    uVar21 = *(puVar12 + 0x26);
                    uVar20 = *(puVar12 + 0x24);
                    *(puVar12 + 0xc) = 0;
                    *(puVar12 + 0xe) = 0;
                    uVar26 = *(puVar12 + 0x1a);
                    uVar24 = *(puVar12 + 0x18);
                    uVar10 = *(puVar12 + 0x1c);
                    uVar22 = *(puVar12 + 0x1e);
                    *(puVar12 + 10) = 0;
                    *(puVar16 + 0x22) = *(puVar12 + 0x22);
                    *(puVar16 + 0x20) = uVar23;
                    *(puVar16 + 0x26) = uVar21;
                    *(puVar16 + 0x24) = uVar20;
                    *(puVar16 + 0x1a) = uVar26;
                    *(puVar16 + 0x18) = uVar24;
                    *(puVar16 + 0x1e) = uVar22;
                    *(puVar16 + 0x1c) = uVar10;
                    uVar24 = *(puVar12 + 0x2e);
                    uVar23 = *(puVar12 + 0x2c);
                    uVar21 = *(puVar12 + 0x32);
                    uVar20 = *(puVar12 + 0x30);
                    uVar10 = *(puVar12 + 0x28);
                    uVar22 = *(puVar12 + 0x2a);
                    puVar16[0x34] = puVar12[0x34];
                    *(puVar16 + 0x2e) = uVar24;
                    *(puVar16 + 0x2c) = uVar23;
                    *(puVar16 + 0x32) = uVar21;
                    *(puVar16 + 0x30) = uVar20;
                    *(puVar16 + 0x2a) = uVar22;
                    *(puVar16 + 0x28) = uVar10;
                    uVar20 = *(puVar12 + 0x10);
                    uVar22 = *(puVar12 + 0x16);
                    uVar10 = *(puVar12 + 0x14);
                    *(puVar16 + 0x12) = *(puVar12 + 0x12);
                    *(puVar16 + 0x10) = uVar20;
                    *(puVar16 + 0x16) = uVar22;
                    *(puVar16 + 0x14) = uVar10;
                    uVar10 = *(puVar12 + 0x36);
                    *(puVar12 + 0x36) = 0;
                    *(puVar16 + 0x36) = uVar10;
                    *(puVar16 + 0x38) = *(puVar12 + 0x38);
                    iVar11 = *(puVar12 + 0x3a);
                    *(puVar12 + 0x38) = 0;
                    *(puVar16 + 0x3a) = iVar11;
                    iVar8 = *(puVar12 + 0x3c);
                    *(puVar16 + 0x3c) = iVar8;
                    puVar16[0x3e] = puVar12[0x3e];
                    if (iVar8 != 0) {
                        uVar15 = *(puVar16 + 0x38);
                        uVar13 = *(iVar11 + 8);
                        if ((uVar15 & uVar15 - 1) == 0) {
                            uVar13 = uVar15 - 1 & uVar13;
                        }
                        else if (uVar15 <= uVar13) {
                            uVar7 = 0;
                            if (uVar15 != 0) {
                                uVar7 = uVar13 / uVar15;
                            }
                            uVar13 = uVar13 - uVar7 * uVar15;
                        }
                        *(*(puVar16 + 0x36) + uVar13 * 8) = puVar16 + 0x3a;
                        *(puVar12 + 0x3a) = 0;
                        *(puVar12 + 0x3c) = 0;
                    }
                    uVar22 = *(puVar12 + 0x42);
                    uVar10 = *(puVar12 + 0x40);
                    *(puVar16 + 0x46) = 0;
                    *(puVar16 + 0x48) = 0;
                    *(puVar16 + 0x44) = 0;
                    *(puVar16 + 0x42) = uVar22;
                    *(puVar16 + 0x40) = uVar10;
                    *(puVar16 + 0x44) = *(puVar12 + 0x44);
                    *(puVar16 + 0x46) = *(puVar12 + 0x46);
                    *(puVar16 + 0x48) = *(puVar12 + 0x48);
                    *(puVar12 + 0x44) = 0;
                    *(puVar12 + 0x46) = 0;
                    *(puVar12 + 0x48) = 0;
                    *(puVar16 + 0x4a) = 0;
                    *(puVar16 + 0x4c) = 0;
                    *(puVar16 + 0x4e) = 0;
                    *(puVar16 + 0x4a) = *(puVar12 + 0x4a);
                    *(puVar16 + 0x4c) = *(puVar12 + 0x4c);
                    *(puVar16 + 0x4e) = *(puVar12 + 0x4e);
                    *(puVar12 + 0x4a) = 0;
                    *(puVar12 + 0x4c) = 0;
                    *(puVar12 + 0x4e) = 0;
                    *(puVar16 + 0x50) = 0;
                    *(puVar16 + 0x52) = 0;
                    *(puVar16 + 0x54) = 0;
                    *(puVar16 + 0x50) = *(puVar12 + 0x50);
                    *(puVar16 + 0x52) = *(puVar12 + 0x52);
                    *(puVar16 + 0x54) = *(puVar12 + 0x54);
                    *(puVar12 + 0x50) = 0;
                    *(puVar12 + 0x52) = 0;
                    *(puVar12 + 0x54) = 0;
                    *(puVar16 + 0x56) = 0;
                    *(puVar16 + 0x58) = 0;
                    *(puVar16 + 0x5a) = 0;
                    *(puVar16 + 0x56) = *(puVar12 + 0x56);
                    *(puVar16 + 0x58) = *(puVar12 + 0x58);
                    *(puVar16 + 0x5a) = *(puVar12 + 0x5a);
                    uVar22 = *(puVar12 + 0x5e);
                    uVar10 = *(puVar12 + 0x5c);
                    *(puVar12 + 0x56) = 0;
                    *(puVar12 + 0x58) = 0;
                    *(puVar12 + 0x5a) = 0;
                    *(puVar16 + 0x60) = *(puVar12 + 0x60);
                    *(puVar16 + 0x5e) = uVar22;
                    *(puVar16 + 0x5c) = uVar10;
                    return puVar16;
                }
                iVar11 = func_0x0784ac90(puVar12 * 0x188);
                puVar3 = iVar11 + (puVar17 - puVar18);
                puVar19 = puVar3;
                if (uVar13 * 0x188 != 0) {
                    puVar19 = puVar3 + uVar13 * 0x31;
                    auVar25 = NEON_fmov(0xbf800000,4);
                    puVar14 = puVar3;
                    do {
                        puVar14[0x2e] = 0;
                        puVar1 = puVar14 + 0x174;
                        puVar2 = puVar14 + 0x17c;
                        puVar14[3] = 0;
                        puVar14[2] = 0;
                        puVar14[5] = 0;
                        puVar14[4] = 0;
                        puVar14[7] = 0;
                        puVar14[6] = 0;
                        puVar14[9] = 0;
                        puVar14[8] = 0;
                        puVar14[0xb] = 0;
                        puVar14[10] = 0;
                        puVar14[0xd] = 0;
                        puVar14[0xc] = 0;
                        puVar14[0xf] = 0;
                        puVar14[0xe] = 0;
                        puVar14[0x11] = 0;
                        puVar14[0x10] = 0;
                        puVar14[0x13] = 0;
                        puVar14[0x12] = 0;
                        puVar14[0x15] = 0;
                        puVar14[0x14] = 0;
                        puVar14[0x17] = 0;
                        puVar14[0x16] = 0;
                        puVar14[0x19] = 0;
                        puVar14[0x18] = 0;
                        puVar14[0x27] = 0;
                        puVar14[0x26] = 0;
                        puVar14[0x29] = 0;
                        puVar14[0x28] = 0;
                        puVar14[0x2b] = 0;
                        puVar14[0x2a] = 0;
                        puVar14[0x2d] = 0;
                        puVar14[0x2c] = 0;
                        puVar14[0x15] = 0xffffffffffffffff;
                        puVar14[0x14] = 0xffffffffffffffff;
                        puVar14[0x17] = 0xffffffffffffffff;
                        puVar14[0x16] = 0xffffffffffffffff;
                        puVar14[0x1b] = 0;
                        puVar14[0x1a] = 0;
                        puVar14[0x1d] = 0;
                        puVar14[0x1c] = 0;
                        puVar14[0x1f] = 0;
                        puVar14[0x1e] = 0;
                        puVar14[0x21] = 0;
                        puVar14[0x20] = 0;
                        puVar14[0x23] = 0;
                        puVar14[0x22] = 0;
                        puVar14[0x25] = 0;
                        puVar14[0x24] = 0;
                        puVar14[1] = 0;
                        *puVar14 = 0;
                        *(puVar14 + 4) = 0xffffffff;
                        puVar14[6] = 0;
                        puVar14[7] = 0;
                        puVar14[5] = 0;
                        puVar14[8] = 0xffffffffffffffff;
                        puVar14[9] = 0xffffffffffffffff;
                        puVar14[10] = 0xffffffffffffffff;
                        puVar14[0xc] = 0;
                        puVar14[0xb] = 0;
                        puVar14[0xe] = 0;
                        puVar14[0xd] = 0;
                        puVar14[0x10] = 0;
                        puVar14[0xf] = 0;
                        puVar14[0x11] = 0xffffffffffffffff;
                        puVar14[0x12] = 0xffffffffffffffff;
                        *(puVar14 + 0x13) = 0xffffffff;
                        *(puVar14 + 0xcc) = auVar25._8_8_;
                        *(puVar14 + 0xc4) = auVar25._0_8_;
                        puVar14[0x1c] = 0;
                        puVar14[0x1b] = 0;
                        puVar14[0x1e] = 0;
                        puVar14[0x1d] = 0;
                        *(puVar14 + 0x1f) = 0x3f800000;
                        puVar14[0x21] = 0;
                        puVar14[0x20] = 0;
                        puVar14[0x23] = 0;
                        puVar14[0x22] = 0;
                        puVar14[0x25] = 0;
                        puVar14[0x24] = 0;
                        puVar14[0x27] = 0;
                        puVar14[0x26] = 0;
                        puVar14[0x29] = 0;
                        puVar14[0x28] = 0;
                        puVar14[0x2b] = 0;
                        puVar14[0x2a] = 0;
                        puVar14[0x2d] = 0;
                        puVar14[0x2c] = 0;
                        *(puVar14 + 0x2e) = 0;
                        *(puVar14 + 0x184) = 0;
                        puVar14 = puVar14 + 0x31;
                        *puVar1 = 0;
                        *puVar2 = 0;
                    } while (puVar14 != puVar19);
                }
                if (puVar17 != puVar18) {
                    auVar25._8_8_ = puVar17 + -0x31;
                    auVar25._0_8_ = puVar3 + -0x31;
                    goto code_r0x077fdd0c;
                }
                *arg1 = puVar3;
                *(arg1 + 8) = puVar19;
                *(arg1 + 0x10) = iVar11 + puVar12 * 0x188;
                if (puVar17 != NULL) {
                    func_0x0784ac60(puVar17);
                }
            }
            else {
                puVar18 = puVar17;
                if (uVar13 * 0x188 != 0) {
                    puVar18 = puVar17 + uVar13 * 0x31;
                    auVar25 = NEON_fmov(0xbf800000,4);
                    do {
                        puVar17[0x2e] = 0;
                        puVar3 = puVar17 + 0x174;
                        puVar19 = puVar17 + 0x17c;
                        puVar17[3] = 0;
                        puVar17[2] = 0;
                        puVar17[5] = 0;
                        puVar17[4] = 0;
                        puVar17[7] = 0;
                        puVar17[6] = 0;
                        puVar17[9] = 0;
                        puVar17[8] = 0;
                        puVar17[0xb] = 0;
                        puVar17[10] = 0;
                        puVar17[0xd] = 0;
                        puVar17[0xc] = 0;
                        puVar17[0xf] = 0;
                        puVar17[0xe] = 0;
                        puVar17[0x11] = 0;
                        puVar17[0x10] = 0;
                        puVar17[0x13] = 0;
                        puVar17[0x12] = 0;
                        puVar17[0x15] = 0;
                        puVar17[0x14] = 0;
                        puVar17[0x17] = 0;
                        puVar17[0x16] = 0;
                        puVar17[0x19] = 0;
                        puVar17[0x18] = 0;
                        puVar17[0x27] = 0;
                        puVar17[0x26] = 0;
                        puVar17[0x29] = 0;
                        puVar17[0x28] = 0;
                        puVar17[0x2b] = 0;
                        puVar17[0x2a] = 0;
                        puVar17[0x2d] = 0;
                        puVar17[0x2c] = 0;
                        puVar17[0x15] = 0xffffffffffffffff;
                        puVar17[0x14] = 0xffffffffffffffff;
                        puVar17[0x17] = 0xffffffffffffffff;
                        puVar17[0x16] = 0xffffffffffffffff;
                        puVar17[0x1b] = 0;
                        puVar17[0x1a] = 0;
                        puVar17[0x1d] = 0;
                        puVar17[0x1c] = 0;
                        puVar17[0x1f] = 0;
                        puVar17[0x1e] = 0;
                        puVar17[0x21] = 0;
                        puVar17[0x20] = 0;
                        puVar17[0x23] = 0;
                        puVar17[0x22] = 0;
                        puVar17[0x25] = 0;
                        puVar17[0x24] = 0;
                        puVar17[1] = 0;
                        *puVar17 = 0;
                        *(puVar17 + 4) = 0xffffffff;
                        puVar17[6] = 0;
                        puVar17[7] = 0;
                        puVar17[5] = 0;
                        puVar17[8] = 0xffffffffffffffff;
                        puVar17[9] = 0xffffffffffffffff;
                        puVar17[10] = 0xffffffffffffffff;
                        puVar17[0xc] = 0;
                        puVar17[0xb] = 0;
                        puVar17[0xe] = 0;
                        puVar17[0xd] = 0;
                        puVar17[0x10] = 0;
                        puVar17[0xf] = 0;
                        puVar17[0x11] = 0xffffffffffffffff;
                        puVar17[0x12] = 0xffffffffffffffff;
                        *(puVar17 + 0x13) = 0xffffffff;
                        *(puVar17 + 0xcc) = auVar25._8_8_;
                        *(puVar17 + 0xc4) = auVar25._0_8_;
                        puVar17[0x1c] = 0;
                        puVar17[0x1b] = 0;
                        puVar17[0x1e] = 0;
                        puVar17[0x1d] = 0;
                        *(puVar17 + 0x1f) = 0x3f800000;
                        puVar17[0x21] = 0;
                        puVar17[0x20] = 0;
                        puVar17[0x23] = 0;
                        puVar17[0x22] = 0;
                        puVar17[0x25] = 0;
                        puVar17[0x24] = 0;
                        puVar17[0x27] = 0;
                        puVar17[0x26] = 0;
                        puVar17[0x29] = 0;
                        puVar17[0x28] = 0;
                        puVar17[0x2b] = 0;
                        puVar17[0x2a] = 0;
                        puVar17[0x2d] = 0;
                        puVar17[0x2c] = 0;
                        *(puVar17 + 0x2e) = 0;
                        *(puVar17 + 0x184) = 0;
                        puVar17 = puVar17 + 0x31;
                        *puVar3 = 0;
                        *puVar19 = 0;
                    } while (puVar17 != puVar18);
                }
                *(arg1 + 8) = puVar18;
            }
        }
        func_0x077fe02c(*arg1 + (uVar5 - 1) * 0x188,arg2);
    }
    return puVar16;
}
