uint64_t fcn.077f0fc8(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    uint64_t uVar1;
    uint64_t uVar2;
    uint64_t uVar3;
    uchar *puVar4;
    int aiStack_50 [4];
    
    uVar2 = 0;
    if ((arg2 != 0) && (arg3 != 0)) {
        uVar3 = arg5 & 0xffffffff;
        uVar1 = /*glCreateProgram*/glCreateProgram();
        uVar2 = uVar1 & 0xffffffff;
        /*glAttachShader*/glAttachShader(uVar1,arg2 & 0xffffffffU);
        /*glAttachShader*/glAttachShader(uVar2,arg3 & 0xffffffffU);
        if (0 < arg5) {
            puVar4 = arg4 + 2;
            do {
                