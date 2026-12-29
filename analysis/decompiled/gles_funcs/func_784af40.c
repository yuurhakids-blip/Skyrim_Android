        fcn.0784af40(0xc11);
    }
    *(arg1 + 0x8a4) = iVar7;
    *(arg1 + 0x89c) = 0;
    *(arg1 + 0x8a8) = uVar10;
    if (*(arg1 + 0xdd) == '\0') {
        if (*(arg1 + 0x121) == '\0') goto code_r0x077f52b4;
        iVar6 = *(arg1 + 0x124) + 0.0;
        iVar8 = *(arg1 + 0x128) + 0.0;
        uVar9 = (iVar7 + *(arg1 + 0x124) * 0.5) - iVar6;
        uVar11 = (uVar10 + *(arg1 + 0x128) * 0.5) - iVar8;
    }
    else {
        uVar11 = uVar10 + 1 >> 1;
code_r0x077f52b4:
        iVar6 = 0;
        iVar8 = 0;
    }
    