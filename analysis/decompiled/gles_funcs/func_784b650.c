        fcn.0784b650(1,arg1 + 0x4708);
        *(arg1 + 0x4708) = 0;
    }
    *(arg1 + 0x800) = 1;
    iVar5 = *(arg1 + 0x118);
    *(arg1 + 0x470c) = iVar7;
    *(arg1 + 0x4710) = uVar10;
    if (((0 < iVar5) && (uVar1 = *(arg1 + 0x11c), 0 < uVar1)) && ((iVar5 < iVar7 || (uVar1 < uVar10)))) {
        if (iVar7 <= iVar5) {
            iVar5 = iVar7;
        }
        if (uVar10 <= uVar1) {
            uVar1 = uVar10;
        }
        cVar3 = *(arg1 + 0x120);
        *(arg1 + 0x120) = 1;
        *(arg1 + 0x124) = iVar5 / iVar7;
        *(arg1 + 0x128) = uVar1 / uVar10;
        if (cVar3 == '\0') {
            