void fcn.077ebb94(int64_t arg1,int64_t arg2,int64_t arg3)

{
    uint32_t uVar1;
    int iVar2;
    uint32_t uVar3;
    ulong uStack_80;
    ulong uStack_78;
    ulong uStack_70;
    ulong uStack_68;
    ulong uStack_60;
    ulong uStack_58;
    ulong uStack_50;
    ulong uStack_48;
    ulong uStack_40;
    ulong uStack_38;
    ulong uStack_30;
    ulong uStack_28;
    
    uStack_78 = 0;
    uStack_80 = 0;
    uStack_68 = 0;
    uStack_70 = 0;
    uStack_58 = 0;
    uStack_60 = 0;
    uStack_48 = 0;
    uStack_50 = 0;
    uStack_38 = 0;
    uStack_40 = 0;
    uStack_28 = 0;
    uStack_30 = 0;
    uVar3 = arg2;
    if ((arg2 & 1U) != 0) {
        uStack_78 = *(arg3 + 8);
        uStack_80 = *arg3;
    }
    if ((uVar3 >> 1 & 1) != 0) {
        uStack_68 = *(arg3 + 0x18);
        uStack_70 = *(arg3 + 0x10);
    }
    if ((uVar3 >> 2 & 1) != 0) {
        uStack_58 = *(arg3 + 0x28);
        uStack_60 = *(arg3 + 0x20);
    }
    if ((uVar3 >> 3 & 1) != 0) {
        uStack_48 = *(arg3 + 0x38);
        uStack_50 = *(arg3 + 0x30);
    }
    if ((uVar3 >> 4 & 1) != 0) {
        uStack_38 = *(arg3 + 0x48);
        uStack_40 = *(arg3 + 0x40);
    }
    if ((uVar3 >> 5 & 1) != 0) {
        uStack_28 = *(arg3 + 0x58);
        uStack_30 = *(arg3 + 0x50);
    }
    if (((uVar3 & 0x3f) != *(arg1 + 0xc)) || (iVar2 = func_0x07849a50(&uStack_80,arg1 + 0x18,0x60), iVar2 != 0)) {
        *(arg1 + 0xc) = uVar3 & 0x3f;
        *(arg1 + 0x40) = uStack_58;
        *(arg1 + 0x38) = uStack_60;
        *(arg1 + 0x50) = uStack_48;
        *(arg1 + 0x48) = uStack_50;
        *(arg1 + 0x60) = uStack_38;
        *(arg1 + 0x58) = uStack_40;
        *(arg1 + 0x70) = uStack_28;
        *(arg1 + 0x68) = uStack_30;
        *(arg1 + 0x20) = uStack_78;
        *(arg1 + 0x18) = uStack_80;
        *(arg1 + 0x30) = uStack_68;
        *(arg1 + 0x28) = uStack_70;
        func_0x077f9928(arg1);
        if (*(arg1 + 8) != '\0') {
            if (*(arg1 + 8) != '\0') {
                uVar3 = *(arg1 + 0xc);
                uVar1 = *(arg1 + 0x14);
                if (uVar3 != uVar1) {
                    if ((uVar1 < 0) || (((uVar3 ^ (uVar1 & 1) == 0) & 1) == 0)) {
                        if ((uVar3 & 1) == 0) {
                            