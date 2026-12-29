void fcn.07810790(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7)

{
    char cVar1;
    
    cVar1 = *(arg1 + 0x8c);
    if (cVar1 != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        func_0x07816bfc(arg1);
    }
    func_0x07816dc4(arg1 + 0x268,*(arg1 + 0x260),1,arg2 & 0xffffffff,arg3 & 0xffffffff,arg4 & 0xffffffff,
                    arg5 & 0xffffffff,arg6 & 0xffffffff,arg7);
    if (cVar1 == '\0') {
        return;
    }
            (**0x79f6f80)(arg1 + 0x90);
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings

void 