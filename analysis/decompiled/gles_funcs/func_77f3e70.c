void fcn.077f3e70(int64_t arg1,int64_t arg2,int64_t arg3)

{
    char cVar1;
    uint32_t uVar2;
    int64_t iVar3;
    
    uVar2 = arg2;
    if (uVar2 < 2) {
        uVar2 = 1;
    }
    iVar3 = 0;
    *(arg1 + 0x4298) = 0;
    *(arg1 + 0x4284) = uVar2;
    do {
        if (arg3 == 0) {
            *(arg1 + 0x4288 + iVar3) = 0;
        }
        else {
            cVar1 = *(arg3 + iVar3);
            *(arg1 + 0x4288 + iVar3) = cVar1;
            if (cVar1 != '\0') {
                *(arg1 + 0x4298) = 1;
            }
        }
        iVar3 = iVar3 + 1;
    } while (iVar3 != 0x10);
    return;
}


uint32_t 