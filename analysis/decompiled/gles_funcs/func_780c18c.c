void fcn.0780c18c(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    ulong *puVar1;
    char cVar2;
    uint32_t uVar3;
    bool bVar4;
    int iVar5;
    int iVar6;
    int iVar7;
    int64_t *piVar8;
    uint64_t uVar9;
    int *piVar10;
    int64_t iVar11;
    
    iVar7 = arg3;
    uVar3 = arg2;
    if (iVar7 + 1U < 2) {
        bVar4 = *(arg1 + 0x8c) != '\0';
        if (uVar3 < 4 && bVar4) {
            /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
            piVar10 = arg1 + 0xb8 + (arg2 & 0xffffffffU) * 0xc;
            iVar5 = 0;
            if (iVar7 != 0) {
                iVar5 = arg4;
            }
            iVar6 = 0;
            if (iVar7 != 0) {
                iVar6 = arg5;
            }
            *piVar10 = iVar7;
            piVar10[1] = iVar5;
            piVar10[2] = iVar6;
            if (((*(arg1 + 0x1a4) != '\0') && (*(arg1 + 0x1a5) == '\0')) &&
               (uVar9 = func_0x078158cc(), (uVar9 & 1) == 0)) {
                func_0x07814648(arg1);
            }
        }
        piVar10 = arg1 + 0x2b0;
        iVar11 = tpidr_el0;
        if (*(arg1 + 0x2b8) == iVar11) {
            *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
            cVar2 = *(arg1 + 0x268);
        }
        else {
            iVar5 = func_0x07844bc0(0,1,piVar10);
            if (iVar5 != 0) {
                func_0x07844ea0(1,arg1 + 0x2c0);
                iVar5 = 0x40;
                do {
                    if (*piVar10 == 0) {
                        iVar6 = func_0x07844bc0(0,1,piVar10);
                        if (iVar6 == 0) goto code_r0x0780c354;
                    }
                    else {
                        iVar6 = 0;
                    }
                    iVar5 = iVar5 + -1;
                    Yield();
                } while (iVar5 != 0);
                if (iVar6 != 2) goto code_r0x0780c320;
                do {
                    /*syscall@LIBC*/syscall(0x62,piVar10,0x80,2,0,0,0);
code_r0x0780c320:
                    iVar5 = func_0x07844d50(2,piVar10);
                } while (iVar5 != 0);
code_r0x0780c354:
                func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
            }
            *(arg1 + 0x2b8) = iVar11;
            *(arg1 + 0x2c4) = 1;
            cVar2 = *(arg1 + 0x268);
        }
        if (cVar2 != '\0') {
            func_0x078139e8(arg1 + 0x268);
        }
        piVar8 = *(arg1 + 0x2d0);
        iVar11 = piVar8[2];
        uVar9 = iVar11 + 0x30;
        if (piVar8[1] < uVar9) {
            piVar8 = func_0x07812908(arg1 + 0x268,0x100000);
            *(*(arg1 + 0x2d0) + 0x30) = piVar8;
            *(*(arg1 + 0x2d0) + 0x28) = 1;
            *(arg1 + 0x2d0) = piVar8;
            iVar11 = piVar8[2];
            uVar9 = iVar11 + 0x30;
        }
        piVar8[2] = uVar9;
        puVar1 = *piVar8 + iVar11;
        *(puVar1 + 1) = 0x30;
        *(puVar1 + 5) = 0x30;
        puVar1[2] = arg1;
        *(puVar1 + 3) = uVar3;
        *(puVar1 + 0x1c) = iVar7;
        *(puVar1 + 4) = arg4;
        *(puVar1 + 0x24) = arg5;
        *puVar1 = 0x78162f8;
        *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
        