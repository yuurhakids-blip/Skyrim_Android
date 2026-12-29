ulong fcn.077ecac4(int64_t arg1,int64_t arg2)

{
    uint uVar1;
    uint uVar2;
    int iVar3;
    ulong uVar4;
    uint32_t uVar5;
    uint32_t uVar6;
    float fVar7;
    uint64_t uStack_c0;
    ulong uStack_b8;
    ulong uStack_b0;
    uint uStack_a8;
    uint uStack_a4;
    uint uStack_a0;
    ulong uStack_9c;
    uint uStack_90;
    uint32_t uStack_8c;
    uint32_t uStack_88;
    uint uStack_84;
    ulong uStack_80;
    ulong uStack_70;
    ulong uStack_68;
    ulong uStack_60;
    uint uStack_58;
    uint uStack_54;
    ushort uStack_50;
    uchar uStack_4e;
    uchar uStack_4d;
    uint uStack_4c;
    uchar uStack_48;
    char cStack_47;
    char cStack_46;
    uchar uStack_45;
    uint64_t uStack_40;
    ulong uStack_38;
    ulong uStack_30;
    uint uStack_28;
    int64_t var_20h;
    int32_t var_14h;
    int64_t var_10h;
    int32_t var_8h;
    
    if (0x1b < *(arg2 + 1) - 1) {
        return 0;
    }
    uStack_40 = *0x24660;
    uStack_38 = *0x24668;
    uStack_30 = *0x1f5d8;
    //switch table (28 cases) at 0x4a7b5c
    switch(*(arg2 + 1)) {
    default:
code_r0x077ecb04:
        break;
    case 2:
    case 4:
        goto code_r0x077eccec;
    case 5:
        uStack_40 = *0x24f80;
        uStack_38 = *0x24f88;
        break;
    case 6:
        uStack_40 = *0x24ce0;
        uStack_38 = *0x24ce8;
        break;
    case 7:
        uStack_40 = *0x24ce0;
        uStack_38 = *0x24ce8;
        goto code_r0x077eccec;
    case 8:
        uStack_40 = *0x24df0;
        uStack_38 = *0x24df8;
        break;
    case 9:
        uStack_30 = 0;
        uStack_28 = 0x1903;
        uStack_38 = *0x251d8;
        uStack_40 = *0x251d0;
        goto code_r0x077ecd1c;
    case 10:
        uStack_30 = 0x190300001903;
        uStack_40 = *0x248f0;
        uStack_38 = *0x248f8;
        goto code_r0x077ecc98;
    case 0xb:
        uStack_28 = 0x1904;
        uStack_38 = *0x24f78;
        uStack_40 = *0x24f70;
        uStack_30 = 0x190300001903;
        goto code_r0x077ecd1c;
    case 0xc:
        if ((*(arg1 + 0x46f8) == '\0') || (*(arg1 + 0xc59) != '\0')) goto code_r0x077ecb04;
        uStack_40 = *0x24a30;
        uStack_38 = *0x24a38;
        break;
    case 0xd:
        if ((*(arg1 + 0x46f8) == '\0') || (*(arg1 + 0xc59) != '\0')) goto code_r0x077ecb04;
        uStack_40 = *0x247e0;
        uStack_38 = *0x247e8;
        break;
    case 0xe:
        if ((*(arg1 + 0x46f8) == '\0') || (*(arg1 + 0xc59) != '\0')) goto code_r0x077ecb04;
        uStack_40 = *0x24c30;
        uStack_38 = *0x24c38;
        break;
    case 0xf:
        uStack_30 = 0x100000001;
        uStack_40 = *0x253c0;
        uStack_38 = *0x253c8;
        goto code_r0x077ecc98;
    case 0x10:
        uStack_40 = *0x24ff0;
        uStack_38 = *0x24ff8;
        goto code_r0x077ecce8;
    case 0x11:
        uStack_40 = *0x24590;
        uStack_38 = *0x24598;
        break;
    case 0x12:
        uStack_30 = 0x100000001;
        uStack_40 = *0x24990;
        uStack_38 = *0x24998;
code_r0x077ecc98:
        uStack_28 = 1;
        goto code_r0x077ecd1c;
    case 0x13:
        uStack_40 = *0x246f0;
        uStack_38 = *0x246f8;
        goto code_r0x077ecce8;
    case 0x14:
        uStack_40 = *0x25060;
        uStack_38 = *0x25068;
        break;
    case 0x15:
    case 0x16:
        uStack_40 = *0x24650;
        uStack_38 = *0x24658;
        break;
    case 0x17:
        uStack_40 = *0x24eb0;
        uStack_38 = *0x24eb8;
code_r0x077ecce8:
        uStack_30 = *0x231b8;
code_r0x077eccec:
        uStack_28 = 1;
        goto code_r0x077ecd1c;
    case 0x18:
        uStack_40 = *0x24bd0;
        uStack_38 = *0x24bd8;
        break;
    case 0x19:
        uStack_40 = *0x253b0;
        uStack_38 = *0x253b8;
        break;
    case 0x1a:
        uStack_40 = *0x252a0;
        uStack_38 = *0x252a8;
        break;
    case 0x1b:
        uStack_40 = *0x24640;
        uStack_38 = *0x24648;
        break;
    case 0x1c:
        uStack_40 = *0x25350;
        uStack_38 = *0x25358;
    }
    uStack_28 = 0x1906;
code_r0x077ecd1c:
    if (*(arg2 + 0x10) != 0) {
        uStack_60 = *(arg2 + 8);
        uStack_68 = *arg2;
        uStack_4e = 0;
        uStack_58 = *(arg2 + 0x10);
        uStack_54 = *(arg2 + 0x10) >> 0x20;
        uStack_4c = 0;
        uStack_48 = 0;
        cStack_47 = '\0';
        cStack_46 = '\0';
        uStack_70 = *0x1f350;
        uStack_50 = 1;
        func_0x077fc2f4(arg1,arg2,&uStack_70,&uStack_40);
        func_0x077fc544();
        