void fcn.077f4934(int64_t arg1)
{
    int64_t *piVar1;
    int64_t iVar2;
    
    iVar2 = *(arg1 + 0x158);
    if (iVar2 == 0) {
        if (*(arg1 + 0x140) != 0) {
            *(arg1 + 0x148) = *(arg1 + 0x140);
            func_0x0784ac60();
        }
        iVar2 = *(arg1 + 0x128);
        if (iVar2 == 0) {
            if (*(arg1 + 0x110) != 0) {
                *(arg1 + 0x118) = *(arg1 + 0x110);
                func_0x0784ac60();
            }
            piVar1 = *(arg1 + 0xe8);
            while (piVar1 != NULL) {
                iVar2 = *piVar1;
                if ((*(piVar1 + 2) & 1) != 0) {
                    iVar2 = piVar1[4];
                    goto code_r0x0784ac60;
                }
                func_0x0784ac60(piVar1);
                piVar1 = iVar2;
            }
            iVar2 = *(arg1 + 0xd8);
            *(arg1 + 0xd8) = 0;
            if (iVar2 == 0) {
                if (*(arg1 + 0x28) != 0) {
                    *(arg1 + 0x30) = *(arg1 + 0x28);
                    func_0x0784ac60();
                }
                iVar2 = *(arg1 + 8);
                if (iVar2 == 0) {
                    return;
                }
                *(arg1 + 0x10) = iVar2;
            }
        }
        else {
            *(arg1 + 0x130) = iVar2;
        }
    }
    else {
        *(arg1 + 0x160) = iVar2;
    }
code_r0x0784ac60:
    //WARNING: Could not recover jumptable at 0x0784ac6c. Too many branches
    //WARNING: Treating indirect jump as call
    (**0x79f6f50)(iVar2);
    return;
}
