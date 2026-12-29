void fcn.077e9c20(int64_t arg1,int64_t arg2,int64_t arg3)

{
    int *piVar1;
    uint32_t *puVar2;
    char cVar3;
    uint8_t uVar4;
    uchar uVar5;
    int iVar6;
    uint64_t *puVar7;
    bool bVar8;
    int iVar9;
    uint uVar10;
    uint32_t uVar11;
    uint uVar12;
    uint uVar13;
    uint uVar14;
    int64_t iVar15;
    int64_t iVar16;
    ulong uVar17;
    ulong uVar18;
    int64_t iVar19;
    int iVar20;
    uint64_t *puVar21;
    uint64_t uVar22;
    int64_t *piVar23;
    ulong *puVar24;
    ulong *puVar25;
    int64_t iVar26;
    int64_t *piVar27;
    uint64_t uVar28;
    uint *puVar29;
    ulong *puVar30;
    int64_t iVar31;
    int *piVar32;
    int64_t *piVar33;
    uint64_t uVar34;
    uint64_t *puVar35;
    int iVar36;
    uint64_t *puVar37;
    int *piVar38;
    int64_t *piVar39;
    int iVar40;
    uint *puVar41;
    code *pcVar42;
    int *piVar43;
    int64_t *piVar44;
    int64_t *piVar45;
    uint32_t uVar46;
    uint64_t *puVar47;
    int64_t iVar48;
    int *piVar49;
    uint *puVar50;
    uint *puVar51;
    uint8_t *puVar52;
    ulong *puVar53;
    uint32_t uVar54;
    uint64_t uVar55;
    uint *puVar56;
    int64_t *piVar57;
    uint64_t uVar58;
    int iVar59;
    uint64_t uVar60;
    int64_t iVar61;
    ulong uVar62;
    ulong uVar63;
    float8 unaff_d8;
    float8 unaff_d9;
    ulong unaff_d10;
    ulong unaff_d11;
    int32_t var_4ch;
    int64_t var_48h;
    int64_t var_38h;
    int64_t var_28h;
    int64_t iStackY_1b8;
    int64_t iStackY_1b0;
    ulong uStackY_1a8;
    uint64_t in_stack_fffffffffffffe60;
    int iStack_184;
    ulong uStack_180;
    ulong uStack_178;
    float8 fStack_170;
    float8 fStack_168;
    uchar *puStack_160;
    ulong uStack_158;
    uint64_t uStack_150;
    uint64_t uStack_148;
    uint64_t uStack_140;
    ulong *puStack_138;
    uint64_t *puStack_130;
    uint64_t *puStack_128;
    uint *puStack_120;
    uint64_t *puStack_118;
    uint64_t *puStack_110;
    int64_t iStack_108;
    uint uStack_100;
    uint uStack_f8;
    uint64_t *puStack_e8;
    uint32_t uStack_dc;
    ulong *puStack_d8;
    uint64_t in_stack_ffffffffffffff30;
    int iStack_bc;
    uint32_t uStack_b0;
    int iStack_ac;
    uint64_t *puStack_a8;
    ulong uStack_9c;
    uint32_t uStack_94;
    uint32_t uStack_90;
    uint uStack_8c;
    uint uStack_88;
    uint uStack_84;
    uchar auStack_4e [2];
    int32_t var_4ch_2;
    int32_t var_48h_2;
    int32_t var_3ch_2;
    int64_t var_30h_2;
    int64_t var_24h;
    
    uStack_9c = 0;
    /*SDL_GL_GetDrawableSize*/SDL_GL_GetDrawableSize(*(arg1 + 0x45a8),&uStack_9c + 4,&uStack_9c);
    uVar11 = uStack_9c;
    puVar35 = uStack_9c & 0xffffffff;
    uVar54 = uStack_9c._4_4_;
    iVar15 = /*eglGetCurrentDisplay*/eglGetCurrentDisplay();
    iVar16 = /*eglGetCurrentSurface*/eglGetCurrentSurface(0x3059);
    uStack_94 = 0;
    uStack_90 = 0;
    uVar46 = uVar54;
    if (((iVar15 != 0) && (iVar16 != 0)) && (iVar9 = /*eglQuerySurface*/eglQuerySurface(iVar15,iVar16,0x3057,&uStack_90), iVar9 != 0))
    {
        iVar9 = /*eglQuerySurface*/eglQuerySurface(iVar15,iVar16,0x3056,&uStack_94);
        uVar46 = uStack_94;
        if ((uStack_90 < 1 || uStack_94 < 1) || iVar9 == 0) {
            uVar46 = uVar11;
        }
        puVar35 = uVar46;
        uVar46 = uStack_90;
        if ((uStack_90 < 1 || uStack_94 < 1) || iVar9 == 0) {
            uVar46 = uVar54;
        }
    }
    puVar24 = arg1 + 0x78c;
    iVar9 = puVar35;
    if (uStack_9c._4_4_ < 1) {
code_r0x077e9d04:
        uStack_9c = CONCAT44(uVar46,iVar9);
        uVar55 = *(arg1 + 0x470c);
        puVar21 = puVar35;
        uVar11 = uVar46;
        if (arg2 == 0) goto code_r0x077e9d4c;
code_r0x077e9d18:
        iVar20 = puVar21;
        if (*(arg2 + 8) < 1) goto code_r0x077e9d4c;
        if (*(arg2 + 0xc) < 1) goto code_r0x077e9d4c;
        iStack_bc = *arg2;
        iStack_ac = *(arg2 + 4);
        uVar55 = *(arg2 + 8);
        if (arg3 != 0) goto code_r0x077e9d58;
code_r0x077e9da0:
        uVar60 = 0;
        puVar21 = uVar46;
        puStack_a8 = puVar35;
    }
    else {
        puVar21 = uStack_9c & 0xffffffff;
        if (uStack_9c < 1) goto code_r0x077e9d04;
        uVar55 = *(arg1 + 0x470c);
        uVar11 = uStack_9c._4_4_;
        if (arg2 != 0) goto code_r0x077e9d18;
code_r0x077e9d4c:
        iVar20 = puVar21;
        iStack_ac = 0;
        iStack_bc = 0;
        if (arg3 == 0) goto code_r0x077e9da0;
code_r0x077e9d58:
        puVar21 = *(arg3 + 8);
        if ((*(arg3 + 8) < 1) || (puStack_a8 = *(arg3 + 0xc), *(arg3 + 0xc) < 1)) {
            arg3 = 0;
            goto code_r0x077e9da0;
        }
        uVar54 = *arg3;
        puVar2 = arg3 + 4;
        if ((uVar11 == uVar46) && (iVar20 == iVar9)) {
            uVar60 = *puVar2;
            arg3 = uVar54;
        }
        else {
            iVar16 = uVar11;
            iVar15 = iVar20;
            arg3 = 0;
            if (iVar16 != 0) {
                arg3 = (uVar54 * uVar46) / iVar16;
            }
            iVar19 = puVar21 * uVar46;
            puVar21 = NULL;
            if (iVar16 != 0) {
                puVar21 = iVar19 / iVar16;
            }
            uVar60 = 0;
            if (iVar15 != 0) {
                uVar60 = (*puVar2 * iVar9) / iVar15;
            }
            puVar47 = NULL;
            if (iVar15 != 0) {
                puVar47 = (puStack_a8 * iVar9) / iVar15;
            }
            puStack_a8 = puVar47;
        }
    }
    uVar10 = 