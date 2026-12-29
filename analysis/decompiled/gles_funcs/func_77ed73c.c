void fcn.077ed73c(double arg4,ulong noname_1,double arg5,int64_t arg1,int64_t arg2,int64_t arg3)

{
    uint32_t uVar1;
    uint32_t uVar2;
    bool bVar3;
    uint32_t uVar4;
    int in_w3;
    int in_w4;
    int iVar5;
    int64_t iVar6;
    char cVar7;
    int iVar8;
    int64_t unaff_x19;
    uint64_t unaff_x20;
    uint64_t *unaff_x29;
    ulong unaff_x30;
    int iVar9;
    uint64_t uVar10;
    ulong uVar11;
    ulong uVar12;
    uint64_t uVar13;
    float fVar14;
    float fVar15;
    uint64_t auStack_40 [2];
    
    uVar4 = arg2;
    iVar9 = arg3;
    if ((uVar4 < 4) &&
       (((iVar6 = arg1 + (arg2 & 0xffffffffU) * 0xc, *(iVar6 + 0x7c4) != iVar9 ||
         (*(arg1 + (arg2 & 0xffffffffU) * 0xc + 0x7c8) != in_w3)) ||
        (*(arg1 + (arg2 & 0xffffffffU) * 0xc + 0x7cc) != in_w4)))) {
        *(iVar6 + 0x7c4) = iVar9;
        *(iVar6 + 0x7c8) = in_w3;
        *(iVar6 + 0x7cc) = in_w4;
        *(arg1 + 0x800) = 1;
    }
    uVar2 = iVar9 - 1;
    if (((uVar4 == 0) && (uVar2 < 0xfffffffe)) && (*(arg1 + 0x7a1) != '\0')) {
        uVar1 = iVar9 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if (uVar1 < (*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar6 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
joined_r0x077ed838:
                if (((iVar6 != 0) && (*(iVar6 + 0x20) != '\0')) && ((*(iVar6 + 9) == '\x12' && (*(iVar6 + 8) == '\0'))))
                {
                    *(arg1 + 0x7a4) = iVar9;
                }
            }
        }
        else if ((arg3 & 0xffffffffU) <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
            iVar6 = *(arg1 + 0x8b8) + uVar2 * 0x2c;
            goto joined_r0x077ed838;
        }
    }
    if ((uVar4 == 0) && (*(arg1 + 0xdc) != '\0')) {
        if (iVar9 == 0) goto code_r0x077ed974;
        if (iVar9 == -1) {
            cVar7 = '\x01';
code_r0x077ed978:
            bVar3 = false;
        }
        else {
            uVar1 = iVar9 + 0xc0000000;
            if (0xbffffffe < uVar1) {
                if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < (arg3 & 0xffffffffU))
                goto code_r0x077ed974;
                iVar6 = *(arg1 + 0x8b8) + (arg3 & 0xffffffffU) * 0x2c + -0x2c;
                cVar7 = '\0';
                if (iVar6 != 0) goto code_r0x077ed910;
                goto code_r0x077ed978;
            }
            if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) {
code_r0x077ed974:
                cVar7 = '\0';
                goto code_r0x077ed978;
            }
            iVar6 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
            if (iVar6 == 0) {
                cVar7 = '\0';
                goto code_r0x077ed978;
            }
code_r0x077ed910:
            if (*(iVar6 + 0x20) == '\0') goto code_r0x077ed974;
            cVar7 = *(iVar6 + 0x29);
            bVar3 = false;
            if ((iVar9 != -1) && (cVar7 != '\0')) {
                if (uVar1 < 0xbfffffff) {
                    if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) goto code_r0x077edadc;
                    iVar6 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
code_r0x077edac0:
                    if (iVar6 == 0) goto code_r0x077edadc;
                    bVar3 = *(iVar6 + 0x10) != *(arg1 + 0x4710);
                }
                else {
                    if ((arg3 & 0xffffffffU) <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                        iVar6 = *(arg1 + 0x8b8) + uVar2 * 0x2c;
                        goto code_r0x077edac0;
                    }
code_r0x077edadc:
                    bVar3 = false;
                }
                cVar7 = '\x01';
            }
        }
        *(arg1 + 0xde) = bVar3;
        if (*(arg1 + 0xdd) != cVar7) {
            unaff_x29 = auStack_40 + 2;
            *(arg1 + 0xdd) = cVar7;
            uVar10 = *(arg1 + 0x89c);
            auStack_40[0] = *(arg1 + 0x8a4);
            iVar9 = uVar10 >> 0x20;
            iVar5 = auStack_40[0] >> 0x20;
            if (cVar7 == '\0') {
                if (*(arg1 + 0x121) != '\0') {
                    uVar11 = NEON_scvtf(uVar10,4);
                    uVar12 = NEON_scvtf(CONCAT44(iVar5 + iVar9,auStack_40[0] + uVar10),4);
                    fVar14 = *(arg1 + 0x124);
                    fVar15 = *(arg1 + 0x124) >> 0x20;
                    iVar9 = fVar14 * uVar11 + 0.5;
                    iVar5 = fVar15 * (uVar11 >> 0x20) + 0.5;
                    uVar10 = CONCAT44(iVar5,iVar9);
                    auStack_40[0] = CONCAT44((fVar15 * (uVar12 >> 0x20) + 0.5) - iVar5,(fVar14 * uVar12 + 0.5) - iVar9)
                    ;
                }
            }
            else {
                uVar10 = CONCAT44(iVar9 >> 1,uVar10);
                auStack_40[0] = CONCAT44((iVar5 + iVar9 + 1 >> 1) - (iVar9 >> 1),auStack_40[0]);
            }
            unaff_x20 = arg2 & 0xffffffff;
            auStack_40[1] = 0;
            