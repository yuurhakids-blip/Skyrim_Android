uint64_t fcn.077f0660(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5)

{
    int iVar1;
    uint64_t uVar2;
    uint uVar3;
    uint64_t uVar4;
    uint64_t uVar5;
    uint64_t uVar6;
    uchar *puVar7;
    uchar auStackY_84c [44];
    int64_t in_stack_fffffffffffff7e0;
    int iStack_4c;
    int64_t iStack_48;
    int64_t var_8h;
    
    if (*(arg1 + 0x2e9) != '\0') {
        uVar6 = arg5 & 0xffffffff;
        uVar3 = 0x8b30;
        if ((arg2 & 0xffU) == 0) {
            uVar3 = 0x8b31;
        }
        iStack_48 = arg3;
        uVar2 = /*glCreateShader*/glCreateShader(uVar3);
        uVar4 = uVar2 & 0xffffffff;
        /*glShaderSource*/glShaderSource(uVar2,1,&iStack_48,0);
        /*glCompileShader*/glCompileShader(uVar4);
        iStack_4c = 0;
        /*glGetShaderiv*/glGetShaderiv(uVar4,0x8b81,&iStack_4c);
        if (iStack_4c == 0) {
            auStackY_84c[0] = 0;
            /*glGetShaderInfoLog*/glGetShaderInfoLog(uVar4,0x800,0,auStackY_84c);
            