void fcn.077f1978(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    uint uVar1;
    uint32_t uVar2;
    int64_t iVar3;
    uint32_t uVar4;
    int iVar5;
    uint64_t uVar6;
    
    uVar6 = arg4 & 0xffffffff;
    iVar3 = func_0x077ff544();
    iVar5 = arg4;
    if ((iVar5 == 0) || (iVar3 == 0)) {
        return;
    }
    uVar1 = func_0x077ffd50(arg1,iVar3,arg1 + 0xe08,0,0);
    func_0x077ffbc4(arg1,iVar3,uVar1);
    uVar2 = arg2 & 0xff;
    if (uVar2 < 3) {
        if (uVar2 == 1) {
            func_0x07800398(arg1,arg4 & 0xffffffff);
            uVar2 = 0;
            goto code_r0x077f1a98;
        }
        if (uVar2 == 2) {
            uVar6 = iVar5 << 1;
            func_0x07800398(arg1,uVar6);
            uVar2 = 1;
            goto code_r0x077f1a98;
        }
    }
    else {
        if (uVar2 == 3) {
            uVar6 = iVar5 + 1;
            func_0x07800398(arg1,uVar6);
            uVar2 = 3;
            goto code_r0x077f1a98;
        }
        if (uVar2 == 4) {
            uVar6 = iVar5 * 3;
            func_0x07800398(arg1,uVar6);
            uVar2 = 4;
            goto code_r0x077f1a98;
        }
    }
    uVar6 = iVar5 + 2;
    func_0x07800398(arg1,uVar6);
    uVar2 = arg2 & 0xff;
    uVar4 = 4;
    if (uVar2 == 5) {
        uVar4 = 5;
    }
    if (uVar2 != 6) {
        uVar2 = uVar4;
    }
code_r0x077f1a98:
            (**0x79f70e0)(uVar2,arg3 & 0xffffffff,uVar6);
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings


void 