int32_t fcn.077f4114(int64_t arg1,int64_t arg2)

{
    uint uVar1;
    uint uVar2;
    int iVar3;
    uint32_t uVar4;
    uint32_t uVar5;
    float fVar6;
    int64_t var_1ch;
    uint uStack_a0;
    uint32_t uStack_9c;
    uint32_t uStack_98;
    uint uStack_94;
    ulong uStack_90;
    uchar auStack_7c [4];
    uint uStack_78;
    ulong uStack_74;
    ulong uStack_6c;
    ulong uStack_64;
    uint uStack_58;
    uchar uStack_54;
    char cStack_53;
    char cStack_52;
    uint64_t uStack_50;
    ulong uStack_48;
    ulong uStack_40;
    uint uStack_38;
    int64_t var_20h;
    int32_t var_14h;
    int64_t var_10h;
    int32_t var_8h;
    
    if (0x1b < *(arg2 + 1) - 1) {
        return 0;
    }
    uStack_50 = *0x24660;
    uStack_48 = *0x24668;
    uStack_40 = *0x1f5d8;
    //switch table (28 cases) at 0x4a7b78
    switch(*(arg2 + 1)) {
    default:
code_r0x077f4158:
        break;
    case 2:
    case 4:
        goto code_r0x077f4340;
    case 5:
        uStack_50 = *0x24f80;
        uStack_48 = *0x24f88;
        break;
    case 6:
        uStack_50 = *0x24ce0;
        uStack_48 = *0x24ce8;
        break;
    case 7:
        uStack_50 = *0x24ce0;
        uStack_48 = *0x24ce8;
        goto code_r0x077f4340;
    case 8:
        uStack_50 = *0x24df0;
        uStack_48 = *0x24df8;
        break;
    case 9:
        uStack_40 = 0;
        uStack_38 = 0x1903;
        uStack_48 = *0x251d8;
        uStack_50 = *0x251d0;
        goto code_r0x077f4370;
    case 10:
        uStack_40 = 0x190300001903;
        uStack_50 = *0x248f0;
        uStack_48 = *0x248f8;
        goto code_r0x077f42ec;
    case 0xb:
        uStack_38 = 0x1904;
        uStack_48 = *0x24f78;
        uStack_50 = *0x24f70;
        uStack_40 = 0x190300001903;
        goto code_r0x077f4370;
    case 0xc:
        if ((*(arg1 + 0x46f8) == '\0') || (*(arg1 + 0xc59) != '\0')) goto code_r0x077f4158;
        uStack_50 = *0x24a30;
        uStack_48 = *0x24a38;
        break;
    case 0xd:
        if ((*(arg1 + 0x46f8) == '\0') || (*(arg1 + 0xc59) != '\0')) goto code_r0x077f4158;
        uStack_50 = *0x247e0;
        uStack_48 = *0x247e8;
        break;
    case 0xe:
        if ((*(arg1 + 0x46f8) == '\0') || (*(arg1 + 0xc59) != '\0')) goto code_r0x077f4158;
        uStack_50 = *0x24c30;
        uStack_48 = *0x24c38;
        break;
    case 0xf:
        uStack_40 = 0x100000001;
        uStack_50 = *0x253c0;
        uStack_48 = *0x253c8;
        goto code_r0x077f42ec;
    case 0x10:
        uStack_50 = *0x24ff0;
        uStack_48 = *0x24ff8;
        goto code_r0x077f433c;
    case 0x11:
        uStack_50 = *0x24590;
        uStack_48 = *0x24598;
        break;
    case 0x12:
        uStack_40 = 0x100000001;
        uStack_50 = *0x24990;
        uStack_48 = *0x24998;
code_r0x077f42ec:
        uStack_38 = 1;
        goto code_r0x077f4370;
    case 0x13:
        uStack_50 = *0x246f0;
        uStack_48 = *0x246f8;
        goto code_r0x077f433c;
    case 0x14:
        uStack_50 = *0x25060;
        uStack_48 = *0x25068;
        break;
    case 0x15:
    case 0x16:
        uStack_50 = *0x24650;
        uStack_48 = *0x24658;
        break;
    case 0x17:
        uStack_50 = *0x24eb0;
        uStack_48 = *0x24eb8;
code_r0x077f433c:
        uStack_40 = *0x231b8;
code_r0x077f4340:
        uStack_38 = 1;
        goto code_r0x077f4370;
    case 0x18:
        uStack_50 = *0x24bd0;
        uStack_48 = *0x24bd8;
        break;
    case 0x19:
        uStack_50 = *0x253b0;
        uStack_48 = *0x253b8;
        break;
    case 0x1a:
        uStack_50 = *0x252a0;
        uStack_48 = *0x252a8;
        break;
    case 0x1b:
        uStack_50 = *0x24640;
        uStack_48 = *0x24648;
        break;
    case 0x1c:
        uStack_50 = *0x25350;
        uStack_48 = *0x25358;
    }
    uStack_38 = 0x1906;
code_r0x077f4370:
    if (*(arg2 + 0x10) != 0) {
        uStack_6c = *(arg2 + 8);
        uStack_74 = *arg2;
        uStack_78 = 0xde1;
        uStack_64 = *(arg2 + 0x10);
        uStack_58 = 0;
        uStack_54 = 0;
        cStack_53 = '\0';
        cStack_52 = '\0';
        