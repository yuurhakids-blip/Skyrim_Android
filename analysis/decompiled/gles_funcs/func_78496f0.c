            fcn.078496f0(10,**0x79f5e08);
            *(arg1 + 0x150) = 0;
            *(arg1 + 0x148) = 0;
            *(arg1 + 0x160) = 0;
            *(arg1 + 0x158) = 0;
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
    }
    uStack_a8 = 0;
    uStack_b0 = 0;
    uStack_98 = 0;
    uStack_a0 = 0;
    if (arg2 != 0) {
        uStack_a8 = *(arg2 + 8);
        uStack_b0 = *arg2;
    }
    if (arg3 != 0) {
        uStack_98 = *(arg3 + 8);
        uStack_a0 = *arg3;
    }
    puVar1 = arg1 + 0x678;
    if (0 < *puVar1) {
        func_0x07849b10(1,&uStack_80);
        uVar13 = *0x255a8;
        uVar20 = *0x255a0;
        iVar19 = CONCAT44(uStack_80._4_4_,uStack_80);
        iVar17 = CONCAT44(uStack_74,uStack_78);
        if (0 < *puVar1) {
            do {
                uStack_78 = uVar13;
                uStack_74 = uVar13 >> 0x20;
                uStack_80._0_4_ = uVar20;
                uStack_80._4_4_ = uVar20 >> 0x20;
                /*syscall@LIBC*/syscall(0x62,arg1 + 0x67c,0x80,*(arg1 + 0x67c),&uStack_80,0,0);
            } while (0 < *(arg1 + 0x678));
        }
        func_0x07849b10(1,&uStack_80);
        **0x79f5f98 = (CONCAT44(uStack_74,uStack_78) - iVar17) +
                      (CONCAT44(uStack_80._4_4_,uStack_80) - iVar19) * 1000000000 + **0x79f5f98;
    }
    