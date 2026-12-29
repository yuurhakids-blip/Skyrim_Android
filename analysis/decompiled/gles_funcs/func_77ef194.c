void fcn.077ef194(int64_t arg1,int64_t arg2)

{
    uint8_t *puVar1;
    int iVar2;
    char cVar3;
    char cVar4;
    uint8_t uVar5;
    uint32_t uVar6;
    bool bVar7;
    bool bVar8;
    uint64_t uVar9;
    uint32_t uVar10;
    uint32_t uVar11;
    uint uVar12;
    int64_t iVar13;
    uint8_t uVar14;
    uint32_t uVar15;
    uint uVar16;
    uint uVar17;
    uint uVar18;
    uint uVar19;
    uint uVar20;
    ulong uVar21;
    ulong uVar22;
    ulong uVar23;
    ulong uVar24;
    ulong uVar25;
    ulong uVar26;
    ulong uVar27;
    uint in_stack_ffffffffffffff90;
    uint in_stack_ffffffffffffff94;
    int32_t var_4h;
    
    if (*(arg1 + 0x890) == '\0') {
        uVar14 = 0;
    }
    else {
        uVar9 = func_0x077d6aac(arg2,arg1 + 0x840);
        if ((uVar9 & 1) != 0) {
            return;
        }
        uVar14 = *(arg1 + 0x890);
    }
    uVar14 = uVar14 ^ 1;
    *(arg1 + 0x890) = 0x101;
    if ((uVar14 == 0) && ((*arg2 != '\0') == (*(arg1 + 0x840) != '\0'))) {
code_r0x077ef210:
        bVar7 = true;
    }
    else {
        if (*arg2 == '\0') {
            