void fcn.077ed6fc(int64_t arg1,int64_t arg2,int64_t arg3)

{
    int64_t iVar1;
    
    if ((arg2 < 0x14) && (iVar1 = arg1 + (arg2 & 0xffffffffU) * 0x1c, *(iVar1 + 0x918) != arg3)) {
        *(iVar1 + 0x918) = arg3;
        *(arg1 + (arg2 & 0xffffffffU) * 0x1c + 0x91c) = 1;
        *(arg1 + 0xc28) = 1;
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings


void 