void fcn.077fe490(int64_t arg1,int64_t arg2)
{
    int iVar1;
    uint uVar2;
    int iVar3;
    uchar *puVar4;
    int iStack_b4;
    ulong uStack_b0;
    uint uStack_a8;
    int iStack_a4;
    int16_t iStack_a0;
    int iStack_64;
    
    if (*(arg1 + 0x4703) != '\0') {
        iVar1 = func_0x0784bae0(*arg2,0x2e9fc);
        if (iVar1 != -1) {
            iStack_a4 = 0;
            func_0x0784baf0(*arg2,iVar1,0x8a40,&iStack_a4);
            func_0x0784bb00(*arg2,iVar1,0);
            *(arg2 + 0x180) = iStack_a4;
        }
        iVar1 = func_0x0784bae0(*arg2,0x52b31);
        if (iVar1 != -1) {
            iStack_a4 = 0;
            func_0x0784baf0(*arg2,iVar1,0x8a40,&iStack_a4);
            func_0x0784bb00(*arg2,iVar1,1);
            *(arg2 + 0x184) = iStack_a4;
        }
    }
    uVar2 = func_0x0784b230(*arg2,0x3c93a);
    *(arg2 + 0xa0) = uVar2;
    uVar2 = func_0x0784b230(*arg2,0x59c8b);
    *(arg2 + 0xa4) = uVar2;
    uVar2 = func_0x0784b230(*arg2,0x40034);
    *(arg2 + 0xa8) = uVar2;
    uVar2 = func_0x0784b230(*arg2,0x2b888);
    *(arg2 + 0x88) = uVar2;
    uVar2 = func_0x0784b230(*arg2,0x28876);
    *(arg2 + 0x90) = uVar2;
    uVar2 = func_0x0784b230(*arg2,0x33657);
    *(arg2 + 0x94) = uVar2;
    uVar2 = func_0x0784b230(*arg2,0x48475);
    *(arg2 + 0x98) = uVar2;
    iStack_64 = 0;
    func_0x0784b690(*arg2,0x8b86,&iStack_64);
    if (0 < iStack_64) {
        iVar1 = 0;
        do {
            uStack_a8 = 0;
            uStack_b0 = 0;
            func_0x0784bb10(*arg2,iVar1,0x40,&uStack_b0,&uStack_a8,&uStack_b0 + 4,&iStack_a4);
            puVar4 = func_0x07849700(&iStack_a4,0x5b);
            if (puVar4 != NULL) {
                *puVar4 = 0;
            }
            if (iStack_a4 == 0x765f626c && iStack_a0 == 99) {
                uVar2 = func_0x0784b230(*arg2,0x431a9);
                *(arg2 + 0x40) = uVar2;
                *(arg2 + 0x58) = uStack_a8;
            }
            if (iStack_a4 == 0x705f626c && iStack_a0 == 99) {
                uVar2 = func_0x0784b230(*arg2,0x49dbe);
                *(arg2 + 0x44) = uVar2;
                *(arg2 + 0x5c) = uStack_a8;
            }
            if (iStack_a4 == 0x765f626c && iStack_a0 == 0x69) {
                uVar2 = func_0x0784b230(*arg2,0x58709);
                *(arg2 + 0x48) = uVar2;
                *(arg2 + 0x60) = uStack_a8;
            }
            if (iStack_a4 == 0x705f626c && iStack_a0 == 0x69) {
                uVar2 = func_0x0784b230(*arg2,0x36986);
                *(arg2 + 0x4c) = uVar2;
                *(arg2 + 100) = uStack_a8;
            }
            if (iStack_a4 == 0x765f626c && iStack_a0 == 0x62) {
                uVar2 = func_0x0784b230(*arg2,0x51164);
                *(arg2 + 0x50) = uVar2;
                *(arg2 + 0x68) = uStack_a8;
            }
            if (iStack_a4 == 0x705f626c && iStack_a0 == 0x62) {
                uVar2 = func_0x0784b230(*arg2,0x3afbb);
                *(arg2 + 0x54) = uVar2;
                *(arg2 + 0x6c) = uStack_a8;
            }
            iStack_b4 = 0;
            iVar3 = func_0x0784a230(&iStack_a4,0x302c1,&iStack_b4);
            if (iVar3 == 1) {
                uVar2 = func_0x0784b230(*arg2,&iStack_a4);
                iVar3 = iStack_b4;
code_r0x077fe66c:
                func_0x077fe854(arg1,arg2,uVar2,iVar3);
            }
            else {
                iVar3 = func_0x0784a230(&iStack_a4,0x5b6aa,&iStack_b4);
                if (iVar3 == 1) {
                    uVar2 = func_0x0784b230(*arg2,&iStack_a4);
                    iVar3 = iStack_b4 + 0x10;
                    goto code_r0x077fe66c;
                }
            }
            iVar1 = iVar1 + 1;
        } while (iVar1 < iStack_64);
    }
    return;
}
