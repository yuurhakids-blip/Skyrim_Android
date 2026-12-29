void fcn.077f1698(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    int64_t iVar1;
    uint32_t uVar2;
    bool bVar3;
    int iVar4;
    uint32_t uVar5;
    uint32_t uVar6;
    uint32_t uVar7;
    int64_t *piVar8;
    uint64_t uVar9;
    int64_t iVar10;
    uint64_t uVar11;
    uint64_t uVar12;
    uint64_t uVar13;
    uint64_t uVar14;
    
    uVar6 = arg5;
    uVar7 = 0xe0;
    if ((arg2 & 0xffU) == 0) {
        uVar7 = 0x100;
    }
    uVar5 = arg3;
    if (uVar7 < uVar5 || uVar7 - uVar5 == 0) {
        return;
    }
    if (uVar6 == 0) {
        return;
    }
    uVar14 = (arg2 & 0xffU) != 0;
    uVar2 = uVar7 - uVar5;
    if (uVar6 + uVar5 <= uVar7) {
        uVar2 = uVar6;
    }
    iVar1 = arg1 + uVar14 * 0x1000 + (uVar5 << 2) * 4;
    iVar4 = func_0x07849a50(iVar1 + 0xedc,arg4,uVar2 << 4);
    if (iVar4 == 0) {
        *(arg1 + 0x230) = *(arg1 + 0x230) + 1;
        return;
    }
    func_0x07849610(iVar1 + 0xedc,arg4,uVar2 << 4);
    iVar1 = arg1 + uVar14 * 4;
    *(iVar1 + 17000) = *(iVar1 + 17000) + 1;
    if (uVar5 << 4 < *(iVar1 + 0x67c)) {
        *(iVar1 + 0x67c) = uVar5 << 4;
    }
    uVar2 = uVar2 + uVar5;
    iVar1 = *(arg1 + 12000) + 1;
    *(arg1 + 12000) = iVar1;
    if (uVar5 < uVar2) {
        uVar11 = arg3 & 0xffffffff;
        uVar9 = uVar2 - uVar11;
        if (3 < uVar9) {
            iVar10 = uVar11 * 8;
            uVar12 = uVar9 & 0xfffffffffffffffc;
            uVar11 = uVar12 + uVar11;
            piVar8 = uVar14 * 0x800 + iVar10 + arg1 + 0x2ef8;
            uVar13 = uVar12;
            do {
                piVar8[-1] = iVar1;
                piVar8[-2] = iVar1;
                piVar8[1] = iVar1;
                *piVar8 = iVar1;
                uVar13 = uVar13 - 4;
                piVar8 = piVar8 + 4;
            } while (uVar13 != 0);
            if (uVar9 == uVar12) goto code_r0x077f17d0;
        }
        iVar10 = uVar2 - uVar11;
        piVar8 = uVar14 * 0x800 + uVar11 * 8 + arg1 + 0x2ee8;
        do {
            iVar10 = iVar10 + -1;
            *piVar8 = iVar1;
            piVar8 = piVar8 + 1;
        } while (iVar10 != 0);
    }
code_r0x077f17d0:
    uVar11 = uVar5 >> 4;
    uVar2 = uVar2 - 1;
    if (uVar5 >> 4 <= uVar2 >> 4) {
        uVar9 = ((uVar2 >> 4) + 1) - uVar11;
        if (3 < uVar9) {
            iVar10 = uVar11 * 8;
            uVar12 = uVar9 & 0xfffffffffffffffc;
            uVar11 = uVar12 + uVar11;
            piVar8 = uVar14 * 0x80 + iVar10 + arg1 + 0x3ef8;
            uVar13 = uVar12;
            do {
                piVar8[-1] = iVar1;
                piVar8[-2] = iVar1;
                piVar8[1] = iVar1;
                *piVar8 = iVar1;
                uVar13 = uVar13 - 4;
                piVar8 = piVar8 + 4;
            } while (uVar13 != 0);
            if (uVar9 == uVar12) {
                return;
            }
        }
        iVar10 = (uVar2 >> 4 ^ 0xffffffffffffffff) + uVar11;
        piVar8 = uVar14 * 0x80 + uVar11 * 8 + arg1 + 0x3ee8;
        do {
            bVar3 = iVar10 != -1;
            iVar10 = iVar10 + 1;
            *piVar8 = iVar1;
            piVar8 = piVar8 + 1;
        } while (bVar3);
    }
    return;
}


void 