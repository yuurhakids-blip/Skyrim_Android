void fcn.077ed518(int64_t arg1,int64_t arg2)

{
    uint32_t uVar1;
    int iVar2;
    uint *puVar3;
    
    iVar2 = arg2;
    uVar1 = iVar2 + 0xc0000000;
    if (uVar1 < 0xbfffffff) {
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) {
            return;
        }
        puVar3 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
    }
    else {
        if (iVar2 == 0) {
            return;
        }
        if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < (arg2 & 0xffffffffU)) {
            return;
        }
        puVar3 = *(arg1 + 0x8b8) + (iVar2 - 1) * 0x2c;
    }
    if ((puVar3 == NULL) || (*(puVar3 + 8) == '\0')) {
        return;
    }
    if (*(arg1 + 0xc2c) != 0x14) {
        