void fcn.077f2020(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7,
                 int64_t arg8,int32_t arg_60h)

{
    uint *puVar1;
    ulong *puVar2;
    int16_t iVar3;
    bool bVar4;
    int iVar5;
    int iVar6;
    uint uVar7;
    int64_t iVar8;
    int64_t iVar9;
    uint32_t uVar10;
    uint uVar11;
    uint64_t uVar12;
    int64_t iVar13;
    uint64_t uVar14;
    int *piVar15;
    ulong *puVar16;
    int16_t *piVar17;
    int *piVar18;
    ulong *puVar19;
    int16_t *piVar20;
    uint64_t uVar21;
    uint32_t uVar22;
    int16_t iVar23;
    int iVar24;
    ulong uVar25;
    ulong uVar26;
    ulong uVar27;
    ulong uVar28;
    uint32_t in_stack_00000000;
    int iStack_170;
    int iStack_168;
    int iStack_164;
    uint32_t uStack_160;
    ulong uStack_15c;
    ulong uStack_154;
    ulong uStack_14c;
    ulong uStack_144;
    ulong uStack_13c;
    ulong uStack_134;
    ulong uStack_12c;
    ulong uStack_124;
    ulong uStack_11c;
    ulong uStack_114;
    ulong uStack_10c;
    ulong uStack_104;
    ulong uStack_fc;
    ulong uStack_f4;
    ulong uStack_ec;
    ulong uStack_e4;
    ulong uStack_dc;
    ulong uStack_d4;
    ulong uStack_cc;
    ulong uStack_c4;
    ulong uStack_bc;
    ulong uStack_b4;
    uint uStack_ac;
    uint uStack_a8;
    uint uStack_a4;
    ushort uStack_a0;
    uchar uStack_9e;
    int64_t iStack_98;
    ulong uStack_90;
    ulong uStack_88;
    ulong uStack_80;
    uint uStack_78;
    uint uStack_74;
    uchar uStack_70;
    int32_t var_48h;
    int32_t var_bp_44h;
    int8_t var_3eh;
    int64_t var_38h;
    int64_t var_28h;
    int32_t var_bp_18h;
    int32_t var_14h;
    
    uVar22 = arg5;
    iVar8 = func_0x077ff544();
    if (arg6 == 0) {
        return;
    }
    if (arg8 == 0) {
        return;
    }
    if (uVar22 == 0) {
        return;
    }
    if (iVar8 == 0) {
        return;
    }
    uVar10 = arg2 & 0xff;
    if (uVar10 < 3) {
        if (uVar10 != 1) {
            if (uVar10 == 2) {
                uVar22 = uVar22 << 1;
            }
            else {
code_r0x077f20b8:
                uVar22 = uVar22 + 2;
            }
        }
    }
    else if (uVar10 == 3) {
        uVar22 = uVar22 + 1;
    }
    else {
        if (uVar10 != 4) goto code_r0x077f20b8;
        uVar22 = uVar22 * 3;
    }
    iVar5 = func_0x078020ec(arg1,*(arg1 + 0xec8),arg1 + 0xed0,arg8 + in_stack_00000000 * (arg3 & 0xffffffffU),
                            in_stack_00000000 * arg4);
    if (iVar5 == -1) {
        return;
    }
    uVar10 = 1;
    if ((arg7 & 1U) != 0) {
        uVar10 = 2;
    }
    iVar6 = uVar22 << uVar10;
    iVar24 = arg3;
    if (iVar6 == 0) {
        iVar9 = 0;
        iStack_170 = 0;
    }
    else {
        iVar9 = /*_Znwm*/operator new(unsigned long)(iVar6);
        iStack_170 = iVar9 + iVar6;
        func_0x078497a0(iVar9,0,iVar6);
    }
    if ((arg7 & 1U) == 0) {
        if (uVar22 != 0) {
            uVar12 = uVar22;
            iVar3 = arg3;
            if (uVar22 < 0x10) {
                uVar14 = 0;
            }
            else {
                iVar23 = arg3 & 0xffffffffU;
                uVar14 = uVar12 & 0xfffffff0;
                puVar16 = arg6 + 0x10;
                puVar19 = iVar9 + 0x10;
                uVar21 = uVar14;
                do {
                    uVar26 = puVar16[-1];
                    uVar25 = puVar16[-2];
                    uVar28 = puVar16[1];
                    uVar27 = *puVar16;
                    uVar21 = uVar21 - 0x10;
                    puVar16 = puVar16 + 4;
                    puVar19[-1] = CONCAT26((uVar26 >> 0x30) - iVar23,
                                           CONCAT24((uVar26 >> 0x20) - iVar23,
                                                    CONCAT22((uVar26 >> 0x10) - iVar23,uVar26 - iVar3)));
                    puVar19[-2] = CONCAT26((uVar25 >> 0x30) - iVar23,
                                           CONCAT24((uVar25 >> 0x20) - iVar23,
                                                    CONCAT22((uVar25 >> 0x10) - iVar23,uVar25 - iVar3)));
                    puVar19[1] = CONCAT26((uVar28 >> 0x30) - iVar23,
                                          CONCAT24((uVar28 >> 0x20) - iVar23,
                                                   CONCAT22((uVar28 >> 0x10) - iVar23,uVar28 - iVar3)));
                    *puVar19 = CONCAT26((uVar27 >> 0x30) - iVar23,
                                        CONCAT24((uVar27 >> 0x20) - iVar23,
                                                 CONCAT22((uVar27 >> 0x10) - iVar23,uVar27 - iVar3)));
                    puVar19 = puVar19 + 4;
                } while (uVar21 != 0);
                if (uVar14 == uVar12) goto code_r0x077f2224;
            }
            iVar13 = uVar12 - uVar14;
            piVar17 = arg6 + uVar14 * 2;
            piVar20 = iVar9 + uVar14 * 2;
            do {
                iVar13 = iVar13 + -1;
                *piVar20 = *piVar17 - iVar3;
                piVar17 = piVar17 + 1;
                piVar20 = piVar20 + 1;
            } while (iVar13 != 0);
        }
    }
    else if (uVar22 != 0) {
        uVar12 = uVar22;
        if (uVar22 < 8) {
            uVar14 = 0;
        }
        else {
            uVar14 = uVar12 & 0xfffffff8;
            puVar16 = arg6 + 0x10;
            puVar19 = iVar9 + 0x10;
            uVar21 = uVar14;
            do {
                puVar2 = puVar16 + -1;
                uVar25 = puVar16[-2];
                uVar27 = puVar16[1];
                uVar26 = *puVar16;
                uVar21 = uVar21 - 8;
                puVar16 = puVar16 + 4;
                puVar19[-1] = CONCAT44((*puVar2 >> 0x20) - iVar24,*puVar2 - iVar24);
                puVar19[-2] = CONCAT44((uVar25 >> 0x20) - iVar24,uVar25 - iVar24);
                puVar19[1] = CONCAT44((uVar27 >> 0x20) - iVar24,uVar27 - iVar24);
                *puVar19 = CONCAT44((uVar26 >> 0x20) - iVar24,uVar26 - iVar24);
                puVar19 = puVar19 + 4;
            } while (uVar21 != 0);
            if (uVar14 == uVar12) goto code_r0x077f2224;
        }
        iVar13 = uVar12 - uVar14;
        piVar15 = arg6 + uVar14 * 4;
        piVar18 = iVar9 + uVar14 * 4;
        do {
            iVar13 = iVar13 + -1;
            *piVar18 = *piVar15 - iVar24;
            piVar15 = piVar15 + 1;
            piVar18 = piVar18 + 1;
        } while (iVar13 != 0);
    }
code_r0x077f2224:
    iVar6 = func_0x078020ec(arg1,*(arg1 + 0xecc),arg1 + 0xed4,iVar9,iStack_170 - iVar9);
    if (iVar6 != -1) {
        iStack_168 = *(arg1 + 0x6a0);
        if (iStack_168 == 0) {
            bVar4 = *(arg1 + 0x1d0) != 0;
            puVar1 = arg1 + 0xec8;
            if (bVar4) {
                puVar1 = arg1 + 0x1cc;
            }
            uStack_a8 = *puVar1;
            uStack_a0 = 0x100;
            uStack_9e = 1;
            uStack_a4 = 0x400000;
            if (bVar4) {
                uStack_a4 = *(arg1 + 0x1d8);
            }
            uStack_90 = 0;
            iStack_98 = 0;
            uStack_80 = 0;
            uStack_88 = 0;
            uStack_74 = 0;
            uStack_70 = 0;
            uStack_78 = uStack_a8;
            iStack_168 = func_0x077fb5a0(arg1 + 0xd08,&uStack_a8);
            *(arg1 + 0x6a0) = iStack_168;
            if (iStack_98 != 0) {
                /*_ZdlPv*/operator delete(void*)(iStack_98);
                iStack_168 = *(arg1 + 0x6a0);
            }
        }
        uStack_160 = in_stack_00000000;
        uStack_d4 = *(arg1 + 0xe9c);
        uStack_dc = *(arg1 + 0xe94);
        uStack_c4 = *(arg1 + 0xeac);
        uStack_cc = *(arg1 + 0xea4);
        uStack_b4 = *(arg1 + 0xebc);
        uStack_bc = *(arg1 + 0xeb4);
        uStack_114 = *(arg1 + 0xe5c);
        uStack_11c = *(arg1 + 0xe54);
        uStack_104 = *(arg1 + 0xe6c);
        uStack_10c = *(arg1 + 0xe64);
        uStack_f4 = *(arg1 + 0xe7c);
        uStack_fc = *(arg1 + 0xe74);
        uStack_e4 = *(arg1 + 0xe8c);
        uStack_ec = *(arg1 + 0xe84);
        uStack_154 = *(arg1 + 0xe1c);
        uStack_15c = *(arg1 + 0xe14);
        uStack_144 = *(arg1 + 0xe2c);
        uStack_14c = *(arg1 + 0xe24);
        uStack_134 = *(arg1 + 0xe3c);
        uStack_13c = *(arg1 + 0xe34);
        uStack_124 = *(arg1 + 0xe4c);
        uStack_12c = *(arg1 + 0xe44);
        uStack_ac = *(arg1 + 0xec4);
        iStack_164 = iVar5;
        uVar7 = func_0x077ffd50(arg1,iVar8,&iStack_168,0,0);
        func_0x077ffbc4(arg1,iVar8,uVar7);
        func_0x07800398(arg1,uVar22);
        piVar15 = arg1 + 0xecc;
        if (*(arg1 + 0x1d0) != 0) {
            piVar15 = arg1 + 0x1cc;
        }
        iVar5 = *piVar15;
        if (*(arg1 + 0x45a0) != iVar5) {
            /*glBindBuffer*/glBindBuffer(0x8893,iVar5);
            *(arg1 + 0x45a0) = iVar5;
        }
        uVar10 = arg2 - 1;
        if ((uVar10 & 0xff) < 6) {
            uVar7 = *((uVar10 & 0xff) * 4 + 0x4a7cf0);
        }
        else {
            uVar7 = 4;
        }
        uVar11 = 0x1405;
        if ((arg7 & 1U) == 0) {
            uVar11 = 0x1403;
        }
        /*glDrawElements*/glDrawElements(uVar7,uVar22,uVar11,iVar6);
    }
    if (iVar9 != 0) {
        /*_ZdlPv*/operator delete(void*)(iVar9);
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings

uint64_t 