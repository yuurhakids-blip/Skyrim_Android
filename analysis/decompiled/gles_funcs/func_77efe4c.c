void fcn.077efe4c(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    if (arg2 < 0x10) {
        arg1 = arg1 + (arg2 & 0xffffffffU) * 0xc;
        *(arg1 + 0xe08) = arg3;
        *(arg1 + 0xe0c) = arg4;
        *(arg1 + 0xe10) = arg5;
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings

void 