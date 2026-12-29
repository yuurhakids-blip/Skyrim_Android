void fcn.077f1e08(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    uint32_t uVar1;
    int *piVar2;
    bool bVar3;
    int iVar4;
    int iVar5;
    uint uVar6;
    int64_t iVar7;
    int iVar8;
    int iStack_100;
    int iStack_fc;
    int iStack_f8;
    uint uStack_f4;
    uint uStack_f0;
    uint uStack_ec;
    uint uStack_e8;
    uint uStack_e4;
    uint uStack_e0;
    uint uStack_dc;
    uint uStack_d8;
    uint uStack_d4;
    int iStack_d0;
    ulong uStack_cc;
    ulong uStack_c4;
    ulong uStack_bc;
    ulong uStack_b4;
    ulong uStack_ac;
    ulong uStack_a4;
    ulong uStack_9c;
    ulong uStack_94;
    ulong uStack_8c;
    ulong uStack_84;
    ulong uStack_7c;
    ulong uStack_74;
    ulong uStack_6c;
    ulong uStack_64;
    ulong uStack_5c;
    ulong uStack_54;
    ulong uStack_4c;
    uint uStack_44;
    
    iVar8 = arg3;
    iVar7 = func_0x077ff544();
    if (arg4 == 0) {
        return;
    }
    if (iVar8 == 0) {
        return;
    }
    if (iVar7 == 0) {
        return;
    }
    uVar1 = arg2 & 0xff;
    if (uVar1 < 3) {
        if (uVar1 == 1) goto code_r0x077f1e94;
        if (uVar1 == 2) {
            iVar8 = iVar8 << 1;
            goto code_r0x077f1e94;
        }
    }
    else {
        if (uVar1 == 3) {
            iVar8 = iVar8 + 1;
            goto code_r0x077f1e94;
        }
        if (uVar1 == 4) {
            iVar8 = iVar8 * 3;
            goto code_r0x077f1e94;
        }
    }
    iVar8 = iVar8 + 2;
code_r0x077f1e94:
    iVar4 = func_0x078020ec(arg1,*(arg1 + 0xec8),arg1 + 0xed0,arg4,iVar8 * arg5);
    if (iVar4 != -1) {
        iVar5 = *(arg1 + 0x6a0);
        if (iVar5 == 0) {
            bVar3 = *(arg1 + 0x1d0) != 0;
            piVar2 = arg1 + 0xec8;
            if (bVar3) {
                piVar2 = arg1 + 0x1cc;
            }
            iStack_100 = *piVar2;
            iStack_f8 = CONCAT13(iStack_f8._3_1_,0x10100);
            iStack_fc = 0x400000;
            if (bVar3) {
                iStack_fc = *(arg1 + 0x1d8);
            }
            uStack_e8 = 0;
            uStack_e4 = 0;
            uStack_f0 = 0;
            uStack_ec = 0;
            uStack_d8 = 0;
            uStack_d4 = 0;
            uStack_e0 = 0;
            uStack_dc = 0;
            uStack_cc = uStack_cc._5_3_ << 0x28;
            iStack_d0 = iStack_100;
            iVar5 = func_0x077fb5a0(arg1 + 0xd08,&iStack_100);
            *(arg1 + 0x6a0) = iVar5;
            if (CONCAT44(uStack_ec,uStack_f0) != 0) {
                /*_ZdlPv*/operator delete(void*)(CONCAT44(uStack_ec,uStack_f0));
                iVar5 = *(arg1 + 0x6a0);
            }
        }
        uStack_6c = *(arg1 + 0xe9c);
        uStack_74 = *(arg1 + 0xe94);
        uStack_5c = *(arg1 + 0xeac);
        uStack_64 = *(arg1 + 0xea4);
        uStack_4c = *(arg1 + 0xebc);
        uStack_54 = *(arg1 + 0xeb4);
        uStack_ac = *(arg1 + 0xe5c);
        uStack_b4 = *(arg1 + 0xe54);
        uStack_9c = *(arg1 + 0xe6c);
        uStack_a4 = *(arg1 + 0xe64);
        uStack_8c = *(arg1 + 0xe7c);
        uStack_94 = *(arg1 + 0xe74);
        uStack_7c = *(arg1 + 0xe8c);
        uStack_84 = *(arg1 + 0xe84);
        uStack_ec = *(arg1 + 0xe1c);
        uStack_e8 = *(arg1 + 0xe1c) >> 0x20;
        uStack_f4 = *(arg1 + 0xe14);
        uStack_f0 = *(arg1 + 0xe14) >> 0x20;
        uStack_dc = *(arg1 + 0xe2c);
        uStack_d8 = *(arg1 + 0xe2c) >> 0x20;
        uStack_e4 = *(arg1 + 0xe24);
        uStack_e0 = *(arg1 + 0xe24) >> 0x20;
        uStack_cc = *(arg1 + 0xe3c);
        uStack_bc = *(arg1 + 0xe4c);
        uStack_c4 = *(arg1 + 0xe44);
        uStack_44 = *(arg1 + 0xec4);
        uStack_d4 = *(arg1 + 0xe34);
        iStack_d0 = *(arg1 + 0xe34) >> 0x20;
        iStack_100 = iVar5;
        iStack_fc = iVar4;
        iStack_f8 = arg5;
        uVar6 = func_0x077ffd50(arg1,iVar7,&iStack_100,0,0);
        func_0x077ffbc4(arg1,iVar7,uVar6);
        func_0x07800398(arg1,iVar8);
        uVar1 = arg2 - 1;
        if ((uVar1 & 0xff) < 6) {
            uVar6 = *((uVar1 & 0xff) * 4 + 0x4a7cf0);
        }
        else {
            uVar6 = 4;
        }
        func_0x0784af80(uVar6,0,iVar8);
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings


void 