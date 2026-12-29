void fcn.077ebb7c(float arg4,float arg5,int64_t arg1,int64_t arg2,int64_t arg3)

{
    int iVar1;
    int iVar2;
    int iVar3;
    uint64_t uVar4;
    uint64_t uVar5;
    ulong uVar6;
    
    *(arg1 + 0x4714) = arg2;
    uVar6 = *arg3;
    *(arg1 + 0x4720) = *(arg3 + 8);
    *(arg1 + 0x4718) = uVar6;
    if (*(arg1 + 0x4714) == '\0') {
                (**0x79f70b8)(0xc11);
        return;
    }
    if (*(arg1 + 0xdd) == '\0') {
        if (*(arg1 + 0x121) == '\0') {
            uVar4 = *(arg1 + 0x4718);
            uVar5 = *(arg1 + 0x4720);
        }
        else {
            iVar1 = *(arg1 + 0x4718);
            iVar2 = iVar1 + *(arg1 + 0x124) * 0.5;
            iVar3 = *(arg1 + 0x471c) + *(arg1 + 0x128) * 0.5;
            uVar4 = CONCAT44(iVar3,iVar2);
            uVar5 = CONCAT44((*(arg1 + 0x4724) + *(arg1 + 0x471c) + *(arg1 + 0x128) * 0.5) - iVar3,
                             (*(arg1 + 0x4720) + iVar1 + *(arg1 + 0x124) * 0.5) - iVar2);
        }
    }
    else {
        iVar1 = *(arg1 + 0x471c) >> 1;
        uVar4 = CONCAT44(iVar1,*(arg1 + 0x4718));
        uVar5 = CONCAT44((*(arg1 + 0x471c) + *(arg1 + 0x4724) + 1 >> 1) - iVar1,*(arg1 + 0x4720));
    }
    