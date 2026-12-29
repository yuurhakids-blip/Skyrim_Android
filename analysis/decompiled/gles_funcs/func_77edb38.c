int64_t * fcn.077edb38(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7)

{
    ulong *puVar1;
    ulong *puVar2;
    int iVar3;
    int iVar4;
    uchar *puVar5;
    char cVar6;
    uint8_t uVar7;
    uint8_t uVar8;
    uint32_t uVar9;
    uint32_t uVar10;
    int **ppiVar11;
    bool bVar12;
    uchar uVar13;
    uint32_t uVar15;
    uint8_t uVar14;
    uint32_t uVar16;
    int iVar17;
    uint16_t *puVar18;
    int64_t *piVar19;
    int64_t *piVar20;
    int iVar21;
    int *piVar22;
    uint *puVar23;
    uint32_t uVar24;
    int64_t iVar25;
    uchar *puVar26;
    int in_w7;
    uint uVar27;
    uint32_t uVar28;
    int64_t iVar29;
    char *pcVar30;
    uint uVar31;
    int64_t iVar32;
    uint32_t *puVar33;
    char *pcVar34;
    uint32_t uVar35;
    int iVar36;
    uchar *puVar37;
    uint64_t uVar38;
    ulong *puVar39;
    uint16_t *puVar40;
    uint32_t *puVar41;
    uint16_t uVar42;
    uint32_t uVar43;
    uint16_t uVar44;
    uint64_t unaff_x19;
    int64_t unaff_x20;
    int64_t *piVar45;
    uint64_t unaff_x21;
    int64_t *piVar46;
    ulong *puVar47;
    uint64_t unaff_x22;
    uint64_t uVar48;
    uint64_t uVar49;
    int64_t *piVar50;
    ulong *puVar51;
    ulong *puVar52;
    uint32_t *unaff_x23;
    uint32_t *puVar53;
    char cVar54;
    int iVar55;
    uint64_t unaff_x24;
    int iVar56;
    uint64_t unaff_x25;
    uint64_t uVar57;
    uint64_t uVar58;
    char cVar59;
    uint64_t unaff_x26;
    ulong *puVar60;
    int iVar61;
    uint64_t unaff_x27;
    int iVar62;
    uint64_t unaff_x28;
    uint64_t uVar63;
    uint64_t uVar64;
    int64_t unaff_x29;
    ulong unaff_x30;
    ulong uVar65;
    ulong uVar66;
    ulong uVar67;
    int64_t iVar68;
    float fVar69;
    int64_t iVar70;
    int64_t iVar71;
    float fVar72;
    float fVar73;
    int64_t iVar74;
    uchar auVar75 [16];
    int64_t var_bp_40h;
    int64_t var_bp_38h;
    int32_t var_bp_28h;
    int32_t var_24h;
    int32_t var_bp_1ch;
    int32_t var_14h_2;
    int64_t var_18h;
    int64_t var_8h;
    int iStack_16c;
    int iStack_168;
    uint32_t uStack_164;
    int iStack_15c;
    uint32_t uStack_158;
    int iStack_154;
    int64_t iStack_150;
    ulong uStack_148;
    uint64_t uStack_140;
    uint64_t uStack_138;
    uint64_t uStack_130;
    uint64_t uStack_128;
    uint64_t uStack_120;
    uint32_t *puStack_118;
    uint64_t uStack_110;
    uint64_t uStack_108;
    uint64_t uStack_100;
    ulong uStack_f8;
    int *piStack_f0;
    uint8_t uStack_e8;
    int iStack_dc;
    int iStack_d8;
    int iStack_d4;
    uint64_t uStack_d0;
    uint32_t uStack_c8;
    uint64_t uStack_c0;
    int64_t iStack_b8;
    uint64_t uStack_b0;
    uint32_t uStack_a8;
    ulong uStack_a0;
    ulong uStack_98;
    ulong uStack_90;
    uint32_t uStack_88;
    int iStack_84;
    uint uStack_80;
    uint32_t uStack_7c;
    uint32_t uStack_78;
    uint uStack_74;
    int32_t var_3ch;
    int32_t var_34h;
    int64_t var_bp_30h;
    int32_t var_24h_2;
    int32_t var_18h_2;
    int32_t var_14h_3;
    int64_t var_ch;
    
    iVar21 = arg4;
    ppiVar11 = &piStack_f0;
    iVar29 = *0x8 + -0x60;
    uVar48 = arg7 & 0xffffffff;
    uVar57 = arg4 & 0xffffffff;
    puVar53 = arg3 & 0xffffffff;
    uVar63 = arg2 & 0xffffffff;
    piVar22 = arg5;
    uVar49 = arg6;
    iVar17 = iVar21;
    uVar24 = arg3;
    uVar28 = arg7;
    func_0x077fc544();
    iVar62 = arg2;
    if ((iVar21 != 0) || (*(arg1 + 0xdc) == '\0')) goto code_r0x077edcc0;
    if (iVar62 == -1) {
        uVar13 = 1;
        puVar53 = arg1 + 0x470c;
        puVar33 = arg1 + 0x4710;
code_r0x077edbf8:
        uStack_b0 = CONCAT44(uStack_b0._4_4_,iVar62);
        if (arg5 == 0) {
            unaff_x19 = 0;
            unaff_x28 = 0;
        }
        else {
            unaff_x19 = *arg5;
            unaff_x28 = *(arg5 + 4);
            puVar53 = arg5 + 0xc;
            puVar33 = arg5 + 0x10;
        }
        unaff_x21 = *puVar33;
        uVar16 = *puVar53;
        uVar48 = uVar16;
        unaff_x23 = unaff_x28 >> 1;
        uVar35 = unaff_x28 + *puVar33 + 1 >> 1;
        uVar38 = uVar35;
        uStack_c8 = arg7;
        iStack_b8 = arg1;
        uStack_a8 = arg3;
        uVar15 = func_0x078172b4(uVar13);
        unaff_x24 = uVar48 * uVar15;
        iStack_84 = unaff_x23;
        uStack_78 = uVar35 - iStack_84;
        unaff_x26 = uVar15;
        uStack_88 = unaff_x19;
        uStack_80 = 0;
        unaff_x27 = unaff_x24 * uStack_78;
        uStack_74 = 1;
        uStack_a0 = 0;
        uStack_98 = 0;
        uStack_90 = 0;
        uStack_7c = uVar16;
        if (unaff_x27 != 0) {
            if (-1 < unaff_x27) {
                uVar49 = /*_Znwm*/operator new(unsigned long)(unaff_x27);
                func_0x078497a0(uVar49,0,unaff_x27);
                goto code_r0x077ede60;
            }
            func_0x07792048(&uStack_a0);
code_r0x077ee240:
            uVar66 = func_0x07792048(&uStack_a0);
            if (unaff_x24 != 0) {
                /*_ZdlPv*/operator delete(void*)(unaff_x24);
            }
            auVar75 = func_0x078451e4(uVar66);
            iVar32 = auVar75._0_8_;
            uStack_148 = 0x77ee28c;
            uVar63 = uVar49 & 0xffffffff;
            uVar58 = auVar75._8_8_ & 0xffffffff;
            iVar21 = auVar75._8_4_;
            iVar62 = uVar49;
            if (iVar21 == -1) {
                cVar54 = '\x01';
                uVar49 = *(iVar32 + 0x470c);
            }
            else {
                uVar16 = iVar21 + 0xc0000000;
                if (uVar16 < 0xbfffffff) {
                    if ((*(iVar32 + 0x8f0) - *(iVar32 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar16) {
                        return NULL;
                    }
                    iVar25 = *(iVar32 + 0x8e8) + uVar16 * 0x2c;
                }
                else {
                    if (iVar21 == 0) {
                        return NULL;
                    }
                    if ((*(iVar32 + 0x8c0) - *(iVar32 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < uVar58) {
                        return NULL;
                    }
                    iVar25 = *(iVar32 + 0x8b8) + uVar58 * 0x2c + -0x2c;
                }
                if (iVar25 == 0) {
                    return NULL;
                }
                if (*(iVar25 + 0x20) == '\0') {
                    return NULL;
                }
                cVar54 = *(iVar25 + 9);
                uVar65 = NEON_ushl(*(iVar25 + 0xc),CONCAT44(-iVar17,-iVar17),4);
                uVar49 = NEON_umax(uVar65,0x100000001,4);
            }
            if (iVar62 == -1) {
                uVar64 = *(iVar32 + 0x470c);
                cVar59 = '\x01';
            }
            else {
                uVar16 = iVar62 + 0xc0000000;
                if (uVar16 < 0xbfffffff) {
                    if ((*(iVar32 + 0x8f0) - *(iVar32 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar16) {
                        return NULL;
                    }
                    iVar25 = *(iVar32 + 0x8e8) + uVar16 * 0x2c;
                }
                else {
                    if (iVar62 == 0) {
                        return NULL;
                    }
                    if ((*(iVar32 + 0x8c0) - *(iVar32 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < uVar63) {
                        return NULL;
                    }
                    iVar25 = *(iVar32 + 0x8b8) + uVar63 * 0x2c + -0x2c;
                }
                if ((iVar25 == 0) || (*(iVar25 + 0x20) == '\0')) {
                    return NULL;
                }
                cVar59 = *(iVar25 + 9);
                uVar65 = NEON_ushl(*(iVar25 + 0xc),CONCAT44(-in_w7,-in_w7),4);
                uVar64 = NEON_umax(uVar65,0x100000001,4);
            }
            iStack_150 = iVar29;
            uStack_140 = unaff_x28;
            uStack_138 = unaff_x27;
            uStack_130 = unaff_x26;
            uStack_128 = uVar57;
            uStack_120 = unaff_x24;
            puStack_118 = unaff_x23;
            uStack_110 = uVar48;
            uStack_108 = unaff_x21;
            uStack_100 = uVar38;
            uStack_f8 = uVar66;
            func_0x077fc544();
            uVar48 = func_0x078172a0(cVar54);
            if ((uVar48 & 1) == 0) {
                uVar14 = func_0x078172a0(cVar59);
            }
            else {
                uVar14 = 1;
            }
            if (piVar22 == NULL) {
                iVar56 = 0;
                iVar55 = 0;
                if (piStack_f0 == NULL) goto code_r0x077ee514;
code_r0x077ee4e4:
                iVar36 = *piStack_f0;
                iVar61 = piStack_f0[1];
                uVar64 = *(piStack_f0 + 2);
                cVar6 = *(iVar32 + 0xdc);
            }
            else {
                iVar55 = *piVar22;
                iVar56 = piVar22[1];
                uVar49 = *(piVar22 + 2);
                if (piStack_f0 != NULL) goto code_r0x077ee4e4;
code_r0x077ee514:
                iVar61 = 0;
                iVar36 = 0;
                cVar6 = *(iVar32 + 0xdc);
            }
            if (cVar6 == '\0') goto code_r0x077ee6bc;
            if (iVar21 == -1) {
code_r0x077ee5dc:
                iVar3 = iVar56 + (uVar49 >> 0x20);
                iVar56 = iVar56 >> 1;
                uVar49 = uVar49 & 0xffffffff | (iVar3 + 1 >> 1) - iVar56 << 0x20;
            }
            else {
                uVar16 = iVar21 + 0xc0000000;
                if (uVar16 < 0xbfffffff) {
                    if (uVar16 < (*(iVar32 + 0x8f0) - *(iVar32 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                        iVar29 = *(iVar32 + 0x8e8) + uVar16 * 0x2c;
                        goto code_r0x077ee5c8;
                    }
                }
                else if (uVar58 <= (*(iVar32 + 0x8c0) - *(iVar32 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                    iVar29 = *(iVar32 + 0x8b8) + uVar58 * 0x2c + -0x2c;
code_r0x077ee5c8:
                    if (((iVar29 != 0) && (*(iVar29 + 0x20) != '\0')) && (*(iVar29 + 0x29) != '\0'))
                    goto code_r0x077ee5dc;
                }
            }
            if (iVar62 == -1) {
code_r0x077ee6a0:
                iVar3 = iVar61 + (uVar64 >> 0x20);
                iVar61 = iVar61 >> 1;
                uVar64 = uVar64 & 0xffffffff | (iVar3 + 1 >> 1) - iVar61 << 0x20;
            }
            else {
                uVar16 = iVar62 + 0xc0000000;
                if (uVar16 < 0xbfffffff) {
                    if (uVar16 < (*(iVar32 + 0x8f0) - *(iVar32 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                        iVar29 = *(iVar32 + 0x8e8) + uVar16 * 0x2c;
                        goto code_r0x077ee68c;
                    }
                }
                else if (uVar63 <= (*(iVar32 + 0x8c0) - *(iVar32 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                    iVar29 = *(iVar32 + 0x8b8) + uVar63 * 0x2c + -0x2c;
code_r0x077ee68c:
                    if (((iVar29 != 0) && (*(iVar29 + 0x20) != '\0')) && (*(iVar29 + 0x29) != '\0'))
                    goto code_r0x077ee6a0;
                }
            }
code_r0x077ee6bc:
            if (*(iVar32 + 0x120) == '\0') goto code_r0x077ee6dc;
            if (1 < iVar21 + 1U) {
                uVar16 = iVar21 + 0xc0000000;
                if (uVar16 < 0xbfffffff) {
                    if (uVar16 < (*(iVar32 + 0x8f0) - *(iVar32 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                        iVar29 = *(iVar32 + 0x8e8) + uVar16 * 0x2c;
                        goto code_r0x077eea80;
                    }
                }
                else if (uVar58 <= (*(iVar32 + 0x8c0) - *(iVar32 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                    iVar29 = *(iVar32 + 0x8b8) + uVar58 * 0x2c + -0x2c;
code_r0x077eea80:
                    if (((iVar29 != 0) && (*(iVar29 + 0x20) != '\0')) && (*(iVar29 + 0x2a) != '\0')) {
                        iVar3 = iVar55 + uVar49;
                        iVar4 = iVar56 + (uVar49 >> 0x20);
                        iVar55 = iVar55 + *(iVar32 + 0x124) * 0.5;
                        iVar56 = iVar56 + *(iVar32 + 0x128) * 0.5;
                        uVar49 = CONCAT44((iVar4 + *(iVar32 + 0x128) * 0.5) - iVar56,
                                          (iVar3 + *(iVar32 + 0x124) * 0.5) - iVar55);
                    }
                }
            }
            if (1 < iVar62 + 1U) {
                uVar16 = iVar62 + 0xc0000000;
                if (uVar16 < 0xbfffffff) {
                    if ((*(iVar32 + 0x8f0) - *(iVar32 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar16)
                    goto code_r0x077ee6dc;
                    iVar29 = *(iVar32 + 0x8e8) + uVar16 * 0x2c;
                }
                else {
                    if ((*(iVar32 + 0x8c0) - *(iVar32 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < uVar63)
                    goto code_r0x077ee6dc;
                    iVar29 = *(iVar32 + 0x8b8) + uVar63 * 0x2c + -0x2c;
                }
                if (((iVar29 != 0) && (*(iVar29 + 0x20) != '\0')) && (*(iVar29 + 0x2a) != '\0')) {
                    iVar3 = iVar36 + uVar64;
                    iVar4 = iVar61 + (uVar64 >> 0x20);
                    iVar61 = iVar61 + *(iVar32 + 0x128) * 0.5;
                    iVar36 = iVar36 + *(iVar32 + 0x124) * 0.5;
                    uVar64 = CONCAT44((iVar4 + *(iVar32 + 0x128) * 0.5) - iVar61,
                                      (iVar3 + *(iVar32 + 0x124) * 0.5) - iVar36);
                }
            }
code_r0x077ee6dc:
            