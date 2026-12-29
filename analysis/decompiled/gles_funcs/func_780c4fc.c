void fcn.0780c4fc(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    int *piVar1;
    ulong *puVar2;
    uint uVar3;
    uint uVar4;
    char cVar5;
    char cVar6;
    int iVar7;
    int iVar8;
    int iVar9;
    uint64_t uVar10;
    int64_t *piVar11;
    int64_t iVar12;
    
    cVar5 = *(arg1 + 0x8c);
    iVar9 = arg2;
    if (cVar5 != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        uVar3 = 0;
        if (iVar9 != 0) {
            uVar3 = arg3;
        }
        uVar4 = 0;
        if (iVar9 != 0) {
            uVar4 = arg4;
        }
        *(arg1 + 0xe8) = iVar9;
        *(arg1 + 0xec) = uVar3;
        *(arg1 + 0xf0) = uVar4;
        if (((*(arg1 + 0x1a4) != '\0') && (*(arg1 + 0x1a5) == '\0')) &&
           (uVar10 = func_0x078158cc(arg1 + 0xb8), (uVar10 & 1) == 0)) {
            func_0x07814648(arg1);
        }
    }
    piVar1 = arg1 + 0x2b0;
    iVar12 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar12) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar6 = *(arg1 + 0x268);
    }
    else {
        iVar7 = func_0x07844bc0(0,1,piVar1);
        if (iVar7 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar7 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar8 = func_0x07844bc0(0,1,piVar1);
                    if (iVar8 == 0) goto code_r0x0780c674;
                }
                else {
                    iVar8 = 0;
                }
                iVar7 = iVar7 + -1;
                Yield();
            } while (iVar7 != 0);
            if (iVar8 != 2) goto code_r0x0780c640;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780c640:
                iVar7 = func_0x07844d50(2,piVar1);
            } while (iVar7 != 0);
code_r0x0780c674:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar12;
        *(arg1 + 0x2c4) = 1;
        cVar6 = *(arg1 + 0x268);
    }
    if (cVar6 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar11 = *(arg1 + 0x2d0);
    iVar12 = piVar11[2];
    uVar10 = iVar12 + 0x30;
    if (piVar11[1] < uVar10) {
        piVar11 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar11;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar11;
        iVar12 = piVar11[2];
        uVar10 = iVar12 + 0x30;
    }
    piVar11[2] = uVar10;
    puVar2 = *piVar11 + iVar12;
    *(puVar2 + 1) = 0x30;
    *(puVar2 + 5) = 0x30;
    puVar2[2] = arg1;
    *(puVar2 + 3) = iVar9;
    *(puVar2 + 0x1c) = arg3;
    *(puVar2 + 4) = arg4;
    *puVar2 = 0x7816318;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    