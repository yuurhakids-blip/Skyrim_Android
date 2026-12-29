uint64_t fcn.07808800(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    ulong uVar4;
    uint32_t uVar5;
    uint uVar6;
    int iVar7;
    int iVar8;
    int64_t *piVar9;
    ulong uVar10;
    int64_t iVar11;
    int64_t iVar12;
    uint64_t uVar13;
    int64_t iVar14;
    int64_t *piVar15;
    int64_t iVar16;
    int64_t *piVar17;
    int64_t var_18h;
    ulong uStack_c8;
    int *piStack_c0;
    int64_t iStack_b8;
    int64_t iStack_b0;
    ulong uStack_a8;
    uint64_t uStack_a0;
    int64_t iStack_98;
    uint64_t uStack_90;
    int64_t *piStack_88;
    ulong uStack_80;
    int64_t *piStack_78;
    ulong uStack_70;
    int64_t *piStack_68;
    ulong *puStack_60;
    ulong uStack_58;
    
    piVar9 = /*_Znwm*/operator new(unsigned long)(0x78);
    *piVar9 = 0x79f5918;
    piVar15 = piVar9 + 1;
    piVar9[2] = 0;
    *piVar15 = 0;
    piVar9[6] = 0;
    piVar9[5] = 0;
    piVar9[8] = 0;
    piVar9[7] = 0;
    piVar9[10] = 0;
    piVar9[9] = 0;
    piVar9[0xc] = 0;
    piVar9[0xb] = 0;
    *(piVar9 + 0x6c) = 0;
    *(piVar9 + 100) = 0;
    piVar17 = piVar9 + 3;
    piVar9[4] = 0;
    *piVar17 = 0;
    piStack_68 = piVar9;
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(piVar17);
    uVar5 = *(piVar9 + 0xe);
    if ((uVar5 >> 1 & 1) == 0) {
        func_0x07844f30(1,piVar9 + 1);
        *(piVar9 + 0xe) = uVar5 | 2;
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(piVar17);
        uVar10 = /*_Znwm*/operator new(unsigned long)(8);
        /*_ZNSt6__ndk115__thread_structC1Ev*/std::__ndk1::__thread_struct::__thread_struct()();
        uStack_58 = uVar10;
        puStack_60 = /*_Znwm*/operator new(unsigned long)(0x28);
        uStack_58 = 0;
        *puStack_60 = uVar10;
        puStack_60[1] = arg1;
        puStack_60[2] = arg2;
        *(puStack_60 + 3) = arg3;
        *(puStack_60 + 0x1c) = arg4;
        puStack_60[4] = &piStack_68;
        uVar10 = /*pthread_create@LIBC*/pthread_create(&uStack_70,0,0x7813d88,puStack_60);
        uVar4 = uStack_70;
        if (uVar10 == 0) {
            if (*(arg1 + 800) == 0) {
                uStack_70 = 0;
                *(arg1 + 800) = uVar4;
                /*_ZNSt6__ndk16threadD1Ev*/std::__ndk1::thread::~thread()(&uStack_70);
                uVar5 = func_0x07814438(piVar9);
                iVar11 = func_0x07844f60(0xffffffffffffffff,piVar15);
                if (iVar11 == 0) {
                    (**(*piVar9 + 0x10))(piVar9);
                }
                if ((uVar5 & 1) == 0) {
                    func_0x078129f8(arg1 + 0x268);
                    /*_ZNSt6__ndk16thread4joinEv*/std::__ndk1::thread::join()(arg1 + 800);
                }
                else {
                    uVar10 = (**(**(arg1 + 0x260) + 0x20))();
                    