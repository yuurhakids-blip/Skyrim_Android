uint64_t fcn.077f0ad4(ulong noname_0,uchar noname_1 [16],int64_t arg1,int64_t arg2,int64_t arg3)

{
    int iVar1;
    int iVar2;
    uint64_t uVar3;
    uint64_t uVar4;
    uint64_t uVar5;
    uchar *puVar6;
    int64_t var_1ch;
    uchar auStackY_850 [48];
    int64_t in_stack_fffffffffffff7e0;
    int iStack_34;
    
    uVar5 = arg3 & 0xffffffff;
    iVar1 = func_0x077fe8ec(0x8b31);
    iVar2 = func_0x077fe8ec(0x8b30,arg1);
    if ((iVar1 == 0) || (iVar2 == 0)) {
        if (iVar1 != 0) {
            /*glDeleteShader*/glDeleteShader(iVar1);
        }
        if (iVar2 != 0) {
            /*glDeleteShader*/glDeleteShader(iVar2);
        }
    }
    else {
        uVar3 = /*glCreateProgram*/glCreateProgram();
        uVar4 = uVar3 & 0xffffffff;
        /*glAttachShader*/glAttachShader(uVar3,iVar1);
        /*glAttachShader*/glAttachShader(uVar4,iVar2);
        if (0 < arg3) {
            puVar6 = arg2 + 2;
            do {
                