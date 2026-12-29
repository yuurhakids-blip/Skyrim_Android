ulong fcn.0780d318(int64_t arg1,int64_t arg2)

{
    int *piVar1;
    ulong *puVar2;
    uint uVar3;
    char cVar4;
    char cVar5;
    int *piVar6;
    int iVar7;
    int iVar8;
    int64_t *piVar9;
    uint64_t uVar10;
    int64_t iVar11;
    int *piStack_60;
    uint uStack_58;
    uchar uStack_54;
    
    cVar4 = *(arg1 + 0x8c);
    if (cVar4 != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        piVar1 = arg1 + 0xe8;
        iVar8 = *piVar1;
        piVar6 = *piVar1;
        piVar1 = *piVar1;
        uVar3 = *(arg1 + 0xf0);
        if ((*(arg1 + 0x1a4) != '\0') && (*(arg1 + 0x1a5) == '\0')) {
            func_0x07814648(arg1);
        }
        func_0x07812da4(arg1 + 0xb8);
        if ((iVar8 != 0) && (*(arg1 + 0x1e8) != 0)) {
            uStack_54 = 1;
            piStack_60 = piVar1;
            uStack_58 = uVar3;
            func_0x07814aa0(arg1 + 0xb8,&piStack_60,1,0,0,0);
            uStack_54 = 1;
            piStack_60 = piVar6;
            uStack_58 = uVar3;
            func_0x07814aa0(arg1 + 0xb8,&piStack_60,2,0,0,0);
            uStack_58 = 0;
            piStack_60 = arg2 & 0xffffffff;
            uStack_54 = 1;
            func_0x07814aa0(arg1 + 0xb8,&piStack_60,1,1,0,0);
            uStack_58 = 0;
            piStack_60 = arg2 & 0xffffffff;
            uStack_54 = 1;
            func_0x07814aa0(arg1 + 0xb8,&piStack_60,2,1,0,0);
        }
    }
    piVar1 = arg1 + 0x2b0;
    iVar11 = tpidr_el0;
    piStack_60 = piVar1;
    if (*(arg1 + 0x2b8) == iVar11) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar5 = *(arg1 + 0x268);
    }
    else {
        iVar8 = func_0x07844bc0(0,1,piVar1);
        if (iVar8 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar8 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar7 = func_0x07844bc0(0,1,piVar1);
                    if (iVar7 == 0) goto code_r0x0780d514;
                }
                else {
                    iVar7 = 0;
                }
                iVar8 = iVar8 + -1;
                Yield();
            } while (iVar8 != 0);
            if (iVar7 != 2) goto code_r0x0780d4e0;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780d4e0:
                iVar8 = func_0x07844d50(2,piVar1);
            } while (iVar8 != 0);
code_r0x0780d514:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar11;
        *(arg1 + 0x2c4) = 1;
        cVar5 = *(arg1 + 0x268);
    }
    if (cVar5 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar9 = *(arg1 + 0x2d0);
    iVar11 = piVar9[2];
    uVar10 = iVar11 + 0x30;
    if (piVar9[1] < uVar10) {
        piVar9 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar9;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar9;
        iVar11 = piVar9[2];
        uVar10 = iVar11 + 0x30;
    }
    piVar9[2] = uVar10;
    puVar2 = *piVar9 + iVar11;
    puVar2[2] = arg1;
    puVar2[3] = arg2 & 0xffffffff;
    *(puVar2 + 1) = 0x30;
    *(puVar2 + 4) = 0x30;
    *puVar2 = 0x781642c;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    