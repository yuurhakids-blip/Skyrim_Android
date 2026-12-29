void fcn.077f1900(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    uint32_t uVar1;
    int64_t iVar2;
    bool bVar3;
    uint32_t uVar4;
    
    uVar4 = arg3;
    if (uVar4 < 0x10) {
        uVar1 = 0x10 - uVar4;
        if (arg5 + uVar4 < 0x11) {
            uVar1 = arg5;
        }
        bVar3 = (arg2 & 0xffU) != 0;
        iVar2 = 0x14;
        if (!bVar3) {
            iVar2 = 0x10;
        }
        