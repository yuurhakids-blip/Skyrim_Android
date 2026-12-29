void fcn.077edae8(double arg5,ulong noname_1,double arg6,int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    uint32_t uVar1;
    uint32_t uVar2;
    bool bVar3;
    int iVar4;
    int64_t iVar5;
    int iVar6;
    int iVar7;
    uint64_t uVar8;
    ulong uVar9;
    ulong uVar10;
    uint64_t uVar11;
    float fVar12;
    float fVar13;
    
    if (((*(arg1 + 0x7f4) != arg2) || (*(arg1 + 0x7f8) != arg3)) || (*(arg1 + 0x7fc) != arg4)) {
        *(arg1 + 0x7f4) = arg2;
        *(arg1 + 0x7f8) = arg3;
        *(arg1 + 0x7fc) = arg4;
        *(arg1 + 0x800) = 1;
    }
    if ((*(arg1 + 0x120) == '\0') || (*(arg1 + 0x7c4) != 0)) {
        return;
    }
    bVar3 = false;
    if (*(arg1 + 0x120) == '\0') goto code_r0x077fcf48;
    uVar2 = *(arg1 + 0x7c4);
    if (uVar2 == 0) {
        uVar2 = *(arg1 + 0x7f4);
        if (1 < uVar2 + 1) {
            uVar1 = uVar2 + 0xc0000000;
            if (uVar1 < 0xbfffffff) {
                if (uVar1 < (*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                    iVar5 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
code_r0x077fcf28:
                    bVar3 = false;
                    if (iVar5 == 0) goto code_r0x077fcf48;
                    goto code_r0x077fcf2c;
                }
            }
            else if (uVar2 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar5 = *(arg1 + 0x8b8) + uVar2 * 0x2c + -0x2c;
                goto code_r0x077fcf28;
            }
        }
    }
    else if (1 < uVar2 + 1) {
        uVar1 = uVar2 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if (uVar1 < (*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar5 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
code_r0x077fcee8:
                if (iVar5 == 0) {
                    bVar3 = false;
                    goto code_r0x077fcf48;
                }
code_r0x077fcf2c:
                if (*(iVar5 + 0x20) != '\0') {
                    bVar3 = *(iVar5 + 0x2a) != '\0';
                    goto code_r0x077fcf48;
                }
            }
        }
        else if (uVar2 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
            iVar5 = *(arg1 + 0x8b8) + uVar2 * 0x2c + -0x2c;
            goto code_r0x077fcee8;
        }
    }
    bVar3 = false;
code_r0x077fcf48:
    if (*(arg1 + 0x121) == bVar3) {
        return;
    }
    uVar8 = *(arg1 + 0x89c);
    uVar11 = *(arg1 + 0x8a4);
    *(arg1 + 0x121) = bVar3;
    iVar7 = uVar8 >> 0x20;
    iVar4 = uVar11 >> 0x20;
    if (*(arg1 + 0xdd) == '\0') {
        if (bVar3 != false) {
            uVar9 = NEON_scvtf(uVar8,4);
            uVar10 = NEON_scvtf(CONCAT44(iVar4 + iVar7,uVar11 + uVar8),4);
            fVar12 = *(arg1 + 0x124);
            fVar13 = *(arg1 + 0x124) >> 0x20;
            iVar7 = fVar12 * uVar9 + 0.5;
            iVar4 = fVar13 * (uVar9 >> 0x20) + 0.5;
            uVar8 = CONCAT44(iVar4,iVar7);
            uVar11 = CONCAT44((fVar13 * (uVar10 >> 0x20) + 0.5) - iVar4,(fVar12 * uVar10 + 0.5) - iVar7);
        }
    }
    else {
        uVar8 = CONCAT44(iVar7 >> 1,uVar8);
        uVar11 = CONCAT44((iVar4 + iVar7 + 1 >> 1) - (iVar7 >> 1),uVar11);
    }
    