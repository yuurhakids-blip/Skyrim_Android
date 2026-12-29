bool fcn.077eeb9c(int64_t arg1,int64_t arg2)

{
    int iVar1;
    char cVar2;
    uint32_t uVar3;
    int iVar4;
    uint64_t uVar5;
    uint64_t uVar6;
    uint32_t uVar7;
    uint32_t uVar8;
    int64_t iVar9;
    uint32_t uVar10;
    uint32_t uVar11;
    uint32_t uVar12;
    uint32_t uVar13;
    int64_t iVar14;
    int64_t unaff_x26;
    float fVar15;
    int aiStack_60 [4];
    
    iVar4 = arg2;
    uVar8 = iVar4 + 0xc0000000;
    if (uVar8 < 0xbfffffff) {
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar8) {
            return false;
        }
        iVar14 = *(arg1 + 0x8e8) + uVar8 * 0x2c;
    }
    else {
        if (iVar4 == 0) {
            return false;
        }
        if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < (arg2 & 0xffffffffU)) {
            return false;
        }
        iVar14 = *(arg1 + 0x8b8) + (iVar4 - 1) * 0x2c;
    }
    if ((((iVar14 == 0) || (*(iVar14 + 0x20) == '\0')) || (uVar5 = func_0x078172a0(*(iVar14 + 9)), (uVar5 & 1) == 0))
       || (*(iVar14 + 8) != '\0')) {
        return false;
    }
    if (*(arg1 + 0x7f4) == 0) {
        return false;
    }
    if (*(arg1 + 0x7f4) == iVar4) {
        return false;
    }
    func_0x077f9c88(arg1);
    aiStack_60[3] = 0;
    func_0x0784af20(0x8ca6,aiStack_60 + 3);
    uVar8 = *(arg1 + 0x7f4);
    uVar5 = uVar8;
    if (uVar8 == 0xffffffff) {
        uVar7 = *(arg1 + 0x470c);
        uVar13 = *(arg1 + 0x4710);
        if (*(arg1 + 0xdc) == '\0') goto code_r0x077eedf0;
        uVar13 = uVar13 + 1 >> 1;
        cVar2 = *(arg1 + 0x120);
    }
    else {
        uVar7 = uVar8 + 0xc0000000;
        if (uVar7 < 0xbfffffff) {
            if (uVar7 < (*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar9 = *(arg1 + 0x8e8) + uVar7 * 0x2c;
                goto code_r0x077eed84;
            }
        }
        else if ((uVar8 != 0) && (uVar5 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3)) {
            iVar9 = *(arg1 + 0x8b8) + uVar5 * 0x2c + -0x2c;
code_r0x077eed84:
            if ((iVar9 != 0) && (*(iVar9 + 0x20) != '\0')) {
                if (*(iVar9 + 0x2a) == '\0') {
                    uVar12 = *(arg1 + 0x7fc);
                    uVar13 = *(iVar9 + 0x10);
                    uVar7 = *(iVar9 + 0xc) >> (uVar12 & 0x1f);
                    if (uVar7 < 2) {
                        uVar7 = 1;
                    }
                    if (*(iVar9 + 0x29) != '\0') {
                        uVar13 = uVar13 + 1 >> 1;
                    }
                }
                else {
                    uVar12 = *(arg1 + 0x7fc);
                    fVar15 = NEON_ucvtf(*(iVar9 + 0x10));
                    uVar7 = *(iVar9 + 0xc) + *(arg1 + 0x124) * 0.5;
                    uVar13 = fVar15 + *(arg1 + 0x128) * 0.5;
                    if (uVar7 < 2) {
                        uVar7 = 1;
                    }
                    uVar7 = uVar7 >> (uVar12 & 0x1f);
                    if (uVar7 < 2) {
                        uVar7 = 1;
                    }
                    if (uVar13 < 2) {
                        uVar13 = 1;
                    }
                }
                uVar13 = uVar13 >> (uVar12 & 0x1f);
                if (uVar13 < 2) {
                    uVar13 = 1;
                }
                cVar2 = *(arg1 + 0x120);
                goto joined_r0x077eed40;
            }
        }
        uVar7 = 0;
        uVar13 = 0;
code_r0x077eedf0:
        cVar2 = *(arg1 + 0x120);
    }
joined_r0x077eed40:
    if (((cVar2 != '\0') && (iVar1 = *(arg1 + 0x7c4), iVar1 != 0)) &&
       ((uVar6 = func_0x077fb274(arg1,iVar1), (uVar6 & 1) != 0 ||
        (uVar5 = func_0x077fb274(arg1,uVar5), (uVar5 & 1) != 0)))) {
        if (iVar1 == -1) {
            uVar12 = *(arg1 + 0x470c);
            uVar10 = *(arg1 + 0x4710);
        }
        else {
            iVar9 = func_0x077f725c(arg1 + 0x8b8,iVar1);
            if (iVar9 == 0) goto code_r0x077eef48;
            if (*(iVar9 + 0x2a) == '\0') {
                uVar10 = *(iVar9 + 0x10);
                uVar11 = *(arg1 + 0x7cc);
                uVar12 = *(iVar9 + 0xc) >> (uVar11 & 0x1f);
                if (uVar12 < 2) {
                    uVar12 = 1;
                }
                if (*(iVar9 + 0x29) != '\0') {
                    uVar10 = uVar10 + 1 >> 1;
                }
            }
            else {
                uVar11 = *(arg1 + 0x7cc);
                fVar15 = NEON_ucvtf(*(iVar9 + 0x10));
                uVar12 = *(iVar9 + 0xc) + *(arg1 + 0x124) * 0.5;
                if (uVar12 < 2) {
                    uVar12 = 1;
                }
                uVar10 = fVar15 + *(arg1 + 0x128) * 0.5;
                uVar12 = uVar12 >> (uVar11 & 0x1f);
                if (uVar12 < 2) {
                    uVar12 = 1;
                }
                if (uVar10 < 2) {
                    uVar10 = 1;
                }
            }
            uVar10 = uVar10 >> (uVar11 & 0x1f);
            if (uVar10 < 2) {
                uVar10 = 1;
            }
        }
        if (0 < uVar12) {
            uVar11 = *(arg1 + 0x4710);
            uVar3 = *(arg1 + 0x470c);
            if (uVar8 != 0xffffffff) {
                uVar11 = uVar13;
                uVar3 = uVar7;
            }
            if (uVar3 != uVar12 || uVar11 != uVar10) {
                uVar7 = uVar12;
                uVar13 = uVar10;
            }
        }
    }
code_r0x077eef48:
    if (uVar7 < 1) {
        return false;
    }
    if (uVar13 < 1) {
        return false;
    }
    func_0x077fc544(0);
    