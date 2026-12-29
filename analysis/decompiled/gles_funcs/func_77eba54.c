void fcn.077eba54(float arg6,float arg7,float arg8,float arg9,int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4
                 ,int64_t arg5)

{
    int64_t iVar1;
    ulong uVar2;
    uint32_t uVar3;
    int iVar4;
    uint32_t uVar5;
    int iVar6;
    int64_t iVar7;
    float *pfVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    float fVar11;
    ulong uVar12;
    float fVar13;
    float fVar14;
    int iVar15;
    
    iVar6 = arg5;
    uVar9 = arg5 & 0xffffffff;
    uVar10 = arg4 & 0xffffffff;
    iVar15 = arg2;
    *(arg1 + 0x89c) = iVar15;
    iVar4 = arg3;
    *(arg1 + 0x8a0) = iVar4;
    *(arg1 + 0x8a4) = arg4;
    *(arg1 + 0x8a8) = iVar6;
    *(arg1 + 0x8ac) = arg6;
    *(arg1 + 0x8b0) = arg7;
    if (*(arg1 + 0xdd) == '\0') {
        if (*(arg1 + 0x121) != '\0') {
            uVar3 = iVar15 + *(arg1 + 0x124) * 0.5;
            arg2 = uVar3;
            uVar5 = iVar4 + *(arg1 + 0x128) * 0.5;
            arg3 = uVar5;
            uVar10 = (arg4 + iVar15 + *(arg1 + 0x124) * 0.5) - uVar3;
            uVar9 = (iVar6 + iVar4 + *(arg1 + 0x128) * 0.5) - uVar5;
        }
    }
    else {
        arg3 = iVar4 >> 1;
        uVar9 = (iVar6 + iVar4 + 1 >> 1) - (iVar4 >> 1);
    }
    