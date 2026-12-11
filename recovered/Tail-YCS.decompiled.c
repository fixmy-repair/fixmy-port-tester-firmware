/* Decompiled pseudocode from Tail-YCS.bin. Not a compilable source tree.
 * Image base: 0xE000. Original SHA-256: 0901d3b9d4e3b1c183e06f95b6c55267b4867f0a1583114b585e64f3842c39a0.
 * HDSC driver names were matched by embedded __FILE__/__LINE__ values; other names and types are inferred.
 */

/* 0000e288 */

void FUN_0000e288(void)

{
  int iVar1;
  code *UNRECOVERED_JUMPTABLE;
  int iVar2;
  undefined4 *puVar3;
  
  iVar1 = DAT_0000e2b4;
  puVar3 = (undefined4 *)((int)&DAT_0000e2b4 + DAT_0000e2b4);
  iVar2 = DAT_0000e2b4 + 0xe2b3;
  if (puVar3 == (undefined4 *)((int)&DAT_0000e2b4 + DAT_0000e2b8)) {
    FUN_0000e2ec();
  }
  UNRECOVERED_JUMPTABLE = *(code **)(iVar1 + 0xe2c0);
  if (((uint)UNRECOVERED_JUMPTABLE & 1) != 0) {
    UNRECOVERED_JUMPTABLE = (code *)(iVar2 - (int)UNRECOVERED_JUMPTABLE);
  }
                    /* WARNING: Could not recover jumptable at 0x0000e2b2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)
            (*puVar3,*(undefined4 *)((int)&DAT_0000e2b8 + iVar1),*(undefined4 *)(iVar1 + 0xe2bc));
  return;
}



/* 0000e2d8 */

/* WARNING: Removing unreachable block (ram,0x0000ec4a) */
/* WARNING: Removing unreachable block (ram,0x0000ecb6) */
/* WARNING: Removing unreachable block (ram,0x0000ecba) */
/* WARNING: Removing unreachable block (ram,0x0000ecca) */
/* WARNING: Removing unreachable block (ram,0x0000ecc6) */
/* WARNING: Removing unreachable block (ram,0x0000eccc) */
/* WARNING: Removing unreachable block (ram,0x0000ece6) */
/* WARNING: Removing unreachable block (ram,0x0000ecea) */
/* WARNING: Removing unreachable block (ram,0x0000ecec) */
/* WARNING: Removing unreachable block (ram,0x0000ecee) */
/* WARNING: Removing unreachable block (ram,0x0000ecf2) */
/* WARNING: Removing unreachable block (ram,0x0000ed0c) */
/* WARNING: Removing unreachable block (ram,0x0000ecfc) */
/* WARNING: Removing unreachable block (ram,0x0000ed00) */
/* WARNING: Removing unreachable block (ram,0x0000ed10) */
/* WARNING: Removing unreachable block (ram,0x0000ed1a) */
/* WARNING: Removing unreachable block (ram,0x0000ed20) */
/* WARNING: Removing unreachable block (ram,0x0000ed14) */
/* WARNING: Removing unreachable block (ram,0x0000ed22) */
/* WARNING: Removing unreachable block (ram,0x0000ec44) */
/* WARNING: Removing unreachable block (ram,0x0000ec4c) */
/* WARNING: Removing unreachable block (ram,0x0000ec5a) */
/* WARNING: Removing unreachable block (ram,0x0000ec56) */
/* WARNING: Removing unreachable block (ram,0x0000ec5e) */
/* WARNING: Removing unreachable block (ram,0x0000ed06) */
/* WARNING: Removing unreachable block (ram,0x0000ed4a) */
/* WARNING: Removing unreachable block (ram,0x0000ed52) */
/* WARNING: Removing unreachable block (ram,0x0000ed56) */
/* WARNING: Removing unreachable block (ram,0x0000ed58) */
/* WARNING: Removing unreachable block (ram,0x0000ed60) */
/* WARNING: Removing unreachable block (ram,0x0000ed62) */
/* WARNING: Removing unreachable block (ram,0x0000ed7a) */
/* WARNING: Removing unreachable block (ram,0x0000ed8a) */
/* WARNING: Removing unreachable block (ram,0x0000ed86) */
/* WARNING: Removing unreachable block (ram,0x0000ed8c) */

undefined4 FUN_0000e2d8(uint *param_1,int param_2,uint *param_3)

{
  undefined uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  undefined *puVar7;
  int iVar8;
  undefined *puVar9;
  int iVar10;
  undefined local_64 [32];
  int local_44;
  undefined4 local_40;
  int local_3c;
  int local_38;
  int local_34;
  int iStack_30;
  undefined local_25;
  
  if (param_2 == 0x66) {
    puVar5 = (undefined4 *)((int)param_3 + 7U & 0xfffffff8);
    local_40 = *puVar5;
    local_3c = puVar5[1];
    iVar4 = FUN_0001d378();
    if (local_3c < 0) {
      local_44 = 0x2d;
    }
    else if ((int)(*param_1 << 0x1e) < 0) {
      local_44 = 0x2b;
    }
    else {
      local_44 = (*param_1 & 4) << 3;
    }
    if ((iVar4 == 3) || (6 < iVar4)) {
      FUN_0000ef88(param_1,0x66,iVar4,local_44);
    }
    else {
      if ((int)((uint)*(byte *)param_1 << 0x1a) < 0) {
        uVar2 = param_1[7];
      }
      else {
        uVar2 = 6;
      }
      FUN_0000ea2c(&local_38,local_64,&local_40,uVar2,1);
      iVar8 = 0;
      iVar4 = local_34;
      if (iStack_30 == 0) {
        iVar4 = local_38 + uVar2 + 1;
      }
      if (-1 < (int)(uVar2 - iVar4)) {
        iVar8 = -1 - (uVar2 - iVar4);
        iVar4 = uVar2 + 1;
      }
      iVar10 = iVar4 - uVar2;
      if ((-1 < (int)((uint)*(byte *)param_1 << 0x1c)) && (iVar4 <= iVar10)) {
        iVar10 = -1;
      }
      puVar9 = &local_25;
      local_25 = 0;
      puVar7 = &local_25 + -(int)puVar9;
      iVar3 = local_44;
      if (local_44 != 0) {
        iVar3 = 1;
      }
      param_1[6] = (param_1[6] - (int)(puVar7 + iVar3 + iVar4 + (iVar10 >> 0x1f))) - 1;
      if (local_44 != 0) {
        (*(code *)param_1[1])(local_44,param_1[2]);
        param_1[8] = param_1[8] + 1;
      }
      while (iVar3 = iVar4 + -1, 0 < iVar4) {
        if ((iVar8 < 0) || (local_34 <= iVar8)) {
          uVar1 = 0x30;
        }
        else {
          uVar1 = local_64[iVar8];
        }
        (*(code *)param_1[1])(uVar1,param_1[2]);
        param_1[8] = param_1[8] + 1;
        iVar8 = iVar8 + 1;
        iVar10 = iVar10 + -1;
        iVar4 = iVar3;
        if (iVar10 == 0) {
          iVar3 = FUN_0000eec0();
          (*(code *)param_1[1])
                    (*(undefined *)((int)*(int **)(iVar3 + 0xc) + **(int **)(iVar3 + 0xc)),
                     param_1[2]);
          param_1[8] = param_1[8] + 1;
        }
      }
      while (0 < (int)puVar7) {
        (*(code *)param_1[1])(*puVar9,param_1[2]);
        param_1[8] = param_1[8] + 1;
        puVar7 = puVar7 + -1;
        puVar9 = puVar9 + 1;
      }
    }
    return 3;
  }
  if (param_2 != 100) {
    return 0;
  }
  uVar6 = 0;
  uVar2 = *param_3;
  puVar7 = (undefined *)0xe564;
  if ((int)uVar2 < 0) {
    uVar2 = -uVar2;
    puVar7 = &DAT_0000e568;
  }
  else if ((int)(*param_1 << 0x1e) < 0) {
    puVar7 = (undefined *)0xe56c;
  }
  else {
    if (-1 < (int)(*param_1 << 0x1d)) goto LAB_0000e534;
    puVar7 = (undefined *)0xe570;
  }
  uVar6 = 1;
LAB_0000e534:
  iVar4 = 0;
  for (; uVar2 != 0; uVar2 = uVar2 / 10) {
    *(byte *)((int)param_1 + iVar4 + 0x24) = (char)uVar2 + (char)(uVar2 / 10) * -10 + 0x30;
    iVar4 = iVar4 + 1;
  }
  uVar6 = FUN_0000e978(param_1,iVar4,puVar7,uVar6);
  return uVar6;
}



/* 0000e2e8 */

void FUN_0000e2e8(void)

{
  return;
}



/* 0000e2ec */

void FUN_0000e2ec(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  byte bVar1;
  undefined4 uVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  byte *pbVar6;
  byte *pbVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  code *UNRECOVERED_JUMPTABLE;
  undefined8 uVar11;
  
  uVar2 = FUN_0000f102();
  FUN_0000e35e(uVar2,param_3);
  app_main_loop();
  UNRECOVERED_JUMPTABLE = (code *)0xe2fe;
  uVar11 = FUN_0000f14c();
  pbVar4 = (byte *)uVar11;
  pbVar6 = (byte *)(param_4 * (int)((ulonglong)uVar11 >> 0x20));
  pbVar7 = pbVar6 + param_3;
  do {
    bVar1 = *pbVar4;
    uVar8 = bVar1 & 7;
    pbVar3 = pbVar4 + 1;
    if ((bVar1 & 7) == 0) {
      pbVar3 = pbVar4 + 2;
      uVar8 = (uint)pbVar4[1];
    }
    uVar9 = (int)(uint)bVar1 >> 4;
    pbVar4 = pbVar3;
    if (uVar9 == 0) {
      pbVar4 = pbVar3 + 1;
      uVar9 = (uint)*pbVar3;
    }
    while (uVar8 = uVar8 - 1, uVar8 != 0) {
      *pbVar6 = *pbVar4;
      pbVar4 = pbVar4 + 1;
      pbVar6 = pbVar6 + 1;
    }
    if ((bVar1 & 8) == 0) {
      while (uVar9 = uVar9 - 1, -1 < (int)uVar9) {
        *pbVar6 = 0;
        pbVar6 = pbVar6 + 1;
      }
    }
    else {
      pbVar5 = pbVar4 + 1;
      iVar10 = uVar9 + 2;
      pbVar3 = pbVar6 + -(uint)*pbVar4;
      while (iVar10 = iVar10 + -1, pbVar4 = pbVar5, -1 < iVar10) {
        *pbVar6 = *pbVar3;
        pbVar6 = pbVar6 + 1;
        pbVar3 = pbVar3 + 1;
      }
    }
  } while (pbVar6 < pbVar7);
                    /* WARNING: Could not recover jumptable at 0x0000e35c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}



/* 0000e35e */

undefined8 FUN_0000e35e(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  FUN_00020592();
  FUN_0000e90c(param_1,param_2);
  iVar1 = FUN_0000eec0();
  uVar2 = FUN_0001fb2c(0,0);
  *(undefined4 *)(iVar1 + 0xc) = uVar2;
  return CONCAT44(param_2,param_1);
}



/* 0000e38c */

void Vector_001(void)

{
  *DAT_0000e3dc = 0x77;
  *DAT_0000e3e0 = 0x77;
  *DAT_0000e3e4 = 0x1100;
  *DAT_0000e3dc = 0x76;
  *DAT_0000e3e0 = 0x76;
  (*DAT_0000e3e8)();
                    /* WARNING: Could not recover jumptable at 0x0000e3ba. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_0000e3ec)();
  return;
}



/* 0000e3bc */

void Vector_002(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3be */

void Vector_003(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3c0 */

void Vector_004(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3c2 */

void Vector_005(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3c4 */

void Vector_006(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3c6 */

void Vector_011(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3c8 */

void Vector_012(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3ca */

void Vector_014(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3cc */

void Vector_015(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 0000e3d0 */

undefined8 FUN_0000e3d0(void)

{
  return CONCAT44(DAT_0000e3f4,DAT_0000e3f0);
}



/* 0000e402 */

uint * FUN_0000e402(uint param_1)

{
  uint *puVar1;
  uint *puVar2;
  uint **ppuVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  uint uVar7;
  uint *puVar8;
  bool bVar9;
  
  ppuVar3 = (uint **)FUN_0000e8d4();
  puVar8 = *ppuVar3;
  uVar7 = param_1 + 0xb & 0xfffffff8;
  if (uVar7 <= param_1) {
    return (uint *)0x0;
  }
  do {
    puVar1 = puVar8;
    for (puVar2 = (uint *)puVar8[1]; puVar2 != (uint *)0x0; puVar2 = (uint *)puVar2[1]) {
      uVar4 = *puVar2;
      if (uVar7 <= uVar4) {
        bVar9 = uVar4 < uVar7 + 8;
        if (bVar9) {
          uVar4 = puVar2[1];
        }
        if (bVar9) {
          puVar1[1] = uVar4;
        }
        else {
          piVar5 = (int *)((int)puVar2 + uVar7);
          piVar5[1] = puVar2[1];
          *piVar5 = *puVar2 - uVar7;
          puVar1[1] = (uint)piVar5;
          *puVar2 = uVar7;
        }
        return puVar2 + 1;
      }
      puVar1 = puVar2;
    }
    iVar6 = FUN_0000e8e4(puVar8,uVar7);
  } while (iVar6 != 0);
  return (uint *)0x0;
}



/* 0000e460 */

void FUN_0000e460(int param_1)

{
  int **ppiVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  
  piVar4 = (int *)(param_1 + -4);
  ppiVar1 = (int **)FUN_0000e8d4();
  if (param_1 == 0) {
    return;
  }
  piVar2 = *ppiVar1;
  for (piVar3 = (int *)(*ppiVar1)[1]; piVar3 != (int *)0x0 && piVar3 < piVar4;
      piVar3 = (int *)piVar3[1]) {
    piVar2 = piVar3;
  }
  if ((int *)(*piVar2 + (int)piVar2) == piVar4) {
    *piVar2 = *piVar2 + *piVar4;
  }
  else {
    piVar2[1] = (int)piVar4;
    piVar2 = piVar4;
  }
  if ((int *)(*piVar2 + (int)piVar2) == piVar3) {
    piVar2[1] = piVar3[1];
    *piVar2 = *piVar2 + *piVar3;
    return;
  }
  piVar2[1] = (int)piVar3;
  return;
}



/* 0000e4b0 */

void FUN_0000e4b0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  FUN_0000ee94(param_1,DAT_0000e4c4,&uStack_c);
  return;
}



/* 0000e4c8 */

void FUN_0000e4c8(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  int local_20;
  int local_1c;
  undefined4 uStack_4;
  
  local_1c = param_1;
  if (param_2 != 0) {
    local_1c = param_1 + param_2 + -1;
  }
  local_20 = param_1;
  uStack_4 = param_4;
  FUN_0000ee52(param_3,&local_20,&uStack_4,DAT_0000e4f8 + 0xe4de);
  if (param_2 != 0) {
    FUN_0000ee78(0,&local_20);
  }
  return;
}



/* 0000e574 */

uint FUN_0000e574(uint *param_1,uint *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint *puVar6;
  
  param_1[8] = 0;
  while (iVar1 = (*(code *)param_1[3])(param_1), iVar1 != 0) {
    if (iVar1 == 0x25) {
      uVar4 = 0;
      iVar1 = (*(code *)param_1[3])(param_1);
      param_1[7] = 0;
      iVar5 = 0;
      param_1[6] = 0;
      puVar6 = param_2;
      do {
        if (iVar1 == 0x2a) {
          param_2 = puVar6 + 1;
          param_1[iVar5 + 6] = *puVar6;
          iVar1 = (*(code *)param_1[3])(param_1);
          if (iVar5 == 1) {
            if ((int)param_1[7] < 0) {
              uVar4 = 0;
            }
            break;
          }
        }
        else {
          iVar2 = FUN_0001d42c(iVar1);
          if (iVar2 != 0) {
            param_1[iVar5 + 6] = iVar1 - 0x30;
            while( true ) {
              iVar1 = (*(code *)param_1[3])(param_1);
              iVar2 = FUN_0001d42c();
              if (iVar2 == 0) break;
              param_1[iVar5 + 6] = (iVar1 + param_1[iVar5 + 6] * 10) - 0x30;
            }
          }
          param_2 = puVar6;
          if (iVar5 == 1) break;
        }
        if (iVar1 != 0x2e) break;
        iVar1 = (*(code *)param_1[3])(param_1);
        iVar5 = iVar5 + 1;
        uVar4 = 0x20;
        puVar6 = param_2;
      } while (iVar5 < 2);
      if ((int)param_1[6] < 0) {
        uVar4 = uVar4 | 1;
        param_1[6] = -param_1[6];
      }
      if ((iVar1 == 0x6c) || (iVar1 == 0x68)) {
        iVar5 = (*(code *)param_1[3])(param_1);
        if (iVar5 == iVar1) {
          if (iVar1 == 0x6c) goto LAB_0000e6bc;
          uVar3 = 0x400;
          goto LAB_0000e670;
        }
        if (iVar1 == 0x6c) {
          uVar3 = 0x40;
        }
        else {
          uVar3 = 0x100;
        }
        uVar4 = uVar4 | uVar3;
        iVar1 = iVar5;
      }
      else {
        if (iVar1 != 0x4c) {
          if (iVar1 == 0x6a) {
LAB_0000e6bc:
            uVar3 = 0x80;
            goto LAB_0000e670;
          }
          if ((iVar1 != 0x74) && (iVar1 != 0x7a)) goto LAB_0000e688;
        }
        uVar3 = 0;
LAB_0000e670:
        uVar4 = uVar4 | uVar3;
        iVar1 = (*(code *)param_1[3])(param_1);
      }
LAB_0000e688:
      if (iVar1 == 0) break;
      if (iVar1 - 0x41U < 0x1a) {
        iVar1 = iVar1 + 0x20;
        uVar4 = uVar4 | 0x800;
      }
      *param_1 = uVar4;
      iVar5 = FUN_0000e2d8(param_1,iVar1,param_2);
      if (iVar5 == 0) goto LAB_0000e592;
      if (iVar5 == 1) {
        param_2 = param_2 + 1;
      }
      else {
        param_2 = (uint *)(((int)param_2 + 7U & 0xfffffff8) + 8);
      }
    }
    else {
LAB_0000e592:
      (*(code *)param_1[1])(iVar1,param_1[2]);
      param_1[8] = param_1[8] + 1;
    }
  }
  return param_1[8];
}



/* 0000e6d4 */

void FUN_0000e6d4(int param_1,char *param_2,int param_3)

{
  char cVar1;
  char *pcVar2;
  bool bVar3;
  
  pcVar2 = (char *)(param_1 + -1);
  do {
    pcVar2 = pcVar2 + 1;
  } while (*pcVar2 != '\0');
  do {
    bVar3 = param_3 == 0;
    param_3 = param_3 + -1;
    if (bVar3) {
      *pcVar2 = '\0';
      return;
    }
    cVar1 = *param_2;
    *pcVar2 = cVar1;
    param_2 = param_2 + 1;
    pcVar2 = pcVar2 + 1;
  } while (cVar1 != '\0');
  return;
}



/* 0000e6f8 */

int FUN_0000e6f8(uint *param_1,uint *param_2,uint param_3)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  uint uVar4;
  
  if ((((uint)param_1 | (uint)param_2) & 3) == 0) {
    while (3 < param_3) {
      uVar4 = *param_1;
      param_1 = param_1 + 1;
      uVar3 = *param_2;
      param_2 = param_2 + 1;
      param_3 = param_3 - 4;
      if (uVar4 != uVar3) {
        if ((uVar4 << 0x18 | (uVar4 >> 8 & 0xff) << 0x10 | (uVar4 >> 0x10 & 0xff) << 8 |
            uVar4 >> 0x18) <=
            (uVar3 << 0x18 | (uVar3 >> 8 & 0xff) << 0x10 | (uVar3 >> 0x10 & 0xff) << 8 |
            uVar3 >> 0x18)) {
          return -1;
        }
        return 1;
      }
    }
  }
  if (param_3 != 0) {
    if ((param_3 & 1) == 0) goto LAB_0000e730;
    param_3 = param_3 + 1;
    puVar1 = param_1;
    puVar2 = param_2;
    while( true ) {
      param_1 = (uint *)((int)puVar1 + 1);
      param_2 = (uint *)((int)puVar2 + 1);
      if ((uint)*(byte *)puVar1 - (uint)*(byte *)puVar2 != 0) {
        return (uint)*(byte *)puVar1 - (uint)*(byte *)puVar2;
      }
      param_3 = param_3 - 2;
      if (param_3 == 0) break;
LAB_0000e730:
      puVar1 = (uint *)((int)param_1 + 1);
      puVar2 = (uint *)((int)param_2 + 1);
      if ((uint)*(byte *)param_1 - (uint)*(byte *)param_2 != 0) {
        return (uint)*(byte *)param_1 - (uint)*(byte *)param_2;
      }
    }
    return 0;
  }
  return 0;
}



/* 0000e750 */

int FUN_0000e750(uint *param_1)

{
  char cVar1;
  uint *puVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  
  puVar3 = param_1;
  while (((uint)puVar3 & 3) != 0) {
    puVar2 = (uint *)((int)puVar3 + 1);
    cVar1 = *(char *)puVar3;
    puVar3 = puVar2;
    if (cVar1 == '\0') {
      return (int)puVar2 - (int)(char *)((int)param_1 + 1);
    }
  }
  do {
    uVar5 = *puVar3;
    puVar3 = puVar3 + 1;
    uVar5 = uVar5 + 0xfefefeff & ~uVar5;
  } while ((uVar5 & 0x80808080) == 0);
  iVar4 = (int)puVar3 - (int)(char *)((int)param_1 + 1);
  if ((uVar5 & 0x80) == 0) {
    if ((uVar5 & 0x8080) == 0) {
      if ((uVar5 & 0x808080) != 0) {
        return iVar4 + -1;
      }
    }
    else {
      iVar4 = iVar4 + -2;
    }
    return iVar4;
  }
  return iVar4 + -3;
}



/* 0000e78e */

undefined8 FUN_0000e78e(uint *param_1,uint *param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint *puVar2;
  uint *puVar3;
  uint *puVar4;
  byte *pbVar5;
  byte bVar6;
  undefined2 uVar7;
  byte in_r12;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  bool bVar13;
  
  puVar4 = param_2;
  if (3 < param_3) {
    uVar8 = (uint)param_1 & 3;
    puVar2 = param_1;
    uVar9 = uVar8;
    if (uVar8 != 0) {
      bVar6 = *(byte *)param_2;
      puVar4 = (uint *)((int)param_2 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_2 + 2);
        uVar9 = (uint)*(byte *)(uint *)((int)param_2 + 1);
      }
      *(byte *)param_1 = bVar6;
      param_2 = puVar4;
      if (uVar8 < 2) {
        param_2 = (uint *)((int)puVar4 + 1);
        bVar6 = *(byte *)puVar4;
      }
      param_3 = (param_3 + uVar8) - 4;
      puVar4 = (uint *)((int)param_1 + 1);
      if (uVar8 < 3) {
        puVar4 = (uint *)((int)param_1 + 2);
        *(byte *)(uint *)((int)param_1 + 1) = (byte)uVar9;
      }
      puVar2 = puVar4;
      if (uVar8 < 2) {
        puVar2 = (uint *)((int)puVar4 + 1);
        *(byte *)puVar4 = bVar6;
      }
    }
    param_4 = (uint)param_2 & 3;
    if (param_4 == 0) {
      uVar9 = 0;
      while (uVar8 = param_3 - 0x20, 0x1f < param_3) {
        uVar9 = param_2[1];
        uVar10 = param_2[2];
        uVar11 = param_2[3];
        *puVar2 = *param_2;
        puVar2[1] = uVar9;
        puVar2[2] = uVar10;
        puVar2[3] = uVar11;
        uVar9 = param_2[4];
        uVar10 = param_2[5];
        uVar11 = param_2[6];
        uVar12 = param_2[7];
        param_2 = param_2 + 8;
        puVar2[4] = uVar9;
        puVar2[5] = uVar10;
        puVar2[6] = uVar11;
        puVar2[7] = uVar12;
        puVar2 = puVar2 + 8;
        param_3 = uVar8;
      }
      if ((uVar8 & 0x10) != 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        uVar11 = param_2[2];
        uVar12 = param_2[3];
        param_2 = param_2 + 4;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2[2] = uVar11;
        puVar2[3] = uVar12;
        puVar2 = puVar2 + 4;
      }
      if ((int)(param_3 << 0x1c) < 0) {
        uVar9 = *param_2;
        uVar10 = param_2[1];
        param_2 = param_2 + 2;
        *puVar2 = uVar9;
        puVar2[1] = uVar10;
        puVar2 = puVar2 + 2;
      }
      puVar3 = puVar2;
      puVar4 = param_2;
      if ((uVar8 & 4) != 0) {
        puVar4 = param_2 + 1;
        uVar9 = *param_2;
        puVar3 = puVar2 + 1;
        *puVar2 = uVar9;
      }
      uVar7 = (undefined2)uVar9;
      if ((uVar8 & 3) != 0) {
        bVar1 = (uVar8 & 2) != 0;
        param_3 = param_3 << 0x1f;
        bVar13 = (int)param_3 < 0;
        puVar2 = puVar4;
        if (bVar1) {
          puVar2 = (uint *)((int)puVar4 + 2);
          uVar7 = *(undefined2 *)puVar4;
        }
        puVar4 = puVar2;
        if (bVar13) {
          puVar4 = (uint *)((int)puVar2 + 1);
          param_3 = (uint)*(byte *)puVar2;
        }
        puVar2 = puVar3;
        if (bVar1) {
          puVar2 = (uint *)((int)puVar3 + 2);
          *(undefined2 *)puVar3 = uVar7;
        }
        puVar3 = puVar2;
        if (bVar13) {
          puVar3 = (uint *)((int)puVar2 + 1);
          *(byte *)puVar2 = (byte)param_3;
        }
        return CONCAT44(puVar4,puVar3);
      }
      return CONCAT44(puVar4,puVar3);
    }
    while( true ) {
      in_r12 = (byte)uVar9;
      if (param_3 < 8) break;
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_2 = param_2 + 2;
      uVar9 = *puVar4;
      *puVar2 = param_4;
      puVar2[1] = uVar9;
      puVar2 = puVar2 + 2;
      param_3 = param_3 - 8;
    }
    param_3 = param_3 - 4;
    param_1 = puVar2;
    puVar4 = param_2;
    if (-1 < (int)param_3) {
      puVar4 = param_2 + 1;
      param_4 = *param_2;
      param_1 = puVar2 + 1;
      *puVar2 = param_4;
    }
  }
  bVar6 = (byte)param_4;
  bVar1 = (param_3 & 2) != 0;
  param_3 = param_3 << 0x1f;
  bVar13 = (int)param_3 < 0;
  if (bVar1) {
    pbVar5 = (byte *)((int)puVar4 + 1);
    bVar6 = *(byte *)puVar4;
    puVar4 = (uint *)((int)puVar4 + 2);
    in_r12 = *pbVar5;
  }
  puVar2 = puVar4;
  if (bVar13) {
    puVar2 = (uint *)((int)puVar4 + 1);
    param_3 = (uint)*(byte *)puVar4;
  }
  if (bVar1) {
    pbVar5 = (byte *)((int)param_1 + 1);
    *(byte *)param_1 = bVar6;
    param_1 = (uint *)((int)param_1 + 2);
    *pbVar5 = in_r12;
  }
  puVar4 = param_1;
  if (bVar13) {
    puVar4 = (uint *)((int)param_1 + 1);
    *(byte *)param_1 = (byte)param_3;
  }
  return CONCAT44(puVar2,puVar4);
}



/* 0000e818 */

undefined8 FUN_0000e818(undefined4 *param_1,undefined4 *param_2,uint param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined4 uVar8;
  bool bVar9;
  bool bVar10;
  
  uVar4 = param_3 - 0x20;
  if (0x1f < param_3) {
    do {
      uVar6 = param_2[1];
      uVar7 = param_2[2];
      uVar8 = param_2[3];
      bVar10 = 0x1f < uVar4;
      uVar4 = uVar4 - 0x20;
      *param_1 = *param_2;
      param_1[1] = uVar6;
      param_1[2] = uVar7;
      param_1[3] = uVar8;
      param_4 = param_2[4];
      uVar6 = param_2[5];
      uVar7 = param_2[6];
      uVar8 = param_2[7];
      param_2 = param_2 + 8;
      param_1[4] = param_4;
      param_1[5] = uVar6;
      param_1[6] = uVar7;
      param_1[7] = uVar8;
      param_1 = param_1 + 8;
    } while (bVar10);
  }
  if ((uVar4 & 0x10) != 0) {
    param_4 = *param_2;
    uVar6 = param_2[1];
    uVar7 = param_2[2];
    uVar8 = param_2[3];
    param_2 = param_2 + 4;
    *param_1 = param_4;
    param_1[1] = uVar6;
    param_1[2] = uVar7;
    param_1[3] = uVar8;
    param_1 = param_1 + 4;
  }
  if ((int)(uVar4 << 0x1c) < 0) {
    param_4 = *param_2;
    uVar6 = param_2[1];
    param_2 = param_2 + 2;
    *param_1 = param_4;
    param_1[1] = uVar6;
    param_1 = param_1 + 2;
  }
  puVar1 = param_1;
  puVar3 = param_2;
  if ((uVar4 & 4) != 0) {
    puVar3 = param_2 + 1;
    param_4 = *param_2;
    puVar1 = param_1 + 1;
    *param_1 = param_4;
  }
  uVar5 = (undefined2)param_4;
  if ((uVar4 & 3) != 0) {
    bVar10 = (uVar4 & 2) != 0;
    uVar4 = uVar4 << 0x1f;
    bVar9 = (int)uVar4 < 0;
    puVar2 = puVar3;
    if (bVar10) {
      puVar2 = (undefined4 *)((int)puVar3 + 2);
      uVar5 = *(undefined2 *)puVar3;
    }
    puVar3 = puVar2;
    if (bVar9) {
      puVar3 = (undefined4 *)((int)puVar2 + 1);
      uVar4 = (uint)*(byte *)puVar2;
    }
    puVar2 = puVar1;
    if (bVar10) {
      puVar2 = (undefined4 *)((int)puVar1 + 2);
      *(undefined2 *)puVar1 = uVar5;
    }
    puVar1 = puVar2;
    if (bVar9) {
      puVar1 = (undefined4 *)((int)puVar2 + 1);
      *(char *)puVar2 = (char)uVar4;
    }
    return CONCAT44(puVar3,puVar1);
  }
  return CONCAT44(puVar3,puVar1);
}



/* 0000e87c */

undefined4 * FUN_0000e87c(undefined4 *param_1,uint param_2)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  bool bVar4;
  
  bVar4 = 0x1f < param_2;
  param_2 = param_2 - 0x20;
  do {
    if (bVar4) {
      *param_1 = 0;
      param_1[1] = 0;
      param_1[2] = 0;
      param_1[3] = 0;
      param_1[4] = 0;
      param_1[5] = 0;
      param_1[6] = 0;
      param_1[7] = 0;
      param_1 = param_1 + 8;
      bVar4 = 0x1f < param_2;
      param_2 = param_2 - 0x20;
    }
  } while (bVar4);
  if ((param_2 & 0x10) != 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1 = param_1 + 4;
  }
  if ((int)(param_2 << 0x1c) < 0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1 = param_1 + 2;
  }
  uVar3 = param_2 << 0x1e;
  puVar2 = param_1;
  if ((param_2 << 0x1c & 0x40000000) != 0) {
    puVar2 = param_1 + 1;
    *param_1 = 0;
  }
  if (uVar3 != 0) {
    puVar1 = puVar2;
    if ((int)uVar3 < 0) {
      puVar1 = (undefined4 *)((int)puVar2 + 2);
      *(undefined2 *)puVar2 = 0;
    }
    puVar2 = puVar1;
    if ((uVar3 & 0x40000000) != 0) {
      puVar2 = (undefined4 *)((int)puVar1 + 1);
      *(undefined *)puVar1 = 0;
    }
    return puVar2;
  }
  return puVar2;
}



/* 0000e8d4 */

undefined4 FUN_0000e8d4(void)

{
  return DAT_0000e8d8;
}



/* 0000e8e4 */

/* WARNING: Removing unreachable block (ram,0x0000e8f8) */

longlong FUN_0000e8e4(void)

{
  undefined local_10 [4];
  
  return ZEXT48(local_10) << 0x20;
}



/* 0000e90c */

void FUN_0000e90c(uint param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint *puVar1;
  uint uVar2;
  bool bVar3;
  uint local_18;
  
  local_18 = param_4;
  if ((param_2 < param_1 + 0x10) &&
     (FUN_0000f0f4(0,&local_18,0x10), bVar3 = local_18 != param_2, param_2 = local_18, bVar3)) {
    param_1 = local_18;
  }
  puVar1 = (uint *)FUN_0000e8d4();
  *puVar1 = param_1;
  uVar2 = param_1 + 0x10;
  FUN_0000e96a(param_1);
  if (param_2 == uVar2) {
    return;
  }
  FUN_0000eec8(*puVar1,uVar2,param_2 - uVar2,local_18);
  return;
}



/* 0000e96a */

void FUN_0000e96a(undefined4 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = param_1;
  return;
}



/* 0000e978 */

undefined4 FUN_0000e978(uint *param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  if ((int)(*param_1 << 0x1a) < 0) {
    uVar1 = param_1[7];
    *param_1 = *param_1 & 0xffffffef;
  }
  else {
    uVar1 = 1;
  }
  if (param_2 < (int)uVar1) {
    iVar4 = uVar1 - param_2;
  }
  else {
    iVar4 = 0;
  }
  param_1[6] = param_1[6] - (iVar4 + param_2 + param_4);
  for (iVar3 = 0; iVar3 < param_4; iVar3 = iVar3 + 1) {
    (*(code *)param_1[1])(*(undefined *)(param_3 + iVar3),param_1[2]);
    param_1[8] = param_1[8] + 1;
  }
  while (0 < iVar4) {
    (*(code *)param_1[1])(0x30,param_1[2]);
    param_1[8] = param_1[8] + 1;
    iVar4 = iVar4 + -1;
  }
  while (0 < param_2) {
    (*(code *)param_1[1])(*(byte *)((int)param_1 + param_2 + 0x23),param_1[2]);
    param_1[8] = param_1[8] + 1;
    param_2 = param_2 + -1;
  }
  if ((int)((uint)*(byte *)param_1 << 0x18) < 0) {
    uVar2 = 2;
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}



/* 0000ea2c */

/* WARNING: Removing unreachable block (ram,0x0000ea76) */

void FUN_0000ea2c(uint *param_1,char *param_2,uint *param_3,uint param_4,uint param_5)

{
  char cVar1;
  bool bVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  byte bVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint unaff_r11;
  undefined8 uVar10;
  ulonglong uVar11;
  longlong lVar12;
  undefined8 local_60;
  int iStack_58;
  int local_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  int local_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  uint local_3c;
  uint local_38;
  uint *local_34;
  char *pcStack_30;
  uint *puStack_2c;
  uint uStack_28;
  
  uVar11 = CONCAT44(local_60._4_4_,(int)local_60);
  local_38 = *param_3;
  uVar3 = param_3[1];
  uVar8 = (uVar3 << 1) >> 0x15;
  if (uVar8 == 0) {
    uVar8 = 0xffffffff;
  }
  if ((local_38 | uVar3 << 1) == 0) {
    uVar3 = 0;
    if (param_5 == 1) {
      uVar8 = ~param_4;
    }
    else {
      for (; (int)uVar3 < (int)param_4; uVar3 = uVar3 + 1) {
        param_2[uVar3] = '0';
      }
      uVar8 = 0;
      uVar3 = param_4;
    }
    param_2[uVar3] = '\0';
    param_1[2] = param_5;
    *param_1 = uVar8;
    param_1[1] = uVar3;
    return;
  }
  uVar8 = (int)((uVar8 - 0x3ff) * 0x4d10) >> 0x10;
  local_34 = param_1;
  pcStack_30 = param_2;
  puStack_2c = param_3;
  uStack_28 = param_4;
LAB_0000ea8c:
  do {
    if (param_5 == 0) {
      iVar5 = (uVar8 - param_4) + 1;
    }
    else {
      iVar5 = -param_4;
    }
    iVar7 = iVar5;
    if (iVar5 < 0) {
      iVar7 = -iVar5;
    }
    local_60 = uVar11;
    FUN_0000f008(&local_48,iVar7,0);
    local_54 = local_48;
    uStack_50 = uStack_44;
    uStack_4c = uStack_40;
    uVar10 = FUN_0000f26a(uVar3,local_38);
    local_60._4_4_ = (undefined4)((ulonglong)uVar10 >> 0x20);
    local_60._0_4_ = (int)uVar10 + -0x201f;
    iVar7 = 0;
    if (iVar5 < 1) {
      local_54 = local_54 + -0x201f;
      uVar11 = FUN_0000f78c(&local_60,&local_54,0,0);
    }
    else {
      local_54 = local_54 + 0x201f;
      uVar11 = FUN_0000f762(&local_60,&local_54,0,0);
    }
    local_60._4_4_ = (undefined4)(uVar11 >> 0x20);
    iVar5 = iVar7;
    uVar4 = local_60._4_4_;
    if ((uVar11 & 0xffff) != 0) {
      iVar5 = -1;
      uVar4 = 0x7fffffff;
    }
    lVar12 = CONCAT44(uVar4,iVar5);
    iStack_58 = iVar7;
    uVar9 = param_4;
    if (param_5 != 0) {
      local_60._0_4_ = 0;
      uVar9 = 0;
      while( true ) {
        uVar11 = CONCAT44(local_60._4_4_,(int)local_60);
        bVar6 = (byte)lVar12 | (byte)((ulonglong)lVar12 >> 0x20);
        if ((lVar12 == 0) || (0x10 < (int)uVar9)) break;
        lVar12 = FUN_0000eefc();
        param_2[uVar9] = bVar6 + 0x30;
        uVar9 = uVar9 + 1;
      }
      if (lVar12 != 0) {
        if ((int)local_60 != 0) goto LAB_0000ebc0;
        param_4 = 0x11;
        param_5 = 0;
        goto LAB_0000ea8c;
      }
      uVar3 = uVar9;
      for (iVar5 = 0; uVar3 = uVar3 - 1, iVar5 < (int)uVar3; iVar5 = iVar5 + 1) {
        cVar1 = param_2[iVar5];
        param_2[iVar5] = param_2[uVar3];
        param_2[uVar3] = cVar1;
      }
      unaff_r11 = uVar9;
      local_3c = (uVar9 - param_4) - 1;
LAB_0000ebc0:
      param_2[unaff_r11] = '\0';
      local_34[2] = param_5;
      *local_34 = local_3c;
      local_34[1] = unaff_r11;
      return;
    }
    while (uVar9 = uVar9 - 1, -1 < (int)uVar9) {
      local_60 = uVar11;
      lVar12 = FUN_0000eefc();
      iVar7 = iVar7 + 0x30;
      param_2[uVar9] = (char)iVar7;
      uVar11 = local_60;
    }
    bVar2 = true;
    if (lVar12 == 0) {
      if (*param_2 == '0') {
        bVar2 = false;
        uVar8 = uVar8 - 1;
      }
    }
    else {
      bVar2 = false;
      uVar8 = uVar8 + 1;
    }
    unaff_r11 = param_4;
    local_3c = uVar8;
    if (bVar2) goto LAB_0000ebc0;
  } while( true );
}



/* 0000ee52 */

void FUN_0000ee52(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined auStack_40 [4];
  undefined4 local_3c;
  undefined4 uStack_38;
  int local_34;
  undefined4 uStack_30;
  undefined4 local_2c;
  
  local_2c = 0;
  local_34 = DAT_0000ee74 + 0xee64;
  local_3c = param_4;
  uStack_38 = param_2;
  uStack_30 = param_1;
  FUN_0000e574(auStack_40,param_3);
  return;
}



/* 0000ee78 */

void FUN_0000ee78(undefined param_1,undefined4 *param_2)

{
  undefined *puVar1;
  
  puVar1 = (undefined *)*param_2;
  *puVar1 = param_1;
  *param_2 = puVar1 + 1;
  return;
}



/* 0000ee94 */

undefined4 FUN_0000ee94(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = FUN_0000ee52();
  iVar2 = FUN_0000f0ec(param_2);
  if (iVar2 != 0) {
    return 0xffffffff;
  }
  return uVar1;
}



/* 0000eeb8 */

undefined4 FUN_0000eeb8(void)

{
  return DAT_0000eebc;
}



/* 0000eec0 */

undefined4 FUN_0000eec0(void)

{
  return DAT_0000eec4;
}



/* 0000eec8 */

void FUN_0000eec8(int *param_1,int *param_2,int param_3)

{
  int *piVar1;
  
  piVar1 = (int *)param_1[1];
  for (; piVar1 != (int *)0x0 && piVar1 < param_2; piVar1 = (int *)piVar1[1]) {
    param_1 = piVar1;
  }
  piVar1 = param_2;
  if ((int *)(*param_1 + (int)param_1) != param_2) {
    piVar1 = (int *)(((int)param_2 + 3U & 0xfffffff8) + 4);
    param_3 = param_3 - ((int)piVar1 - (int)param_2);
  }
  *piVar1 = param_3;
  FUN_0000e460(piVar1 + 1);
  return;
}



/* 0000eefc */

undefined8 FUN_0000eefc(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = param_1 >> 2 | param_2 << 0x1e;
  uVar1 = param_1 - uVar3;
  uVar2 = (param_2 - (param_2 >> 2)) - (uint)(param_1 < uVar3);
  uVar4 = uVar1 >> 4 | uVar2 * 0x10000000;
  uVar3 = uVar1 + uVar4;
  uVar2 = uVar2 + (uVar2 >> 4) + (uint)CARRY4(uVar1,uVar4);
  uVar4 = uVar3 >> 8 | uVar2 * 0x1000000;
  uVar1 = uVar3 + uVar4;
  uVar2 = uVar2 + (uVar2 >> 8) + (uint)CARRY4(uVar3,uVar4);
  uVar4 = uVar1 >> 0x10 | uVar2 * 0x10000;
  uVar3 = uVar1 + uVar4;
  uVar2 = uVar2 + (uVar2 >> 0x10) + (uint)CARRY4(uVar1,uVar4);
  uVar4 = uVar2 + CARRY4(uVar3,uVar2);
  uVar1 = uVar4 * 0x20000000;
  uVar3 = uVar3 + uVar2 >> 3 | uVar1;
  uVar4 = uVar4 >> 3;
  if (-1 < (int)(((param_2 - (param_1 < 10)) -
                 (((uVar4 << 2 | uVar1 >> 0x1e) + uVar4 + CARRY4(uVar3,uVar3 * 4)) * 2 +
                 (uint)CARRY4(uVar3 * 5,uVar3 * 5))) - (uint)(param_1 - 10 < uVar3 * 10))) {
    return CONCAT44(uVar4 + (0xfffffffe < uVar3),uVar3 + 1);
  }
  return CONCAT44(uVar4,uVar3);
}



/* 0000ef88 */

uint * FUN_0000ef88(uint *param_1,undefined4 param_2,int param_3,int param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = 3;
  uVar1 = *param_1 & 0x800;
  if (param_3 < 7) {
    if (uVar1 == 0) {
      puVar2 = (undefined1 *)0xf004;
    }
    else {
      puVar2 = (undefined1 *)0xf000;
    }
  }
  else if (uVar1 == 0) {
    puVar2 = (undefined1 *)0xeffc;
  }
  else {
    puVar2 = &DAT_0000eff8;
  }
  *param_1 = *param_1 & 0xffffffef;
  uVar1 = param_1[6];
  param_1[6] = uVar1 - 3;
  if (param_4 == 0) {
    uVar1 = param_1[8];
  }
  else {
    param_1[6] = uVar1 - 4;
    (*(code *)param_1[1])(param_4,param_1[2]);
    uVar1 = param_1[8] + 1;
    param_1[8] = uVar1;
  }
  param_1[8] = uVar1 + 3;
  while (bVar4 = iVar3 != 0, iVar3 = iVar3 + -1, bVar4) {
    (*(code *)param_1[1])(*puVar2,param_1[2]);
    puVar2 = puVar2 + 1;
  }
  return param_1;
}



/* 0000f008 */

void FUN_0000f008(undefined8 *param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  bool bVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 local_48;
  int iStack_40;
  undefined8 local_3c;
  int iStack_34;
  undefined4 local_30;
  undefined4 uStack_2c;
  int local_28;
  
  uVar9 = *(undefined8 *)(DAT_0000f0e8 + 0xf018);
  iStack_40 = *(int *)(DAT_0000f0e8 + 0xf020);
  local_3c._0_4_ = *(undefined4 *)(DAT_0000f0e8 + 0xf024);
  local_3c._4_4_ = *(undefined4 *)(DAT_0000f0e8 + 0xf028);
  iStack_34 = *(int *)(DAT_0000f0e8 + 0xf02c);
  uVar4 = (param_2 + 0x1b9b) / 0x37 - 0x80;
  uVar3 = (param_2 + 0x1b9b) % 0x37 - 0x1b;
  bVar7 = -1 < (int)uVar3;
  if (!bVar7) {
    uVar3 = -uVar3;
  }
  iVar5 = 0;
  iVar6 = DAT_0000f0e8 + 0xef9c;
  for (; uVar8 = CONCAT44(local_3c._4_4_,(undefined4)local_3c), uVar3 != 0; uVar3 = (int)uVar3 >> 1)
  {
    if ((uVar3 & 1) != 0) {
      iVar2 = param_3;
      local_48 = uVar9;
      uVar9 = FUN_0000f78c(&local_48,iVar6 + iVar5 * 0xc,param_3,1);
      iStack_40 = iVar2;
    }
    iVar5 = iVar5 + 1;
  }
  iVar6 = DAT_0000f0e8 + 0xefd8;
  iVar5 = 0;
  for (; local_48 = uVar9, local_3c = uVar8, uVar4 != 0; uVar4 = (int)uVar4 >> 1) {
    if ((uVar4 & 1) != 0) {
      puVar1 = (undefined4 *)(iVar6 + iVar5 * 0x10);
      local_30 = *puVar1;
      uStack_2c = puVar1[1];
      local_28 = puVar1[2];
      if (puVar1[3] + param_3 == 0) {
        local_28 = local_28 + param_3;
      }
      iVar2 = param_3;
      uVar8 = FUN_0000f78c(&local_3c,&local_30,param_3,1);
      iStack_34 = iVar2;
      uVar9 = local_48;
    }
    iVar5 = iVar5 + 1;
  }
  if (bVar7) {
    uVar9 = FUN_0000f78c(&local_3c,&local_48,param_3,1);
  }
  else {
    uVar9 = FUN_0000f762();
  }
  *param_1 = uVar9;
  *(int *)(param_1 + 1) = param_3;
  return;
}



/* 0000f0ec */

byte FUN_0000f0ec(int param_1)

{
  return *(byte *)(param_1 + 0xc) & 0x80;
}



/* 0000f0f4 */

void FUN_0000f0f4(void)

{
  int iVar1;
  
  iVar1 = FUN_0000f168();
  if (iVar1 != 0) {
    FUN_0001d43a();
    return;
  }
  return;
}



/* 0000f102 */

void FUN_0000f102(void)

{
  uint uVar1;
  undefined4 *puVar2;
  undefined4 in_lr;
  uint *puVar3;
  
  uVar1 = FUN_0000eeb8();
  *(undefined4 *)((uVar1 & 0xfffffff8) + 0x5c) = in_lr;
  puVar3 = (uint *)((uVar1 & 0xfffffff8) + 0x58);
  *puVar3 = uVar1;
  FUN_0000e3d0();
  puVar2 = (undefined4 *)*puVar3;
  *puVar2 = 0;
  puVar2[1] = 0;
  puVar2[2] = 0;
  puVar2[3] = 0;
  puVar2[4] = 0;
  puVar2[5] = 0;
  puVar2[6] = 0;
  puVar2[7] = 0;
  puVar2[8] = 0;
  puVar2[9] = 0;
  puVar2[10] = 0;
  puVar2[0xb] = 0;
  puVar2[0xc] = 0;
  puVar2[0xd] = 0;
  puVar2[0xe] = 0;
  puVar2[0xf] = 0;
  return;
}



/* 0000f14c */

void FUN_0000f14c(undefined4 param_1,undefined4 param_2)

{
  FUN_0000e2e8();
  FUN_0001d43a(param_1,param_2);
  *DAT_0000e3dc = 0x77;
  *DAT_0000e3e0 = 0x77;
  *DAT_0000e3e4 = 0x1100;
  *DAT_0000e3dc = 0x76;
  *DAT_0000e3e0 = 0x76;
  (*DAT_0000e3e8)();
                    /* WARNING: Could not recover jumptable at 0x0000e3ba. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_0000e3ec)();
  return;
}



/* 0000f168 */

undefined4 FUN_0000f168(int param_1)

{
  char *pcVar1;
  
  if (param_1 == 1) {
    pcVar1 = s___Heap_memory_corrupted_0000f1a0;
  }
  else {
    pcVar1 = (char *)0x0;
  }
  FUN_0000f238(s_SIGRTMEM__Out_of_heap_memory_0000f180,pcVar1);
  return 1;
}



/* 0000f1b8 */

int FUN_0000f1b8(uint *param_1,uint *param_2)

{
  uint *puVar1;
  uint uVar2;
  uint *puVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  while( true ) {
    uVar4 = *param_1;
    uVar5 = *param_2;
    if (uVar4 != uVar5) break;
    if ((uVar4 + 0xfefefeff & ~uVar4 & 0x80808080) != 0) {
      return 0;
    }
    puVar1 = param_1 + 2;
    uVar4 = param_1[1];
    puVar3 = param_2 + 2;
    uVar5 = param_2[1];
    if (uVar4 != uVar5) break;
    if ((uVar4 + 0xfefefeff & ~uVar4 & 0x80808080) != 0) {
      return 0;
    }
    param_1 = param_1 + 3;
    uVar4 = *puVar1;
    param_2 = param_2 + 3;
    uVar5 = *puVar3;
    if (uVar4 != uVar5) break;
    if ((uVar4 + 0xfefefeff & ~uVar4 & 0x80808080) != 0) {
      return 0;
    }
  }
  uVar2 = uVar4 - uVar5;
  uVar2 = LZCOUNT(uVar2 * 0x1000000 | (uVar2 >> 8 & 0xff) << 0x10 | (uVar2 >> 0x10 & 0xff) << 8 |
                  uVar2 >> 0x18) & 0x18;
  uVar6 = 0x1010101 >> (0x20 - uVar2 & 0xff);
  if ((uVar4 - uVar6 & ~uVar4 & uVar6 << 7) != 0) {
    return 0;
  }
  return (uVar4 >> uVar2 & 0xff) - (uVar5 >> uVar2 & 0xff);
}



/* 0000f238 */

void FUN_0000f238(char *param_1,char *param_2)

{
  char cVar1;
  
  cVar1 = '\n';
  for (; (FUN_0001d43e(cVar1), param_1 != (char *)0x0 && (cVar1 = *param_1, cVar1 != '\0'));
      param_1 = param_1 + 1) {
  }
  for (; (param_2 != (char *)0x0 && (*param_2 != '\0')); param_2 = param_2 + 1) {
    FUN_0001d43e();
  }
  FUN_0001d43e(10);
  return;
}



/* 0000f26a */

undefined8 FUN_0000f26a(uint param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  uVar4 = param_1 << 1;
  uVar3 = param_2 << 0xb;
  uVar2 = param_1 << 0xb | param_2 >> 0x15;
  uVar1 = uVar4 >> 0x14;
  if (uVar4 != 0 || param_2 != 0) {
    uVar1 = uVar1 + 0x7800;
  }
  uVar1 = (uint)((param_1 & 0x80000000) != 0) << 0x1f | uVar1 >> 1;
  if (uVar4 != 0 || param_2 != 0) {
    uVar2 = uVar2 | 0x80000000;
  }
  if ((int)uVar4 >> 0x15 != 0) {
    if ((int)uVar4 >> 0x15 == -1) {
      uVar1 = uVar1 | 0x40000000;
    }
    return CONCAT44(uVar2,uVar1);
  }
  if ((uVar2 & 0x80000000) == 0) {
    return CONCAT44(uVar2,uVar1);
  }
  uVar2 = uVar2 & 0x7fffffff;
  if (uVar2 == 0) {
    if (uVar3 >> 0x10 == 0) {
      uVar3 = param_2 << 0x1b;
      iVar5 = 0x10;
    }
    else {
      iVar5 = 0;
    }
    if (uVar3 >> 0x18 == 0) {
      uVar3 = uVar3 << 8;
      iVar5 = iVar5 + 8;
    }
    if (uVar3 >> 0x1c == 0) {
      uVar3 = uVar3 << 4;
      iVar5 = iVar5 + 4;
    }
    if (uVar3 >> 0x1e == 0) {
      uVar3 = uVar3 << 2;
      iVar5 = iVar5 + 2;
    }
    if (-1 < (int)uVar3) {
      uVar3 = uVar3 << 1;
      iVar5 = iVar5 + 1;
    }
    return CONCAT44(uVar3,(uVar1 - 0x1f) - iVar5);
  }
  if (uVar2 >> 0x10 == 0) {
    uVar2 = uVar2 << 0x10;
    iVar5 = 0x10;
  }
  else {
    iVar5 = 0;
  }
  if (uVar2 >> 0x18 == 0) {
    uVar2 = uVar2 << 8;
    iVar5 = iVar5 + 8;
  }
  if (uVar2 >> 0x1c == 0) {
    uVar2 = uVar2 << 4;
    iVar5 = iVar5 + 4;
  }
  if (uVar2 >> 0x1e == 0) {
    uVar2 = uVar2 << 2;
    iVar5 = iVar5 + 2;
  }
  if (-1 < (int)uVar2) {
    uVar2 = uVar2 << 1;
    iVar5 = iVar5 + 1;
  }
  return CONCAT44(uVar2 | uVar3 >> (0x20U - iVar5 & 0xff),(uVar1 - iVar5) + 1);
}



/* 0000f34e */

ulonglong FUN_0000f34e(uint param_1,uint param_2,uint param_3,uint param_4)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint unaff_r4;
  uint unaff_r5;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  bool bVar22;
  bool bVar23;
  bool bVar24;
  bool bVar25;
  bool bVar26;
  bool bVar27;
  
  param_1 = param_1 ^ param_4;
  uVar2 = param_1 & 0x80000000;
  uVar17 = unaff_r5 >> 0x10;
  uVar8 = unaff_r4 >> 0x10;
  uVar21 = unaff_r5 & ~(unaff_r5 & 0xffff0000);
  uVar16 = unaff_r4 & ~(unaff_r4 & 0xffff0000);
  uVar10 = (uint)*(byte *)((unaff_r4 >> 0x18) + 0xf588);
  uVar3 = (uint)((param_2 & 1) != 0) << 0x1f | param_3 >> 1;
  iVar11 = ((0x800000 - (uVar8 * uVar10 + uVar10)) * uVar10 >> 0x13) + 2;
  uVar10 = 0x20000000 - ((unaff_r4 >> 0xd) * iVar11 + iVar11);
  uVar10 = (uVar10 >> 0x10) * iVar11 + ((uVar10 & ~(uVar10 & 0xffff0000)) * iVar11 >> 0x10) >> 6;
  if ((param_3 & 1) == 0) {
    uVar2 = 0;
  }
  if ((param_3 & 1) != 0) {
    uVar2 = 0x80000000;
  }
  uVar18 = uVar10 * (param_2 >> 0x10);
  uVar19 = uVar18 >> 0x10;
  uVar4 = uVar3 - uVar19 * uVar17;
  uVar12 = uVar19 * uVar21;
  bVar22 = uVar12 * 0x10000 <= uVar2;
  uVar2 = uVar2 + uVar12 * -0x10000;
  uVar12 = uVar12 >> 0x10;
  bVar27 = uVar4 - uVar12 < (uint)bVar22;
  bVar23 = uVar12 < uVar4 || bVar27;
  uVar5 = (uVar4 - uVar12) - (uint)!bVar22;
  uVar13 = uVar19 * uVar16;
  if (uVar12 < uVar4 || bVar27) {
    bVar23 = uVar13 * 0x10000 <= uVar5;
  }
  uVar5 = uVar5 + uVar13 * -0x10000;
  uVar12 = ((((param_2 >> 1) - uVar8 * uVar19) - (uint)(uVar3 < uVar19 * uVar17)) - (uVar13 >> 0x10)
           ) - (uint)!bVar23;
  uVar19 = uVar10 * (uVar12 >> 2) >> 0x10;
  uVar3 = uVar19 * uVar17;
  bVar22 = uVar3 * 0x80000 <= uVar2;
  uVar2 = uVar2 + uVar3 * -0x80000;
  uVar3 = uVar3 >> 0xd;
  bVar27 = uVar5 - uVar3 < (uint)bVar22;
  bVar23 = uVar3 < uVar5 || bVar27;
  uVar4 = (uVar5 - uVar3) - (uint)!bVar22;
  uVar13 = uVar8 * uVar19;
  if (uVar3 < uVar5 || bVar27) {
    bVar23 = uVar13 * 0x80000 <= uVar4;
  }
  uVar4 = uVar4 + uVar13 * -0x80000;
  uVar5 = uVar19 * uVar21;
  bVar24 = uVar5 * 8 <= uVar2;
  uVar3 = uVar5 >> 0x1d;
  bVar27 = uVar4 - uVar3 < (uint)bVar24;
  bVar22 = uVar3 < uVar4 || bVar27;
  uVar6 = (uVar4 - uVar3) - (uint)!bVar24;
  uVar14 = uVar19 * uVar16;
  if (uVar3 < uVar4 || bVar27) {
    bVar22 = uVar14 * 8 <= uVar6;
  }
  uVar6 = uVar6 + uVar14 * -8;
  uVar3 = ((((uVar12 - (uVar13 >> 0xd)) - (uint)!bVar23) - (uVar14 >> 0x1d)) - (uint)!bVar22) *
          0x4000000 | uVar6 >> 6;
  uVar14 = uVar10 * (uVar3 >> 0xf);
  uVar12 = uVar6 * 0x4000000 | uVar2 + uVar5 * -8 >> 6;
  uVar5 = uVar5 * -0x20000000;
  uVar20 = uVar14 >> 0x10;
  uVar4 = uVar12 - uVar20 * uVar17;
  uVar2 = uVar20 * uVar21;
  bVar22 = uVar2 * 0x10000 <= uVar5;
  uVar5 = uVar5 + uVar2 * -0x10000;
  uVar2 = uVar2 >> 0x10;
  bVar27 = uVar4 - uVar2 < (uint)bVar22;
  bVar23 = uVar2 < uVar4 || bVar27;
  uVar13 = (uVar4 - uVar2) - (uint)!bVar22;
  uVar6 = uVar20 * uVar16;
  if (uVar2 < uVar4 || bVar27) {
    bVar23 = uVar6 * 0x10000 <= uVar13;
  }
  uVar13 = uVar13 + uVar6 * -0x10000;
  uVar3 = (((uVar3 - uVar8 * uVar20) - (uint)(uVar12 < uVar20 * uVar17)) - (uVar6 >> 0x10)) -
          (uint)!bVar23;
  uVar6 = uVar10 * (uVar3 >> 2) >> 0x10;
  uVar2 = uVar6 * uVar17;
  bVar22 = uVar2 * 0x80000 <= uVar5;
  uVar5 = uVar5 + uVar2 * -0x80000;
  uVar2 = uVar2 >> 0xd;
  bVar27 = uVar13 - uVar2 < (uint)bVar22;
  bVar23 = uVar2 < uVar13 || bVar27;
  uVar12 = (uVar13 - uVar2) - (uint)!bVar22;
  uVar4 = uVar8 * uVar6;
  if (uVar2 < uVar13 || bVar27) {
    bVar23 = uVar4 * 0x80000 <= uVar12;
  }
  uVar12 = uVar12 + uVar4 * -0x80000;
  uVar13 = uVar6 * uVar21;
  bVar24 = uVar13 * 8 <= uVar5;
  uVar2 = uVar13 >> 0x1d;
  bVar27 = uVar12 - uVar2 < (uint)bVar24;
  bVar22 = uVar2 < uVar12 || bVar27;
  uVar7 = (uVar12 - uVar2) - (uint)!bVar24;
  uVar15 = uVar6 * uVar16;
  if (uVar2 < uVar12 || bVar27) {
    bVar22 = uVar15 * 8 <= uVar7;
  }
  uVar7 = uVar7 + uVar15 * -8;
  uVar9 = uVar20 * 0x400000 + uVar6 * 0x200;
  uVar3 = ((((uVar3 - (uVar4 >> 0xd)) - (uint)!bVar23) - (uVar15 >> 0x1d)) - (uint)!bVar22) *
          0x4000000 | uVar7 >> 6;
  uVar12 = uVar7 * 0x4000000 | uVar5 + uVar13 * -8 >> 6;
  uVar10 = uVar10 * (uVar3 >> 0xf);
  uVar13 = uVar13 * -0x20000000;
  uVar7 = uVar10 >> 0x10;
  uVar4 = uVar12 - uVar7 * uVar17;
  uVar21 = uVar7 * uVar21;
  bVar22 = uVar21 * 0x10000 <= uVar13;
  uVar2 = uVar21 >> 0x10;
  bVar27 = uVar4 - uVar2 < (uint)bVar22;
  bVar23 = uVar2 < uVar4 || bVar27;
  uVar5 = (uVar4 - uVar2) - (uint)!bVar22;
  uVar16 = uVar7 * uVar16;
  if (uVar2 < uVar4 || bVar27) {
    bVar23 = uVar16 * 0x10000 <= uVar5;
  }
  uVar5 = uVar5 + uVar16 * -0x10000;
  uVar10 = uVar10 >> 0x14;
  uVar4 = uVar9 + uVar10;
  uVar8 = ((((uVar3 - uVar8 * uVar7) - (uint)(uVar12 < uVar7 * uVar17)) - (uVar16 >> 0x10)) -
          (uint)!bVar23) * 0x4000 | uVar5 >> 0x12;
  uVar2 = uVar5 * 0x4000 | uVar13 + uVar21 * -0x10000 >> 0x12;
  uVar7 = uVar7 << 0x1c;
  uVar16 = unaff_r4 & (~(unaff_r4 & 0xffff0000) | 0xffff0000);
  uVar17 = unaff_r5 & (~(unaff_r5 & 0xffff0000) | 0xffff0000);
  bVar27 = uVar8 - uVar16 < (uint)(uVar17 <= uVar2);
  uVar3 = uVar8;
  if (uVar16 < uVar8 || bVar27) {
    uVar3 = (uVar8 - uVar16) - (uint)(uVar17 > uVar2);
    uVar2 = uVar2 - uVar17;
  }
  bVar23 = CARRY4(uVar21 * -0x40000000,uVar21 * -0x40000000);
  bVar24 = CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint)bVar23);
  uVar2 = uVar2 * 2 + (uint)bVar23;
  bVar23 = CARRY4(uVar3,uVar3);
  bVar22 = CARRY4(uVar3 * 2,(uint)bVar24);
  uVar3 = uVar3 * 2 + (uint)bVar24;
  bVar24 = (bVar23 || bVar22) < (uVar16 < uVar3 || uVar3 - uVar16 < (uint)(uVar17 <= uVar2));
  if ((bVar23 || bVar22) || bVar24) {
    uVar3 = (uVar3 - uVar16) - (uint)(uVar17 > uVar2);
    uVar2 = uVar2 - uVar17;
  }
  bVar25 = CARRY4(uVar21 * -0x80000000,uVar21 * -0x80000000);
  bVar26 = CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint)bVar25);
  uVar2 = uVar2 * 2 + (uint)bVar25;
  bVar25 = CARRY4(uVar3,uVar3);
  bVar1 = CARRY4(uVar3 * 2,(uint)bVar26);
  uVar3 = uVar3 * 2 + (uint)bVar26;
  bVar26 = (bVar25 || bVar1) < (uVar16 < uVar3 || uVar3 - uVar16 < (uint)(uVar17 <= uVar2));
  if ((bVar25 || bVar1) || bVar26) {
    uVar3 = (uVar3 - uVar16) - (uint)(uVar17 > uVar2);
    uVar2 = uVar2 - uVar17;
  }
  if ((uVar3 | uVar2) != 0) {
    uVar7 = uVar7 | 1;
  }
  uVar2 = (((uint)(uVar16 < uVar8 || bVar27) * 2 + (uint)((bVar23 || bVar22) || bVar24)) * 2 +
          (uint)((bVar25 || bVar1) || bVar26)) * 0x10000000;
  bVar27 = CARRY4(uVar7,uVar2);
  uVar7 = uVar7 + uVar2;
  uVar2 = uVar4 + bVar27;
  iVar11 = (uVar18 & 0xffff0000) + uVar19 * 8 + (uVar14 >> 0x1a) +
           (uint)CARRY4(uVar20 * 0x400000,uVar6 * 0x200) + (uint)CARRY4(uVar9,uVar10) +
           (uint)CARRY4(uVar4,(uint)bVar27);
  if (-1 < iVar11) {
    return CONCAT44(iVar11 * 2 +
                    (uint)(CARRY4(uVar2,uVar2) || CARRY4(uVar2 * 2,(uint)CARRY4(uVar7,uVar7))),
                    param_1) & 0xffffffff80000000;
  }
  return CONCAT44(iVar11,param_1) & 0xffffffff80000000;
}



/* 0000f686 */

undefined8 FUN_0000f686(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint unaff_r6;
  int unaff_r11;
  bool bVar3;
  
  if ((int)param_4 < 0) {
    bVar3 = (int)(param_4 + 0x40) < 0;
    unaff_r6 = (unaff_r6 | unaff_r6 << 0x10) >> 0x10;
    if (param_4 == 0xffffffc0 || bVar3 != SCARRY4(param_4,0x40)) {
      unaff_r6 = (unaff_r6 | param_3 | (unaff_r6 | param_3) << 0x10) >> 0x10 | param_2;
      if (bVar3 != SCARRY4(param_4,0x40)) {
        unaff_r6 = (unaff_r6 | unaff_r6 << 0x10) >> 0x10;
      }
      param_4 = 0;
      param_3 = 0;
      param_2 = 0;
    }
    else {
      uVar2 = param_4;
      if (param_4 == 0xffffffe0 || (int)(param_4 + 0x20) < 0 != SCARRY4(param_4,0x20)) {
        unaff_r6 = unaff_r6 | param_3;
        uVar2 = param_4 + 0x20;
        param_3 = param_2;
        param_2 = 0;
      }
      param_4 = -uVar2;
      if (param_4 != 0) {
        unaff_r6 = (unaff_r6 | unaff_r6 << 0x10) >> 0x10 | param_3 << (uVar2 + 0x20 & 0xff);
        uVar1 = param_4 & 0xff;
        uVar2 = param_2 << (uVar2 + 0x20 & 0xff);
        param_2 = param_2 >> (param_4 & 0xff);
        param_4 = 0;
        param_3 = param_3 >> uVar1 | uVar2;
      }
    }
  }
  if (((unaff_r6 & 0x7fffffff) != 0) || ((unaff_r6 & 0x80000000) != 0)) {
    bVar3 = unaff_r11 != -1 && 0xfffffffe < param_3;
    if (unaff_r11 != -1 && 0xfffffffe < param_3) {
      bVar3 = 0xfffffffe < param_2;
      param_2 = param_2 + 1;
    }
    if (bVar3 != false) {
      param_2 = 0x80000000;
    }
    param_4 = param_4 + bVar3;
  }
  return CONCAT44(param_2,param_4 | param_1 & 0x80000000);
}



/* 0000f762 */

void FUN_0000f762(int *param_1,int *param_2)

{
  bool bVar1;
  
  bVar1 = (param_1[1] & ~(*param_1 << 1)) < 0;
  if (bVar1) {
    bVar1 = (param_2[1] & ~(*param_2 << 1)) < 0;
  }
  if (bVar1) {
    FUN_0000f34e(*param_1,param_1[1],param_1[2]);
    FUN_0000f686();
  }
  return;
}



/* 0000f78c */

void FUN_0000f78c(uint *param_1,uint *param_2)

{
  bool bVar1;
  
  bVar1 = (*param_1 & 0x40000000) == 0;
  if (bVar1) {
    bVar1 = (*param_2 & 0x40000000) == 0;
  }
  if (bVar1) {
    FUN_0000f7b6(*param_1,param_1[1],param_1[2]);
    FUN_0000f686();
  }
  return;
}



/* 0000f7b6 */

ulonglong FUN_0000f7b6(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  uint unaff_r4;
  uint unaff_r5;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  bool bVar17;
  bool bVar18;
  
  param_1 = param_1 ^ param_4;
  if (param_3 == 0) {
    if (unaff_r5 == 0) {
      uVar11 = unaff_r4 & ~(unaff_r4 & 0xffff0000);
      uVar7 = param_2 & ~(param_2 & 0xffff0000);
      uVar6 = uVar11 * (param_2 >> 0x10);
      uVar11 = uVar7 * uVar11;
      uVar7 = (unaff_r4 >> 0x10) * uVar7;
      uVar2 = uVar6 * 0x10000;
      uVar3 = uVar11 + uVar2;
      uVar1 = uVar7 * 0x10000;
      uVar4 = uVar3 + uVar1;
      iVar5 = (unaff_r4 >> 0x10) * (param_2 >> 0x10) + (uVar6 >> 0x10) + (uint)CARRY4(uVar11,uVar2)
              + (uVar7 >> 0x10) + (uint)CARRY4(uVar3,uVar1);
      if (-1 < iVar5) {
        return CONCAT44(iVar5 * 2 + (uint)CARRY4(uVar4,uVar4),param_1) & 0xffffffff80000000;
      }
      return CONCAT44(iVar5,param_1) & 0xffffffff80000000;
    }
    uVar4 = param_2 >> 0x10;
    param_2 = param_2 & ~(param_2 & 0xffff0000);
    uVar16 = unaff_r4 & ~(unaff_r4 & 0xffff0000);
    uVar14 = param_2 * (unaff_r4 >> 0x10);
    uVar6 = uVar16 * param_2;
    uVar16 = uVar4 * uVar16;
    uVar2 = uVar14 * 0x10000;
    uVar7 = uVar6 + uVar2;
    uVar1 = uVar16 * 0x10000;
    uVar8 = uVar7 + uVar1;
    uVar12 = unaff_r5 & ~(unaff_r5 & 0xffff0000);
    uVar15 = param_2 * (unaff_r5 >> 0x10);
    param_2 = uVar12 * param_2;
    uVar12 = uVar4 * uVar12;
    uVar11 = uVar15 * 0x10000;
    uVar9 = param_2 + uVar11;
    uVar3 = uVar12 * 0x10000;
    uVar10 = uVar9 + uVar3;
    uVar11 = uVar4 * (unaff_r5 >> 0x10) + (uVar15 >> 0x10) + (uint)CARRY4(param_2,uVar11) +
             (uVar12 >> 0x10) + (uint)CARRY4(uVar9,uVar3);
    uVar3 = uVar11 + uVar8;
    iVar5 = uVar4 * (unaff_r4 >> 0x10) + (uVar14 >> 0x10) + (uint)CARRY4(uVar6,uVar2) +
            (uVar16 >> 0x10) + (uint)CARRY4(uVar7,uVar1) + (uint)CARRY4(uVar11,uVar8);
    if (-1 < iVar5) {
      return CONCAT44(iVar5 * 2 +
                      (uint)(CARRY4(uVar3,uVar3) || CARRY4(uVar3 * 2,(uint)CARRY4(uVar10,uVar10))),
                      param_1) & 0xffffffff80000000;
    }
    return CONCAT44(iVar5,param_1) & 0xffffffff80000000;
  }
  if (unaff_r5 == 0) {
    uVar8 = unaff_r4 >> 0x10;
    uVar9 = unaff_r4 & ~(unaff_r4 & 0xffff0000);
    uVar12 = param_2 & ~(param_2 & 0xffff0000);
    uVar15 = uVar9 * (param_2 >> 0x10);
    uVar4 = uVar12 * uVar9;
    uVar12 = uVar8 * uVar12;
    uVar2 = uVar15 * 0x10000;
    uVar6 = uVar4 + uVar2;
    uVar1 = uVar12 * 0x10000;
    uVar7 = uVar6 + uVar1;
    uVar13 = param_3 & ~(param_3 & 0xffff0000);
    uVar16 = uVar9 * (param_3 >> 0x10);
    uVar9 = uVar13 * uVar9;
    uVar13 = uVar8 * uVar13;
    uVar11 = uVar16 * 0x10000;
    uVar10 = uVar9 + uVar11;
    uVar3 = uVar13 * 0x10000;
    uVar14 = uVar10 + uVar3;
    uVar3 = uVar8 * (param_3 >> 0x10) + (uVar16 >> 0x10) + (uint)CARRY4(uVar9,uVar11) +
            (uVar13 >> 0x10) + (uint)CARRY4(uVar10,uVar3);
    uVar11 = uVar3 + uVar7;
    iVar5 = uVar8 * (param_2 >> 0x10) + (uVar15 >> 0x10) + (uint)CARRY4(uVar4,uVar2) +
            (uVar12 >> 0x10) + (uint)CARRY4(uVar6,uVar1) + (uint)CARRY4(uVar3,uVar7);
    if (-1 < iVar5) {
      return CONCAT44(iVar5 * 2 +
                      (uint)(CARRY4(uVar11,uVar11) || CARRY4(uVar11 * 2,(uint)CARRY4(uVar14,uVar14))
                            ),param_1) & 0xffffffff80000000;
    }
    return CONCAT44(iVar5,param_1) & 0xffffffff80000000;
  }
  uVar8 = param_2 & ~(param_2 & 0xffff0000);
  uVar6 = unaff_r4 & ~(unaff_r4 & 0xffff0000);
  uVar3 = uVar8 * (unaff_r4 >> 0x10);
  uVar8 = uVar6 * uVar8;
  uVar6 = (param_2 >> 0x10) * uVar6;
  uVar2 = uVar3 * 0x10000;
  uVar9 = uVar8 + uVar2;
  uVar1 = uVar6 * 0x10000;
  uVar10 = uVar9 + uVar1;
  uVar14 = param_3 & ~(param_3 & 0xffff0000);
  uVar7 = unaff_r5 & ~(unaff_r5 & 0xffff0000);
  uVar4 = uVar14 * (unaff_r5 >> 0x10);
  uVar14 = uVar7 * uVar14;
  uVar7 = (param_3 >> 0x10) * uVar7;
  uVar11 = uVar4 * 0x10000;
  uVar15 = uVar14 + uVar11;
  uVar14 = (param_3 >> 0x10) * (unaff_r5 >> 0x10) + (uVar4 >> 0x10) + (uint)CARRY4(uVar14,uVar11);
  iVar5 = 0;
  uVar11 = uVar7 * 0x10000;
  uVar16 = uVar15 + uVar11;
  uVar4 = uVar14 + (uVar7 >> 0x10) + (uint)CARRY4(uVar15,uVar11);
  uVar11 = uVar10 + uVar4;
  uVar1 = (param_2 >> 0x10) * (unaff_r4 >> 0x10) + (uVar3 >> 0x10) + (uint)CARRY4(uVar8,uVar2) +
          (uVar6 >> 0x10) + (uint)CARRY4(uVar9,uVar1) + (uint)CARRY4(uVar10,uVar4);
  uVar3 = uVar11 + uVar1 + CARRY4(uVar11,uVar16);
  bVar18 = param_3 <= param_2;
  param_2 = param_2 - param_3;
  bVar17 = param_2 == 0;
  uVar2 = 0;
  if (!bVar18) {
    uVar2 = 0xffffffff;
    iVar5 = unaff_r4 - unaff_r5;
  }
  if (!bVar17) {
    bVar18 = unaff_r4 <= unaff_r5;
    uVar14 = unaff_r5 - unaff_r4;
    bVar17 = uVar14 == 0;
  }
  if (bVar17) {
    uVar2 = 0;
  }
  if (!bVar18) {
    uVar2 = ~uVar2;
    iVar5 = iVar5 - param_2;
  }
  uVar7 = param_2 & ~(param_2 & 0xffff0000);
  uVar15 = uVar14 & ~(uVar14 & 0xffff0000);
  uVar10 = uVar7 * (uVar14 >> 0x10);
  uVar7 = uVar15 * uVar7;
  uVar15 = (param_2 >> 0x10) * uVar15;
  uVar4 = uVar10 * 0x10000;
  uVar8 = uVar7 + uVar4;
  uVar6 = uVar15 * 0x10000;
  uVar9 = uVar8 + uVar6;
  uVar4 = (param_2 >> 0x10) * (uVar14 >> 0x10) + iVar5 +
          (uVar10 >> 0x10) + (uint)CARRY4(uVar7,uVar4) +
          (uVar15 >> 0x10) + (uint)CARRY4(uVar8,uVar6);
  bVar17 = CARRY4(uVar11 + uVar16,uVar9);
  uVar6 = uVar3 + uVar4 + bVar17;
  iVar5 = uVar2 + uVar1 + (CARRY4(uVar11,uVar1) ||
                          CARRY4(uVar11 + uVar1,(uint)CARRY4(uVar11,uVar16))) +
          (uint)(CARRY4(uVar3,uVar4) || CARRY4(uVar3 + uVar4,(uint)bVar17));
  uVar2 = uVar11 + uVar16 + uVar9 | (uVar16 | uVar16 * 4) >> 2;
  if (-1 < iVar5) {
    return CONCAT44(iVar5 * 2 +
                    (uint)(CARRY4(uVar6,uVar6) || CARRY4(uVar6 * 2,(uint)CARRY4(uVar2,uVar2))),
                    param_1) & 0xffffffff80000000;
  }
  return CONCAT44(iVar5,param_1) & 0xffffffff80000000;
}



/* 0000f9fc */

void FUN_0000f9fc(void)

{
  undefined2 local_34;
  undefined2 local_32;
  undefined2 local_2a;
  undefined auStack_20 [8];
  undefined auStack_18 [16];
  undefined2 local_8;
  
  if ((*(byte *)(DAT_0000faa8 + 1) < 3) && (*DAT_0000faac == '\0')) {
    GPIO_StructInit(&local_34);
    local_34 = 0;
    local_32 = 0;
    local_2a = 0x40;
    GPIO_Init(2,9,&local_34);
    *DAT_0000faac = '\x01';
  }
  else {
    *DAT_0000faac = '\0';
  }
  FUN_00010e0a(DAT_0000fab4,DAT_0000fab0);
  CLK_SetPeriClockSrc(0);
  GPIO_StructInit(auStack_18);
  local_8 = 0x8000;
  GPIO_Init(2,9,auStack_18);
  FCG_Fcg3PeriphClockCmd(1);
  FUN_00010188(auStack_20);
  ADC_Init(DAT_0000fab8,auStack_20);
  ADC_ChCmd(DAT_0000fab8,0,10,1);
  ADC_ChCmd(DAT_0000fab8,0,0xd,1);
  ADC_SetSampleTime(DAT_0000fab8,10,0x80);
  ADC_SetSampleTime(DAT_0000fab8,0xd,0x80);
  return;
}



/* 0000fabc */

void FUN_0000fabc(void)

{
  undefined auStack_20 [8];
  undefined auStack_18 [16];
  undefined2 local_8;
  
  FUN_00010e0a(DAT_0000fbbc,DAT_0000fbb8);
  CLK_SetPeriClockSrc(0);
  GPIO_StructInit(auStack_18);
  local_8 = 0x8000;
  GPIO_Init(0,0xdc,auStack_18);
  GPIO_Init(2,6,auStack_18);
  FCG_Fcg3PeriphClockCmd(1);
  FUN_00010188(auStack_20);
  ADC_Init(DAT_0000fbc0,auStack_20);
  ADC_ChCmd(DAT_0000fbc0,0,3,1);
  ADC_ChCmd(DAT_0000fbc0,0,7,1);
  ADC_ChCmd(DAT_0000fbc0,0,6,1);
  ADC_ChCmd(DAT_0000fbc0,0,2,1);
  ADC_ChCmd(DAT_0000fbc0,0,4,1);
  ADC_ChCmd(DAT_0000fbc0,0,0xb,1);
  ADC_ChCmd(DAT_0000fbc0,0,0xc,1);
  ADC_SetSampleTime(DAT_0000fbc0,3,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,4,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,2,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,7,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,6,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,10,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,0xb,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,0xc,0x80);
  ADC_SetSampleTime(DAT_0000fbc0,0xd,0x80);
  return;
}



/* 0000fbc4 */

void FUN_0000fbc4(void)

{
  ADC_ConvDataAverageConfig(DAT_0000fc30,0x200);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,5,1);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,3,1);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,7,1);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,2,1);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,6,1);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,4,1);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,0xb,1);
  ADC_ConvDataAverageChCmd(DAT_0000fc30,0xc,1);
  ADC_ChCmd(DAT_0000fc30,0,5,1);
  return;
}



/* 0000fc34 */

void FUN_0000fc34(void)

{
  undefined auStack_20 [8];
  undefined auStack_18 [16];
  undefined2 local_8;
  
  FUN_00010e0a(DAT_0000fc88,DAT_0000fc84);
  CLK_SetPeriClockSrc(0);
  GPIO_StructInit(auStack_18);
  local_8 = 0x8000;
  GPIO_Init(0,0x20,auStack_18);
  FCG_Fcg3PeriphClockCmd(1);
  FUN_00010188(auStack_20);
  ADC_Init(DAT_0000fc8c,auStack_20);
  ADC_SetSampleTime(DAT_0000fc8c,5,0x80);
  return;
}



/* 0000fc90 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ADC_ChCmd(int param_1,int param_2,uint param_3,int param_4)

{
  uint *puVar1;
  
  if (((param_1 != DAT_0000fd1c) || (0x10 < param_3)) &&
     ((param_1 != _DAT_0000fd20 || (8 < param_3)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fd23 + 1,0x15c);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fd23 + 1,0x15d);
  }
  if ((param_4 != 0) && (param_4 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fd23 + 1,0x15e);
  }
  puVar1 = (uint *)(param_1 + 0xc + param_2 * 4);
  if (param_4 == 1) {
    *puVar1 = *puVar1 | 1 << (param_3 & 0xff);
  }
  else {
    *puVar1 = *puVar1 & ~(1 << (param_3 & 0xff));
  }
  return;
}



/* 0000fd48 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ADC_ClearStatus(int param_1,uint param_2)

{
  if ((param_1 != DAT_0000fd90) && (param_1 != _DAT_0000fd94)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fd97 + 1,0x24f);
  }
  if ((param_2 == 0) || ((param_2 | 3) != 3)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fd97 + 1,0x250);
  }
  *(byte *)(param_1 + 0x46) = *(byte *)(param_1 + 0x46) & ~(byte)param_2;
  return;
}



/* 0000fdbc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ADC_ConvDataAverageChCmd(int param_1,uint param_2,int param_3)

{
  if (((param_1 != DAT_0000fe1c) || (0x10 < param_2)) &&
     ((param_1 != _DAT_0000fe20 || (8 < param_2)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fe23 + 1,0x1a7);
  }
  if ((param_3 != 0) && (param_3 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fe23 + 1,0x1a8);
  }
  if (param_3 == 1) {
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 1 << (param_2 & 0xff);
  }
  else {
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) & ~(1 << (param_2 & 0xff));
  }
  return;
}



/* 0000fe48 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ADC_ConvDataAverageConfig(int param_1,uint param_2)

{
  if ((param_1 != DAT_0000fe98) && (param_1 != _DAT_0000fe9c)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fe9f + 1,0x196);
  }
  if ((param_2 | 0x700) != 0x700) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000fe9f + 1,0x197);
  }
  *(ushort *)(param_1 + 2) = *(ushort *)(param_1 + 2) & 0xf8ff | (ushort)param_2 & 0x700;
  return;
}



/* 0000fec4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool ADC_GetStatus(int param_1,uint param_2)

{
  if ((param_1 != DAT_0000ff10) && (param_1 != _DAT_0000ff14)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000ff17 + 1,0x23a);
  }
  if ((param_2 == 0) || ((param_2 | 3) != 3)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000ff17 + 1,0x23b);
  }
  return (*(byte *)(param_1 + 0x46) & param_2) != 0;
}



/* 0000ff3c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined2 ADC_GetValue(int param_1,uint param_2)

{
  if (((param_1 != DAT_0000ff70) || (0x10 < param_2)) &&
     ((param_1 != _DAT_0000ff74 || (8 < param_2)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0000ff77 + 1,0x228);
  }
  return *(undefined2 *)(param_1 + 0x50 + param_2 * 2);
}



/* 0000ff9c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 ADC_Init(int param_1,ushort *param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if ((param_1 != DAT_00010030) && (param_1 != _DAT_00010034)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_00010037 + 1,0xdc);
  }
  if (param_2 != (ushort *)0x0) {
    if ((((*param_2 != 0) && (*param_2 != 1)) && (*param_2 != 2)) && (*param_2 != 3)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_00010037 + 1,0xdf);
    }
    if (((param_2[1] != 0x20) && (param_2[1] != 0x10)) && (param_2[1] != 0)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_00010037 + 1,0xe0);
    }
    if ((param_2[2] != 0) && (param_2[2] != 0x80)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_00010037 + 1,0xe1);
    }
    *(ushort *)(param_1 + 2) = *param_2 | param_2[1] | param_2[2];
    uVar1 = 0;
  }
  return uVar1;
}



/* 0001005c */

void ADC_SetSampleTime(int param_1,uint param_2,uint param_3)

{
  if (param_3 < 5) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ad_000100b4,0x178);
  }
  if (((param_1 != DAT_000100d8) || (0x10 < param_2)) &&
     ((param_1 != DAT_000100dc || (8 < param_2)))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ad_000100b4,0x17a);
  }
  if (param_2 < 0x10) {
    *(char *)(param_1 + 0x20 + param_2) = (char)param_3;
  }
  else {
    *(char *)(param_1 + 0x30) = (char)param_3;
  }
  return;
}



/* 000100e0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ADC_Start(undefined *param_1)

{
  if ((param_1 != DAT_00010108) && (param_1 != _DAT_0001010c)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0001010f + 1,0x20c);
  }
  *param_1 = 1;
  return;
}



/* 00010134 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ADC_Stop(undefined *param_1)

{
  if ((param_1 != DAT_0001015c) && (param_1 != _DAT_00010160)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_00010163 + 1,0x219);
  }
  *param_1 = 0;
  return;
}



/* 00010188 */

undefined4 FUN_00010188(undefined2 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if (param_1 != (undefined2 *)0x0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    uVar1 = 0;
  }
  return uVar1;
}



/* 0001019c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void AOS_SetTriggerEventSrc(uint *param_1,uint param_2)

{
  if (((((((param_1 != _DAT_0001025c) && (param_1 != _DAT_0001025c + 1)) &&
         (param_1 != _DAT_0001025c + 2)) &&
        ((param_1 != _DAT_0001025c + 3 && (param_1 != _DAT_0001025c + 4)))) &&
       (param_1 != _DAT_0001025c + 5)) &&
      (((((param_1 != _DAT_0001025c + 6 && (param_1 != _DAT_0001025c + 7)) &&
         ((param_1 != _DAT_0001025c + 8 &&
          (((param_1 != _DAT_0001025c + 9 && (param_1 != _DAT_0001025c + 10)) &&
           (param_1 != _DAT_0001025c + 0xb)))))) &&
        (((param_1 != _DAT_0001025c + 0xc && (param_1 != _DAT_0001025c + 0xd)) &&
         ((param_1 != _DAT_0001025c + 0xe &&
          ((((param_1 != _DAT_0001025c + 0xf && (param_1 != _DAT_0001025c + 0x10)) &&
            ((param_1 != _DAT_0001025c + 0x11 &&
             (((param_1 != _DAT_0001025c + 0x12 && (param_1 != _DAT_0001025c + 0x13)) &&
              (param_1 != _DAT_0001025c + 0x14)))))) &&
           ((param_1 != _DAT_0001025c + 0x15 && (param_1 != _DAT_0001025c + 0x16)))))))))) &&
       (param_1 != _DAT_0001025c + 0x17)))) &&
     (((param_1 != _DAT_0001025c + 0x18 && (param_1 != _DAT_0001025c + 0x19)) &&
      (param_1 != _DAT_0001025c + 0x1a)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_a_0001025f + 1,0x9e);
  }
  *param_1 = *param_1 & 0xfffffe00 | param_2 & 0x1ff;
  return;
}



/* 00010284 */

void FUN_00010284(void)

{
  ADC_ChCmd(DAT_000102e8,0,5);
  ADC_ChCmd(DAT_000102e8,0,2);
  ADC_ChCmd(DAT_000102e8,0,3);
  ADC_ChCmd(DAT_000102e8,0,4);
  ADC_ChCmd(DAT_000102e8,0,6);
  ADC_ChCmd(DAT_000102e8,0,7);
  ADC_ChCmd(DAT_000102e8,0,0xb);
  ADC_ChCmd(DAT_000102e8,0,0xc);
  return;
}



/* 000102ec */

byte FUN_000102ec(uint param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = *param_2;
  for (uVar2 = 1; uVar2 < param_1; uVar2 = uVar2 + 1) {
    bVar1 = bVar1 ^ param_2[uVar2];
  }
  return bVar1;
}



/* 00010304 */

byte FUN_00010304(uint param_1,byte *param_2)

{
  byte bVar1;
  uint uVar2;
  
  bVar1 = *param_2;
  for (uVar2 = 1; uVar2 < param_1; uVar2 = uVar2 + 1) {
    bVar1 = bVar1 ^ param_2[uVar2];
  }
  return bVar1;
}



/* 0001031c */

uint FUN_0001031c(void)

{
  char *pcVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  char cVar5;
  uint local_18;
  
  local_18 = 0;
  uVar4 = 0;
  cVar5 = *DAT_00010470;
  do {
    iVar3 = FUN_000132fa(DAT_00010474,&local_18);
    if (iVar3 != 0) {
      return uVar4;
    }
    FUN_0001180e(DAT_00010474);
    puVar2 = DAT_00010480;
    switch(*DAT_00010470) {
    case '\x01':
      *DAT_00010480 = local_18 & 0xff;
      cVar5 = '\x02';
      uVar4 = 0;
      break;
    case '\x02':
      *DAT_00010480 = *DAT_00010480 | (local_18 & 0xff) << 8;
      if (((int)*puVar2 < 1) || (0x500 < (int)*puVar2)) {
        uVar4 = 5;
      }
      else {
        cVar5 = '\x03';
        uVar4 = 0;
      }
      break;
    case '\x03':
      uVar4 = FUN_00013314(local_18 & 0xff);
      if (uVar4 == 0) {
        cVar5 = '\x04';
      }
      break;
    case '\x04':
      uVar4 = FUN_000111ac(local_18 & 0xff);
      if (uVar4 == 0) {
        cVar5 = '\x05';
      }
      break;
    case '\x05':
      cVar5 = '\x06';
      uVar4 = 0;
      break;
    case '\x06':
      cVar5 = '\a';
      break;
    case '\a':
      cVar5 = '\b';
      break;
    case '\b':
      *DAT_00010480 = *DAT_00010480 - 1;
      if (*puVar2 == 0) {
        cVar5 = '\t';
      }
      break;
    case '\t':
      handle_usb_frame(DAT_00010478);
      FUN_0000e87c(DAT_00010478,0x464);
      *DAT_0001047c = 0;
      cVar5 = *DAT_00010470;
    case '\0':
      if ((char)local_18 == -0x26) {
        cVar5 = '\x01';
      }
      uVar4 = (uint)((char)local_18 != -0x26);
    }
    pcVar1 = DAT_00010470;
    if (uVar4 == 0) {
      if (*DAT_00010470 != '\t') {
        *(char *)(DAT_00010478 + *DAT_0001047c) = (char)local_18;
        *DAT_0001047c = *DAT_0001047c + 1;
      }
    }
    else {
      *DAT_00010470 = '\0';
      cVar5 = *pcVar1;
      FUN_0000e87c(DAT_00010478,0x464);
      *DAT_0001047c = 0;
      FUN_0000e4b0(s_ret119__d_00010484,uVar4);
    }
    *DAT_00010470 = cVar5;
    if (cVar5 == '\t') {
      handle_usb_frame(DAT_00010478);
      FUN_0000e87c(DAT_00010478,0x464);
      *DAT_0001047c = 0;
      cVar5 = '\0';
    }
  } while( true );
}



/* 00010490 */

undefined8 FUN_00010490(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  uint local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_18 = param_1;
  local_14 = param_2;
  local_10 = param_3;
  local_c = param_4;
  GPIO_AnalogCmd(5,3,1);
  FUN_0001117c(&local_10);
  FUN_00010c88(&local_18);
  FUN_00010e0a(DAT_0001055c,DAT_00010558);
  uVar1 = (uint)local_10 >> 0x10;
  local_10 = CONCAT22((ushort)uVar1 & 0xff00,0x3000);
  local_c = CONCAT31(local_c._1_3_,5);
  CLK_XtalInit(&local_10);
  local_14 = 0x11103100;
  local_18 = local_18 & 0xffffff00;
  CLK_PLLInit(&local_18);
  do {
    iVar2 = CLK_GetStableStatus(0x20);
  } while (iVar2 != 1);
  SRAM_SetWaitCycle(4,0);
  SRAM_SetWaitCycle(0xb,1);
  EFM_SetWaitCycle(0x50);
  GPIO_SetReadWaitCycle(0xc000);
  PWC_HighSpeedToHighPerformance();
  FUN_00010eb8(5);
  return CONCAT44(local_14,local_18);
}



/* 00010560 */

void FUN_00010560(void)

{
  int iVar1;
  
  *DAT_00010584 = *DAT_00010584 | 0x800;
  do {
    iVar1 = GPIO_ReadInputPins(1,2);
  } while (iVar1 == 0);
  EXTINT_ClearExtIntStatus(2);
  return;
}



/* 00010688 */

void FUN_00010688(void)

{
  uint uVar1;
  undefined auStack_1c [2];
  undefined2 local_1a;
  
  GPIO_StructInit(auStack_1c);
  local_1a = 2;
  for (uVar1 = 0; uVar1 < 4; uVar1 = uVar1 + 1 & 0xff) {
    GPIO_Init(*(undefined *)(DAT_000106bc + uVar1 * 4),*(undefined2 *)(DAT_000106bc + uVar1 * 4 + 2)
              ,auStack_1c);
  }
  return;
}



/* 000106c0 */

void show_battery_low(void)

{
  undefined4 in_r3;
  
  FUN_000156ec();
  FUN_00015fde(((*DAT_000107c0 - 0x96) - ((int)(*DAT_000107c0 - 0x96) >> 0x1f)) * 0x8000 >> 0x10,
               ((*DAT_000107bc - 0x32) - ((int)(*DAT_000107bc - 0x32) >> 0x1f)) * 0x8000 >> 0x10,
               (int)(*DAT_000107c0 - 0x96) / 2 + 0x96U & 0xffff,
               (int)(*DAT_000107bc - 0x32) / 2 + 0x32U & 0xffff,0xf800,in_r3);
  if (*(char *)(DAT_000107c4 + 0x18) == '\0') {
    FUN_00016a4c(((*DAT_000107c0 - 0x96) - ((int)(*DAT_000107c0 - 0x96) >> 0x1f)) * 0x8000 >> 0x10,
                 (int)(*DAT_000107c0 - 0x96) / 2 + 0x96U & 0xffff,
                 (int)(*DAT_000107bc - 0x32) / 2 + 0x11U & 0xffff,&DAT_000107c8,0,0xf800);
  }
  else {
    FUN_00016a4c(((*DAT_000107c0 - 0x96) - ((int)(*DAT_000107c0 - 0x96) >> 0x1f)) * 0x8000 >> 0x10,
                 (int)(*DAT_000107c0 - 0x96) / 2 + 0x96U & 0xffff,
                 (int)(*DAT_000107bc - 0x32) / 2 + 0x11U & 0xffff,s_Battery_Is_Low_000107d4,0,0xf800
                );
  }
  return;
}



/* 000107e4 */

void FUN_000107e4(void)

{
  ushort uVar1;
  
  for (uVar1 = 0; uVar1 < 500; uVar1 = uVar1 + 1) {
    GPIO_SetPins(3,4);
    DDL_DelayUS(0x7d);
    GPIO_ResetPins(3,4);
    DDL_DelayUS(0x7d);
  }
  return;
}



/* 00010812 */

void FUN_00010812(void)

{
  undefined2 local_18;
  undefined2 local_16;
  
  GPIO_StructInit(&local_18);
  local_18 = 0;
  local_16 = 2;
  GPIO_Init(3,4,&local_18);
  GPIO_ResetPins(3,4);
  return;
}



/* 00010840 */

bool CLK_GetStableStatus(uint param_1)

{
  if ((param_1 == 0) || ((param_1 | 0x69) != 0x69)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010870,0x590);
  }
  return (*DAT_00010894 & param_1) != 0;
}



/* 00010898 */

undefined4 CLK_LrcCmd(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 != 0) && (param_1 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010900,0x2e6);
  }
  if ((*DAT_00010924 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010900,0x2e7);
  }
  if (param_1 == 0) {
    if ((*DAT_00010928 & 7) == 2) {
      uVar1 = 0xfffffffa;
    }
    else {
      *(undefined *)((int)DAT_00010924 + 0x29) = 1;
    }
  }
  else {
    *(undefined *)((int)DAT_00010924 + 0x29) = 0;
  }
  DDL_DelayUS(0xa0);
  return uVar1;
}



/* 0001092c */

int CLK_PLLCmd(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if ((param_1 != 0) && (param_1 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_000109c0,0x4e6);
  }
  if ((*DAT_000109e4 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_000109c0,0x4e7);
  }
  if (param_1 == 0) {
    if ((*DAT_000109e8 & 7) == 5) {
      iVar1 = -6;
    }
    else {
      DAT_000109e8[4] = 1;
    }
  }
  else {
    if (*(int *)(DAT_000109e8 + 0xda) << 0x18 < 0) {
      iVar1 = FUN_00010f54(1,0x1000);
    }
    else {
      iVar1 = FUN_00010f54(8,0x1000);
    }
    if (iVar1 == 0) {
      DAT_000109e8[4] = 0;
      iVar1 = FUN_00010f54(0x20,0x1000);
    }
  }
  return iVar1;
}



/* 000109ec */

undefined4 CLK_PLLInit(char *param_1)

{
  uint *puVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  
  if (param_1 == (char *)0x0) {
    uVar3 = 0xfffffffd;
  }
  else {
    if (((int)((uint)(byte)param_1[4] << 0x18) < 0) && (-1 < (int)((uint)(byte)param_1[4] << 0x18)))
    {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4b9);
    }
    if ((0x18 < (byte)((param_1[4] & 0x1fU) + 1)) || (((byte)param_1[4] & 0x1f) == 0xffffffff)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4ba);
    }
    if ((0x1e0 < ((uint)(*(int *)(param_1 + 4) << 0xf) >> 0x17) + 1) ||
       (((uint)(*(int *)(param_1 + 4) << 0xf) >> 0x17) + 1 < 0x14)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4bb);
    }
    if ((0x10 < (*(uint *)(param_1 + 4) >> 0x1c) + 1) || ((*(uint *)(param_1 + 4) >> 0x1c) + 1 < 2))
    {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4bc);
    }
    uVar4 = DAT_00010c64;
    if ((int)((uint)(byte)param_1[4] << 0x18) < 0) {
      uVar4 = *DAT_00010c68;
    }
    uVar4 = uVar4 / (((byte)param_1[4] & 0x1f) + 1);
    uVar2 = (((uint)(*(int *)(param_1 + 4) << 0xf) >> 0x17) + 1) * uVar4;
    if ((DAT_00010c6c < uVar4) || (uVar4 < DAT_00010c70)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c1);
    }
    if ((DAT_00010c74 <= uVar2 && uVar2 - DAT_00010c74 != 0) ||
       (uVar2 < (uint)((int)DAT_00010c74 >> 1))) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c2);
    }
    if ((DAT_00010c78 < uVar2 / ((*(uint *)(param_1 + 4) >> 0x1c) + 1)) ||
       (uVar2 / ((*(uint *)(param_1 + 4) >> 0x1c) + 1) < DAT_00010c7c)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c3);
    }
    if ((0x10 < ((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1) ||
       (((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1 < 2)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c4);
    }
    if ((0x10 < ((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1) ||
       (((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1 < 2)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c5);
    }
    if ((DAT_00010c78 < uVar2 / (((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1)) ||
       (uVar2 / (((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1) < DAT_00010c7c)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c6);
    }
    if ((DAT_00010c78 < uVar2 / (((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1)) ||
       (uVar2 / (((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1) < DAT_00010c7c)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c7);
    }
    if ((*param_1 != '\x01') && (*param_1 != '\0')) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4c9);
    }
    if ((*DAT_00010c80 & 1) == 0) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010c40,0x4ca);
    }
    puVar1 = DAT_00010c84;
    *DAT_00010c84 = *DAT_00010c84 & 0xffffff7f | (uint)((byte)param_1[4] >> 7) << 7;
    *puVar1 = *(uint *)(param_1 + 4);
    if (*param_1 == '\0') {
      uVar3 = CLK_PLLCmd(1);
    }
    else {
      uVar3 = CLK_PLLCmd(0);
    }
  }
  return uVar3;
}



/* 00010c88 */

undefined4 FUN_00010c88(undefined *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 == (undefined *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    *(undefined4 *)(param_1 + 4) = 0;
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffff7f;
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffffe0;
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffe00ff | 0x1300;
    *(uint *)(param_1 + 4) = (*(uint *)(param_1 + 4) & 0xfffffff) + 0x10000000;
    *(uint *)(param_1 + 4) = (*(uint *)(param_1 + 4) & 0xf0ffffff) + 0x1000000;
    *(uint *)(param_1 + 4) = (*(uint *)(param_1 + 4) & 0xff0fffff) + 0x100000;
    *param_1 = 1;
  }
  return uVar1;
}



/* 00010cdc */

int CLK_PLLxCmd(int param_1)

{
  int iVar1;
  
  iVar1 = 0;
  if ((param_1 != 0) && (param_1 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010d5c,0x54a);
  }
  if ((*DAT_00010d80 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010d5c,0x54b);
  }
  if (param_1 == 0) {
    *DAT_00010d84 = 1;
  }
  else {
    if (*(int *)(DAT_00010d84 + 0xd2) << 0x18 < 0) {
      iVar1 = FUN_00010f54(1,0x1000);
    }
    else {
      iVar1 = FUN_00010f54(8,0x1000);
    }
    if (iVar1 == 0) {
      *DAT_00010d84 = 0;
      iVar1 = FUN_00010f54(0x40,0x1000);
    }
  }
  return iVar1;
}



/* 00010d88 */

undefined4 FUN_00010d88(char *param_1)

{
  undefined4 uVar1;
  
  if (param_1 == (char *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    PLLxParamCheck(param_1);
    *DAT_00010dbc = *(undefined4 *)(param_1 + 4);
    if (*param_1 == '\0') {
      uVar1 = CLK_PLLxCmd(1);
    }
    else {
      uVar1 = CLK_PLLxCmd(0);
    }
  }
  return uVar1;
}



/* 00010dc0 */

undefined4 FUN_00010dc0(undefined *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 == (undefined *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    *(undefined4 *)(param_1 + 4) = 0;
    *param_1 = 1;
    *(uint *)(param_1 + 4) = (*(uint *)(param_1 + 4) & 0xfffffff) + 0x10000000;
    *(uint *)(param_1 + 4) = (*(uint *)(param_1 + 4) & 0xf0ffffff) + 0x1000000;
    *(uint *)(param_1 + 4) = (*(uint *)(param_1 + 4) & 0xff0fffff) + 0x100000;
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xfffe00ff | 0x1300;
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffffe0;
  }
  return uVar1;
}



/* 00010e0a */

void FUN_00010e0a(undefined4 param_1,undefined4 param_2)

{
  SetSysClockDiv(param_1,param_2);
  FUN_0001c824();
  return;
}



/* 00010e20 */

void CLK_SetPeriClockSrc(int param_1)

{
  if ((((param_1 != 0) && (param_1 != 8)) && (param_1 != 9)) &&
     (((param_1 != 10 && (param_1 != 0xb)) && ((param_1 != 0xc && (param_1 != 0xd)))))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010e8c,0x630);
  }
  if ((*DAT_00010eb0 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010e8c,0x631);
  }
  if ((*DAT_00010eb0 & 2) != 2) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010e8c,0x632);
  }
  *(ushort *)(DAT_00010eb4 + 0x10) = (ushort)param_1 & 0xff;
  return;
}



/* 00010eb8 */

void FUN_00010eb8(undefined4 param_1)

{
  SetSysClockSrc(param_1);
  FUN_0001c824();
  return;
}



/* 00010ec8 */

void CLK_SetUSBClockSrc(int param_1)

{
  if ((((((param_1 != 0x20) && (param_1 != 0x30)) && (param_1 != 0x40)) &&
       ((param_1 != 0x80 && (param_1 != 0x90)))) &&
      ((param_1 != 0xa0 && ((param_1 != 0xb0 && (param_1 != 0xc0)))))) && (param_1 != 0xd0)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010f28,0x63e);
  }
  if ((*DAT_00010f4c & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00010f28,0x63f);
  }
  *DAT_00010f50 = (char)param_1;
  DDL_DelayUS(0x1e);
  return;
}



/* 00010f54 */

undefined4 FUN_00010f54(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint local_18;
  
  local_18 = 0;
  while( true ) {
    if (param_2 < local_18) {
      return 0xfffffff8;
    }
    iVar1 = CLK_GetStableStatus(param_1);
    if (iVar1 == 1) break;
    local_18 = local_18 + 1;
  }
  return 0;
}



/* 00010f84 */

undefined4 CLK_XtalCmd(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((param_1 != 0) && (param_1 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011014,0x3a9);
  }
  if ((*DAT_00011038 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011014,0x3aa);
  }
  if (param_1 == 0) {
    if ((*DAT_0001103c & 7) == 3) {
      uVar1 = 0xfffffffa;
    }
    else if (*(int *)(DAT_0001103c + 0xda) << 0x18 < 0) {
      DAT_0001103c[0xc] = 1;
    }
    else if (DAT_0001103c[4] == 0) {
      uVar1 = 0xfffffffa;
    }
    else {
      DAT_0001103c[0xc] = 1;
    }
  }
  else {
    DAT_0001103c[0xc] = 0;
    uVar1 = FUN_00010f54(8,0x1000);
  }
  return uVar1;
}



/* 00011040 */

undefined4 CLK_XtalInit(char *param_1)

{
  undefined4 uVar1;
  
  if (param_1 == (char *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    if ((*param_1 != '\x01') && (*param_1 != '\0')) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011150,0x389);
    }
    if ((((param_1[1] != '\0') && (param_1[1] != '\x10')) && (param_1[1] != ' ')) &&
       (param_1[1] != '0')) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011150,0x38a);
    }
    if ((param_1[2] != '\0') && (param_1[2] != '@')) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011150,0x38b);
    }
    if ((param_1[3] != -0x80) && (param_1[3] != '\0')) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011150,0x38c);
    }
    if ((((param_1[4] != '\x01') && (param_1[4] != '\x02')) && (param_1[4] != '\x03')) &&
       ((((param_1[4] != '\x04' && (param_1[4] != '\x05')) &&
         ((param_1[4] != '\x06' && ((param_1[4] != '\a' && (param_1[4] != '\b')))))) &&
        (param_1[4] != '\t')))) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011150,0x38d);
    }
    if ((*DAT_00011174 & 1) == 0) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00011150,0x38e);
    }
    *DAT_00011178 = param_1[4];
    *(char *)(DAT_00011174 + 9) = param_1[3] | param_1[1] | param_1[2];
    if (*param_1 == '\0') {
      uVar1 = CLK_XtalCmd(1);
    }
    else {
      uVar1 = CLK_XtalCmd(0);
    }
  }
  return uVar1;
}



/* 0001117c */

undefined4 FUN_0001117c(undefined *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 == (undefined *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    *param_1 = 1;
    param_1[2] = 0;
    param_1[1] = 0;
    param_1[3] = 0x80;
    param_1[4] = 5;
  }
  return uVar1;
}



/* 0001119c */

undefined4 FUN_0001119c(void)

{
  *DAT_000111a8 = 0x1c;
  return 0;
}



/* 000111ac */

undefined4 FUN_000111ac(int param_1)

{
  undefined4 uVar1;
  
  if ((param_1 < 9) && (0 < param_1)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}



/* 000111c0 */

bool FUN_000111c0(uint param_1)

{
  byte bVar1;
  
  bVar1 = *DAT_000111d8;
  if (bVar1 != param_1) {
    *DAT_000111d8 = (byte)param_1;
  }
  return bVar1 != param_1;
}



/* 000111dc */

undefined8 FUN_000111dc(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar3 = DAT_0001129c;
  FUN_00015fde(0,(byte)(DAT_0001129c >> 8) - 2,(DAT_0001129c & 0xff) - 1 & 0xffff,
               *DAT_000112a4 + -0x14,0,param_2,DAT_0001129c,DAT_000112a0);
  FUN_00015fde(((uint)*DAT_000112a8 - (uVar3 & 0xff)) + 1 & 0xffff,(byte)(uVar3 >> 8) - 2,
               *DAT_000112a8,*DAT_000112a4 + -0x14,0);
  FUN_00015eda((byte)uVar3 + 0x1e,
               (uVar3 >> 8 & 0xff) + (uVar3 >> 0x10 & 0xff) * 4 + (uVar3 >> 0x18) * 4 + 10,1,6,0,4);
  uVar1 = 0;
  uVar2 = 3;
  FUN_00015eda(((uint)*DAT_000112a8 - (uVar3 & 0xff)) - 0x1e & 0xffff,
               (uVar3 >> 8 & 0xff) + (uVar3 >> 0x10 & 0xff) * 4 + (uVar3 >> 0x18) * 4 + 10,1,6);
  return CONCAT44(uVar2,uVar1);
}



/* 000112ac FUN_000112ac: 
Low-level Error: Overlapping input varnodes */

/* 0001159c */

void FUN_0001159c(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* 000115a0 */

void DDL_DelayMS(int param_1)

{
  bool bVar1;
  uint local_8;
  
  while (bVar1 = param_1 != 0, param_1 = param_1 + -1,
        local_8 = ((*DAT_000115dc >> ((uint)(*(int *)(DAT_000115d8 + 0x20) << 5) >> 0x1d)) + 9999) /
                  10000, bVar1) {
    do {
      bVar1 = local_8 != 0;
      local_8 = local_8 - 1;
    } while (bVar1);
  }
  return;
}



/* 000115e0 */

void DDL_DelayUS(int param_1)

{
  bool bVar1;
  uint local_8;
  
  while (bVar1 = param_1 != 0, param_1 = param_1 + -1,
        local_8 = (((*DAT_00011618 >> ((uint)(*(int *)(DAT_00011614 + 0x20) << 5) >> 0x1d)) +
                   DAT_0001161c) - 1) / DAT_0001161c, bVar1) {
    do {
      bVar1 = local_8 != 0;
      local_8 = local_8 - 1;
    } while (bVar1);
  }
  return;
}



/* 00011620 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void DMA_Cmd(int *param_1,int param_2)

{
  if ((param_1 != DAT_00011658) && (param_1 != _DAT_0001165c)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_0001165f + 1,0xe4);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_0001165f + 1,0xe5);
  }
  *param_1 = param_2;
  return;
}



/* 00011684 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 DMA_Init(int param_1,uint param_2,uint *param_3)

{
  uint *puVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((param_1 != DAT_000117c0) && (param_1 != _DAT_000117c4)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_000117c7 + 1,0x38e);
  }
  if (3 < param_2) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_000117c7 + 1,0x38f);
  }
  if (param_3 == (uint *)0x0) {
    uVar2 = 0xfffffffd;
  }
  else {
    if (((param_3[3] != 0) && (param_3[3] != 0x100)) && (param_3[3] != 0x200)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_000117c7 + 1,0x394);
    }
    if (((param_3[6] != 0) && (param_3[6] != 1)) && (param_3[6] != 2)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_000117c7 + 1,0x395);
    }
    if (((param_3[7] != 0) && (param_3[7] != 4)) && (param_3[7] != 8)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_000117c7 + 1,0x396);
    }
    if (0x400 < param_3[4]) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_000117c7 + 1,0x397);
    }
    if ((*param_3 != 0x1000) && (*param_3 != 0)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_d_000117c7 + 1,0x398);
    }
    *(uint *)(param_1 + 0x40 + param_2 * 0x40) = param_3[1];
    *(uint *)(param_1 + 0x44 + param_2 * 0x40) = param_3[2];
    *(uint *)(param_1 + 0x48 + param_2 * 0x40) =
         *(ushort *)(param_3 + 4) & 0x3ff | (uint)*(ushort *)(param_3 + 5) << 0x10;
    puVar1 = (uint *)(param_1 + 0x5c + param_2 * 0x40);
    *puVar1 = (*param_3 | param_3[3] | param_3[6] | param_3[7]) & 0x130f | *puVar1 & 0xffffecf0;
  }
  return uVar2;
}



/* 000117ec */

undefined4 FUN_000117ec(undefined4 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 == (undefined4 *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 1;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
  }
  return uVar1;
}



/* 0001180e */

void FUN_0001180e(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 4) != *(int *)(param_1 + 8)) {
    iVar1 = *(int *)(param_1 + 4) + 1;
    *(int *)(param_1 + 4) =
         iVar1 + ((int)(iVar1 + ((uint)(iVar1 >> 0x1f) >> 0x16)) >> 10) * -0x400 + 100;
  }
  return;
}



/* 00011830 */

void FUN_00011830(uint param_1,int param_2)

{
  char cVar1;
  int iVar2;
  
  for (iVar2 = 1; -1 < iVar2; iVar2 = (int)(char)((char)iVar2 + -1)) {
    cVar1 = (char)((int)param_1 % 10);
    if (((int)param_1 % 10 & 0xffU) < 10) {
      *(char *)(param_2 + iVar2) = cVar1 + '0';
    }
    else {
      *(char *)(param_2 + iVar2) = cVar1 + '7';
    }
    param_1 = (int)param_1 / 10 & 0xff;
  }
  return;
}



/* 00011870 */

undefined4 FUN_00011870(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined4 uVar4;
  int iVar5;
  
  bVar3 = 0;
  bVar1 = 0;
  if (*(byte *)(DAT_000119a4 + 1) < 3) {
    GPIO_ResetPins(1,0x4000);
    for (bVar2 = 0; bVar2 < 7; bVar2 = bVar2 + 1) {
      ADC_Stop(DAT_000119a8);
      FUN_0001c708(bVar2);
      DDL_DelayMS(5);
      ADC_Start(DAT_000119a8);
      DDL_DelayMS(5);
      iVar5 = FUN_000130bc(7);
      if (iVar5 < 4000) {
        bVar1 = bVar1 + 1;
      }
    }
    GPIO_SetPins(1,0x4000);
    GPIO_ResetPins(0,0x100);
    for (bVar2 = 0; bVar2 < 7; bVar2 = bVar2 + 1) {
      ADC_Stop(DAT_000119a8);
      FUN_0001c708(bVar2);
      DDL_DelayMS(5);
      ADC_Start(DAT_000119a8);
      DDL_DelayMS(5);
      iVar5 = FUN_000130bc(6);
      if (iVar5 < 4000) {
        bVar3 = bVar3 + 1;
      }
    }
    GPIO_SetPins(0,0x100);
    GPIO_ResetPins(1,0x8000);
    for (bVar2 = 0; bVar2 < 7; bVar2 = bVar2 + 1) {
      ADC_Stop(DAT_000119a8);
      FUN_0001c708(bVar2);
      DDL_DelayMS(5);
      ADC_Start(DAT_000119a8);
      DDL_DelayMS(5);
      iVar5 = FUN_000130bc(6);
      if (iVar5 < 4000) {
        bVar3 = bVar3 + 1;
      }
    }
    GPIO_SetPins(1,0x8000);
    if ((bVar1 < 4) || (1 < bVar3)) {
      if ((bVar1 < 4) && (7 < bVar3)) {
        uVar4 = 1;
      }
      else {
        uVar4 = 0;
      }
    }
    else {
      uVar4 = 2;
    }
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}



/* 000119ac */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void EFM_ClearStatus(uint param_1)

{
  if (*_DAT_000119f8 != 1) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_000119fb + 1,0x1e8);
  }
  if ((param_1 | 0x13f) != 0x13f) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_000119fb + 1,0x1e9);
  }
  _DAT_000119f8[5] = _DAT_000119f8[5] | param_1;
  return;
}



/* 00011a20 */

void EFM_FWMC_Cmd(int param_1)

{
  if ((param_1 != 0) && (param_1 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_00011a40,0x3b9);
  }
  *DAT_00011a64 = param_1;
  return;
}



/* 00011a68 */

bool EFM_GetStatus(uint param_1)

{
  if ((param_1 | 0x13f) != 0x13f) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_00011a9c,0x1da);
  }
  return (*DAT_00011ac0 & param_1) == param_1;
}



/* 00011ac4 */

void FUN_00011ac4(undefined4 *param_1)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = *DAT_00011ae0;
    param_1[1] = DAT_00011ae0[1];
    param_1[2] = DAT_00011ae0[2];
  }
  return;
}



/* 00011ae4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 EFM_Program(uint *param_1,uint *param_2,uint param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  uint local_30;
  undefined4 local_2c;
  
  local_2c = 0;
  if (*_DAT_00011cc4 != 1) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011cc7 + 1,0x238,param_3,param_4,param_1,
                 param_2);
  }
  if (*DAT_00011cec != 1) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011cc7 + 1,0x239);
  }
  if ((((uint *)0x7ffff < param_1) && ((param_1 < DAT_00011cf0 || (DAT_00011cf4 < param_1)))) &&
     ((param_1 < DAT_00011cf8 || ((uint *)0x317ffff < param_1)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011cc7 + 1,0x23a);
  }
  if (((0x7ffff < (int)param_1 + (param_3 - 1)) &&
      (((uint *)((int)param_1 + (param_3 - 1)) < DAT_00011cf0 ||
       (DAT_00011cf4 < (uint *)((int)param_1 + (param_3 - 1)))))) &&
     (((uint *)((int)param_1 + (param_3 - 1)) < DAT_00011cf8 ||
      (0x317ffff < (int)param_1 + (param_3 - 1))))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011cc7 + 1,0x23b);
  }
  if (((uint)param_1 & 3) != 0) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011cc7 + 1,0x23c);
  }
  EFM_ClearStatus(0x13f);
  piVar1 = _DAT_00011cc4;
  uVar3 = _DAT_00011cc4[2] & DAT_00011cfc;
  _DAT_00011cc4[2] = _DAT_00011cc4[2] & ~DAT_00011cfc;
  piVar1[3] = piVar1[3] & 0xffffff8fU | 0x10;
  local_30 = param_3 >> 2;
  while (local_30 != 0) {
    *param_1 = *param_2;
    param_1 = param_1 + 1;
    iVar2 = FUN_00012154(0x100,(*DAT_00011d04 >>
                               ((uint)(*(int *)(DAT_00011d00 + 0x20) << 5) >> 0x1d)) / 20000);
    if (iVar2 == -8) {
      local_2c = 0xfffffffb;
    }
    EFM_ClearStatus(0x10);
    param_2 = param_2 + 1;
    local_30 = local_30 - 1;
  }
  if ((param_3 & 3) != 0) {
    *param_1 = -1 << ((param_3 & 3) << 3) | *param_2;
    iVar2 = FUN_00012154(0x100,(*DAT_00011d04 >>
                               ((uint)(*(int *)(DAT_00011d00 + 0x20) << 5) >> 0x1d)) / 20000);
    if (iVar2 == -8) {
      local_2c = 0xfffffffb;
    }
    EFM_ClearStatus(0x10);
  }
  piVar1 = _DAT_00011cc4;
  _DAT_00011cc4[3] = _DAT_00011cc4[3] & 0xffffff8f;
  _DAT_00011cc4[2] = piVar1[2] & ~DAT_00011cfc | uVar3 & DAT_00011cfc;
  return local_2c;
}



/* 00011d08 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 EFM_ProgramWord(undefined4 *param_1,undefined4 param_2)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  if (*_DAT_00011e24 != 1) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011e27 + 1,0x278);
  }
  if (*DAT_00011e4c != 1) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011e27 + 1,0x279);
  }
  if ((((undefined4 *)0x7ffff < param_1) && ((param_1 < DAT_00011e50 || (DAT_00011e54 < param_1))))
     && ((param_1 < DAT_00011e58 || ((undefined4 *)0x317ffff < param_1)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011e27 + 1,0x27a);
  }
  if (((uint)param_1 & 3) != 0) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00011e27 + 1,0x27b);
  }
  EFM_ClearStatus(0x13f);
  piVar1 = _DAT_00011e24;
  uVar3 = _DAT_00011e24[2] & DAT_00011e5c;
  _DAT_00011e24[2] = _DAT_00011e24[2] & ~DAT_00011e5c;
  piVar1[3] = piVar1[3] & 0xffffff8fU | 0x10;
  *param_1 = param_2;
  iVar2 = FUN_00012154(0x100,(*DAT_00011e64 >> ((uint)(*(int *)(DAT_00011e60 + 0x20) << 5) >> 0x1d))
                             / 20000);
  if (iVar2 == -8) {
    uVar4 = 0xfffffffb;
  }
  EFM_ClearStatus(0x10);
  piVar1 = _DAT_00011e24;
  _DAT_00011e24[3] = _DAT_00011e24[3] & 0xffffff8f;
  _DAT_00011e24[2] = piVar1[2] & ~DAT_00011e5c | DAT_00011e5c & uVar3;
  return uVar4;
}



/* 00011e68 */

undefined4 EFM_ReadByte(undefined *param_1,undefined *param_2,int param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0xfffffffd;
  if ((((undefined *)0x7ffff < param_1) && ((param_1 < DAT_00011f34 || (DAT_00011f38 < param_1))))
     && ((param_1 < DAT_00011f3c || ((undefined *)0x317ffff < param_1)))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_00011f40,0x210);
  }
  if ((((undefined *)0x7ffff < param_1 + param_3 + -1) &&
      ((param_1 + param_3 + -1 < DAT_00011f34 || (DAT_00011f38 < param_1 + param_3 + -1)))) &&
     ((param_1 + param_3 + -1 < DAT_00011f3c || ((undefined *)0x317ffff < param_1 + param_3 + -1))))
  {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_00011f40,0x211);
  }
  if (param_2 != (undefined *)0x0) {
    iVar1 = FUN_00012154(0x100,(*DAT_00011f68 >>
                               ((uint)(*(int *)(DAT_00011f64 + 0x20) << 5) >> 0x1d)) / 20000);
    if (iVar1 == 0) {
      for (; param_3 != 0; param_3 = param_3 + -1) {
        *param_2 = *param_1;
        param_2 = param_2 + 1;
        param_1 = param_1 + 1;
      }
      uVar2 = 0;
    }
    else {
      uVar2 = 0xfffffffb;
    }
  }
  return uVar2;
}



/* 00011f6c */

undefined4 EFM_SectorErase(undefined4 *param_1)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  if ((undefined4 *)0x7ffff < param_1) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_0001206c,0x347);
  }
  if (((uint)param_1 & 3) != 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_0001206c,0x348);
  }
  if (*DAT_00012090 != 1) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_0001206c,0x349);
  }
  if (*DAT_00012094 != 1) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ef_0001206c,0x34a);
  }
  EFM_ClearStatus(0x13f);
  piVar1 = DAT_00012090;
  uVar3 = DAT_00012090[2] & DAT_00012098;
  DAT_00012090[2] = DAT_00012090[2] & ~DAT_00012098;
  piVar1[3] = piVar1[3] & 0xffffff8fU | 0x40;
  *param_1 = 0;
  iVar2 = FUN_00012154(0x100,(*DAT_000120a0 >> ((uint)(*(int *)(DAT_0001209c + 0x20) << 5) >> 0x1d))
                             / 0x32);
  if (iVar2 == -8) {
    uVar4 = 0xfffffffb;
  }
  EFM_ClearStatus(0x10);
  piVar1 = DAT_00012090;
  DAT_00012090[3] = DAT_00012090[3] & 0xffffff8f;
  DAT_00012090[2] = piVar1[2] & ~DAT_00012098 | DAT_00012098 & uVar3;
  return uVar4;
}



/* 000120a4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 EFM_SetWaitCycle(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if (*_DAT_00012124 != 1) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00012127 + 1,0x112);
  }
  if (0xf0 < param_1) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_e_00012127 + 1,0x113);
  }
  _DAT_00012124[2] = _DAT_00012124[2] & 0xffffff0fU | param_1 & 0xf0;
  do {
    if ((_DAT_00012124[2] & 0xf0U) == param_1) {
      return 0;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 <= (*DAT_00012150 >> ((uint)(*(int *)(DAT_0001214c + 0x20) << 5) >> 0x1d)) / 20000)
  ;
  return 0xfffffff8;
}



/* 00012154 */

undefined4 FUN_00012154(undefined4 param_1,uint param_2)

{
  int iVar1;
  uint local_18;
  
  local_18 = 0;
  do {
    iVar1 = EFM_GetStatus(param_1);
    if (iVar1 == 1) {
      return 0;
    }
    local_18 = local_18 + 1;
  } while (local_18 <= param_2);
  return 0xfffffff8;
}



/* 00012184 */

void EXTINT_ClearExtIntStatus(uint param_1)

{
  if ((param_1 == 0) || ((param_1 | 0xffff) != 0xffff)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_in_000121b4,0x20a);
  }
  *(uint *)(DAT_000121e0 + 0x58) = *(uint *)(DAT_000121e0 + 0x58) | param_1;
  return;
}



/* 000121e4 */

bool EXTINT_GetExtIntStatus(uint param_1)

{
  if ((param_1 == 0) || ((param_1 | 0xffff) != 0xffff)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_in_00012218,0x217);
  }
  return (*(uint *)(DAT_00012244 + 0x54) & param_1) != 0;
}



/* 00012248 */

void FUN_00012248(int *param_1,undefined param_2)

{
  int iVar1;
  
  iVar1 = param_1[2] + 1;
  if (iVar1 + ((int)(iVar1 + ((uint)(iVar1 >> 0x1f) >> 0x16)) >> 10) * -0x400 + 100 != param_1[1]) {
    *(undefined *)(*param_1 + param_1[2]) = param_2;
    iVar1 = param_1[2] + 1;
    param_1[2] = iVar1 + ((int)(iVar1 + ((uint)(iVar1 >> 0x1f) >> 0x16)) >> 10) * -0x400 + 100;
  }
  return;
}



/* 00012284 */

void FCG_Fcg0PeriphClockCmd(uint param_1,int param_2)

{
  if ((param_1 == 0) || ((DAT_000122ec | param_1) != DAT_000122ec)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_000122f0,0x71);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_000122f0,0x72);
  }
  if ((DAT_00012314[4] & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_000122f0,0x73);
  }
  if (param_2 == 1) {
    *DAT_00012314 = *DAT_00012314 & ~param_1;
  }
  else {
    *DAT_00012314 = *DAT_00012314 | param_1;
  }
  return;
}



/* 00012318 */

void FCG_Fcg1PeriphClockCmd(uint param_1,int param_2)

{
  if ((param_1 == 0) || ((DAT_00012368 | param_1) != DAT_00012368)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_0001236c,0x84);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_0001236c,0x85);
  }
  if (param_2 == 1) {
    *(uint *)(DAT_00012390 + 4) = *(uint *)(DAT_00012390 + 4) & ~param_1;
  }
  else {
    *(uint *)(DAT_00012390 + 4) = *(uint *)(DAT_00012390 + 4) | param_1;
  }
  return;
}



/* 00012394 */

void FCG_Fcg2PeriphClockCmd(uint param_1,int param_2)

{
  if ((param_1 == 0) || ((DAT_000123e4 | param_1) != DAT_000123e4)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_000123e8,0x96);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_000123e8,0x97);
  }
  if (param_2 == 1) {
    *(uint *)(DAT_0001240c + 8) = *(uint *)(DAT_0001240c + 8) & ~param_1;
  }
  else {
    *(uint *)(DAT_0001240c + 8) = *(uint *)(DAT_0001240c + 8) | param_1;
  }
  return;
}



/* 00012410 */

void FCG_Fcg3PeriphClockCmd(uint param_1,int param_2)

{
  if ((param_1 == 0) || ((param_1 | 0x1103) != 0x1103)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_00012464,0xa8);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_fc_00012464,0xa9);
  }
  if (param_2 == 1) {
    *(uint *)(DAT_00012488 + 0xc) = *(uint *)(DAT_00012488 + 0xc) & ~param_1;
  }
  else {
    *(uint *)(DAT_00012488 + 0xc) = *(uint *)(DAT_00012488 + 0xc) | param_1;
  }
  return;
}



/* 0001248c */

void dispatch_firmware_command(void)

{
  uint *puVar1;
  int iVar2;
  undefined auStack_498 [1024];
  undefined4 local_98;
  undefined local_94;
  undefined local_93;
  undefined auStack_7c [24];
  undefined auStack_64 [8];
  undefined auStack_5c [8];
  undefined auStack_54 [4];
  undefined auStack_50 [60];
  
  local_98 = 0xcd;
  FUN_0000e4b0(s_model_is__d_cmd_is__d_000126c8,*(undefined *)(DAT_000126c4 + 8),
               *(undefined *)(DAT_000126c4 + 9));
  if (*(char *)(DAT_000126c4 + 8) == '\x01') {
    if (*(char *)(DAT_000126c4 + 9) == '\x01') {
      local_94 = 0x4f;
      local_93 = 0x59;
      FUN_0001d268(2,&local_94);
      *(undefined4 *)(DAT_000126e0 + 0x14) = 0;
      *DAT_000126e4 = *DAT_000126e4 + 0x32;
    }
    else if (*(char *)(DAT_000126c4 + 9) == '\x04') {
      FUN_0000e87c(&local_94,0x80);
      FUN_0000e6d4(&local_94,&DAT_000126e8,3);
      FUN_0000e6d4(auStack_7c,&DAT_000126ec,4);
      FUN_0000e6d4(auStack_64,s_Y10_0_000126f4,5);
      FUN_0000e6d4(auStack_5c,DAT_000126e0 + 0xc,7);
      FUN_00011830(0x18,auStack_54);
      FUN_00013140(auStack_50);
      FUN_0001d268(0x5c,&local_94);
    }
  }
  else if (*(char *)(DAT_000126c4 + 8) == '\x04') {
    if (*(char *)(DAT_000126c4 + 9) == '\x02') {
      local_98 = 0x11;
      iVar2 = FUN_00012928(1,&local_98);
      if (iVar2 == 0) {
        FUN_000143a4(0);
      }
      else {
        FUN_0001d194(0,*(undefined *)(DAT_000126c4 + 10));
      }
    }
    else if (*(char *)(DAT_000126c4 + 9) == '\x05') {
      if (**(char **)(DAT_000126c4 + 0x10) == '\0') {
        *(undefined *)(DAT_000126e0 + 0x30) = 1;
      }
      else {
        *(undefined *)(DAT_000126e0 + 0x30) = 0;
      }
    }
    else if (*(char *)(DAT_000126c4 + 9) == '\b') {
      *DAT_000126fc = (uint)**(byte **)(DAT_000126c4 + 0x10) | *DAT_000126fc << 8;
      puVar1 = DAT_000126fc;
      *DAT_000126fc =
           CONCAT13(*(undefined *)(*(int *)(DAT_000126c4 + 0x10) + 3),
                    CONCAT12(*(undefined *)(*(int *)(DAT_000126c4 + 0x10) + 2),
                             CONCAT11(*(undefined *)(*(int *)(DAT_000126c4 + 0x10) + 1),
                                      **(undefined **)(DAT_000126c4 + 0x10))));
      if ((*(ushort *)puVar1 & 0x3ff) == 0) {
        *DAT_000126fc = *DAT_000126fc >> 10;
      }
      else {
        *DAT_000126fc = (*puVar1 >> 10) + 1;
      }
      FUN_0001d194(1,*(undefined *)(DAT_000126c4 + 10));
      FUN_0000e4b0(s_receiv_file_size_is__ld_00012700,*DAT_000126fc);
    }
    else if (*(char *)(DAT_000126c4 + 9) == '\x03') {
      iVar2 = (uint)*(byte *)(DAT_000126c4 + 10) << 10;
      if ((uint)*(byte *)(DAT_000126c4 + 10) == ((int)(uint)*(byte *)(DAT_000126c4 + 10) >> 3) * 8)
      {
        EFM_SectorErase(((int)(uint)*(byte *)(DAT_000126c4 + 10) >> 3) << 0xd);
      }
      EFM_Program(iVar2,*(undefined4 *)(DAT_000126c4 + 0x10),*(undefined4 *)(DAT_000126c4 + 4));
      DDL_DelayMS(0x32);
      EFM_ReadByte(iVar2,auStack_498,*(undefined4 *)(DAT_000126c4 + 4));
      iVar2 = FUN_0000e6f8(auStack_498,*(undefined4 *)(DAT_000126c4 + 0x10),
                           *(undefined4 *)(DAT_000126c4 + 4));
      if (iVar2 == 0) {
        FUN_0001d194(1,*(undefined *)(DAT_000126c4 + 10));
      }
      else {
        FUN_0001d194(0,*(undefined *)(DAT_000126c4 + 10));
      }
      FUN_0000e4b0(s_ret___d_00012718,iVar2);
      if ((uint)*(byte *)(DAT_000126c4 + 10) == *DAT_000126fc - 1) {
        FUN_000143a4(0);
      }
    }
  }
  *DAT_00012724 = 0;
  return;
}



/* 00012728 */

undefined4 FUN_00012728(int *param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  
  if ((param_2 < 0xdffc) && (0x9fff < param_2)) {
    EFM_ReadByte(param_2,param_1,4);
    if (*param_1 == -1) {
      if ((param_2 + param_3 + 4 < 0xbffd) || (0xbfff < param_2)) {
        if ((param_2 + param_3 + 4 < 0xdffd) || (param_2 < 0xc000)) {
          if (param_2 + param_3 + 4 < 0xdffd) {
            uVar1 = 0;
          }
          else {
            uVar1 = 1;
          }
        }
        else {
          uVar1 = 1;
        }
      }
      else {
        uVar1 = 1;
      }
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}



/* 000127ac */

void FUN_000127ac(uint param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint local_70;
  undefined auStack_6c [76];
  undefined4 local_20;
  
  iVar3 = 0;
  FUN_0000e87c(&local_70,0x50);
  local_20._0_3_ = (uint3)(ushort)local_20;
  for (uVar2 = 0; uVar2 < 4; uVar2 = uVar2 + 1) {
    iVar1 = FUN_000131ba(uVar2,0xbffb < param_1);
    if (iVar1 != 0xdffc) {
      EFM_ReadByte(iVar1,&local_20,4);
      *(uint *)((int)&local_70 + iVar3) = local_20;
      EFM_ReadByte(iVar1 + 4,auStack_6c + iVar3,4);
      iVar3 = (local_20 >> 0x10 & 0xff) + iVar3 + 4;
    }
  }
  EFM_SectorErase(param_1);
  EFM_Program(param_1 + 4,&local_70,iVar3);
  EFM_ProgramWord(param_1,DAT_00012878);
  if (param_1 < 0xbffc) {
    iVar3 = FUN_0001287c(0xc000);
    if (iVar3 != 1) {
      EFM_ProgramWord(0xc000,0);
    }
  }
  else {
    iVar3 = FUN_0001287c(0xa000);
    if (iVar3 != 1) {
      EFM_ProgramWord(0xa000,0);
    }
  }
  return;
}



/* 0001287c */

undefined4 FUN_0001287c(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  undefined4 uVar1;
  int local_10;
  
  local_10 = param_4;
  EFM_ReadByte(param_1,&local_10,4);
  if (local_10 == DAT_000128bc) {
    uVar1 = 0;
  }
  else if (local_10 == 0) {
    uVar1 = 1;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}



/* 000128c0 */

undefined4 FUN_000128c0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  iVar1 = FUN_000131ba(param_1,0);
  if (iVar1 == 0xdffc) {
    iVar1 = FUN_000131ba(param_1,1);
    if (iVar1 == 0xdffc) {
      uVar2 = 0xffffffff;
    }
    else {
      EFM_ReadByte(iVar1,&uStack_18,4);
      EFM_ReadByte(iVar1 + 4,param_2,uStack_18._2_1_);
      uVar2 = 0;
    }
  }
  else {
    EFM_ReadByte(iVar1,&uStack_18,4);
    EFM_ReadByte(iVar1 + 4,param_2,uStack_18._2_1_);
    uVar2 = 0;
  }
  return uVar2;
}



/* 00012928 */

char FUN_00012928(uint param_1,undefined4 param_2,int param_3)

{
  undefined uVar1;
  char cVar2;
  undefined4 *puVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  undefined local_40 [3];
  char local_3d;
  undefined4 local_3c;
  int local_38;
  int local_34;
  uint uStack_30;
  undefined4 local_2c;
  int iStack_28;
  
  local_34 = param_3 + 4;
  uStack_30 = param_1;
  local_2c = param_2;
  iStack_28 = param_3;
  puVar3 = (undefined4 *)FUN_0000e402(local_34);
  local_38 = param_3 + 4;
  uVar4 = FUN_0000e402(local_38);
  uVar5 = FUN_00013246(param_3);
  if (uVar5 < 0xdffc) {
    local_3c = (param_1 & 0xff) << 8;
    local_3c._0_3_ = CONCAT12((char)param_3,(undefined2)local_3c);
    local_3c = CONCAT31((uint3)local_3c >> 8,0xff);
    *puVar3 = local_3c;
    FUN_0000e78e(puVar3 + 1,local_2c,param_3);
    uVar1 = FUN_00010304(param_3 + 4,puVar3);
    local_3c = CONCAT13(uVar1,(uint3)local_3c);
    *(undefined *)((int)puVar3 + 3) = uVar1;
    iVar6 = FUN_000131ba(param_1,0);
    if (iVar6 == 0xdffc) {
      iVar6 = FUN_000131ba(param_1,1);
    }
    if (iVar6 != 0xdffc) {
      EFM_ReadByte(iVar6,local_40,4);
      if (local_3d == local_3c._3_1_) {
        FUN_0000e460(uVar4);
        FUN_0000e460(puVar3);
        return '\x01';
      }
    }
    if (uVar5 == 0xa004) {
      EFM_ProgramWord(0xa000,DAT_00012a7c);
    }
    if (uVar5 == 0xc004) {
      EFM_ProgramWord(0xc000,DAT_00012a7c);
    }
    EFM_Program(uVar5,puVar3,param_3 + 4);
    DDL_DelayMS(10);
    EFM_ReadByte(uVar5,uVar4,param_3 + 4);
    cVar2 = FUN_0000e6f8(puVar3,uVar4,param_3 + 4);
    if ((cVar2 == '\0') && (iVar6 != 0xdffc)) {
      local_40[0] = 0xac;
      EFM_Program(iVar6,local_40,1);
    }
    iVar6 = FUN_00016e54(param_3);
    FUN_00012a80(iVar6 + uVar5 + 4);
    FUN_0000e460(uVar4);
    FUN_0000e460(puVar3);
  }
  else {
    FUN_0000e460(uVar4);
    FUN_0000e460(puVar3);
    cVar2 = '\x03';
  }
  return cVar2;
}



/* 00012a80 */

void FUN_00012a80(uint param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if (param_1 < 0xc000) {
    iVar1 = FUN_000151ec(0xa000);
    uVar2 = 0xc000;
  }
  else {
    iVar1 = FUN_000151ec(0xc000);
    uVar2 = 0xa000;
  }
  if (iVar1 != 0) {
    FUN_000127ac(uVar2);
  }
  return;
}



/* 00012ab2 */

void FUN_00012ab2(void)

{
  undefined2 local_18;
  undefined2 local_16;
  
  GPIO_StructInit(&local_18);
  local_18 = 1;
  local_16 = 2;
  GPIO_Init(1,4,&local_18);
  GPIO_Init(2,0x220,&local_18);
  GPIO_ResetPins(2,0x20);
  GPIO_ResetPins(2,0x200);
  GPIO_ResetPins(1,4);
  return;
}



/* 00012afc */

void GPIO_AnalogCmd(int param_1,uint param_2,int param_3)

{
  ushort *puVar1;
  uint uVar2;
  
  if (((((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 != 4))))
     && (param_1 != 5)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012b84,0x280);
  }
  if ((param_2 == 0) || ((param_2 & 0xffff) == 0)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012b84,0x281);
  }
  uVar2 = 0;
  while( true ) {
    if (0xf < uVar2) {
      return;
    }
    if ((param_2 & 1) != 0) {
      puVar1 = (ushort *)(DAT_00012bac + param_1 * 0x40 + uVar2 * 4);
      if (param_3 == 1) {
        *puVar1 = *puVar1 | 0x8000;
      }
      else {
        *puVar1 = (ushort)(((uint)*puVar1 << 0x11) >> 0x11);
      }
    }
    param_2 = (int)param_2 >> 1;
    if (param_2 == 0) break;
    uVar2 = uVar2 + 1 & 0xff;
  }
  return;
}



/* 00012bb0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 GPIO_Init(int param_1,uint param_2,ushort *param_3)

{
  uint uVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (param_3 == (ushort *)0x0) {
    uVar2 = 0xfffffffd;
  }
  else {
    if ((*_DAT_00012d7c & 1) == 0) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0xfe);
    }
    if (((((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) &&
        ((param_1 != 3 && (param_1 != 4)))) && (param_1 != 5)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0xff);
    }
    if ((param_2 == 0) || ((param_2 & 0xffff) == 0)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x100);
    }
    if ((*param_3 != 0) && (*param_3 != 1)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x101);
    }
    if ((param_3[1] != 0) && (param_3[1] != 2)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x102);
    }
    if ((param_3[2] != 0) && (param_3[2] != 4)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x103);
    }
    if (((param_3[3] != 0) && (param_3[3] != 0x10)) && (param_3[3] != 0x20)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x104);
    }
    if ((param_3[4] != 0) && (param_3[4] != 0x4000)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x105);
    }
    if ((param_3[5] != 0) && (param_3[5] != 0x40)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x106);
    }
    if ((param_3[6] != 0) && (param_3[6] != 0x200)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x107);
    }
    if ((param_3[7] != 0) && (param_3[7] != 0x1000)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x108);
    }
    if ((param_3[8] != 0) && (param_3[8] != 0x8000)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_g_00012d7f + 1,0x109);
    }
    for (uVar1 = 0; uVar1 < 0x10; uVar1 = uVar1 + 1 & 0xff) {
      if ((param_2 & 1) != 0) {
        _DAT_00012d7c[param_1 * 0x20 + uVar1 * 2 + 2] =
             _DAT_00012d7c[param_1 * 0x20 + uVar1 * 2 + 2] & 0x2d88 |
             (param_3[8] |
             *param_3 | param_3[1] | param_3[2] | param_3[3] | param_3[5] | param_3[6] | param_3[7]
             | param_3[4]) & 0xd277;
      }
      param_2 = (int)param_2 >> 1;
      if (param_2 == 0) {
        return 0;
      }
    }
  }
  return uVar2;
}



/* 00012da8 */

bool GPIO_ReadInputPins(int param_1,uint param_2)

{
  if (((((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 != 4))))
     && (param_1 != 5)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012e00,0x1fd);
  }
  if ((param_2 == 0) || ((param_2 & 0xffff) == 0)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012e00,0x1fe);
  }
  return (*(ushort *)(DAT_00012e28 + param_1 * 0x10 + 0x800) & param_2) != 0;
}



/* 00012e2c */

void GPIO_ResetPins(int param_1,uint param_2)

{
  ushort *puVar1;
  
  if (((((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 != 4))))
     && (param_1 != 5)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012e80,0x249);
  }
  if ((param_2 == 0) || ((param_2 & 0xffff) == 0)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012e80,0x24a);
  }
  puVar1 = (ushort *)(param_1 * 0x10 + DAT_00012ea8);
  *puVar1 = *puVar1 | (ushort)param_2;
  return;
}



/* 00012eac */

void GPIO_SetFunc(int param_1,uint param_2,uint param_3)

{
  uint uVar1;
  
  if (((((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 != 4))))
     && (param_1 != 5)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012f68,0x17b);
  }
  if ((param_2 == 0) || ((param_2 & 0xffff) == 0)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012f68,0x17c);
  }
  if ((0xf < param_3) && ((param_3 < 0x20 || (0x3b < param_3)))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012f68,0x17d);
  }
  if ((*DAT_00012f90 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012f68,0x17e);
  }
  uVar1 = 0;
  while( true ) {
    if (0xf < uVar1) {
      return;
    }
    if ((param_2 & 1) != 0) {
      DAT_00012f90[param_1 * 0x20 + uVar1 * 2 + 3] =
           DAT_00012f90[param_1 * 0x20 + uVar1 * 2 + 3] & 0xffc0 | (ushort)param_3 & 0x3f;
    }
    param_2 = (int)param_2 >> 1;
    if (param_2 == 0) break;
    uVar1 = uVar1 + 1 & 0xff;
  }
  return;
}



/* 00012f94 */

void GPIO_SetPins(int param_1,uint param_2)

{
  ushort *puVar1;
  
  if (((((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 != 4))))
     && (param_1 != 5)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012fe8,0x237);
  }
  if ((param_2 == 0) || ((param_2 & 0xffff) == 0)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00012fe8,0x238);
  }
  puVar1 = (ushort *)(param_1 * 0x10 + DAT_00013010);
  *puVar1 = *puVar1 | (ushort)param_2;
  return;
}



/* 00013014 */

void GPIO_SetReadWaitCycle(int param_1)

{
  if ((((param_1 != 0) && (param_1 != 0x4000)) && (param_1 != 0x8000)) && (param_1 != 0xc000)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00013070,0x1d9);
  }
  if ((*DAT_00013098 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_gp_00013070,0x1da);
  }
  DAT_00013098[-2] = (ushort)(((uint)DAT_00013098[-2] << 0x12) >> 0x12) | (ushort)param_1 & 0xc000;
  return;
}



/* 0001309c */

undefined4 GPIO_StructInit(undefined2 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 == (undefined2 *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[3] = 0;
    param_1[8] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[2] = 0;
  }
  return uVar1;
}



/* 000130bc */

undefined4 FUN_000130bc(undefined4 param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int iVar4;
  bool bVar5;
  uint local_18;
  
  uVar3 = 0;
  iVar4 = -1;
  local_18 = 0;
  ADC_Start(DAT_0001313c);
  do {
    iVar1 = ADC_GetStatus(DAT_0001313c,1);
    if (iVar1 == 1) {
      ADC_ClearStatus(DAT_0001313c,1);
      iVar4 = 0;
      break;
    }
    uVar2 = local_18 + 1;
    bVar5 = local_18 < 1000;
    local_18 = uVar2;
  } while (bVar5);
  ADC_Start(DAT_0001313c);
  do {
    iVar1 = ADC_GetStatus(DAT_0001313c,1);
    if (iVar1 == 1) {
      ADC_ClearStatus(DAT_0001313c,1);
      iVar4 = 0;
      break;
    }
    bVar5 = local_18 < 1000;
    local_18 = local_18 + 1;
  } while (bVar5);
  if (iVar4 == 0) {
    uVar3 = ADC_GetValue(DAT_0001313c,param_1);
  }
  else {
    ADC_Stop(DAT_0001313c);
  }
  return uVar3;
}



/* 00013140 */

void FUN_00013140(undefined4 param_1)

{
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined local_14;
  undefined local_13;
  undefined local_12;
  undefined local_11;
  undefined local_10;
  undefined local_f;
  undefined local_e;
  undefined local_d;
  undefined local_c;
  undefined local_b;
  undefined local_a;
  undefined local_9;
  
  FUN_00011ac4(&local_20);
  local_14 = (undefined)((uint)local_20 >> 0x18);
  local_13 = (undefined)((uint)local_20 >> 0x10);
  local_12 = (undefined)((uint)local_20 >> 8);
  local_11 = (undefined)local_20;
  local_10 = (undefined)((uint)local_1c >> 0x18);
  local_f = (undefined)((uint)local_1c >> 0x10);
  local_e = (undefined)((uint)local_1c >> 8);
  local_d = (undefined)local_1c;
  local_c = (undefined)((uint)local_18 >> 0x18);
  local_b = (undefined)((uint)local_18 >> 0x10);
  local_a = (undefined)((uint)local_18 >> 8);
  local_9 = (undefined)local_18;
  FUN_0001353a(&local_14,param_1,0xc);
  return;
}



/* 000131ba */

uint FUN_000131ba(uint param_1,int param_2,undefined4 param_3,uint param_4)

{
  byte bVar1;
  uint uVar2;
  undefined4 local_18;
  
  local_18 = param_4;
  if (param_2 == 0) {
    for (uVar2 = 0xa004; uVar2 < 0xc000; uVar2 = uVar2 + 4 + (uint)bVar1) {
      EFM_ReadByte(uVar2,&local_18,4);
      if (((char)local_18 == -1) && ((local_18 >> 8 & 0xff) == param_1)) {
        return uVar2;
      }
      bVar1 = FUN_00016e54(local_18._2_1_);
    }
  }
  else if (param_2 == 1) {
    for (uVar2 = 0xc004; uVar2 < 0xdffc; uVar2 = uVar2 + 4 + (uint)bVar1) {
      EFM_ReadByte(uVar2,&local_18,4);
      if (((char)local_18 == -1) && ((local_18 >> 8 & 0xff) == param_1)) {
        return uVar2;
      }
      bVar1 = FUN_00016e54(local_18._2_1_);
    }
  }
  return 0xdffc;
}



/* 00013246 */

uint FUN_00013246(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 uStack_20;
  
  uVar4 = 0xa004;
  uVar5 = 0xdffc;
  uStack_20._0_3_ = (uint3)(ushort)param_4;
  iVar2 = FUN_0001287c(0xa000);
  if (iVar2 == 1) {
    uVar4 = 0xc004;
  }
  iVar3 = FUN_0001287c(0xc000);
  if (iVar3 == 1) {
    uVar5 = 0xc000;
  }
  bVar1 = iVar3 == 1 || iVar2 == 1;
  while( true ) {
    if (uVar5 <= uVar4) {
      if (uVar4 < 0xdffc) {
        if (uVar4 < 0xbffc) {
          uVar4 = 0xdffc;
        }
        else {
          FUN_000127ac(0xc000);
          uVar4 = FUN_00013246(param_1);
        }
      }
      else {
        FUN_000127ac(0xa000);
        uVar4 = FUN_00013246(param_1);
      }
      return uVar4;
    }
    iVar2 = FUN_00012728(&uStack_20,uVar4,param_1);
    if (iVar2 == 0) break;
    iVar2 = FUN_00016e54(uStack_20._2_1_);
    uVar4 = uVar4 + 4 + iVar2;
    if ((0xbffc < uVar4 + param_1 + 4) && (!bVar1)) {
      uVar4 = 0xc004;
      bVar1 = true;
    }
  }
  return uVar4;
}



/* 000132fa */

bool FUN_000132fa(int *param_1,undefined *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1[1];
  iVar2 = param_1[2];
  if (iVar1 != iVar2) {
    *param_2 = *(undefined *)(*param_1 + param_1[1]);
  }
  return iVar1 == iVar2;
}



/* 00013314 */

undefined4 FUN_00013314(int param_1)

{
  undefined4 uVar1;
  
  if ((param_1 < 5) && (0 < param_1)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}



/* 00013328 */

void FUN_00013328(void)

{
  if (*(char *)(DAT_0001333c + 1) == '\x03') {
    FUN_00013404();
  }
  return;
}



/* 00013340 */

void FUN_00013340(undefined4 param_1)

{
  FUN_000128c0(0,param_1,7);
  return;
}



/* 00013350 */

void FUN_00013350(void)

{
  int iVar1;
  undefined4 local_8 [2];
  
  local_8[0] = 0;
  FUN_000128c0(5,DAT_000133c4,1);
  FUN_000128c0(6,DAT_000133c4 + 2,1);
  FUN_000128c0(7,DAT_000133c4 + 3,1);
  FUN_000128c0(8,DAT_000133c4 + 4,1);
  FUN_000128c0(9,local_8,1);
  *(undefined *)(DAT_000133c4 + 0x18) = 0;
  if ((char)local_8[0] != 'Q') {
    local_8[0] = 0x51;
    FUN_00012928(9,local_8,1);
    iVar1 = DAT_000133c4;
    *(undefined *)(DAT_000133c4 + 4) = 2;
    FUN_00012928(8,iVar1 + 4,1);
  }
  return;
}



/* 000133c8 */

void FUN_000133c8(void)

{
  FUN_00013340(DAT_000133e0);
  FUN_0001d318(DAT_000133e0);
  FUN_00013340(DAT_000133e0);
  return;
}



/* 000133e4 */

undefined4 FUN_000133e4(void)

{
  int iVar1;
  undefined4 in_r3;
  undefined4 uVar2;
  undefined4 local_10;
  
  local_10 = in_r3;
  iVar1 = FUN_0001695c(&local_10,10000);
  uVar2 = DAT_00013400;
  if (iVar1 == 0) {
    uVar2 = local_10;
  }
  return uVar2;
}



/* 00013404 */

/* WARNING: Heritage AFTER dead removal. Example location: s1 : 0x000134fc */
/* WARNING: Restarted to delay deadcode elimination for space: register */

void FUN_00013404(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  char cVar2;
  undefined4 uVar3;
  float fVar4;
  undefined8 uVar5;
  
  if (0x32 < *(uint *)(DAT_0001350c + 0x14)) {
    *(undefined4 *)(DAT_0001350c + 0x14) = 0;
    if (*DAT_00013510 != '\x01') {
      if (*DAT_00013514 != '\x01') {
        if (*DAT_00013518 == '\0') {
          *DAT_00013518 = '\x01';
        }
        else {
          *DAT_00013518 = '\0';
        }
        FUN_0001d114(*DAT_00013518);
      }
    }
  }
  cVar2 = 0x31 < *(uint *)(DAT_0001350c + 0x20);
  if (0x32 < *(uint *)(DAT_0001350c + 0x20)) {
    *(undefined4 *)(DAT_0001350c + 0x20) = 0;
    uVar3 = FUN_00014444();
    iVar1 = DAT_0001350c;
    *(undefined4 *)(DAT_0001350c + 0x24) = uVar3;
    uVar5 = FUN_000204b0(*(undefined4 *)(iVar1 + 0x24));
    FUN_00020270((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)DAT_0001351c,
                 (int)((ulonglong)DAT_0001351c >> 0x20));
    if (cVar2 == '\0') {
      *DAT_00013514 = '\x01';
    }
    else {
      *DAT_00013514 = '\0';
    }
    uVar3 = FUN_000144b4();
    iVar1 = DAT_0001350c;
    *(undefined4 *)(DAT_0001350c + 0x28) = uVar3;
    uVar5 = FUN_000204b0(*(undefined4 *)(iVar1 + 0x28));
    FUN_00020270((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)DAT_00013524,
                 (int)((ulonglong)DAT_00013524 >> 0x20));
    if (cVar2 == '\0') {
      fVar4 = *(float *)(DAT_0001350c + 0x28);
      if (fVar4 != 1.0 && fVar4 < 1.0 == NAN(fVar4)) {
        *DAT_00013510 = '\x01';
      }
    }
    else {
      *DAT_00013510 = '\0';
      *DAT_00013514 = '\0';
    }
    uVar3 = FUN_00014544();
    iVar1 = DAT_0001350c;
    *(undefined4 *)(DAT_0001350c + 0x2c) = uVar3;
    FUN_000112ac(*(undefined4 *)(iVar1 + 0x24),param_2,*(undefined4 *)(iVar1 + 0x2c));
    FUN_00016e64();
  }
  return;
}



/* 0001352c */

void FUN_0001352c(void)

{
  GPIO_SetPins(2,0x1000);
  return;
}



/* 0001353a */

void FUN_0001353a(int param_1,int param_2,int param_3)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  
  for (uVar2 = 0; (int)uVar2 < param_3; uVar2 = uVar2 + 1 & 0xff) {
    uVar3 = (uint)*(byte *)(param_1 + uVar2);
    for (iVar4 = 1; -1 < iVar4; iVar4 = (int)(char)((char)iVar4 + -1)) {
      uVar5 = uVar3 + ((int)uVar3 >> 4) * -0x10;
      cVar1 = (char)uVar5;
      if ((uVar5 & 0xff) < 10) {
        *(char *)(param_2 + iVar4 + uVar2 * 2) = cVar1 + '0';
      }
      else {
        *(char *)(param_2 + iVar4 + uVar2 * 2) = cVar1 + '7';
      }
      uVar3 = uVar3 * 0x100000 >> 0x18;
    }
  }
  return;
}



/* 000135a4 */

void FUN_000135a4(int param_1)

{
  if (param_1 != 1) {
    if (param_1 == 2) {
      FUN_000172bc();
    }
    else if (param_1 == 3) {
      *(char *)(DAT_000135e0 + 1) = *(char *)(DAT_000135e0 + 1) + '\x01';
    }
    else if (param_1 == 4) {
      draw_settings_menu();
      *(undefined *)(DAT_000135e0 + 1) = 4;
    }
  }
  return;
}



/* 000135e4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_AckConfig(uint *param_1,uint param_2)

{
  if (((param_1 != DAT_00013634) && (param_1 != DAT_00013638)) && (param_1 != _DAT_0001363c)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001363f + 1,0x2dd);
  }
  if ((param_2 != 0) && (param_2 != 0x400)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001363f + 1,0x2de);
  }
  *param_1 = *param_1 & 0xfffffbff | param_2 & 0x400;
  return;
}



/* 00013664 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int I2C_BaudrateConfig(int param_1,uint *param_2,float *param_3)

{
  uint uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint in_fpscr;
  float fVar7;
  float fVar8;
  undefined4 uVar9;
  uint uVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  
  fVar11 = DAT_00013840;
  iVar6 = 0;
  iVar3 = 0;
  uVar9 = 2;
  if ((param_2 == (uint *)0x0) || (param_3 == (float *)0x0)) {
    iVar6 = -3;
  }
  else {
    if (((param_1 != DAT_00013844) && (param_1 != DAT_00013848)) && (param_1 != _DAT_0001384c)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001384f + 1,0x10a);
    }
    if ((param_2[1] == 0) || (DAT_00013874 < param_2[1])) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001384f + 1,0x10b);
    }
    if (7 < *param_2) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001384f + 1,0x10c);
    }
    uVar5 = *DAT_0001387c >> ((uint)(*(int *)(DAT_00013878 + 0x20) << 0x11) >> 0x1d);
    uVar4 = 1 << *(sbyte *)param_2;
    if ((*(uint *)(param_1 + 0x30) & 0x10) != 0) {
      iVar3 = (*(uint *)(param_1 + 0x30) & 3) + 1;
    }
    if (*param_2 == 0) {
      uVar9 = 3;
    }
    if (uVar4 == 0) {
      iVar6 = -3;
    }
    else {
      fVar7 = (float)VectorUnsignedToFloat(uVar5,(byte)(in_fpscr >> 0x15) & 3);
      fVar13 = (float)VectorUnsignedToFloat(param_2[1],(byte)(in_fpscr >> 0x15) & 3);
      fVar8 = (float)VectorUnsignedToFloat(uVar4,(byte)(in_fpscr >> 0x15) & 3);
      fVar8 = (fVar7 / fVar13) / fVar8;
      fVar7 = (float)VectorUnsignedToFloat(uVar9,(byte)(in_fpscr >> 0x15) & 3);
      fVar13 = (float)VectorUnsignedToFloat(iVar3,(byte)(in_fpscr >> 0x15) & 3);
      fVar12 = (float)VectorUnsignedToFloat(param_2[2],(byte)(in_fpscr >> 0x15) & 3);
      fVar12 = fVar7 * 2.0 + fVar13 * 2.0 + fVar12;
      fVar13 = fVar8 - fVar12;
      uVar9 = VectorFloatToUnsigned(fVar8,3);
      fVar7 = (float)VectorUnsignedToFloat(uVar9,(byte)(in_fpscr >> 0x15) & 3);
      uVar1 = in_fpscr & 0xfffffff | (uint)(fVar8 - fVar7 < 0.5) << 0x1f;
      if (SUB41(uVar1 >> 0x1f,0) == NAN(fVar8 - fVar7)) {
        uVar9 = VectorFloatToUnsigned(fVar8,3);
        fVar7 = (float)VectorUnsignedToFloat(uVar9,(byte)(uVar1 >> 0x15) & 3);
        fVar7 = fVar7 + 1.0;
      }
      else {
        uVar9 = VectorFloatToUnsigned(fVar8,3);
        fVar7 = (float)VectorUnsignedToFloat(uVar9,(byte)(uVar1 >> 0x15) & 3);
      }
      if (fVar12 < fVar7) {
        uVar1 = in_fpscr & 0xfffffff | (uint)(fVar13 < DAT_00013880) << 0x1f |
                (uint)(fVar13 == DAT_00013880) << 0x1e;
        bVar2 = (byte)(uVar1 >> 0x18);
        if ((bool)(bVar2 >> 6 & 1) || (bool)(bVar2 >> 7) != (NAN(fVar13) || NAN(DAT_00013880))) {
          uVar10 = VectorFloatToUnsigned(fVar7,3);
          uVar9 = (undefined4)(((ulonglong)uVar5 / (ulonglong)uVar10) / (ulonglong)uVar4);
          fVar8 = (float)VectorUnsignedToFloat(param_2[1],(byte)(uVar1 >> 0x15) & 3);
          fVar7 = (float)VectorUnsignedToFloat(uVar9,(byte)(uVar1 >> 0x15) & 3);
          fVar11 = (float)VectorUnsignedToFloat(uVar9,(byte)(uVar1 >> 0x15) & 3);
          fVar11 = (fVar8 - fVar7) / fVar11;
          uVar4 = VectorFloatToUnsigned(fVar13,3);
          uVar5 = VectorFloatToUnsigned(fVar13,3);
          *(uint *)(param_1 + 0x2c) =
               (uint)*(ushort *)param_2 << 0x10 | uVar4 >> 1 | (uVar5 - (uVar5 >> 1)) * 0x100;
        }
        else {
          iVar6 = -3;
        }
      }
      else {
        iVar6 = -3;
      }
    }
  }
  if ((param_3 != (float *)0x0) && (iVar6 == 0)) {
    *param_3 = fVar11;
  }
  return iVar6;
}



/* 00013884 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_BusWaitCmd(int param_1,int param_2)

{
  if (((param_1 != DAT_000138dc) && (param_1 != DAT_000138e0)) && (param_1 != _DAT_000138e4)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000138e7 + 1,0x1f2);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000138e7 + 1,499);
  }
  if (param_2 == 1) {
    *(uint *)(param_1 + 0xc) = *(uint *)(param_1 + 0xc) | 0x400;
  }
  else {
    *(uint *)(param_1 + 0xc) = *(uint *)(param_1 + 0xc) & 0xfffffbff;
  }
  return;
}



/* 0001390c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_ClearStatus(int param_1,uint param_2)

{
  if (((param_1 != DAT_00013954) && (param_1 != DAT_00013958)) && (param_1 != _DAT_0001395c)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001395f + 1,0x28a);
  }
  if ((param_2 == 0) || ((DAT_00013984 | param_2) != DAT_00013984)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001395f + 1,0x28b);
  }
  *(uint *)(param_1 + 0x20) = param_2;
  return;
}



/* 00013988 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_Cmd(uint *param_1,uint param_2)

{
  if (((param_1 != DAT_000139d0) && (param_1 != DAT_000139d4)) && (param_1 != _DAT_000139d8)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000139db + 1,0x1cf);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000139db + 1,0x1d0);
  }
  *param_1 = *param_1 & 0xfffffffe | param_2 & 1;
  return;
}



/* 00013a00 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_DeInit(uint *param_1)

{
  if (((param_1 != DAT_00013a38) && (param_1 != DAT_00013a3c)) && (param_1 != _DAT_00013a40)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013a43 + 1,0x150);
  }
  *param_1 = *param_1 & 0xfffffffe;
  *param_1 = *param_1 | 0x8000;
  return;
}



/* 00013a68 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_GenerateStart(uint *param_1)

{
  if (((param_1 != DAT_00013a98) && (param_1 != DAT_00013a9c)) && (param_1 != _DAT_00013aa0)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013aa3 + 1,0xc0);
  }
  *param_1 = *param_1 | 0x100;
  return;
}



/* 00013ac8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_GenerateStop(uint *param_1)

{
  if (((param_1 != DAT_00013af8) && (param_1 != DAT_00013afc)) && (param_1 != _DAT_00013b00)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013b03 + 1,0xda);
  }
  *param_1 = *param_1 | 0x200;
  return;
}



/* 00013b28 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool I2C_GetStatus(int param_1,uint param_2)

{
  if (((param_1 != DAT_00013b7c) && (param_1 != DAT_00013b80)) && (param_1 != _DAT_00013b84)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013b87 + 1,0x26c);
  }
  if ((param_2 == 0) || ((DAT_00013bac | param_2) != DAT_00013bac)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013b87 + 1,0x26d);
  }
  return (*(uint *)(param_1 + 0x1c) & param_2) != 0;
}



/* 00013bb0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 I2C_Init(uint *param_1,uint *param_2,undefined4 param_3)

{
  undefined4 uVar1;
  
  if (param_2 == (uint *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    if (((param_1 != DAT_00013c60) && (param_1 != DAT_00013c64)) && (param_1 != _DAT_00013c68)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013c6b + 1,0x179);
    }
    if ((param_2[1] == 0) || (DAT_00013c90 < param_2[1])) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013c6b + 1,0x17a);
    }
    if (7 < *param_2) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013c6b + 1,0x17b);
    }
    *param_1 = *param_1 & 0xfffffffe;
    *param_1 = *param_1 | 0x8000;
    *param_1 = *param_1 | 1;
    uVar1 = I2C_BaudrateConfig(param_1,param_2,param_3);
    *param_1 = *param_1 & 0xffffffbf;
    *param_1 = *param_1 & 0xffff7fff;
    *param_1 = *param_1 & 0xfffffffe;
    param_1[4] = param_1[4] & 0xffffefff;
  }
  return uVar1;
}



/* 00013c94 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int I2C_MasterReceiveDataAndStop(int param_1,int param_2,uint param_3,undefined4 param_4)

{
  undefined uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  
  iVar4 = 0;
  if (((param_1 != DAT_00013d70) && (param_1 != DAT_00013d74)) && (param_1 != _DAT_00013d78)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013d7b + 1,0x459);
  }
  if (param_2 == 0) {
    iVar4 = -3;
  }
  else {
    uVar2 = *(uint *)(param_1 + 8);
    for (uVar3 = 0; uVar3 < param_3; uVar3 = uVar3 + 1) {
      iVar4 = I2C_WaitStatus(param_1,0x40,1,param_4);
      if ((uVar2 & 0x80) == 0) {
        if ((1 < param_3) && (param_3 - 2 == uVar3)) {
          I2C_AckConfig(param_1,0x400);
        }
      }
      else if (param_3 - 1 == uVar3) {
        I2C_AckConfig(param_1,0x400);
      }
      else {
        I2C_AckConfig(param_1,0);
      }
      if (iVar4 != 0) break;
      if (param_3 - 1 == uVar3) {
        I2C_ClearStatus(param_1,0x10);
        I2C_GenerateStop(param_1);
      }
      uVar1 = I2C_ReadData(param_1);
      *(undefined *)(param_2 + uVar3) = uVar1;
      if (param_3 - 1 == uVar3) {
        iVar4 = I2C_WaitStatus(param_1,0x10,1,param_4);
      }
    }
    I2C_AckConfig(param_1,0);
  }
  return iVar4;
}



/* 00013da0 */

int FUN_00013da0(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  
  I2C_Cmd(DAT_00013e1c,1);
  I2C_SWResetCmd(DAT_00013e1c,1);
  I2C_SWResetCmd(DAT_00013e1c,0);
  iVar1 = I2C_Start(DAT_00013e1c,param_4);
  if (iVar1 == 0) {
    if (param_3 == 1) {
      I2C_AckConfig(DAT_00013e1c,0x400);
    }
    iVar1 = I2C_TransAddr(DAT_00013e1c,param_1,1,param_4);
    if (iVar1 == 0) {
      iVar1 = I2C_MasterReceiveDataAndStop(DAT_00013e1c,param_2,param_3,param_4);
    }
    I2C_AckConfig(DAT_00013e1c,0);
  }
  if (iVar1 != 0) {
    I2C_Stop(DAT_00013e1c,param_4);
  }
  I2C_Cmd(DAT_00013e1c,0);
  return iVar1;
}



/* 00013e20 */

int FUN_00013e20(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  
  I2C_Cmd(DAT_00013e84,1);
  I2C_SWResetCmd(DAT_00013e84,1);
  I2C_SWResetCmd(DAT_00013e84,0);
  iVar1 = I2C_Start(DAT_00013e84,param_4);
  if ((iVar1 == 0) && (iVar1 = I2C_TransAddr(DAT_00013e84,param_1,0,param_4), iVar1 == 0)) {
    iVar1 = I2C_TransData(DAT_00013e84,param_2,param_3,param_4);
  }
  I2C_Stop(DAT_00013e84,param_4);
  I2C_Cmd(DAT_00013e84,0);
  return iVar1;
}



/* 00013e88 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined I2C_ReadData(int param_1)

{
  if (((param_1 != DAT_00013eb4) && (param_1 != DAT_00013eb8)) && (param_1 != _DAT_00013ebc)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013ebf + 1,0x2ce);
  }
  return *(undefined *)(param_1 + 0x28);
}



/* 00013ee4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_SWResetCmd(uint *param_1,uint param_2)

{
  if (((param_1 != DAT_00013f2c) && (param_1 != DAT_00013f30)) && (param_1 != _DAT_00013f34)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013f37 + 1,0x29a);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013f37 + 1,0x29b);
  }
  *param_1 = *param_1 & 0xffff7fff | (param_2 & 1) << 0xf;
  return;
}



/* 00013f5c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int I2C_Start(int param_1,undefined4 param_2)

{
  int iVar1;
  
  if (((param_1 != DAT_00013fb0) && (param_1 != DAT_00013fb4)) && (param_1 != _DAT_00013fb8)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00013fbb + 1,0x34a);
  }
  iVar1 = I2C_WaitStatus(param_1,0x20000,0,param_2);
  if (iVar1 == 0) {
    I2C_GenerateStart(param_1);
    iVar1 = I2C_WaitStatus(param_1,DAT_00013fe0,1,param_2);
  }
  return iVar1;
}



/* 00013fe4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 I2C_Stop(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if (((param_1 != DAT_00014040) && (param_1 != DAT_00014044)) && (param_1 != _DAT_00014048)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_0001404b + 1,0x494);
  }
  for (; (iVar1 = I2C_GetStatus(param_1,0x10), iVar1 == 1 && (param_2 != 0)); param_2 = param_2 + -1
      ) {
    I2C_ClearStatus(param_1,0x10);
  }
  I2C_GenerateStop(param_1);
  uVar2 = I2C_WaitStatus(param_1,0x10,1,param_2);
  return uVar2;
}



/* 00014070 */

undefined4 FUN_00014070(undefined4 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (param_1 == (undefined4 *)0x0) {
    uVar1 = 0xfffffffd;
  }
  else {
    param_1[1] = 50000;
    param_1[2] = 0;
    *param_1 = 0;
  }
  return uVar1;
}



/* 00014088 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int I2C_TransAddr(int param_1,uint param_2,uint param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  
  if (((param_1 != DAT_00014138) && (param_1 != DAT_0001413c)) && (param_1 != _DAT_00014140)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00014143 + 1,899);
  }
  if ((param_3 != 0) && (param_3 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00014143 + 1,900);
  }
  if (0x7f < param_2) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00014143 + 1,0x385);
  }
  iVar1 = I2C_WaitStatus(param_1,0x80,1,param_4);
  if (iVar1 == 0) {
    I2C_WriteData(param_1,param_3 | (param_2 << 0x19) >> 0x18);
    if (param_3 == 0) {
      iVar1 = I2C_WaitStatus(param_1,8,1,param_4);
    }
    else {
      iVar1 = I2C_WaitStatus(param_1,0x40000,0,param_4);
    }
    if ((iVar1 == 0) && (iVar2 = I2C_GetStatus(param_1,0x1000), iVar2 == 1)) {
      iVar1 = -1;
    }
  }
  return iVar1;
}



/* 00014168 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int I2C_TransData(int param_1,int param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  int iVar2;
  int local_20;
  
  iVar2 = 0;
  local_20 = 0;
  if (((param_1 != DAT_000141f4) && (param_1 != DAT_000141f8)) && (param_1 != _DAT_000141fc)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000141ff + 1,0x3f7);
  }
  if (param_2 == 0) {
    iVar2 = -3;
  }
  else {
    while( true ) {
      do {
        if (local_20 == param_3) {
          return iVar2;
        }
        if (iVar2 != 0) {
          return iVar2;
        }
        iVar2 = I2C_WaitStatus(param_1,0x80,1,param_4);
      } while (iVar2 != 0);
      I2C_WriteData(param_1,*(undefined *)(param_2 + local_20));
      iVar2 = I2C_WaitStatus(param_1,8,1,param_4);
      iVar1 = I2C_GetStatus(param_1,0x1000);
      if (iVar1 == 1) break;
      local_20 = local_20 + 1;
    }
  }
  return iVar2;
}



/* 00014224 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int I2C_WaitStatus(int param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = -8;
  if (((param_1 != DAT_000142b4) && (param_1 != DAT_000142b8)) && (param_1 != _DAT_000142bc)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000142bf + 1,0xa4);
  }
  if ((param_2 == 0) || ((DAT_000142e4 | param_2) != DAT_000142e4)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000142bf + 1,0xa5);
  }
  if ((param_3 != 0) && (param_3 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_000142bf + 1,0xa6);
  }
  while( true ) {
    uVar1 = *(uint *)(param_1 + 0x1c) & param_2;
    if (((param_3 == 1) && (param_2 == uVar1)) || ((param_3 == 0 && (uVar1 == 0)))) {
      iVar2 = 0;
    }
    if ((iVar2 == 0) || (param_4 == 0)) break;
    param_4 = param_4 + -1;
  }
  return iVar2;
}



/* 000142e8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void I2C_WriteData(int param_1,undefined param_2)

{
  if (((param_1 != DAT_00014318) && (param_1 != DAT_0001431c)) && (param_1 != _DAT_00014320)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_i_00014323 + 1,0x2c0);
  }
  *(undefined *)(param_1 + 0x24) = param_2;
  return;
}



/* 00014348 */

void FUN_00014348(void)

{
  FUN_00010eb8(1);
  PWC_HighPerformanceToHighSpeed();
  FUN_00010e0a(DAT_0001438c,0);
  CLK_PLLCmd(0);
  CLK_XtalCmd(0);
  SRAM_SetWaitCycle(0xf,0);
  SRAM_SetWaitCycle(4,0);
  GPIO_SetReadWaitCycle(0);
  EFM_SetWaitCycle(0);
  return;
}



/* 00014390 */

void FUN_00014390(void)

{
  FUN_0001119c();
  FCG_Fcg0PeriphClockCmd(0x800000,0);
  return;
}



/* 000143a4 */

undefined4 FUN_000143a4(uint *param_1)

{
  bool bVar1;
  code **ppcVar2;
  code **ppcVar3;
  uint uVar4;
  
  uVar4 = *param_1;
  if ((DAT_000143e0 < uVar4) && (uVar4 <= DAT_000143e4)) {
    FUN_000143f0();
    ppcVar2 = DAT_000143e8;
    disableIRQinterrupts();
    *DAT_000143e8 = (code *)param_1[1];
    ppcVar3 = DAT_000143ec;
    *DAT_000143ec = *ppcVar2;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      setMainStackPointer(uVar4);
    }
    (**ppcVar3)();
  }
  return 0xffffffff;
}



/* 000143f0 */

void FUN_000143f0(void)

{
  TMRA_Stop(DAT_00014424);
  FUN_00010284();
  FUN_0001442c();
  FUN_00014390();
  FUN_00014348();
  FUN_0001db26(DAT_00014428,1);
  FUN_0001df40(DAT_00014428);
  EFM_FWMC_Cmd(0);
  FUN_000165d4(0xff);
  return;
}



/* 0001442c */

void FUN_0001442c(void)

{
  FCG_Fcg1PeriphClockCmd(0x40,0);
  I2C_BusWaitCmd(DAT_00014440,0);
  return;
}



/* 00014444 */

undefined8 FUN_00014444(void)

{
  float fVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  
  FUN_000145e4(2);
  uVar3 = FUN_0001ffd4();
  uVar3 = FUN_00020074((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),(int)DAT_000144a0,
                       (int)((ulonglong)DAT_000144a0 >> 0x20));
  FUN_0001fd24((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),(int)DAT_000144a8,
               (int)((ulonglong)DAT_000144a8 >> 0x20));
  uVar2 = 0;
  fVar1 = (float)FUN_0001fb58();
  if (fVar1 < 0.0) {
    fVar1 = DAT_000144b0;
  }
  return CONCAT44(uVar2,fVar1);
}



/* 000144b4 */

float FUN_000144b4(void)

{
  float fVar1;
  undefined4 uVar2;
  uint in_fpscr;
  float fVar3;
  
  fVar1 = DAT_00014538;
  uVar2 = FUN_000145e4(4);
  fVar3 = (float)VectorUnsignedToFloat(uVar2,(byte)(in_fpscr >> 0x15) & 3);
  fVar3 = fVar3 * fVar1;
  if ((int)(fVar3 * 10.0) % 10 < 5) {
    fVar3 = (fVar3 * DAT_0001453c) / DAT_0001453c;
  }
  else {
    fVar3 = fVar3 - 1.0;
  }
  if (fVar3 < 0.0) {
    fVar3 = DAT_00014540;
  }
  return fVar3 / DAT_0001453c;
}



/* 00014544 */

undefined8 FUN_00014544(void)

{
  float fVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  
  FUN_000145e4(3);
  uVar3 = FUN_0001ffd4();
  uVar3 = FUN_00020074((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),(int)DAT_000145b0,
                       (int)((ulonglong)DAT_000145b0 >> 0x20));
  uVar3 = FUN_00020074((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),(int)DAT_000145b8,
                       (int)((ulonglong)DAT_000145b8 >> 0x20));
  FUN_0001fd24((int)uVar3,(int)((ulonglong)uVar3 >> 0x20),(int)DAT_000145c0,
               (int)((ulonglong)DAT_000145c0 >> 0x20));
  uVar2 = 0;
  fVar1 = (float)FUN_0001fb58();
  if (fVar1 < 0.0) {
    fVar1 = DAT_000145c8;
  }
  return CONCAT44(uVar2,fVar1);
}



/* 000145cc */

void FUN_000145cc(void)

{
  FUN_00014612(0,0x45ff);
  FUN_00014612(5,0x91a);
  return;
}



/* 000145e4 */

undefined8 FUN_000145e4(undefined4 param_1)

{
  undefined4 uStack_10;
  undefined local_c;
  undefined local_b;
  undefined4 auStack_8 [2];
  
  auStack_8[0] = param_1;
  FUN_00013e20(0x40,auStack_8,1,0x40000);
  FUN_00013da0(0x40,&local_c,2,0x40000);
  return CONCAT44(uStack_10,(uint)CONCAT11(local_c,local_b));
}



/* 00014612 */

undefined FUN_00014612(undefined param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined uVar1;
  undefined4 local_20;
  
  uVar1 = FUN_00013e20(0x40,&local_20,3,0x40000);
  return uVar1;
}



/* 00014644 */

undefined4 INTC_IrqSignIn(uint *param_1)

{
  uint *puVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if (param_1 == (uint *)0x0) {
    uVar2 = 0xfffffffd;
  }
  else {
    if (0x1ff < *param_1) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_in_000146e4,0xcb);
    }
    if (((param_1[1] < (*param_1 >> 5) * 6 + 0x20) || ((*param_1 >> 5) * 6 + 0x25 < param_1[1])) &&
       (0x1f < param_1[1])) {
      uVar2 = 0xfffffffd;
    }
    else {
      puVar1 = (uint *)(param_1[1] * 4 + DAT_00014710);
      if ((*puVar1 & 0x1ff) == 0x1ff) {
        *puVar1 = *param_1;
        *(uint *)(DAT_00014714 + param_1[1] * 4) = param_1[2];
      }
      else if (*param_1 == (*puVar1 & 0x1ff)) {
        *(uint *)(DAT_00014714 + param_1[1] * 4) = param_1[2];
      }
      else {
        uVar2 = 0xfffffffe;
      }
    }
  }
  return uVar2;
}



/* 00014718 */

void Vector_016(void)

{
  (**DAT_00014728)();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001472c */

void Vector_017(void)

{
  (**(code **)(DAT_0001473c + 4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014740 */

void Vector_018(void)

{
  (**(code **)(DAT_00014750 + 8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014754 */

void Vector_019(void)

{
  (**(code **)(DAT_00014764 + 0xc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014768 */

void Vector_020(void)

{
  (**(code **)(DAT_00014778 + 0x10))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001477c */

void Vector_021(void)

{
  (**(code **)(DAT_0001478c + 0x14))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014790 */

void Vector_022(void)

{
  (**(code **)(DAT_000147a0 + 0x18))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000147a4 */

void Vector_023(void)

{
  (**(code **)(DAT_000147b4 + 0x1c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000147b8 */

void Vector_024(void)

{
  (**(code **)(DAT_000147c8 + 0x20))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000147cc */

void Vector_025(void)

{
  (**(code **)(DAT_000147dc + 0x24))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000147e0 */

void Vector_026(void)

{
  (**(code **)(DAT_000147f0 + 0x28))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000147f4 */

void Vector_027(void)

{
  (**(code **)(DAT_00014804 + 0x2c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014808 */

void Vector_028(void)

{
  (**(code **)(DAT_00014818 + 0x30))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001481c */

void Vector_029(void)

{
  (**(code **)(DAT_0001482c + 0x34))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014830 */

void Vector_030(void)

{
  (**(code **)(DAT_00014840 + 0x38))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014844 */

void Vector_031(void)

{
  (**(code **)(DAT_00014854 + 0x3c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014858 */

void Vector_032(void)

{
  (**(code **)(DAT_00014868 + 0x40))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001486c */

void Vector_033(void)

{
  (**(code **)(DAT_0001487c + 0x44))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014880 */

void Vector_034(void)

{
  (**(code **)(DAT_00014890 + 0x48))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014894 */

void Vector_035(void)

{
  (**(code **)(DAT_000148a4 + 0x4c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000148a8 */

void Vector_036(void)

{
  (**(code **)(DAT_000148b8 + 0x50))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000148bc */

void Vector_037(void)

{
  (**(code **)(DAT_000148cc + 0x54))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000148d0 */

void Vector_038(void)

{
  (**(code **)(DAT_000148e0 + 0x58))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000148e4 */

void Vector_039(void)

{
  (**(code **)(DAT_000148f4 + 0x5c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000148f8 */

void Vector_040(void)

{
  (**(code **)(DAT_00014908 + 0x60))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001490c */

void Vector_041(void)

{
  (**(code **)(DAT_0001491c + 100))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014920 */

void Vector_042(void)

{
  (**(code **)(DAT_00014930 + 0x68))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014934 */

void Vector_043(void)

{
  (**(code **)(DAT_00014944 + 0x6c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014948 */

void Vector_044(void)

{
  (**(code **)(DAT_00014958 + 0x70))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001495c */

void Vector_045(void)

{
  (**(code **)(DAT_0001496c + 0x74))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014970 */

void Vector_046(void)

{
  (**(code **)(DAT_00014980 + 0x78))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014984 */

void Vector_047(void)

{
  (**(code **)(DAT_00014994 + 0x7c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014998 */

void Vector_048(void)

{
  (**(code **)(DAT_000149a8 + 0x80))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000149ac */

void Vector_049(void)

{
  (**(code **)(DAT_000149bc + 0x84))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000149c0 */

void Vector_050(void)

{
  (**(code **)(DAT_000149d0 + 0x88))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000149d4 */

void Vector_051(void)

{
  (**(code **)(DAT_000149e4 + 0x8c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000149e8 */

void Vector_052(void)

{
  (**(code **)(DAT_000149f8 + 0x90))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000149fc */

void Vector_053(void)

{
  (**(code **)(DAT_00014a0c + 0x94))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a10 */

void Vector_054(void)

{
  (**(code **)(DAT_00014a20 + 0x98))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a24 */

void Vector_055(void)

{
  (**(code **)(DAT_00014a34 + 0x9c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a38 */

void Vector_056(void)

{
  (**(code **)(DAT_00014a48 + 0xa0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a4c */

void Vector_057(void)

{
  (**(code **)(DAT_00014a5c + 0xa4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a60 */

void Vector_058(void)

{
  (**(code **)(DAT_00014a70 + 0xa8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a74 */

void Vector_059(void)

{
  (**(code **)(DAT_00014a84 + 0xac))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a88 */

void Vector_060(void)

{
  (**(code **)(DAT_00014a98 + 0xb0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014a9c */

void Vector_061(void)

{
  (**(code **)(DAT_00014aac + 0xb4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ab0 */

void Vector_062(void)

{
  (**(code **)(DAT_00014ac0 + 0xb8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ac4 */

void Vector_063(void)

{
  (**(code **)(DAT_00014ad4 + 0xbc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ad8 */

void Vector_064(void)

{
  (**(code **)(DAT_00014ae8 + 0xc0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014aec */

void Vector_065(void)

{
  (**(code **)(DAT_00014afc + 0xc4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b00 */

void Vector_066(void)

{
  (**(code **)(DAT_00014b10 + 200))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b14 */

void Vector_067(void)

{
  (**(code **)(DAT_00014b24 + 0xcc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b28 */

void Vector_068(void)

{
  (**(code **)(DAT_00014b38 + 0xd0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b3c */

void Vector_069(void)

{
  (**(code **)(DAT_00014b4c + 0xd4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b50 */

void Vector_070(void)

{
  (**(code **)(DAT_00014b60 + 0xd8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b64 */

void Vector_071(void)

{
  (**(code **)(DAT_00014b74 + 0xdc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b78 */

void Vector_072(void)

{
  (**(code **)(DAT_00014b88 + 0xe0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014b8c */

void Vector_073(void)

{
  (**(code **)(DAT_00014b9c + 0xe4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ba0 */

void Vector_074(void)

{
  (**(code **)(DAT_00014bb0 + 0xe8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014bb4 */

void Vector_075(void)

{
  (**(code **)(DAT_00014bc4 + 0xec))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014bc8 */

void Vector_076(void)

{
  (**(code **)(DAT_00014bd8 + 0xf0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014bdc */

void Vector_077(void)

{
  (**(code **)(DAT_00014bec + 0xf4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014bf0 */

void Vector_078(void)

{
  (**(code **)(DAT_00014c00 + 0xf8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c04 */

void Vector_079(void)

{
  (**(code **)(DAT_00014c14 + 0xfc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c18 */

void Vector_080(void)

{
  (**(code **)(DAT_00014c28 + 0x100))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c2c */

void Vector_081(void)

{
  (**(code **)(DAT_00014c3c + 0x104))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c40 */

void Vector_082(void)

{
  (**(code **)(DAT_00014c50 + 0x108))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c54 */

void Vector_083(void)

{
  (**(code **)(DAT_00014c64 + 0x10c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c68 */

void Vector_084(void)

{
  (**(code **)(DAT_00014c78 + 0x110))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c7c */

void Vector_085(void)

{
  (**(code **)(DAT_00014c8c + 0x114))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014c90 */

void Vector_086(void)

{
  (**(code **)(DAT_00014ca0 + 0x118))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ca4 */

void Vector_087(void)

{
  (**(code **)(DAT_00014cb4 + 0x11c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014cb8 */

void Vector_088(void)

{
  (**(code **)(DAT_00014cc8 + 0x120))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ccc */

void Vector_089(void)

{
  (**(code **)(DAT_00014cdc + 0x124))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ce0 */

void Vector_090(void)

{
  (**(code **)(DAT_00014cf0 + 0x128))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014cf4 */

void Vector_091(void)

{
  (**(code **)(DAT_00014d04 + 300))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d08 */

void Vector_092(void)

{
  (**(code **)(DAT_00014d18 + 0x130))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d1c */

void Vector_093(void)

{
  (**(code **)(DAT_00014d2c + 0x134))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d30 */

void Vector_094(void)

{
  (**(code **)(DAT_00014d40 + 0x138))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d44 */

void Vector_095(void)

{
  (**(code **)(DAT_00014d54 + 0x13c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d58 */

void Vector_096(void)

{
  (**(code **)(DAT_00014d68 + 0x140))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d6c */

void Vector_097(void)

{
  (**(code **)(DAT_00014d7c + 0x144))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d80 */

void Vector_098(void)

{
  (**(code **)(DAT_00014d90 + 0x148))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014d94 */

void Vector_099(void)

{
  (**(code **)(DAT_00014da4 + 0x14c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014da8 */

void Vector_100(void)

{
  (**(code **)(DAT_00014db8 + 0x150))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014dbc */

void Vector_101(void)

{
  (**(code **)(DAT_00014dcc + 0x154))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014dd0 */

void Vector_102(void)

{
  (**(code **)(DAT_00014de0 + 0x158))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014de4 */

void Vector_103(void)

{
  (**(code **)(DAT_00014df4 + 0x15c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014df8 */

void Vector_104(void)

{
  (**(code **)(DAT_00014e08 + 0x160))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e0c */

void Vector_105(void)

{
  (**(code **)(DAT_00014e1c + 0x164))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e20 */

void Vector_106(void)

{
  (**(code **)(DAT_00014e30 + 0x168))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e34 */

void Vector_107(void)

{
  (**(code **)(DAT_00014e44 + 0x16c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e48 */

void Vector_108(void)

{
  (**(code **)(DAT_00014e58 + 0x170))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e5c */

void Vector_109(void)

{
  (**(code **)(DAT_00014e6c + 0x174))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e70 */

void Vector_110(void)

{
  (**(code **)(DAT_00014e80 + 0x178))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e84 */

void Vector_111(void)

{
  (**(code **)(DAT_00014e94 + 0x17c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014e98 */

void Vector_112(void)

{
  (**(code **)(DAT_00014ea8 + 0x180))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014eac */

void Vector_113(void)

{
  (**(code **)(DAT_00014ebc + 0x184))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ec0 */

void Vector_114(void)

{
  (**(code **)(DAT_00014ed0 + 0x188))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ed4 */

void Vector_115(void)

{
  (**(code **)(DAT_00014ee4 + 0x18c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014ee8 */

void Vector_116(void)

{
  (**(code **)(DAT_00014ef8 + 400))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014efc */

void Vector_117(void)

{
  (**(code **)(DAT_00014f0c + 0x194))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f10 */

void Vector_118(void)

{
  (**(code **)(DAT_00014f20 + 0x198))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f24 */

void Vector_119(void)

{
  (**(code **)(DAT_00014f34 + 0x19c))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f38 */

void Vector_120(void)

{
  (**(code **)(DAT_00014f48 + 0x1a0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f4c */

void Vector_121(void)

{
  (**(code **)(DAT_00014f5c + 0x1a4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f60 */

void Vector_122(void)

{
  (**(code **)(DAT_00014f70 + 0x1a8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f74 */

void Vector_123(void)

{
  (**(code **)(DAT_00014f84 + 0x1ac))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f88 */

void Vector_124(void)

{
  (**(code **)(DAT_00014f98 + 0x1b0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014f9c */

void Vector_125(void)

{
  (**(code **)(DAT_00014fac + 0x1b4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014fb0 */

void Vector_126(void)

{
  (**(code **)(DAT_00014fc0 + 0x1b8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014fc4 */

void Vector_127(void)

{
  (**(code **)(DAT_00014fd4 + 0x1bc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014fd8 */

void FUN_00014fd8(void)

{
  (**(code **)(DAT_00014fe8 + 0x1c0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00014fec */

void FUN_00014fec(void)

{
  (**(code **)(DAT_00014ffc + 0x1c4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015000 */

void FUN_00015000(void)

{
  (**(code **)(DAT_00015010 + 0x1c8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015014 */

void FUN_00015014(void)

{
  (**(code **)(DAT_00015024 + 0x1cc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015028 */

void FUN_00015028(void)

{
  (**(code **)(DAT_00015038 + 0x1d0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001503c */

void FUN_0001503c(void)

{
  (**(code **)(DAT_0001504c + 0x1d4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015050 */

void FUN_00015050(void)

{
  (**(code **)(DAT_00015060 + 0x1d8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015064 */

void FUN_00015064(void)

{
  (**(code **)(DAT_00015074 + 0x1dc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015078 */

void FUN_00015078(void)

{
  (**(code **)(DAT_00015088 + 0x1e0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 0001508c */

void FUN_0001508c(void)

{
  (**(code **)(DAT_0001509c + 0x1e4))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000150a0 */

void FUN_000150a0(void)

{
  (**(code **)(DAT_000150b0 + 0x1e8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000150b4 */

void FUN_000150b4(void)

{
  (**(code **)(DAT_000150c4 + 0x1ec))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000150c8 */

void FUN_000150c8(void)

{
  (**(code **)(DAT_000150d8 + 0x1f0))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000150dc */

void FUN_000150dc(void)

{
  (**(code **)(DAT_000150ec + 500))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 000150f0 */

void FUN_000150f0(void)

{
  (**(code **)(DAT_00015100 + 0x1f8))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015104 */

void FUN_00015104(void)

{
  (**(code **)(DAT_00015114 + 0x1fc))();
  DataSynchronizationBarrier(0xf);
  return;
}



/* 00015118 */

void FUN_00015118(void)

{
  undefined2 local_18;
  undefined2 local_16;
  
  GPIO_StructInit(&local_18);
  local_18 = 0;
  local_16 = 2;
  GPIO_Init(1,0x4000,&local_18);
  GPIO_Init(0,0x100,&local_18);
  GPIO_Init(1,0x8000,&local_18);
  GPIO_Init(2,0x1000,&local_18);
  GPIO_Init(2,0xe000,&local_18);
  GPIO_SetPins(1,0x4000);
  GPIO_SetPins(0,0x100);
  GPIO_SetPins(1,0x8000);
  GPIO_SetPins(2,0x1000);
  return;
}



/* 00015194 */

int handle_usb_frame(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = check_packet_bcc(param_1);
  if (iVar1 == 0) {
    dispatch_firmware_command();
  }
  else {
    *DAT_000151bc = 0;
    FUN_0000e4b0(s_err__d_000151c0,iVar1);
  }
  return iVar1;
}



/* 000151cc */

void FUN_000151cc(undefined4 *param_1)

{
  FUN_0000e87c(DAT_000151e8,0x464);
  param_1[1] = 0;
  param_1[2] = 0;
  *param_1 = DAT_000151e8;
  return;
}



/* 000151ec */

undefined4 FUN_000151ec(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 local_18;
  
  local_18 = param_4;
  EFM_ReadByte(param_1,&local_18,4);
  if (local_18 != 0) {
    for (uVar2 = param_1 + 4; uVar2 < param_1 + 0x1ffcU; uVar2 = uVar2 + iVar1 + 4) {
      iVar1 = FUN_00012728(&local_18,uVar2,4);
      if (iVar1 == 0) {
        return 0;
      }
      iVar1 = FUN_00016e54(local_18._2_1_);
    }
    EFM_ProgramWord(param_1,0);
  }
  return 1;
}



/* 00015258 FUN_00015258: 
Low-level Error: Overlapping input varnodes */

/* 000153c8 */

void FUN_000153c8(float param_1,float param_2,float param_3,undefined2 param_4,undefined2 param_5)

{
  undefined auStack_40 [20];
  undefined4 local_2c;
  undefined4 uStack_28;
  
  param_1 = param_1 / DAT_000154c0;
  local_2c = DAT_000154c4;
  uStack_28 = DAT_000154c8;
  if ((param_1 == param_2 || param_1 < param_2 != (NAN(param_1) || NAN(param_2))) ||
     (10.0 <= param_1)) {
    if (param_3 <= param_1) {
      if (param_1 < 10.0 == NAN(param_1)) {
        FUN_000163d4(param_4,param_5,&local_2c,0,0xf800,0x10);
      }
      else {
        FUN_000204b0(param_1);
        FUN_0000e4c8(auStack_40,0x14,&DAT_000154cc);
        FUN_000163d4(param_4,param_5,auStack_40,0,0x2ee8,0x10);
      }
    }
    else {
      FUN_000204b0(param_1);
      FUN_0000e4c8(auStack_40,0x14,&DAT_000154cc);
      FUN_000163d4(param_4,param_5,auStack_40,0,0xf800,0x10);
    }
  }
  else {
    FUN_000163d4(param_4,param_5,&local_2c,0,0x2ee8,0x10);
  }
  return;
}



/* 000154d4 */

void FUN_000154d4(float param_1,float param_2,float param_3,undefined2 param_4,undefined2 param_5)

{
  undefined auStack_40 [20];
  undefined4 local_2c;
  undefined4 uStack_28;
  
  param_1 = param_1 / DAT_000155cc;
  local_2c = DAT_000155d0;
  uStack_28 = DAT_000155d4;
  if ((param_1 == param_2 || param_1 < param_2 != (NAN(param_1) || NAN(param_2))) ||
     (10.0 <= param_1)) {
    if (param_3 <= param_1) {
      if (param_1 < 10.0 == NAN(param_1)) {
        FUN_000163d4(param_4,param_5,&local_2c,0,0xf800,0x10);
      }
      else {
        FUN_000204b0(param_1);
        FUN_0000e4c8(auStack_40,0x14,&DAT_000155d8);
        FUN_000163d4(param_4,param_5,auStack_40,0,0x2ee8,0x10);
      }
    }
    else {
      FUN_000204b0(param_1);
      FUN_0000e4c8(auStack_40,0x14,&DAT_000155d8);
      FUN_000163d4(param_4,param_5,auStack_40,0,0xf800,0x10);
    }
  }
  else {
    FUN_000163d4(param_4,param_5,&local_2c,0,0xf800,0x10);
  }
  return;
}



/* 000155e0 */

void FUN_000155e0(float param_1,float param_2,float param_3,undefined2 param_4,undefined2 param_5)

{
  undefined auStack_48 [20];
  undefined4 local_34;
  undefined4 uStack_30;
  undefined4 local_2c;
  undefined4 uStack_28;
  
  param_1 = param_1 / DAT_000156d0;
  local_2c = DAT_000156d4;
  uStack_28 = DAT_000156d8;
  local_34 = DAT_000156dc;
  uStack_30 = DAT_000156e0;
  if (param_1 < 10.0 == NAN(param_1)) {
    FUN_000163d4(param_4,param_5,&local_2c,0,0xf800,0x10);
  }
  else if ((param_1 == param_2 || param_1 < param_2 != (NAN(param_1) || NAN(param_2))) ||
          (10.0 <= param_1)) {
    if ((param_1 < param_3 != (NAN(param_1) || NAN(param_3))) || (param_2 < param_1)) {
      FUN_000163d4(param_4,param_5,&local_34,0,0xf800,0x10);
    }
    else {
      FUN_000204b0(param_1);
      FUN_0000e4c8(auStack_48,0x14,&DAT_000156e4);
      FUN_000163d4(param_4,param_5,auStack_48,0,0x2ee8,0x10);
    }
  }
  else {
    FUN_000163d4(param_4,param_5,&local_2c,0,0x2ee8,0x10);
  }
  return;
}



/* 000156ec */

void FUN_000156ec(void)

{
  if (*(byte *)(DAT_00015738 + 1) < 4) {
    if (*(char *)(DAT_00015738 + 0x1c) == '\x02') {
      if ((*(byte *)(DAT_00015738 + 1) < 2) || (*(char *)(DAT_00015738 + 1) == '\x03')) {
        set_lcd_rotation(0);
      }
      else if (*(char *)(DAT_00015738 + 1) == '\x02') {
        set_lcd_rotation(1);
      }
    }
    else {
      set_lcd_rotation(*(undefined *)(DAT_00015738 + 0x1c));
    }
  }
  else {
    set_lcd_rotation(0);
  }
  return;
}



/* 0001573c */

void init_button_gpio(void)

{
  undefined2 local_18;
  undefined2 local_16;
  undefined2 local_e;
  
  GPIO_StructInit(&local_18);
  local_18 = 1;
  local_16 = 0;
  local_e = 0x40;
  GPIO_Init(0,3,&local_18);
  GPIO_Init(1,0x401,&local_18);
  return;
}



/* 00015774 */

undefined4 read_button_event(void)

{
  ushort uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = GPIO_ReadInputPins(0,1);
  if (iVar2 == 0) {
    iVar2 = GPIO_ReadInputPins(0,1);
    if (iVar2 == 0) {
      while (iVar2 = GPIO_ReadInputPins(0,1), iVar2 == 0) {
        uVar1 = uVar1 + 1;
        DDL_DelayMS(10);
        if (0x50 < uVar1) {
          return 2;
        }
      }
      if (3 < uVar1) {
        return 1;
      }
    }
  }
  else {
    iVar2 = GPIO_ReadInputPins(0,2);
    if (iVar2 == 0) {
      iVar2 = GPIO_ReadInputPins(0,2);
      if (iVar2 == 0) {
        while (iVar2 = GPIO_ReadInputPins(0,2), iVar2 == 0) {
          if (*DAT_00015864 == '\x01') {
            return 0;
          }
          uVar1 = uVar1 + 1;
          DDL_DelayMS(10);
          if (0x50 < uVar1) {
            *DAT_00015864 = '\x01';
            return 3;
          }
        }
        if (3 < uVar1) {
          return 3;
        }
      }
    }
    else {
      iVar2 = GPIO_ReadInputPins(1);
      if (iVar2 == 0) {
        iVar2 = GPIO_ReadInputPins(1);
        if (iVar2 == 0) {
          while (iVar2 = GPIO_ReadInputPins(1), iVar2 == 0) {
            if (*DAT_00015864 == '\x01') {
              return 0;
            }
            uVar1 = uVar1 + 1;
            DDL_DelayMS(10);
            if (0x50 < uVar1) {
              *DAT_00015864 = '\x01';
              return 4;
            }
          }
          if (3 < uVar1) {
            return 4;
          }
        }
      }
      else {
        *DAT_00015864 = '\0';
      }
    }
  }
  *DAT_00015864 = '\0';
  return 0;
}



/* 00015868 */

void init_lcd_gpio_and_panel(void)

{
  undefined2 local_18;
  undefined2 local_16;
  
  GPIO_StructInit(&local_18);
  local_18 = 0;
  local_16 = 2;
  GPIO_Init(5,4,&local_18);
  GPIO_Init(1,0x300,&local_18);
  init_lcd_panel();
  return;
}



/* 0001589c */

void FUN_0001589c(undefined4 param_1,int param_2,undefined4 param_3,int param_4)

{
  if (*DAT_00015918 == '\0') {
    lcd_command(0x2a);
    lcd_data16(param_1);
    lcd_data16(param_3);
    lcd_command(0x2b);
    lcd_data16(param_2);
    lcd_data16(param_4);
    lcd_command(0x2c);
  }
  else if (*DAT_00015918 == '\x01') {
    lcd_command(0x2a);
    lcd_data16(param_1);
    lcd_data16(param_3);
    lcd_command(0x2b);
    lcd_data16(param_2 + 0x24U & 0xffff);
    lcd_data16(param_4 + 0x24U & 0xffff);
    lcd_command(0x2c);
  }
  return;
}



/* 0001591c */

void FUN_0001591c(undefined4 param_1)

{
  FUN_00015fde(0,0,*DAT_00015938,*DAT_00015934,param_1);
  return;
}



/* 0001593c */

void init_lcd_panel(void)

{
  GPIO_SetPins(1,0x200);
  DDL_DelayMS(10);
  GPIO_ResetPins(1,0x200);
  DDL_DelayMS(200);
  GPIO_SetPins(1,0x200);
  DDL_DelayMS(0x78);
  lcd_command(0xfd);
  lcd_data8(6);
  lcd_data8(8);
  lcd_command(0x38);
  lcd_data8(1);
  lcd_command(0x61);
  lcd_data8(7);
  lcd_data8(4);
  lcd_command(0x62);
  lcd_data8(0);
  lcd_data8(0x44);
  lcd_data8(0x45);
  lcd_command(99);
  lcd_data8(0x41);
  lcd_data8(7);
  lcd_data8(0x12);
  lcd_data8(0x12);
  lcd_command(100);
  lcd_data8(0x37);
  lcd_command(0x65);
  lcd_data8(9);
  lcd_data8(0x10);
  lcd_data8(0x21);
  lcd_command(0x66);
  lcd_data8(9);
  lcd_data8(0x10);
  lcd_data8(0x21);
  lcd_command(0x67);
  lcd_data8(0x20);
  lcd_data8(0x40);
  lcd_command(0x68);
  lcd_data8(0x90);
  lcd_data8(0x4c);
  lcd_data8(0x7c);
  lcd_data8(0x66);
  lcd_command(0xb1);
  lcd_data8(0xf);
  lcd_data8(2);
  lcd_data8(1);
  lcd_command(0xb4);
  lcd_data8(1);
  lcd_command(0xb5);
  lcd_data8(2);
  lcd_data8(2);
  lcd_data8(10);
  lcd_data8(0x14);
  lcd_command(0xb6);
  lcd_data8(4);
  lcd_data8(1);
  lcd_data8(0x9f);
  lcd_data8(0);
  lcd_data8(2);
  lcd_command(0xdf);
  lcd_data8(0x11);
  lcd_command(0xe2);
  lcd_data8(0x22);
  lcd_data8(0x22);
  lcd_data8(0x21);
  lcd_data8(0x35);
  lcd_data8(0x36);
  lcd_data8(0x3f);
  lcd_command(0xe5);
  lcd_data8(0x3f);
  lcd_data8(0x35);
  lcd_data8(0x34);
  lcd_data8(0x21);
  lcd_data8(0x22);
  lcd_data8(0x22);
  lcd_command(0xe1);
  lcd_data8(0x35);
  lcd_data8(0x75);
  lcd_command(0xe4);
  lcd_data8(0x74);
  lcd_data8(0x35);
  lcd_command(0xe0);
  lcd_data8(6);
  lcd_data8(5);
  lcd_data8(0xb);
  lcd_data8(0x12);
  lcd_data8(0x10);
  lcd_data8(0x10);
  lcd_data8(0x10);
  lcd_data8(0x15);
  lcd_command(0xe3);
  lcd_data8(0x15);
  lcd_data8(0x10);
  lcd_data8(0x11);
  lcd_data8(0xe);
  lcd_data8(0x12);
  lcd_data8(0xd);
  lcd_data8(6);
  lcd_data8(6);
  lcd_command(0xe6);
  lcd_data8(0);
  lcd_data8(0xff);
  lcd_command(0xe7);
  lcd_data8(1);
  lcd_data8(4);
  lcd_data8(3);
  lcd_data8(3);
  lcd_data8(0);
  lcd_data8(0x12);
  lcd_command(0xe8);
  lcd_data8(0);
  lcd_data8(0x70);
  lcd_data8(0);
  lcd_command(0xec);
  lcd_data8(0x52);
  lcd_command(0xf1);
  lcd_data8(1);
  lcd_data8(1);
  lcd_data8(2);
  lcd_command(0xf6);
  lcd_data8(9);
  lcd_data8(0x10);
  lcd_data8(0);
  lcd_data8(0);
  lcd_command(0xfd);
  lcd_data8(0xfa);
  lcd_data8(0xfc);
  lcd_command(0x3a);
  lcd_data8(5);
  lcd_command(0x35);
  lcd_data8(1);
  lcd_command(0x36);
  set_lcd_rotation(0);
  lcd_command(0x21);
  lcd_command(0x11);
  DDL_DelayMS(200);
  FUN_0001591c(0);
  lcd_command(0x29);
  DDL_DelayMS(10);
  GPIO_SetPins(5,4);
  return;
}



/* 00015c90 */

void set_lcd_rotation(int param_1)

{
  lcd_command(0x36);
  if (param_1 == 0) {
    lcd_data8(8);
    *DAT_00015cd8 = 0xf0;
    *DAT_00015cdc = 0x11c;
  }
  else if (param_1 == 1) {
    lcd_data8(200);
    *DAT_00015cd8 = 0xf0;
    *DAT_00015cdc = 0x11c;
  }
  *DAT_00015ce0 = (char)param_1;
  lcd_command(0x21);
  return;
}



/* 00015ce4 */

void FUN_00015ce4(uint param_1,uint param_2,int param_3,int param_4,undefined4 param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint local_44;
  uint local_40;
  int local_3c;
  uint local_38;
  
  local_3c = 0;
  iVar4 = 0;
  param_3 = param_3 - param_1;
  param_4 = param_4 - param_2;
  if (param_3 < 1) {
    if (param_3 == 0) {
      iVar2 = 0;
    }
    else {
      iVar2 = -1;
      param_3 = -param_3;
    }
  }
  else {
    iVar2 = 1;
  }
  if (param_4 < 1) {
    if (param_4 == 0) {
      iVar3 = 0;
    }
    else {
      iVar3 = -1;
      param_4 = -param_4;
    }
  }
  else {
    iVar3 = 1;
  }
  iVar1 = param_4;
  if (param_4 < param_3) {
    iVar1 = param_3;
  }
  local_44 = param_2;
  local_40 = param_1;
  for (local_38 = 0; (int)local_38 < iVar1 + 1; local_38 = local_38 + 1 & 0xffff) {
    FUN_00015d90(local_40 & 0xffff,local_44 & 0xffff,param_5);
    local_3c = local_3c + param_3;
    iVar4 = iVar4 + param_4;
    if (iVar1 < local_3c) {
      local_3c = local_3c - iVar1;
      local_40 = local_40 + iVar2;
    }
    if (iVar1 < iVar4) {
      iVar4 = iVar4 - iVar1;
      local_44 = local_44 + iVar3;
    }
  }
  return;
}



/* 00015d90 */

void FUN_00015d90(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  FUN_0001589c(param_1,param_2,param_1,param_2);
  lcd_data16(param_3);
  return;
}



/* 00015dac */

void FUN_00015dac(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  FUN_00015ce4(param_1,param_2,param_3,param_2,param_5);
  FUN_00015ce4(param_1,param_2,param_1,param_4,param_5);
  FUN_00015ce4(param_1,param_4,param_3,param_4,param_5);
  FUN_00015ce4(param_3,param_2,param_3,param_4,param_5);
  return;
}



/* 00015df6 */

void FUN_00015df6(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  FUN_00015ce4(param_1,param_2,param_3,param_2,param_5);
  FUN_00015ce4(param_1,param_2,param_1,param_4,param_5);
  FUN_00015ce4(param_1,param_4,param_3,param_4,param_5);
  FUN_00015ce4(param_3,param_2,param_3,param_4,param_5);
  return;
}



/* 00015e40 */

void FUN_00015e40(undefined4 param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar1 = 0;
  iVar2 = param_4 * -2 + 3;
  uVar4 = param_1;
  uVar5 = param_3;
  iVar6 = param_4;
  if (param_5 == 0) {
    for (; iVar1 <= param_4; iVar1 = iVar1 + 1) {
      FUN_0001d3a8(param_1,param_2,iVar1,param_4,param_3,uVar4,param_2,uVar5,iVar6);
      if (iVar2 < 0) {
        iVar2 = iVar1 * 4 + iVar2 + 6;
      }
      else {
        iVar2 = (iVar1 - param_4) * 4 + iVar2 + 10;
        param_4 = param_4 + -1;
      }
    }
  }
  else {
    for (; iVar3 = iVar1, iVar1 <= param_4; iVar1 = iVar1 + 1) {
      for (; iVar3 <= param_4; iVar3 = iVar3 + 1) {
        FUN_0001d3a8(param_1,param_2,iVar1,iVar3,param_3,uVar4,param_2,uVar5,iVar6);
      }
      if (iVar2 < 0) {
        iVar2 = iVar1 * 4 + iVar2 + 6;
      }
      else {
        iVar2 = (iVar1 - param_4) * 4 + iVar2 + 10;
        param_4 = param_4 + -1;
      }
    }
  }
  return;
}



/* 00015eda */

void FUN_00015eda(int param_1,int param_2,int param_3,int param_4,undefined4 param_5,int param_6)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_6 == 1) {
    for (; (int)uVar1 < param_4; uVar1 = uVar1 + 1 & 0xffff) {
      FUN_00015ce4(param_1 - uVar1 * param_3 & 0xffff,param_2 + uVar1 & 0xffff,
                   uVar1 * param_3 + param_1 & 0xffff,param_2 + uVar1 & 0xffff,param_5);
    }
  }
  else if (param_6 == 2) {
    for (uVar1 = 0; (int)uVar1 < param_4; uVar1 = uVar1 + 1 & 0xffff) {
      FUN_00015ce4(param_1 - uVar1 * param_3 & 0xffff,param_2 - uVar1 & 0xffff,
                   uVar1 * param_3 + param_1 & 0xffff,param_2 - uVar1 & 0xffff,param_5);
    }
  }
  else if (param_6 == 3) {
    for (uVar1 = 0; (int)uVar1 < param_4; uVar1 = uVar1 + 1 & 0xffff) {
      FUN_00015ce4(param_1 + uVar1 & 0xffff,param_2 - uVar1 * param_3 & 0xffff,
                   param_1 + uVar1 & 0xffff,uVar1 * param_3 + param_2 & 0xffff,param_5);
    }
  }
  else if (param_6 == 4) {
    for (uVar1 = 0; (int)uVar1 < param_4; uVar1 = uVar1 + 1 & 0xffff) {
      FUN_00015ce4(param_1 - uVar1 & 0xffff,param_2 - uVar1 * param_3 & 0xffff,
                   param_1 - uVar1 & 0xffff,uVar1 * param_3 + param_2 & 0xffff,param_5);
    }
  }
  return;
}



/* 00015fde */

void FUN_00015fde(uint param_1,uint param_2,int param_3,int param_4,undefined4 param_5)

{
  uint uVar1;
  
  FUN_0001589c(param_1,param_2,param_3 - 1U & 0xffff,param_4 - 1U & 0xffff);
  for (; uVar1 = param_1, (int)param_2 < param_4; param_2 = param_2 + 1 & 0xffff) {
    for (; (int)uVar1 < param_3; uVar1 = uVar1 + 1 & 0xffff) {
      lcd_data16(param_5);
    }
  }
  return;
}



/* 00016028 */

void FUN_00016028(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = param_3 - 0x20U & 0xff;
  if (uVar3 < 0x5f) {
    FUN_0001589c(param_1,param_2,param_1 + 0xbU & 0xffff,param_2 + 0x17U & 0xffff);
    for (uVar2 = 0; uVar2 < 0x30; uVar2 = uVar2 + 1 & 0xff) {
      uVar4 = (uint)*(byte *)(DAT_000160d4 + uVar3 * 0x30 + uVar2);
      if (uVar2 % 2 == 0) {
        for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
          if ((uVar4 & 0x80) == 0) {
            lcd_data16(param_5);
          }
          else {
            lcd_data16(param_4);
          }
          uVar4 = (uVar4 << 0x19) >> 0x18;
        }
      }
      else {
        for (bVar1 = 0; bVar1 < 4; bVar1 = bVar1 + 1) {
          if ((uVar4 & 0x80) == 0) {
            lcd_data16(param_5);
          }
          else {
            lcd_data16(param_4);
          }
          uVar4 = (uVar4 << 0x19) >> 0x18;
        }
      }
    }
  }
  return;
}



/* 000160d8 */

void FUN_000160d8(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = param_3 - 0x20U & 0xff;
  if (uVar3 < 0x5f) {
    FUN_0001589c(param_1,param_2,param_1 + 5U & 0xffff,param_2 + 0xbU & 0xffff,param_4);
    for (uVar4 = 0; uVar4 < 0xc; uVar4 = uVar4 + 1 & 0xff) {
      uVar2 = (uint)*(byte *)(DAT_0001615c + uVar3 * 0xc + uVar4);
      for (bVar1 = 0; bVar1 < 6; bVar1 = bVar1 + 1) {
        if ((uVar2 & 0x80) == 0) {
          lcd_data16(param_5);
        }
        else {
          lcd_data16(param_4);
        }
        uVar2 = (uVar2 << 0x19) >> 0x18;
      }
    }
  }
  return;
}



/* 00016160 */

void FUN_00016160(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = param_3 - 0x20U & 0xff;
  if (uVar3 < 0x5f) {
    FUN_0001589c(param_1,param_2,param_1 + 7U & 0xffff,param_2 + 0xfU & 0xffff,param_4);
    for (uVar4 = 0; uVar4 < 0x10; uVar4 = uVar4 + 1 & 0xff) {
      uVar2 = (uint)*(byte *)(DAT_000161e0 + uVar3 * 0x10 + uVar4);
      for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
        if ((uVar2 & 0x80) == 0) {
          lcd_data16(param_5);
        }
        else {
          lcd_data16(param_4);
        }
        uVar2 = (uVar2 << 0x19) >> 0x18;
      }
    }
  }
  return;
}



/* 000161e4 */

void FUN_000161e4(int param_1,int param_2,char *param_3,undefined4 param_4,undefined4 param_5)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = 0;
  while( true ) {
    if (0x45 < uVar2) {
      return;
    }
    if ((*(char *)(DAT_0001629c + uVar2 * 0x22) == *param_3) &&
       (*(char *)(DAT_0001629c + uVar2 * 0x22 + 1) == param_3[1])) break;
    uVar2 = uVar2 + 1 & 0xffff;
  }
  FUN_0001589c(param_1,param_2,param_1 + 0xfU & 0xffff,param_2 + 0xfU & 0xffff);
  for (uVar3 = 0; uVar3 < 0x20; uVar3 = uVar3 + 1 & 0xff) {
    uVar4 = (uint)*(byte *)(DAT_0001629c + uVar2 * 0x22 + 2 + uVar3);
    for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
      if ((uVar4 & 0x80) == 0) {
        lcd_data16(param_5);
      }
      else {
        lcd_data16(param_4);
      }
      uVar4 = (uVar4 << 0x19) >> 0x18;
    }
  }
  return;
}



/* 000162a0 */

void FUN_000162a0(uint param_1,int param_2,char *param_3,undefined4 param_4,undefined4 param_5)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  do {
    if (*param_3 == '\0') {
      return;
    }
    uVar2 = 0;
    while( true ) {
      if (0x35 < uVar2) goto code_r0x00016360;
      if ((*(char *)(DAT_00016374 + uVar2 * 0x4a) == *param_3) &&
         (*(char *)(DAT_00016374 + uVar2 * 0x4a + 1) == param_3[1])) break;
      uVar2 = uVar2 + 1 & 0xffff;
    }
    FUN_0001589c(param_1,param_2,param_1 + 0x17 & 0xffff,param_2 + 0x17U & 0xffff);
    for (uVar3 = 0; uVar3 < 0x48; uVar3 = uVar3 + 1 & 0xff) {
      uVar4 = (uint)*(byte *)(DAT_00016374 + uVar2 * 0x4a + 2 + uVar3);
      for (bVar1 = 0; bVar1 < 8; bVar1 = bVar1 + 1) {
        if ((uVar4 & 0x80) == 0) {
          lcd_data16(param_5);
        }
        else {
          lcd_data16(param_4);
        }
        uVar4 = (uVar4 << 0x19) >> 0x18;
      }
    }
code_r0x00016360:
    param_3 = param_3 + 2;
    param_1 = param_1 + 0x18 & 0xffff;
  } while( true );
}



/* 00016378 */

void FUN_00016378(int param_1,int param_2,int param_3,int param_4,undefined *param_5)

{
  undefined *puVar1;
  uint uVar2;
  uint uVar3;
  
  FUN_0001589c(param_1,param_2,(param_1 + param_3) - 1U & 0xffff,(param_2 + param_4) - 1U & 0xffff);
  for (uVar2 = 0; (int)uVar2 < param_3; uVar2 = uVar2 + 1 & 0xffff) {
    for (uVar3 = 0; (int)uVar3 < param_4; uVar3 = uVar3 + 1 & 0xffff) {
      puVar1 = param_5 + 1;
      lcd_data8(*param_5);
      param_5 = param_5 + 2;
      lcd_data8(*puVar1);
    }
  }
  return;
}



/* 000163d4 */

void FUN_000163d4(uint param_1,undefined4 param_2,char *param_3,undefined4 param_4,
                 undefined4 param_5,int param_6)

{
  for (; *param_3 != '\0'; param_3 = param_3 + 1) {
    if (param_6 == 0xc) {
      FUN_000160d8(param_1,param_2,*param_3,param_4,param_5);
    }
    else if (param_6 == 0x10) {
      FUN_00016160(param_1,param_2,*param_3,param_4,param_5);
    }
    else if (param_6 == 0x18) {
      FUN_00016028(param_1,param_2,*param_3,param_4,param_5);
    }
    else if (param_6 == 0x30) {
      FUN_00016464(param_1,param_2,*param_3,param_4,param_5);
    }
    else {
      FUN_00016160(param_1,param_2,*param_3,param_4,param_5);
    }
    param_1 = param_1 + param_6 / 2 & 0xffff;
  }
  return;
}



/* 00016464 */

void FUN_00016464(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = param_3 - 0x2eU & 0xff;
  if (uVar2 < 0x5f) {
    FUN_0001589c(param_1,param_2,param_1 + 0x17U & 0xffff,param_2 + 0x2fU & 0xffff);
    for (uVar3 = 0; uVar3 < 0x90; uVar3 = uVar3 + 1 & 0xffff) {
      uVar4 = (uint)*(byte *)(DAT_000164e8 + uVar2 * 0x90 + uVar3);
      for (uVar1 = 0; uVar1 < 8; uVar1 = uVar1 + 1) {
        if ((uVar4 & 0x80) == 0) {
          lcd_data16(param_5);
        }
        else {
          lcd_data16(param_4);
        }
        uVar4 = (uVar4 & 0x7fff) << 1;
      }
    }
  }
  return;
}



/* 000164ec */

void lcd_data16(uint param_1)

{
  lcd_spi_send_byte((int)param_1 >> 8);
  lcd_spi_send_byte(param_1 & 0xff);
  return;
}



/* 000164fe */

void lcd_data8(undefined4 param_1)

{
  lcd_spi_send_byte(param_1);
  return;
}



/* 0001650a */

void lcd_command(undefined4 param_1)

{
  GPIO_ResetPins(1,0x100);
  lcd_spi_send_byte(param_1);
  GPIO_SetPins(1,0x100);
  return;
}



/* 0001652c */

void lcd_spi_send_byte(undefined4 param_1)

{
  undefined4 auStack_8 [2];
  
  auStack_8[0] = param_1;
  FUN_00017736(DAT_00016540,auStack_8,1,0x20000000);
  return;
}



/* 00016544 */

void FUN_00016544(uint param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_000165c0;
  if ((param_1 & 1) != 0) {
    *DAT_000165c0 = 0x123;
    *puVar1 = 0x3210;
  }
  if ((param_1 & 2) != 0) {
    *(undefined4 *)(DAT_000165c8 + 0x10) = DAT_000165c4;
  }
  if ((param_1 & 4) != 0) {
    *DAT_000165cc = 0xa501;
  }
  if ((param_1 & 0x10) != 0) {
    FUN_00016e3c(0xa508);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_00016e3c(0xa503);
  }
  if ((param_1 & 0x80) != 0) {
    *DAT_000165d0 = 0x77;
    DAT_000165d0[2] = 0x77;
  }
  return;
}



/* 000165d4 */

void FUN_000165d4(uint param_1)

{
  if ((param_1 & 1) != 0) {
    *DAT_00016648 = 0;
  }
  if ((param_1 & 2) != 0) {
    *(undefined4 *)(DAT_00016650 + 0x10) = DAT_0001664c;
  }
  if ((param_1 & 4) != 0) {
    *DAT_00016654 = 0xa500;
  }
  if ((param_1 & 0x10) != 0) {
    FUN_00016e20(0xa508);
  }
  if ((param_1 & 0x40) != 0) {
    FUN_00016e20(0xa503);
  }
  if ((param_1 & 0x80) != 0) {
    *DAT_00016658 = 0x76;
    DAT_00016658[2] = 0x76;
  }
  return;
}



/* 0001665c */

void FUN_0001665c(int param_1)

{
  if (param_1 == 1) {
    *DAT_000166a0 = 0;
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    DAT_000166a0[1] = DAT_000166a0[1] + '\x01';
  }
  else if (param_1 == 4) {
    DAT_000166a0[1] = DAT_000166a0[1] + -1;
  }
  return;
}



/* 000166a4 */

undefined4 FUN_000166a4(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  uStack_18 = param_1;
  local_14 = param_2;
  local_10 = param_3;
  local_c = param_4;
  GPIO_SetFunc(2,0x40,0x31);
  GPIO_SetFunc(2,0x80,0x30);
  FCG_Fcg1PeriphClockCmd(0x40,1);
  I2C_DeInit(DAT_000166f4);
  FUN_00014070(&local_14);
  local_14 = 1;
  local_10 = DAT_000166f8;
  local_c = 3;
  uVar1 = I2C_Init(DAT_000166f4,&local_14,&uStack_18);
  I2C_BusWaitCmd(DAT_000166f4,1);
  return uVar1;
}



/* 000166fc */

void FUN_000166fc(int param_1)

{
  byte bVar1;
  code **ppcVar2;
  int iVar3;
  char cVar4;
  undefined8 uVar5;
  
  bVar1 = *(byte *)(DAT_00016800 + 1);
  cVar4 = 2 < *(byte *)(DAT_00016800 + 1);
  iVar3 = param_1;
  if (*(byte *)(DAT_00016800 + 1) == 3) {
    uVar5 = FUN_000204b0(*(undefined4 *)(DAT_00016800 + 0x24));
    FUN_00020270((int)uVar5,(int)((ulonglong)uVar5 >> 0x20),(int)DAT_00016804,
                 (int)((ulonglong)DAT_00016804 >> 0x20));
    if (((cVar4 == '\0') && (param_1 != 2)) && (param_1 != 1)) {
      iVar3 = 0;
      show_remove_fast_charge_cable();
      DDL_DelayMS(1000);
      DDL_DelayMS(1000);
      draw_supply_monitor();
    }
  }
  ppcVar2 = DAT_00016810;
  if (iVar3 != 0) {
    cVar4 = *(char *)(DAT_00016800 + 1);
    *DAT_00016810 = *(code **)(DAT_0001680c + (uint)*(byte *)(DAT_00016800 + 1) * 8 + 4);
    (**ppcVar2)(param_1);
    if ((*(char *)(DAT_00016800 + 1) != cVar4) || (*(char *)(DAT_00016800 + 0x19) == '\0')) {
      if ((*(char *)(DAT_00016800 + 1) == '\0') || (0x21 < *(byte *)(DAT_00016800 + 1))) {
        if ((*(char *)(DAT_00016800 + 1) == '\0') || (0x21 < *(byte *)(DAT_00016800 + 1))) {
          FUN_00018cb8();
        }
      }
      else if (((*(char *)(DAT_00016800 + 1) == '\x02') || (*(char *)(DAT_00016800 + 1) == '\x01'))
              && (iVar3 == 1)) {
        if ((bVar1 < 3) && (bVar1 != 0)) {
          if (*(char *)(DAT_00016800 + 1) == '\x01') {
            FUN_0001d454();
          }
          else if (*(char *)(DAT_00016800 + 1) == '\x02') {
            FUN_0001d454();
          }
        }
      }
      else {
        FUN_000156ec();
        ppcVar2 = DAT_00016818;
        *DAT_00016818 = *(code **)(DAT_00016814 + (uint)*(byte *)(DAT_00016800 + 1) * 8 + 4);
        (**ppcVar2)();
      }
    }
  }
  return;
}



/* 0001681c */

float FUN_0001681c(void)

{
  uint in_fpscr;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  fVar1 = (float)VectorUnsignedToFloat((uint)*DAT_000168bc,(byte)(in_fpscr >> 0x15) & 3);
  fVar2 = (float)VectorUnsignedToFloat((uint)DAT_000168bc[1],(byte)(in_fpscr >> 0x15) & 3);
  fVar3 = (float)VectorUnsignedToFloat((uint)DAT_000168bc[2],(byte)(in_fpscr >> 0x15) & 3);
  if ((DAT_000168bc[-1] & 2) == 0) {
    fVar3 = 1.0;
  }
  fVar4 = DAT_000168b8;
  if (((fVar1 != 0.0) && (fVar2 != 0.0)) && (fVar3 != 0.0)) {
    fVar4 = *DAT_000168c4 + (1.0 / fVar1 - 1.0 / fVar2) * *DAT_000168c0 * fVar3;
  }
  return fVar4;
}



/* 000168c8 */

undefined4 OTS_Init(ushort *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if (param_1 != (ushort *)0x0) {
    if ((*param_1 != 2) && (*param_1 != 0)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ot_0001692c,0x85);
    }
    if ((param_1[1] != 0) && (param_1[1] != 8)) {
      FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_ot_0001692c,0x86);
    }
    FUN_000169a4();
    *DAT_00016950 = *param_1 | param_1[1];
    *DAT_00016954 = *(undefined4 *)(param_1 + 2);
    *DAT_00016958 = *(undefined4 *)(param_1 + 4);
    uVar1 = 0;
  }
  return uVar1;
}



/* 0001695c */

undefined4 FUN_0001695c(undefined4 *param_1,int param_2)

{
  undefined4 uVar1;
  int local_18;
  
  uVar1 = 0xfffffffd;
  if (param_1 != (undefined4 *)0x0) {
    uVar1 = 0xfffffff8;
    *DAT_000169a0 = 1;
    local_18 = param_2;
    do {
      if (local_18 == 0) goto code_r0x00016996;
      local_18 = local_18 + -1;
    } while (*DAT_000169a0 != 0);
    uVar1 = FUN_0001681c();
    *param_1 = uVar1;
    uVar1 = 0;
code_r0x00016996:
    FUN_000169a4();
  }
  return uVar1;
}



/* 000169a4 */

void FUN_000169a4(void)

{
  *DAT_000169ac = 0;
  return;
}



/* 000169b0 */

undefined4 FUN_000169b0(undefined2 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if (param_1 != (undefined2 *)0x0) {
    *param_1 = 2;
    *(undefined4 *)(param_1 + 2) = DAT_000169d4;
    *(undefined4 *)(param_1 + 4) = DAT_000169d4;
    param_1[1] = 8;
    uVar1 = 0;
  }
  return uVar1;
}



/* 000169d8 */

void FUN_000169d8(uint param_1,uint param_2,byte *param_3,undefined4 param_4,undefined4 param_5)

{
  while (*param_3 != 0) {
    if ((*param_3 < 0x20) || (0x7e < *param_3)) {
      FUN_000161e4(param_1,param_2,param_3,param_4,param_5);
      param_1 = param_1 + 0x10;
      param_3 = param_3 + 2;
    }
    else {
      FUN_00016160(param_1,param_2,*param_3,param_4,param_5);
      param_1 = param_1 + 8;
      param_3 = param_3 + 1;
    }
    param_1 = param_1 & 0xffff;
    if (*DAT_00016a48 <= param_1) {
      param_1 = 0;
      param_2 = param_2 + 0x10 & 0xffff;
    }
  }
  return;
}



/* 00016a4c */

void FUN_00016a4c(int param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5,
                 undefined4 param_6)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  uVar1 = FUN_0000e750(param_4);
  if (param_1 < param_2) {
    uVar4 = (param_2 - param_1) + 1U & 0xffff;
    uVar2 = uVar4 / 8;
    if (uVar2 != 0) {
      uVar5 = (uint)uVar1;
      if (uVar2 <= uVar1) {
        uVar5 = uVar2;
      }
      iVar3 = uVar4 + uVar5 * -8;
      FUN_000169d8(((uint)((iVar3 - (iVar3 >> 0x1f)) * 0x8000) >> 0x10) + param_1 & 0xffff,param_3,
                   param_4,param_5,param_6);
    }
  }
  return;
}



/* 00016ab0 */

void FUN_00016ab0(void)

{
  CLK_LrcCmd(1);
  return;
}



/* 00016aba */

void FUN_00016aba(void)

{
  FUN_00016ac8();
  FUN_00016ab0();
  return;
}



/* 00016ac8 */

void FUN_00016ac8(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_10 = param_2;
  local_c = param_3;
  local_8 = param_4;
  FUN_000169b0(&local_10);
  local_10 = local_10 & 0xffff0000;
  local_c = DAT_00016af8;
  local_8 = DAT_00016afc;
  FCG_Fcg3PeriphClockCmd(0x1000);
  OTS_Init(&local_10);
  return;
}



/* 00016b00 */

void PLLxParamCheck(char *param_1)

{
  uint uVar1;
  uint uVar2;
  
  if (((byte)((param_1[4] & 0x1fU) + 1) < 2) || (0x18 < (byte)((param_1[4] & 0x1fU) + 1))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x227);
  }
  if ((((uint)(*(int *)(param_1 + 4) << 0xf) >> 0x17) + 1 < 0x14) ||
     (0x1e0 < ((uint)(*(int *)(param_1 + 4) << 0xf) >> 0x17) + 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x228);
  }
  if ((((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1 < 2) ||
     (0x10 < ((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x229);
  }
  if ((((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1 < 2) ||
     (0x10 < ((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x22a);
  }
  if (((*(uint *)(param_1 + 4) >> 0x1c) + 1 < 2) || (0x10 < (*(uint *)(param_1 + 4) >> 0x1c) + 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x22b);
  }
  uVar2 = DAT_00016d28;
  if (*DAT_00016d24 << 0x18 < 0) {
    uVar2 = *DAT_00016d2c;
  }
  uVar2 = uVar2 / (((byte)param_1[4] & 0x1f) + 1);
  uVar1 = (((uint)(*(int *)(param_1 + 4) << 0xf) >> 0x17) + 1) * uVar2;
  if ((uVar2 < DAT_00016d30) || (DAT_00016d34 < uVar2)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x231);
  }
  if ((uVar1 < DAT_00016d38) || (DAT_00016d38 * 2 <= uVar1 && uVar1 + DAT_00016d38 * -2 != 0)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x232);
  }
  if ((uVar1 / (((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1) < DAT_00016d3c) ||
     (DAT_00016d40 < uVar1 / (((uint)(*(int *)(param_1 + 4) << 8) >> 0x1c) + 1))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x233);
  }
  if ((uVar1 / (((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1) < DAT_00016d3c) ||
     (DAT_00016d40 < uVar1 / (((uint)(*(int *)(param_1 + 4) << 4) >> 0x1c) + 1))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x234);
  }
  if ((uVar1 / ((*(uint *)(param_1 + 4) >> 0x1c) + 1) < DAT_00016d3c) ||
     (DAT_00016d40 < uVar1 / ((*(uint *)(param_1 + 4) >> 0x1c) + 1))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x235);
  }
  if ((*param_1 != '\x01') && (*param_1 != '\0')) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x236);
  }
  if ((*DAT_00016d44 & 1) == 0) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_cl_00016d00,0x237);
  }
  return;
}



/* 00016d48 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 PWC_HighPerformanceToHighSpeed(void)

{
  if ((*_DAT_00016d8c & 2) != 2) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_p_00016d8f + 1,0x47e);
  }
  *(byte *)(_DAT_00016d8c + 2) = *(byte *)(_DAT_00016d8c + 2) & 0xc0 | 0x3f;
  *(undefined *)((int)_DAT_00016d8c + 0x11) = 0x10;
  DDL_DelayUS(0x1e);
  return 0;
}



/* 00016db4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 PWC_HighSpeedToHighPerformance(void)

{
  if ((*_DAT_00016df8 & 2) != 2) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_p_00016dfb + 1,0x467);
  }
  *(byte *)(_DAT_00016df8 + 2) = *(byte *)(_DAT_00016df8 + 2) & 0xc0 | 0xf;
  *(undefined *)((int)_DAT_00016df8 + 0x11) = 0x10;
  DDL_DelayUS(0x1e);
  return 0;
}



/* 00016e20 */

void FUN_00016e20(ushort param_1)

{
  *(ushort *)(DAT_00016e38 + 0x3fe) = *DAT_00016e34 & ~param_1 | 0xa500;
  return;
}



/* 00016e3c */

void FUN_00016e3c(ushort param_1)

{
  *(ushort *)(DAT_00016e50 + 0x3fe) = *DAT_00016e4c | param_1;
  return;
}



/* 00016e54 */

uint FUN_00016e54(uint param_1)

{
  if ((param_1 & 3) != 0) {
    param_1 = param_1 + (4 - (param_1 & 3));
  }
  return param_1;
}



/* 00016e64 */

void FUN_00016e64(void)

{
  undefined4 uVar1;
  char in_CY;
  uint in_fpscr;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  undefined8 uVar7;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  uVar7 = FUN_000204b0(*(undefined4 *)(DAT_00017098 + 0x24));
  FUN_00020270((int)uVar7,(int)((ulonglong)uVar7 >> 0x20),(int)DAT_0001709c,
               (int)((ulonglong)DAT_0001709c >> 0x20));
  fVar2 = DAT_000170b0;
  fVar5 = DAT_000170b0;
  fVar3 = DAT_000170b0;
  fVar6 = DAT_000170b0;
  if (in_CY == '\0') {
    uVar1 = FUN_000130bc(10);
    fVar2 = (float)VectorUnsignedToFloat(uVar1,(byte)(in_fpscr >> 0x15) & 3);
    fVar5 = ((fVar2 * DAT_000170a4) / DAT_000170a8) * DAT_000170ac;
    uVar1 = FUN_000130bc(0xb);
    fVar2 = (float)VectorUnsignedToFloat(uVar1,(byte)(in_fpscr >> 0x15) & 3);
    fVar2 = ((fVar2 * DAT_000170a4) / DAT_000170a8) * DAT_000170ac;
    uVar1 = FUN_000130bc(0xc);
    fVar3 = (float)VectorUnsignedToFloat(uVar1,(byte)(in_fpscr >> 0x15) & 3);
    fVar6 = ((fVar3 * DAT_000170a4) / DAT_000170a8) * DAT_000170ac;
    uVar1 = FUN_000130bc(0xd);
    fVar3 = (float)VectorUnsignedToFloat(uVar1,(byte)(in_fpscr >> 0x15) & 3);
    fVar3 = ((fVar3 * DAT_000170a4) / DAT_000170a8) * DAT_000170ac;
  }
  fVar4 = (float)FUN_000133e4();
  if ((int)fVar4 != 0) {
    FUN_0000e4c8(&local_38,10,&DAT_000170b4,(int)fVar4);
    FUN_000163d4(0x22,0xdb,&local_38,0xffff,0,0x10);
  }
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  FUN_000204b0(fVar5 / DAT_000170ac);
  FUN_0000e4c8(&local_38,10,&DAT_000170b8);
  local_34 = CONCAT31(local_34._1_3_,0x56);
  FUN_000163d4(0x6c,0xda,&local_38,0xffff,0,0x10);
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  FUN_000204b0(fVar2 / DAT_000170ac);
  FUN_0000e4c8(&local_38,10,&DAT_000170b8);
  local_34 = CONCAT31(local_34._1_3_,0x56);
  FUN_000163d4(0xbe,0xc2,&local_38,0xffff,0,0x10);
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  FUN_000204b0(fVar6 / DAT_000170ac);
  FUN_0000e4c8(&local_38,10,&DAT_000170b8);
  local_34 = CONCAT31(local_34._1_3_,0x56);
  FUN_000163d4(0x6c,0xc2,&local_38,0xffff,0,0x10);
  local_38 = 0;
  local_34 = 0;
  local_30 = 0;
  FUN_000204b0(fVar3 / DAT_000170ac);
  FUN_0000e4c8(&local_38,10,&DAT_000170b8);
  local_34 = CONCAT31(local_34._1_3_,0x56);
  FUN_000163d4(0xbe,0xda,&local_38,0xffff,0,0x10);
  return;
}



/* 000170c0 */

void FUN_000170c0(void)

{
  undefined2 local_18;
  undefined2 local_16;
  
  GPIO_StructInit(&local_18);
  local_18 = 1;
  local_16 = 2;
  GPIO_Init(1,2,&local_18);
  GPIO_SetPins(1,2);
  return;
}



/* 000170ec */

void FUN_000170ec(int param_1)

{
  if (param_1 != 1) {
    if (param_1 == 2) {
      FUN_000172bc();
    }
    else if (param_1 == 3) {
      *(char *)(DAT_0001712c + 1) = *(char *)(DAT_0001712c + 1) + '\x01';
      draw_settings_menu();
    }
    else if (param_1 == 4) {
      *(char *)(DAT_0001712c + 1) = *(char *)(DAT_0001712c + 1) + -1;
    }
  }
  return;
}



/* 00017130 */

void show_remove_fast_charge_cable(void)

{
  undefined4 in_r3;
  
  FUN_000156ec();
  FUN_00015fde((int)(*DAT_0001727c - 0x96) / 2 - 10U & 0xffff,
               ((*DAT_00017278 - 0x32) - ((int)(*DAT_00017278 - 0x32) >> 0x1f)) * 0x8000 >> 0x10,
               (int)(*DAT_0001727c - 0x96) / 2 + 0xa0U & 0xffff,
               (int)(*DAT_00017278 - 0x32) / 2 + 0x32U & 0xffff,0xf800,in_r3);
  if (*(char *)(DAT_00017280 + 0x18) == '\0') {
    FUN_00016a4c(((*DAT_0001727c - 0x96) - ((int)(*DAT_0001727c - 0x96) >> 0x1f)) * 0x8000 >> 0x10,
                 (int)(*DAT_0001727c - 0x96) / 2 + 0x96U & 0xffff,
                 (int)(*DAT_00017278 - 0x32) / 2 + 0x11U & 0xffff,&DAT_00017284,0,0xf800);
  }
  else {
    FUN_00016a4c(((*DAT_0001727c - 0x96) - ((int)(*DAT_0001727c - 0x96) >> 0x1f)) * 0x8000 >> 0x10,
                 (int)(*DAT_0001727c - 0x96) / 2 + 0x96U & 0xffff,
                 (int)(*DAT_00017278 - 0x32) / 2 + 10U & 0xffff,s_Please_remove_the_00017294,0,
                 0xf800);
    FUN_00016a4c(((*DAT_0001727c - 0x96) - ((int)(*DAT_0001727c - 0x96) >> 0x1f)) * 0x8000 >> 0x10,
                 (int)(*DAT_0001727c - 0x96) / 2 + 0x96U & 0xffff,
                 (int)(*DAT_00017278 - 0x32) / 2 + 0x1aU & 0xffff,s_fast_charging_cable_000172a8,0,
                 0xf800);
  }
  return;
}



/* 000172bc */

void FUN_000172bc(void)

{
  FUN_000107e4();
  GPIO_ResetPins(1,2);
  return;
}



/* 000172cc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SPI_Cmd(int param_1,int param_2)

{
  if ((((param_1 != DAT_00017344) && (param_1 != DAT_00017348)) && (param_1 != DAT_0001734c)) &&
     (param_1 != _DAT_00017350)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_00017353 + 1,0x24f);
  }
  if ((param_2 != 0) && (param_2 != 1)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_00017353 + 1,0x250);
  }
  if (((*(uint *)(param_1 + 0x14) & 4) != 0) && (param_2 != 0)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_00017353 + 1,0x251);
  }
  if (param_2 == 1) {
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | 0x40;
  }
  else {
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & 0xffffffbf;
  }
  return;
}



/* 00017378 */

void init_lcd_spi3_dma(void)

{
  int iVar1;
  undefined auStack_64 [4];
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined auStack_44 [6];
  undefined2 local_3e;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_8;
  
  GPIO_StructInit(auStack_44);
  local_3e = 0x20;
  GPIO_Init(1,0x20,auStack_44);
  GPIO_Init(1,0x40,auStack_44);
  GPIO_Init(1,0x80,auStack_44);
  GPIO_SetFunc(1,0x20,0x2a);
  GPIO_SetFunc(1,0x40,0x2b);
  GPIO_SetFunc(1,0x80,0x28);
  FCG_Fcg1PeriphClockCmd(0x40000);
  FUN_00017708(&local_30);
  local_30 = 0;
  local_2c = 2;
  local_28 = 8;
  local_20 = 0;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0x400;
  local_10 = 0;
  local_8 = 0;
  SPI_Init(DAT_00017454,&local_30);
  FCG_Fcg0PeriphClockCmd(&DAT_00024000,1);
  FUN_000117ec(auStack_64);
  local_54 = 1;
  local_50 = 1;
  local_58 = 0;
  local_4c = 1;
  local_48 = 0;
  local_60 = DAT_00017458;
  local_5c = DAT_00017454;
  iVar1 = DMA_Init(DAT_0001745c,0,auStack_64);
  if (iVar1 != 0) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  AOS_SetTriggerEventSrc(DAT_00017460,300);
  DMA_Cmd(DAT_0001745c,0);
  SPI_Cmd(DAT_00017454,1);
  return;
}



/* 00017464 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 SPI_Init(int param_1,uint *param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if ((((param_1 != DAT_000176d4) && (param_1 != DAT_000176d8)) && (param_1 != DAT_000176dc)) &&
     (param_1 != _DAT_000176e0)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1df);
  }
  if (param_2 != (uint *)0x0) {
    if ((*param_2 != 0) && (*param_2 != 1)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e2);
    }
    if ((param_2[1] != 0) && (param_2[1] != 2)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e3);
    }
    if ((param_2[2] != 0) && (param_2[2] != 8)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e4);
    }
    if ((param_2[3] != 0) && (param_2[3] != 0x1000)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e5);
    }
    if (((param_2[4] != 0) && (param_2[4] != 0x8000)) && (param_2[4] != 0xc000)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e6);
    }
    if (((param_2[5] != 0) && (param_2[5] != 1)) && ((param_2[5] != 2 && (param_2[5] != 3)))) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e7);
    }
    if (((param_2[6] != 0) && (param_2[6] != 4)) &&
       (((param_2[6] != 8 && (((param_2[6] != 0xc && (param_2[6] != 0x10)) && (param_2[6] != 0x14)))
         ) && ((param_2[6] != 0x18 && (param_2[6] != 0x1c)))))) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e8);
    }
    if ((((((param_2[7] != 0) && (param_2[7] != 0x100)) &&
          ((param_2[7] != 0x200 &&
           (((((param_2[7] != 0x300 && (param_2[7] != 0x400)) && (param_2[7] != 0x500)) &&
             ((param_2[7] != 0x600 && (param_2[7] != 0x700)))) && (param_2[7] != 0x800)))))) &&
         ((param_2[7] != 0x900 && (param_2[7] != 0xa00)))) && (param_2[7] != 0xb00)) &&
       ((((param_2[7] != 0xc00 && (param_2[7] != 0xd00)) && (param_2[7] != 0xe00)) &&
        (param_2[7] != 0xf00)))) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1e9);
    }
    if ((param_2[8] != 0) && (param_2[8] != 0x1000)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1ea);
    }
    if ((param_2[9] != 0) && (param_2[9] != 0x80)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1eb);
    }
    if ((((param_2[10] != 0) && (param_2[10] != 1)) && (param_2[10] != 2)) && (param_2[10] != 3)) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_s_000176e3 + 1,0x1ec);
    }
    if (((param_2[2] != 8) || (param_2[3] != 0x1000)) &&
       (((*param_2 != 1 || (param_2[2] != 0)) || ((param_2[5] != 0 && (param_2[5] != 2)))))) {
      *(uint *)(param_1 + 4) =
           *param_2 | param_2[1] | param_2[2] | param_2[9] | param_2[3] | param_2[4];
      *(uint *)(param_1 + 0xc) = *(uint *)(param_1 + 0xc) & 0xfffffffc | *(byte *)(param_2 + 10) & 3
      ;
      *(uint *)(param_1 + 0x18) = param_2[5] | param_2[6] | param_2[7] | param_2[8];
      uVar1 = 0;
    }
  }
  return uVar1;
}



/* 00017708 */

undefined4 FUN_00017708(undefined4 *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 8;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 8;
    param_1[7] = 0x400;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    uVar1 = 0;
  }
  return uVar1;
}



/* 00017736 */

undefined4 FUN_00017736(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if ((param_2 != 0) && (param_3 != 0)) {
    if ((*(uint *)(param_1 + 4) & 2) == 2) {
      uVar1 = SPI_Tx(param_1,param_2,param_3,param_4,param_4);
    }
    else {
      uVar1 = SPI_TxRx(param_1,param_2,0,param_3,param_4);
    }
  }
  return uVar1;
}



/* 0001777c */

int SPI_Tx(uint *param_1,int param_2,uint param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint local_24;
  
  local_24 = 0;
  iVar2 = 0;
  uVar3 = (param_1[3] & 3) + 1;
  if (param_3 != uVar3 * (param_3 / uVar3)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_sp_0001783c,0x1a5,param_3,param_4,param_3);
  }
  uVar1 = param_1[6];
  do {
    if (param_3 <= local_24) break;
    for (uVar4 = 0; uVar4 < uVar3; uVar4 = uVar4 + 1) {
      if ((uVar1 & 0xf00) < 0x401) {
        *param_1 = (uint)*(byte *)(param_2 + local_24);
      }
      else if ((uVar1 & 0xf00) < 0xc01) {
        *param_1 = (uint)*(ushort *)(param_2 + local_24 * 2);
      }
      else {
        *param_1 = *(uint *)(param_2 + local_24 * 4);
      }
      local_24 = local_24 + 1;
    }
    iVar2 = FUN_000179f8(param_1,0x20,0x20,param_4);
  } while (iVar2 == 0);
  if (((param_1[1] & 8) == 8) && (iVar2 == 0)) {
    iVar2 = FUN_000179f8(param_1,2,0,param_4);
  }
  return iVar2;
}



/* 00017860 */

int SPI_TxRx(uint *param_1,int param_2,int param_3,uint param_4,uint param_5)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint local_38;
  uint local_30;
  uint local_2c;
  uint local_28;
  
  local_28 = 0;
  local_2c = 0;
  local_30 = 0;
  iVar3 = 0;
  uVar2 = (param_1[3] & 3) + 1;
  if (param_4 != uVar2 * (param_4 / uVar2)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_sp_000179d4,0x140);
  }
  uVar1 = param_1[6] & 0xf00;
  do {
    if (param_4 <= local_2c) {
code_r0x000179ae:
      if (((param_1[1] & 8) == 8) && (iVar3 == 0)) {
        iVar3 = FUN_000179f8(param_1,2,0,param_5);
      }
      return iVar3;
    }
    if ((local_28 < param_4) && (iVar3 = FUN_000179f8(param_1,0x20,0x20,0), iVar3 == 0)) {
      if (param_2 == 0) {
        for (local_38 = 0; local_38 < uVar2; local_38 = local_38 + 1) {
          *param_1 = 0xffffffff;
          local_28 = local_28 + 1;
        }
      }
      else {
        for (local_38 = 0; local_38 < uVar2; local_38 = local_38 + 1) {
          if (uVar1 < 0x401) {
            *param_1 = (uint)*(byte *)(param_2 + local_28);
          }
          else if (uVar1 < 0xc01) {
            *param_1 = (uint)*(ushort *)(param_2 + local_28 * 2);
          }
          else {
            *param_1 = *(uint *)(param_2 + local_28 * 4);
          }
          local_28 = local_28 + 1;
        }
      }
    }
    iVar3 = FUN_000179f8(param_1,0x80,0x80,0);
    if (iVar3 == 0) {
      if (param_3 == 0) {
        for (local_38 = 0; local_38 < uVar2; local_38 = local_38 + 1) {
          local_2c = local_2c + 1;
        }
      }
      else {
        for (local_38 = 0; local_38 < uVar2; local_38 = local_38 + 1) {
          uVar4 = *param_1;
          if (uVar1 < 0x401) {
            *(char *)(param_3 + local_2c) = (char)uVar4;
          }
          else if (uVar1 < 0xc01) {
            *(short *)(param_3 + local_2c * 2) = (short)uVar4;
          }
          else {
            *(uint *)(param_3 + local_2c * 4) = uVar4;
          }
          local_2c = local_2c + 1;
        }
      }
    }
    if (param_5 < local_30) {
      iVar3 = -8;
      goto code_r0x000179ae;
    }
    local_30 = local_30 + 1;
  } while( true );
}



/* 000179f8 */

undefined4 FUN_000179f8(int param_1,uint param_2,uint param_3,int param_4)

{
  while( true ) {
    if ((*(uint *)(param_1 + 0x14) & param_2) == param_3) {
      return 0;
    }
    if (param_4 == 0) break;
    param_4 = param_4 + -1;
  }
  return 0xfffffff8;
}



/* 00017a18 */

void SRAM_SetWaitCycle(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  if ((param_1 == 0) || ((param_1 | 0xf) != 0xf)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_sr_00017ad0,0xab);
  }
  if (7 < param_2) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_sr_00017ad0,0xac);
  }
  if (7 < param_3) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_sr_00017ad0,0xad);
  }
  if (*DAT_00017af8 != 0x77) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_sr_00017ad0,0xae);
  }
  for (; param_1 != 0; param_1 = param_1 >> 1) {
    if ((param_1 & 1) != 0) {
      uVar1 = (uVar3 << 0x1b) >> 0x18;
      uVar2 = uVar1 + 4 & 0xff;
      DAT_00017af8[-1] =
           (param_2 << uVar2 | param_3 << uVar1) & (7 << uVar2 | 7 << uVar1) |
           DAT_00017af8[-1] & ~(7 << uVar2 | 7 << uVar1);
    }
    uVar3 = uVar3 + 1 & 0xff;
  }
  return;
}



/* 00017afc */

void FUN_00017afc(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 local_18;
  undefined4 local_14;
  
  iVar1 = DAT_00017b88;
  if (9 < *(uint *)(DAT_00017b88 + 0x34)) {
    *(undefined4 *)(DAT_00017b88 + 0x34) = 0;
    if ((*(char *)(iVar1 + 0x30) == '\x01') && (*(char *)(iVar1 + 1) == '\x03')) {
      uVar2 = VectorFloatToUnsigned(*(float *)(iVar1 + 0x28) * DAT_00017b8c,3);
      uVar3 = VectorFloatToUnsigned(*(float *)(iVar1 + 0x24) * DAT_00017b90,3);
      local_18 = CONCAT13((char)uVar2,
                          CONCAT12((char)((uint)uVar2 >> 8),
                                   CONCAT11((char)((uint)uVar2 >> 0x10),(char)((uint)uVar2 >> 0x18))
                                  ));
      local_14 = CONCAT13((char)uVar3,
                          CONCAT12((char)((uint)uVar3 >> 8),
                                   CONCAT11((char)((uint)uVar3 >> 0x10),(char)((uint)uVar3 >> 0x18))
                                  ));
      FUN_0001d21c(8,&local_18);
    }
  }
  return;
}



/* 00017b94 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 SetSysClockDiv(uint param_1,uint param_2)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  bVar1 = false;
  iVar3 = *_DAT_00017e80;
  iVar4 = _DAT_00017e80[1];
  iVar5 = _DAT_00017e80[2];
  iVar6 = _DAT_00017e80[3];
  if (((((param_2 & 0x7000000) != 0) && ((param_2 & 0x7000000) != 0x1000000)) &&
      ((param_2 & 0x7000000) != 0x2000000)) &&
     ((((param_2 & 0x7000000) != 0x3000000 && ((param_2 & 0x7000000) != 0x4000000)) &&
      (((param_2 & 0x7000000) != 0x5000000 && ((param_2 & 0x7000000) != 0x6000000)))))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2ae);
  }
  if ((((param_2 & 0x70) != 0) && ((param_2 & 0x70) != 0x10)) &&
     (((param_2 & 0x70) != 0x20 &&
      (((((param_2 & 0x70) != 0x30 && ((param_2 & 0x70) != 0x40)) && ((param_2 & 0x70) != 0x50)) &&
       ((param_2 & 0x70) != 0x60)))))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2af);
  }
  if (((((param_2 & 0x70000) != 0) && ((param_2 & 0x70000) != 0x10000)) &&
      (((param_2 & 0x70000) != 0x20000 &&
       (((param_2 & 0x70000) != 0x30000 && ((param_2 & 0x70000) != 0x40000)))))) &&
     (((param_2 & 0x70000) != 0x50000 && ((param_2 & 0x70000) != 0x60000)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2b0);
  }
  if (((((param_2 & 0x700000) != 0) && ((param_2 & 0x700000) != 0x100000)) &&
      ((param_2 & 0x700000) != 0x200000)) &&
     ((((param_2 & 0x700000) != 0x300000 && ((param_2 & 0x700000) != 0x400000)) &&
      (((param_2 & 0x700000) != 0x500000 && ((param_2 & 0x700000) != 0x600000)))))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2b1);
  }
  if (((((param_2 & 7) != 0) && ((param_2 & 7) != 1)) &&
      (((param_2 & 7) != 2 &&
       ((((param_2 & 7) != 3 && ((param_2 & 7) != 4)) && ((param_2 & 7) != 5)))))) &&
     ((param_2 & 7) != 6)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2b2);
  }
  if ((((param_2 & 0x700) != 0) && ((param_2 & 0x700) != 0x100)) &&
     (((((param_2 & 0x700) != 0x200 &&
        (((param_2 & 0x700) != 0x300 && ((param_2 & 0x700) != 0x400)))) &&
       ((param_2 & 0x700) != 0x500)) && ((param_2 & 0x700) != 0x600)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2b3);
  }
  if ((((((param_2 & 0x7000) != 0) && ((param_2 & 0x7000) != 0x1000)) &&
       ((param_2 & 0x7000) != 0x2000)) &&
      (((param_2 & 0x7000) != 0x3000 && ((param_2 & 0x7000) != 0x4000)))) &&
     (((param_2 & 0x7000) != 0x5000 && ((param_2 & 0x7000) != 0x6000)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2b4);
  }
  if ((DAT_00017ea8 & param_1) == 0) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2b5);
  }
  if ((*DAT_00017eac & 1) == 0) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2b6);
  }
  if ((*DAT_00017eb0 & 7) == 5) {
    bVar1 = true;
    if ((_DAT_00017e80[4] & 1U) == 0) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017e83 + 1,0x2bd);
    }
    iVar7 = DAT_00017eb4;
    piVar2 = _DAT_00017e80;
    *_DAT_00017e80 = DAT_00017eb4;
    iVar7 = iVar7 >> 0xb;
    piVar2[1] = iVar7;
    piVar2[2] = iVar7;
    piVar2[3] = iVar7;
    DDL_DelayUS(0x1e);
  }
  *(uint *)(DAT_00017eb0 + -6) = *(uint *)(DAT_00017eb0 + -6) & ~param_1 | param_2 & param_1;
  DDL_DelayUS(0x1e);
  piVar2 = _DAT_00017e80;
  if (bVar1) {
    *_DAT_00017e80 = iVar3;
    piVar2[1] = iVar4;
    piVar2[2] = iVar5;
    piVar2[3] = iVar6;
    DDL_DelayUS(0x1e);
  }
  return CONCAT44(iVar5,iVar6);
}



/* 00017eb8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 SetSysClockSrc(int param_1)

{
  bool bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  bVar1 = false;
  iVar3 = *_DAT_00017f80;
  iVar4 = _DAT_00017f80[1];
  iVar5 = _DAT_00017f80[2];
  iVar6 = _DAT_00017f80[3];
  if (((((param_1 != 0) && (param_1 != 1)) && (param_1 != 2)) && ((param_1 != 3 && (param_1 != 4))))
     && (param_1 != 5)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017f83 + 1,0x244);
  }
  if ((*DAT_00017fa8 & 1) == 0) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017f83 + 1,0x245);
  }
  if (((*DAT_00017fac & 7) == 5) || (param_1 == 5)) {
    bVar1 = true;
    if ((_DAT_00017f80[4] & 1U) == 0) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_c_00017f83 + 1,0x24d);
    }
    iVar7 = DAT_00017fb0;
    piVar2 = _DAT_00017f80;
    *_DAT_00017f80 = DAT_00017fb0;
    iVar7 = iVar7 >> 0xb;
    piVar2[1] = iVar7;
    piVar2[2] = iVar7;
    piVar2[3] = iVar7;
    DDL_DelayUS(0x1e);
  }
  *DAT_00017fac = (byte)param_1;
  DDL_DelayUS(0x1e);
  piVar2 = _DAT_00017f80;
  if (bVar1) {
    *_DAT_00017f80 = iVar3;
    piVar2[1] = iVar4;
    piVar2[2] = iVar5;
    piVar2[3] = iVar6;
    DDL_DelayUS(0x1e);
  }
  return CONCAT44(iVar5,iVar6);
}



/* 00017fb4 */

void FUN_00017fb4(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00017ffc + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_00017ffc + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_00017ffc + 1) = 4;
    draw_settings_menu();
  }
  return;
}



/* 00018000 */

void FUN_00018000(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00018044 + 1) = 0x1e;
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018044 + 1) = *(char *)(DAT_00018044 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018044 + 1) = *(char *)(DAT_00018044 + 1) + -1;
  }
  return;
}



/* 00018048 */

void FUN_00018048(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_000180a0;
  if (param_1 == 1) {
    *(undefined *)(DAT_000180a0 + 0x1a) = 0;
    FUN_00012928(6,iVar1 + 0x1a,1);
    *(undefined *)(DAT_000180a0 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_000180a0 + 1) = *(char *)(DAT_000180a0 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_000180a0 + 1) = *(char *)(DAT_000180a0 + 1) + -1;
  }
  return;
}



/* 000180a4 */

void FUN_000180a4(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_000180f8;
  if (param_1 == 1) {
    *(undefined *)(DAT_000180f8 + 0x1a) = 1;
    FUN_00012928(6,iVar1 + 0x1a,1);
    *(undefined *)(DAT_000180f8 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_000180f8 + 1) = *(char *)(DAT_000180f8 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_000180f8 + 1) = 0x11;
  }
  return;
}



/* 000180fc */

void FUN_000180fc(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00018140 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_00018140 + 1) = 0xd;
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018140 + 1) = *(char *)(DAT_00018140 + 1) + -1;
  }
  return;
}



/* 00018144 */

void FUN_00018144(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_0001819c;
  if (param_1 == 1) {
    *(undefined *)(DAT_0001819c + 0x1a) = 10;
    FUN_00012928(6,iVar1 + 0x1a,1);
    *(undefined *)(DAT_0001819c + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_0001819c + 1) = *(char *)(DAT_0001819c + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_0001819c + 1) = *(char *)(DAT_0001819c + 1) + -1;
  }
  return;
}



/* 000181a0 */

void FUN_000181a0(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_000181f8;
  if (param_1 == 1) {
    *(undefined *)(DAT_000181f8 + 0x1a) = 5;
    FUN_00012928(6,iVar1 + 0x1a,1);
    *(undefined *)(DAT_000181f8 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_000181f8 + 1) = *(char *)(DAT_000181f8 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_000181f8 + 1) = *(char *)(DAT_000181f8 + 1) + -1;
  }
  return;
}



/* 000181fc */

void FUN_000181fc(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00018240 + 1) = 0xd;
    draw_auto_power_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018240 + 1) = *(char *)(DAT_00018240 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_00018240 + 1) = 0xc;
  }
  return;
}



/* 00018244 */

void FUN_00018244(int param_1)

{
  if (param_1 != 1) {
    if (param_1 == 2) {
      FUN_000172bc();
    }
    else if (param_1 == 3) {
      *(char *)(DAT_00018280 + 1) = *(char *)(DAT_00018280 + 1) + '\x01';
    }
    else if (param_1 == 4) {
      *(char *)(DAT_00018280 + 1) = *(char *)(DAT_00018280 + 1) + -1;
    }
  }
  return;
}



/* 00018284 */

void FUN_00018284(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_000182d8;
  if (param_1 == 1) {
    *(undefined *)(DAT_000182d8 + 0x1b) = 1;
    FUN_00012928(7,iVar1 + 0x1b,1);
    *(undefined *)(DAT_000182d8 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_000182d8 + 1) = *(char *)(DAT_000182d8 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_000182d8 + 1) = 0x1a;
  }
  return;
}



/* 000182dc */

void FUN_000182dc(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00018320 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_00018320 + 1) = 0x16;
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018320 + 1) = *(char *)(DAT_00018320 + 1) + -1;
  }
  return;
}



/* 00018324 */

void FUN_00018324(int param_1)

{
  if (param_1 != 1) {
    if (param_1 == 2) {
      FUN_000172bc();
    }
    else if (param_1 == 3) {
      *(char *)(DAT_00018360 + 1) = *(char *)(DAT_00018360 + 1) + '\x01';
    }
    else if (param_1 == 4) {
      *(char *)(DAT_00018360 + 1) = *(char *)(DAT_00018360 + 1) + -1;
    }
  }
  return;
}



/* 00018364 */

void FUN_00018364(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_000183bc;
  if (param_1 == 1) {
    *(undefined *)(DAT_000183bc + 0x1b) = 3;
    FUN_00012928(7,iVar1 + 0x1b,1);
    *(undefined *)(DAT_000183bc + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_000183bc + 1) = *(char *)(DAT_000183bc + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_000183bc + 1) = *(char *)(DAT_000183bc + 1) + -1;
  }
  return;
}



/* 000183c0 */

void FUN_000183c0(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00018408 + 1) = 0x16;
    draw_default_home_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018408 + 1) = *(char *)(DAT_00018408 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018408 + 1) = *(char *)(DAT_00018408 + 1) + -1;
  }
  return;
}



/* 0001840c */

void FUN_0001840c(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00018460;
  if (param_1 == 1) {
    *(undefined *)(DAT_00018460 + 0x18) = 0;
    FUN_00012928(5,iVar1 + 0x18,1);
    *(undefined *)(DAT_00018460 + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018460 + 1) = *(char *)(DAT_00018460 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_00018460 + 1) = 0x1d;
  }
  return;
}



/* 00018464 */

void FUN_00018464(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_000184a8 + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_000184a8 + 1) = 0x1b;
  }
  else if (param_1 == 4) {
    *(char *)(DAT_000184a8 + 1) = *(char *)(DAT_000184a8 + 1) + -1;
  }
  return;
}



/* 000184ac */

void FUN_000184ac(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00018504;
  if (param_1 == 1) {
    *(undefined *)(DAT_00018504 + 0x18) = 1;
    FUN_00012928(5,iVar1 + 0x18,1);
    *(undefined *)(DAT_00018504 + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018504 + 1) = *(char *)(DAT_00018504 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018504 + 1) = *(char *)(DAT_00018504 + 1) + -1;
  }
  return;
}



/* 00018508 */

void FUN_00018508(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00018550 + 1) = 0x1b;
    draw_language_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018550 + 1) = *(char *)(DAT_00018550 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018550 + 1) = *(char *)(DAT_00018550 + 1) + -1;
  }
  return;
}



/* 00018554 */

void FUN_00018554(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_0001859c + 1) = 0x1f;
    draw_factory_reset_dialog();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_0001859c + 1) = *(char *)(DAT_0001859c + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_0001859c + 1) = *(char *)(DAT_0001859c + 1) + -1;
  }
  return;
}



/* 000185a0 */

void FUN_000185a0(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00018624;
  if (param_1 == 1) {
    *(undefined *)(DAT_00018624 + 0x18) = 0;
    *(undefined *)(iVar1 + 0x1b) = 1;
    *(undefined *)(iVar1 + 0x1c) = 2;
    *(undefined *)(iVar1 + 0x1a) = 0;
    FUN_00012928(6,iVar1 + 0x1a,1);
    FUN_00012928(8,DAT_00018624 + 0x1c,1);
    FUN_00012928(7,DAT_00018624 + 0x1b,1);
    FUN_00012928(5,DAT_00018624 + 0x18,1);
    *(undefined *)(DAT_00018624 + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018624 + 1) = *(char *)(DAT_00018624 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_00018624 + 1) = 0x1d;
  }
  return;
}



/* 00018628 */

void FUN_00018628(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_0001866c + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_0001866c + 1) = 0x1b;
  }
  else if (param_1 == 4) {
    *(char *)(DAT_0001866c + 1) = *(char *)(DAT_0001866c + 1) + -1;
  }
  return;
}



/* 00018670 */

void FUN_00018670(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_000186b8 + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_000186b8 + 1) = *(char *)(DAT_000186b8 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_000186b8 + 1) = *(char *)(DAT_000186b8 + 1) + -1;
  }
  return;
}



/* 000186bc */

void FUN_000186bc(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00018718;
  if (param_1 == 1) {
    *(undefined *)(DAT_00018718 + 1) = *(undefined *)(DAT_00018718 + 0x1b);
    if (*(char *)(iVar1 + 1) == '\x01') {
      FUN_0001c1bc();
    }
    else if (*(char *)(DAT_00018718 + 1) == '\x02') {
      draw_lightning_label();
    }
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_00018718 + 1) = 4;
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018718 + 1) = *(char *)(DAT_00018718 + 1) + -1;
  }
  return;
}



/* 0001871c */

void FUN_0001871c(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00018778;
  if (param_1 == 1) {
    *(undefined *)(DAT_00018778 + 0x1c) = 0;
    FUN_00012928(8,iVar1 + 0x1c,1);
    set_lcd_rotation(*(undefined *)(DAT_00018778 + 0x1c));
    *(undefined *)(DAT_00018778 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018778 + 1) = *(char *)(DAT_00018778 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_00018778 + 1) = 0x15;
  }
  return;
}



/* 0001877c */

void FUN_0001877c(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_000187c0 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_000187c0 + 1) = 0x12;
  }
  else if (param_1 == 4) {
    *(char *)(DAT_000187c0 + 1) = *(char *)(DAT_000187c0 + 1) + -1;
  }
  return;
}



/* 000187c4 */

void FUN_000187c4(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_0001881c;
  if (param_1 == 1) {
    *(undefined *)(DAT_0001881c + 0x1c) = 2;
    FUN_00012928(8,iVar1 + 0x1c,1);
    *(undefined *)(DAT_0001881c + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_0001881c + 1) = *(char *)(DAT_0001881c + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_0001881c + 1) = *(char *)(DAT_0001881c + 1) + -1;
  }
  return;
}



/* 00018820 */

void FUN_00018820(int param_1)

{
  int iVar1;
  
  iVar1 = DAT_00018878;
  if (param_1 == 1) {
    *(undefined *)(DAT_00018878 + 0x1c) = 1;
    FUN_00012928(8,iVar1 + 0x1c,1);
    *(undefined *)(DAT_00018878 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018878 + 1) = *(char *)(DAT_00018878 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_00018878 + 1) = *(char *)(DAT_00018878 + 1) + -1;
  }
  return;
}



/* 0001887c */

void FUN_0001887c(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_000188c4 + 1) = 0x12;
    draw_rotation_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_000188c4 + 1) = *(char *)(DAT_000188c4 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(char *)(DAT_000188c4 + 1) = *(char *)(DAT_000188c4 + 1) + -1;
  }
  return;
}



/* 000188c8 */

void FUN_000188c8(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_0001890c + 1) = 4;
    draw_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(undefined *)(DAT_0001890c + 1) = 9;
  }
  else if (param_1 == 4) {
    *(char *)(DAT_0001890c + 1) = *(char *)(DAT_0001890c + 1) + -1;
  }
  return;
}



/* 00018910 */

void FUN_00018910(int param_1)

{
  if (param_1 == 1) {
    *(undefined *)(DAT_00018954 + 1) = 9;
    draw_display_settings_menu();
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    *(char *)(DAT_00018954 + 1) = *(char *)(DAT_00018954 + 1) + '\x01';
  }
  else if (param_1 == 4) {
    *(undefined *)(DAT_00018954 + 1) = 8;
  }
  return;
}



/* 00018958 */

void FUN_00018958(void)

{
  char cVar1;
  int iVar2;
  
  if (*(char *)(DAT_00018cb0 + 2) != '\x01') {
    return;
  }
  *(undefined *)(DAT_00018cb0 + 2) = 0;
  iVar2 = FUN_000130bc(5);
  cVar1 = GPIO_ReadInputPins(0,0x200);
  FUN_00015df6(0xa0,5,0xc2,0x13,0x2ee8);
  FUN_00015fde(0xc2,9,0xc5,0x10,0x2ee8);
  if (cVar1 != '\x01') {
    if (iVar2 < 0x8f5) {
      FUN_00015fde(0xa2,7,0xa9,0x12,0);
      FUN_00015fde(0xaa,7,0xb1,0x12,0);
      FUN_00015fde(0xb2,7,0xb9,0x12,0);
      FUN_00015fde(0xba,7,0xc1,0x12,0);
      if ((*(byte *)(DAT_00018cb0 + 1) < 4) && (*(char *)(DAT_00018cb0 + 0x1d) == '\0')) {
        show_battery_low();
        *(undefined *)(DAT_00018cb0 + 0x1d) = 1;
        FUN_000107e4();
        DDL_DelayMS(1000);
        DDL_DelayMS(1000);
        FUN_000107e4();
        cVar1 = *(char *)(DAT_00018cb0 + 1);
        if (cVar1 == '\x01') {
          FUN_0001c1bc();
        }
        else if (cVar1 == '\x02') {
          draw_lightning_label();
        }
        else if (cVar1 == '\x03') {
          draw_supply_monitor();
        }
      }
      if (0x8ca < iVar2) {
        return;
      }
      FUN_000172bc();
      FUN_00015fde(0xa2,7,0xc1,0x12,0);
      return;
    }
    if ((0x8f4 < iVar2) && (iVar2 < 0x964)) {
      *(undefined *)(DAT_00018cb0 + 0x1d) = 0;
      FUN_00015fde(0xa2,7,0xa9,0x12,0x2ee8);
      FUN_00015fde(0xaa,7,0xb1,0x12,0);
      FUN_00015fde(0xb2,7,0xb9,0x12,0);
      FUN_00015fde(0xba,7,0xc1,0x12,0);
      return;
    }
    if ((0x963 < iVar2) && (iVar2 < 0x9c5)) {
      *(undefined *)(DAT_00018cb0 + 0x1d) = 0;
      FUN_00015fde(0xa2,7,0xa9,0x12,0x2ee8);
      FUN_00015fde(0xaa,7,0xb1,0x12,0x2ee8);
      FUN_00015fde(0xb2,7,0xb9,0x12,0);
      FUN_00015fde(0xba,7,0xc1,0x12,0);
      return;
    }
    if ((0x9c4 < iVar2) && (iVar2 < 0xa25)) {
      *(undefined *)(DAT_00018cb0 + 0x1d) = 0;
      FUN_00015fde(0xa2,7,0xa9,0x12,0x2ee8);
      FUN_00015fde(0xaa,7,0xb1,0x12,0x2ee8);
      FUN_00015fde(0xb2,7,0xb9,0x12,0x2ee8);
      FUN_00015fde(0xba,7,0xc1,0x12,0);
      return;
    }
    *(undefined *)(DAT_00018cb0 + 0x1d) = 0;
    FUN_00015fde(0xa2,7,0xa9,0x12,0x2ee8);
    FUN_00015fde(0xaa,7,0xb1,0x12,0x2ee8);
    FUN_00015fde(0xb2,7,0xb9,0x12,0x2ee8);
    FUN_00015fde(0xba,7,0xc1,0x12,0x2ee8);
    return;
  }
  *(undefined *)(DAT_00018cb0 + 0x1d) = 0;
  if (0xa25 < iVar2 + -0x14) {
    FUN_00015fde(0xa2,7,0xa9,0x12,0x2ee8);
    FUN_00015fde(0xaa,7,0xb1,0x12,0x2ee8);
    FUN_00015fde(0xb2,7,0xb9,0x12,0x2ee8);
    FUN_00015fde(0xba,7,0xc1,0x12,0x2ee8);
    return;
  }
  iVar2 = *DAT_00018cb4;
  if (iVar2 != 1) {
    if (iVar2 != 2) {
      if (iVar2 != 3) {
        if (iVar2 != 4) {
          FUN_00015fde(0xa2,7,0xc1,0x12,0);
          *DAT_00018cb4 = 0;
          goto code_r0x00018a80;
        }
        FUN_00015fde(0xba,7,0xc1,0x12,0x2ee8);
      }
      FUN_00015fde(0xb2,7,0xb9,0x12,0x2ee8);
    }
    FUN_00015fde(0xaa,7,0xb1,0x12,0x2ee8);
  }
  FUN_00015fde(0xa2,7,0xa9,0x12,0x2ee8);
code_r0x00018a80:
  *DAT_00018cb4 = *DAT_00018cb4 + 1;
  return;
}



/* 00018cb8 */

void FUN_00018cb8(void)

{
  int iVar1;
  code **ppcVar2;
  
  iVar1 = DAT_00018cf4;
  *(undefined *)(DAT_00018cf4 + 1) = *(undefined *)(DAT_00018cf4 + 0x1b);
  if ((0x21 < *(byte *)(iVar1 + 1)) || (*(char *)(iVar1 + 1) == '\0')) {
    *(undefined *)(DAT_00018cf4 + 1) = 1;
  }
  FUN_000156ec();
  ppcVar2 = DAT_00018cfc;
  *DAT_00018cfc = *(code **)(DAT_00018cf8 + (uint)*(byte *)(DAT_00018cf4 + 1) * 8 + 4);
  (**ppcVar2)();
  return;
}



/* 00018d00 */

void draw_splash_screen(void)

{
  undefined4 in_r3;
  
  *(undefined4 *)(DAT_00018d80 + 8) = 0;
  FUN_000156ec();
  FUN_00015fde(0,0,0xf0,0x11c,0,in_r3);
  FUN_00016378(0x41,0x1e,0x6f,0x6a,DAT_00018d84);
  FUN_00016a4c(0,0xf0,0xa0,&LAB_00018d88,0xf800,0);
  FUN_00016a4c(0,0xf0,0xbe,s_Tail_plug_detection_fast_00018da0,0xf800,0);
  FUN_00016a4c(0,0xf0,0xd2,s_charging_current_analyzer_00018dbc,0xf800,0);
  FUN_00016a4c(0,0xf0,0xe6,&DAT_00018dd8,0xf800,0);
  return;
}



/* 00018de0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void draw_lightning_label(void)

{
  int iVar1;
  uint uVar2;
  undefined4 local_1c;
  undefined4 uStack_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = s_Lightning_00018ee8._4_4_;
  uStack_c = ram0x00018ef0;
  local_14 = s_Lightning_00018ee8._0_4_;
  local_1c = DAT_00018ef4;
  uStack_18 = DAT_00018ef8;
  GPIO_ResetPins(2,0x20);
  GPIO_ResetPins(2,0x200);
  GPIO_ResetPins(1,4);
  FUN_0000f9fc();
  iVar1 = DAT_00018efc;
  *(undefined *)(DAT_00018efc + 1) = 2;
  *(undefined4 *)(iVar1 + 8) = 0;
  FUN_000156ec();
  FUN_00015fde(0,0,0xf0,0x11c,0);
  FUN_00016378(0x55,0x1e,0x46,0xe6,DAT_00018f00);
  FUN_00015fde(0x9b,0x3c,0xd0,0xe9,0x1107);
  FUN_000163d4(0x28,5,&local_14,0x2dab,0,0x10);
  FUN_000163d4(0x78,5,&local_1c,0x2dab,0,0x10);
  for (uVar2 = 0; uVar2 < 8; uVar2 = uVar2 + 1 & 0xff) {
    FUN_000163d4(0x32,uVar2 * 0x11 + 0x50,*(undefined4 *)(DAT_00018f04 + uVar2 * 8 + 4),0xffff,0,
                 0x10);
  }
  FUN_000161e4(0x5a,0x107,&DAT_00018f08,0x2ee8,0);
  FUN_00016a4c(0,*DAT_00018f14,0x107,&DAT_00018f0c,0x2ee8,0);
  return;
}



/* 00018f18 */

void FUN_00018f18(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_00019040;
  uStack_c = DAT_00019044;
  uVar1 = *DAT_00019048;
  uVar2 = DAT_00019048[1];
  uVar3 = DAT_00019048[2];
  FUN_000163d4(uVar1 & 0xffff,uVar2 & 0xffff,&local_10,0,0x2ee8,0x10);
  FUN_000154d4(DAT_0001904c[5],DAT_00019054,DAT_00019050,uVar1,uVar3 + uVar2);
  FUN_000154d4(DAT_0001904c[4],DAT_00019054,DAT_00019050,uVar1,uVar3 * 2 + uVar2);
  FUN_000153c8(DAT_0001904c[3],DAT_00019054,DAT_00019050,uVar1,uVar3 * 3 + uVar2);
  FUN_000155e0(DAT_0001904c[2],DAT_00019054,DAT_00019058,uVar1,uVar3 * 4 + uVar2);
  FUN_000154d4(DAT_0001904c[1],DAT_00019054,DAT_00019050,uVar1,uVar3 * 5 + uVar2);
  FUN_000154d4(*DAT_0001904c,DAT_00019054,DAT_00019050,uVar1,uVar3 * 6 + uVar2);
  FUN_000153c8(DAT_0001904c[6],DAT_00019054,DAT_00019050,uVar1,uVar3 * 7 + uVar2);
  return;
}



/* 0001905c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void draw_supply_monitor(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  undefined8 in_stack_ffffffb8;
  undefined4 uVar5;
  undefined auStack_30 [8];
  undefined4 local_28;
  undefined4 uStack_24;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 local_8;
  
  local_8 = DAT_0001945c;
  uVar5 = (undefined4)((ulonglong)in_stack_ffffffb8 >> 0x20);
  FUN_00015fde(0,0,0xf0,0x11c,0);
  local_14 = DAT_00019464;
  uStack_10 = DAT_00019468;
  local_18 = DAT_00019460;
  local_c = DAT_0001946c;
  local_20._0_1_ = s______N_A______00019470[8];
  local_20._1_1_ = s______N_A______00019470[9];
  local_20._2_1_ = s______N_A______00019470[10];
  local_20._3_1_ = s______N_A______00019470[11];
  uStack_1c = ram0x0001947c;
  local_28._0_1_ = s______N_A______00019470[0];
  local_28._1_1_ = s______N_A______00019470[1];
  local_28._2_1_ = s______N_A______00019470[2];
  local_28._3_1_ = s______N_A______00019470[3];
  uStack_24._0_1_ = s______N_A______00019470[4];
  uStack_24._1_1_ = s______N_A______00019470[5];
  uStack_24._2_1_ = s______N_A______00019470[6];
  uStack_24._3_1_ = s______N_A______00019470[7];
  GPIO_SetPins(2,0x20);
  GPIO_SetPins(2,0x200);
  GPIO_SetPins(1,4);
  *(undefined *)(DAT_00019480 + 1) = 3;
  FUN_000156ec();
  uVar4 = local_8 >> 8 & 0xff;
  FUN_00015fde(local_8 & 0xff,uVar4,(uint)*DAT_00019484 - (local_8 & 0xff) & 0xffff,
               (local_8 >> 0x10 & 0xff) + uVar4,0xc9e,uVar5,local_8 & 0xff);
  FUN_00015fde(local_8 & 0xff,(uint)local_8._3_1_ + (uint)local_8._1_1_ + (uint)local_8._2_1_,
               (uint)*DAT_00019484 - (local_8 & 0xff) & 0xffff,
               (uint)local_8._3_1_ + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 2,0x2ee8,uVar5,
               local_8 & 0xff);
  FUN_00015fde(local_8 & 0xff,
               (uint)local_8._1_1_ + (uint)local_8._2_1_ * 2 + (uint)local_8._3_1_ * 2,
               (uint)*DAT_00019484 - (local_8 & 0xff) & 0xffff,
               (uint)local_8._2_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._3_1_ * 2,0x73af,uVar5,
               local_8 & 0xff);
  FUN_00015dac(local_8 & 0xff,
               (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + (uint)local_8._3_1_ * 3,
               (local_8 & 0xff) + 0x46,
               (uint)local_8._3_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 +
               ((int)(uint)local_8._2_1_ >> 1),0xffff,local_8 & 0xff);
  iVar1 = (local_8 & 0xff) + 0x47;
  FUN_00015dac(iVar1,(uint)local_8._3_1_ * 3 + (uint)local_8._2_1_ * 3 + (uint)local_8._1_1_,
               (local_8 & 0xff) + 0x97,
               (uint)local_8._3_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 +
               ((int)(uint)local_8._2_1_ >> 1),0xffff,iVar1);
  iVar1 = (local_8 & 0xff) + 0x98;
  FUN_00015dac(iVar1,(uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + (uint)local_8._3_1_ * 3,
               (local_8 & 0xff) + 0xe6,
               (uint)local_8._3_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 +
               ((int)(uint)local_8._2_1_ >> 1),0xffff,iVar1);
  FUN_00015dac(local_8 & 0xff,
               (uint)local_8._3_1_ * 3 + (uint)local_8._2_1_ * 3 + (uint)local_8._1_1_ + 0x16,
               (local_8 & 0xff) + 0x46,
               (uint)local_8._3_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 +
               ((int)(uint)local_8._2_1_ >> 1) + 0x16,0xffff,local_8 & 0xff);
  iVar1 = (local_8 & 0xff) + 0x47;
  FUN_00015dac(iVar1,(uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + (uint)local_8._3_1_ * 3 + 0x16,
               (local_8 & 0xff) + 0x97,
               (uint)local_8._3_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 +
               ((int)(uint)local_8._2_1_ >> 1) + 0x16,0xffff,iVar1);
  iVar1 = (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + (uint)local_8._3_1_ * 3 + 0x16;
  iVar2 = (local_8 & 0xff) + 0xe6;
  iVar3 = (local_8 & 0xff) + 0x98;
  FUN_00015dac(iVar3,iVar1,iVar2,
               (uint)local_8._3_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 +
               ((int)(uint)local_8._2_1_ >> 1) + 0x16,0xffff,iVar3);
  if (*(char *)(DAT_00019480 + 0x18) == '\0') {
    FUN_00016a4c(0,200,5,&local_18,0xffff,0);
    FUN_00016a4c(0,0xf0,0x104,&local_28,0xffff,0);
  }
  else {
    FUN_00016a4c(0,200,5,s_Supply_Monitor_00019488,0xffff,0);
    FUN_00016a4c(0,0xf0,0x104,&local_28,0xffff,0);
  }
  FUN_000163d4(0xb9,0x23,&DAT_00019498,0xffff,0xc9e,0x18);
  FUN_000163d4(0xcd,0x3d,&DAT_000194a0,0xffff,0xc9e,0x18);
  FUN_000163d4(0xb9,0x58,&DAT_00019764,0xffff,0x2ee8,0x18);
  FUN_000163d4(0xcd,0x70,&DAT_0001976c,0xffff,0x2ee8,0x18);
  FUN_000163d4(0xbe,0x8c,&DAT_00019770,0xffff,0x73af,0x18);
  FUN_000163d4(200,0xa5,&DAT_00019774,0xffff,0x73af,0x18);
  iVar3 = (local_8 & 0xff) + 0x4b;
  FUN_000163d4(iVar3,(local_8 >> 8 & 0xff) + (local_8 >> 0x10 & 0xff) * 3 + (local_8 >> 0x18) * 3 +
                     3,&DAT_00019778,0x841f,0,0x10,iVar1,iVar2,iVar3);
  iVar3 = (local_8 & 0xff) + 0x9d;
  FUN_000163d4(iVar3,(local_8 >> 8 & 0xff) + (local_8 >> 0x10 & 0xff) * 3 + (local_8 >> 0x18) * 3 +
                     3,&DAT_0001977c,0xf81f,0,0x10,iVar1,iVar2,iVar3);
  iVar3 = (local_8 & 0xff) + 0x4b;
  FUN_000163d4(iVar3,(local_8 >> 8 & 0xff) + (local_8 >> 0x10 & 0xff) * 3 + (local_8 >> 0x18) * 3 +
                     0x1b,&DAT_00019780,0x1cf,0,0x10,iVar1,iVar2,iVar3);
  iVar3 = (local_8 & 0xff) + 0x9d;
  FUN_000163d4(iVar3,(local_8 >> 8 & 0xff) + (local_8 >> 0x10 & 0xff) * 3 + (local_8 >> 0x18) * 3 +
                     0x1b,&DAT_00019784,0x2b12,0,0x10,iVar1,iVar2,iVar3);
  FUN_00016378(0xd,(local_8 >> 8 & 0xff) + (local_8 >> 0x10 & 0xff) * 3 + (local_8 >> 0x18) * 3 +
                   0x1f,0xc,0xe,DAT_00019788);
  FUN_000161e4(0x33,(local_8 >> 8 & 0xff) + (local_8 >> 0x10 & 0xff) * 3 + (local_8 >> 0x18) * 3 +
                    0x1d,&DAT_0001978c,0xffff,0);
  FUN_00015dac(0xf,(uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + (uint)local_8._3_1_ * 3 + 2,0x28,
               (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + (uint)local_8._3_1_ * 3 + 0x11,0xffff
              );
  iVar3 = (uint)local_8._3_1_ * 3 + (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + 0x13;
  FUN_00015ce4(0xf,iVar3,0x28,
               (uint)local_8._1_1_ + (uint)local_8._2_1_ * 3 + (uint)local_8._3_1_ * 3 + 0x13,0xffff
              );
  FUN_000161e4(0x33,0xc2,&DAT_00019790,0xffff,0);
  FUN_0000e4c8(auStack_30,6,&DAT_0001979c);
  FUN_000163d4(0x28,0x58,auStack_30,0xffff,0x2ee8,0x30,iVar1,iVar2,iVar3);
  FUN_0000e4c8(auStack_30,6,&DAT_0001979c);
  FUN_000163d4(0x28,0x25,auStack_30,0xffff,0xc9e,0x30);
  FUN_0000e4c8(auStack_30,6,&DAT_0001979c);
  FUN_000163d4(0x28,0x8c,auStack_30,0xffff,0x73af,0x30);
  return;
}



/* 000197a4 */

undefined8
draw_settings_menu(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  byte bVar5;
  byte bVar6;
  uint uVar4;
  byte bVar7;
  uint uVar8;
  
  FUN_00015fde(0,0,0xf0,0x11c,0,param_2,param_3,param_4);
  uVar4 = DAT_00019bb0;
  uVar8 = DAT_00019bb4;
  FUN_000156ec();
  uVar1 = uVar4 >> 8 & 0xff;
  FUN_00015fde(uVar4 & 0xff,uVar1,(uint)*DAT_00019bb8 - (uVar4 & 0xff) & 0xffff,
               uVar1 + (uVar4 >> 0x10 & 0xff),0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde(uVar4 & 0xff,(uint)bVar5 + (uint)bVar6 + (uint)bVar7,
               (uint)*DAT_00019bb8 - (uVar4 & 0xff) & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 2 + (uint)bVar7,0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde(uVar4 & 0xff,(uint)bVar5 + (uint)bVar6 * 2 + (uint)bVar7 * 2,
               (uint)*DAT_00019bb8 - (uVar4 & 0xff) & 0xffff,
               (uint)bVar6 * 3 + (uint)bVar5 + (uint)bVar7 * 2,0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde(uVar4 & 0xff,(uint)bVar5 + (uint)bVar6 * 3 + (uint)bVar7 * 3,
               (uint)*DAT_00019bb8 - (uVar4 & 0xff) & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 3,0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde((uVar4 & 0xff) + 0x23,(uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 4,
               ((uint)*DAT_00019bb8 - (uVar4 & 0xff)) - 0x23 & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 4 + 0x14,0x1107);
  FUN_00016378((uVar4 & 0xff) + 0x14,(uVar4 >> 8 & 0xff) + (uVar8 >> 8 & 0xff),0x11,0x14,
               DAT_00019bbc);
  FUN_00016378((uVar4 & 0xff) + 0x14,
               (uVar4 >> 0x18) + (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) + (uVar8 >> 8 & 0xff),
               0x16,0x16,DAT_00019bc0);
  FUN_00016378((uVar4 & 0xff) + 0x14,
               (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 2 + (uVar4 >> 0x18) * 2 +
               (uVar8 >> 8 & 0xff),0x12,0x12,DAT_00019bc4);
  FUN_00016378((uVar4 & 0xff) + 0x14,
               (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 3 + (uVar4 >> 0x18) * 3 +
               (uVar8 >> 8 & 0xff),0x13,0x13,DAT_00019bc8);
  if (*(char *)(DAT_00019bcc + 0x18) == '\0') {
    FUN_00016a4c(0,*DAT_00019bb8,5,&DAT_00019bd0,0xffff,0);
    FUN_000162a0((uVar4 & 0xff) + (uVar8 & 0xff),(uVar4 >> 8 & 0xff) + (uVar8 >> 8 & 0xff),
                 &DAT_00019bd8,0xffff,0x1107);
    FUN_000162a0((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 0x18) + (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) +
                 (uVar8 >> 8 & 0xff),&DAT_00019be0,0xffff,0x1107);
    FUN_000162a0((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 2 + (uVar4 >> 0x18) * 2 +
                 (uVar8 >> 8 & 0xff),&DAT_00019be8,0xffff,0x1107);
    FUN_000162a0((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 3 + (uVar4 >> 0x18) * 3 +
                 (uVar8 >> 8 & 0xff),&DAT_00019bf4,0xffff,0x1107);
    uVar2 = 0xffff;
    uVar3 = 0x1107;
    FUN_00016a4c((uVar4 & 0xff) + 0x23,((uint)*DAT_00019bb8 - (uVar4 & 0xff)) - 0x23 & 0xffff,
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 4 + (uVar4 >> 0x18) * 4 + 3,
                 &DAT_00019bfc);
  }
  else {
    FUN_00016a4c(0,*DAT_00019bb8,5,&DAT_00019c04,0xffff,0);
    FUN_000163d4((uVar4 & 0xff) + (uVar8 & 0xff),(uVar4 >> 8 & 0xff) + (uVar8 >> 8 & 0xff),
                 s_Display_00019c08,0xffff,0x1107,0x18);
    FUN_000163d4((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 0x18) + (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) +
                 (uVar8 >> 8 & 0xff),s_Language_00019c10,0xffff,0x1107,0x18);
    FUN_000163d4((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 2 + (uVar4 >> 0x18) * 2 +
                 (uVar8 >> 8 & 0xff),s_Reset_00019c1c,0xffff,0x1107,0x18);
    FUN_000163d4((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 3 + (uVar4 >> 0x18) * 3 +
                 (uVar8 >> 8 & 0xff),s_About_00019c24,0xffff,0x1107,0x18);
    uVar2 = 0x1107;
    uVar3 = 0x10;
    FUN_000163d4((uVar4 & 0xff) + 0x41,
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 4 + (uVar4 >> 0x18) * 4 + 1,
                 &LAB_00019c60,0xffff);
  }
  return CONCAT44(uVar3,uVar2);
}



/* 00019ff4 */

undefined8 draw_language_menu(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  byte bStack_17;
  byte bStack_16;
  byte bStack_15;
  
  uVar2 = DAT_0001a280;
  uVar1 = DAT_0001a27c;
  FUN_00015fde(0,0,0xf0,0x11c,0,param_2);
  uVar3 = uVar1 >> 8 & 0xff;
  FUN_00015fde(uVar1 & 0xff,uVar3,(uint)*DAT_0001a284 - (uVar1 & 0xff) & 0xffff,
               uVar3 + (uVar1 >> 0x10 & 0xff),0x1107);
  bStack_17 = (byte)(uVar1 >> 8);
  bStack_16 = (byte)(uVar1 >> 0x10);
  bStack_15 = (byte)(uVar1 >> 0x18);
  FUN_00015fde(uVar1 & 0xff,(uint)bStack_17 + (uint)bStack_16 + (uint)bStack_15,
               (uint)*DAT_0001a284 - (uVar1 & 0xff) & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15,0x1107);
  FUN_00015fde((uVar1 & 0xff) + 0x23,(uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4,
               ((uint)*DAT_0001a284 - (uVar1 & 0xff)) - 0x23 & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 0x14,0x1107);
  if (*(char *)(DAT_0001a288 + 0x18) == '\0') {
    FUN_00016a4c(0,*DAT_0001a284 - 0x14,5,&DAT_0001a28c,0xffff,0);
    FUN_00016a4c((uVar1 & 0xff) + 0x23,((uint)*DAT_0001a284 - (uVar1 & 0xff)) - 0x23 & 0xffff,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 3,&DAT_0001a298,
                 0xffff,0x1107);
  }
  else {
    FUN_00016a4c(0,*DAT_0001a284 - 0x14,5,s_Language_set_0001a2a0,0xffff,0);
    FUN_000163d4((uVar1 & 0xff) + 0x41,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 1,&DAT_0001a2b0,
                 0xffff,0x1107,0x10);
  }
  FUN_000162a0((uVar1 & 0xff) + (uVar2 & 0xff),(uint)bStack_17 + (uVar2 >> 8 & 0xff) + 5,
               &DAT_0001a2b8,0xffff,0x1107);
  uVar5 = 0x18;
  FUN_000163d4((uVar1 & 0xff) + (uVar2 & 0xff),
               (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar2 >> 8 & 0xff) + 5,
               s_English_0001a2c4,0xffff,0x1107);
  if (*(char *)(DAT_0001a288 + 0x18) == '\0') {
    uVar4 = 1;
    FUN_00015e40(((uint)*DAT_0001a284 - (uVar1 & 0xff)) + -7,
                 (uint)bStack_17 + ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  else if (*(char *)(DAT_0001a288 + 0x18) == '\x01') {
    uVar4 = 1;
    FUN_00015e40(((uint)*DAT_0001a284 - (uVar1 & 0xff)) + -7,
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + ((int)(uint)bStack_16 >> 1),
                 0x7e0,5);
  }
  else {
    uVar4 = 1;
    FUN_00015e40(((uint)*DAT_0001a284 - (uVar1 & 0xff)) + -7,
                 (uint)bStack_17 + (uint)bStack_16 * 3 + (uint)bStack_15 * 3 +
                 ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  return CONCAT44(uVar5,uVar4);
}



/* 0001a6a4 */

undefined8 draw_factory_reset_dialog(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  byte bStack_17;
  byte bStack_16;
  byte bStack_15;
  
  uVar2 = DAT_0001a8d8;
  uVar1 = DAT_0001a8d4;
  FUN_00015fde(0,0,0xf0,0x11c,0,param_2);
  uVar3 = uVar1 >> 8 & 0xff;
  FUN_00015fde(uVar1 & 0xff,uVar3,(uint)*DAT_0001a8dc - (uVar1 & 0xff) & 0xffff,
               uVar3 + (uVar1 >> 0x10 & 0xff),0x1107);
  bStack_17 = (byte)(uVar1 >> 8);
  bStack_16 = (byte)(uVar1 >> 0x10);
  bStack_15 = (byte)(uVar1 >> 0x18);
  FUN_00015fde(uVar1 & 0xff,(uint)bStack_17 + (uint)bStack_16 + (uint)bStack_15,
               (uint)*DAT_0001a8dc - (uVar1 & 0xff) & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15,0x1107);
  FUN_00015fde((uVar1 & 0xff) + 0x23,(uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4,
               ((uint)*DAT_0001a8dc - (uVar1 & 0xff)) - 0x23 & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 0x14,0x1107);
  if (*(char *)(DAT_0001a8e0 + 0x18) == '\0') {
    FUN_00016a4c(0,*DAT_0001a8dc,5,&DAT_0001a8e4,0xffff,0);
    FUN_000162a0((uVar1 & 0xff) + (uVar2 & 0xff),(uint)bStack_17 + (uVar2 >> 8 & 0xff),&DAT_0001a8f0
                 ,0xffff,0x1107);
    FUN_000162a0((uVar1 & 0xff) + (uVar2 & 0xff),
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar2 >> 8 & 0xff),
                 &DAT_0001a8f8,0xffff,0x1107);
    uVar4 = 0xffff;
    uVar5 = 0x1107;
    FUN_00016a4c((uVar1 & 0xff) + 0x23,((uint)*DAT_0001a8dc - (uVar1 & 0xff)) - 0x23 & 0xffff,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 3,&DAT_0001a900);
  }
  else {
    FUN_00016a4c(0,*DAT_0001a8dc - 0x1e,5,s_Factory_Reset_0001a908,0xffff,0);
    FUN_000163d4(((uVar1 & 0xff) + (uVar2 & 0xff)) - 10 & 0xffff,
                 (uint)bStack_17 + (uVar2 >> 8 & 0xff),s_Confirm_0001a918,0xffff,0x1107,0x18);
    FUN_000163d4(((uVar1 & 0xff) + (uVar2 & 0xff)) - 10 & 0xffff,
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar2 >> 8 & 0xff),
                 s_Cancel_0001a920,0xffff,0x1107,0x18);
    uVar4 = 0x1107;
    uVar5 = 0x10;
    FUN_000163d4((uVar1 & 0xff) + 0x41,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 1,&LAB_0001a928,
                 0xffff);
  }
  return CONCAT44(uVar5,uVar4);
}



/* 0001aa88 */

undefined8 FUN_0001aa88(void)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  byte bVar5;
  byte bVar6;
  uint uVar4;
  byte bVar7;
  
  uVar4 = DAT_0001aba0;
  uVar2 = DAT_0001aba4;
  FUN_000111dc();
  FUN_00015eda((uVar4 & 0xff) - 5 & 0xffff,(uVar4 >> 8 & 0xff) + ((int)(uVar4 >> 0x10 & 0xff) >> 1),
               1,0xf,0xffff,4,uVar4,uVar2);
  uVar3 = 3;
  FUN_00015eda(((uint)*DAT_0001aba8 - (uVar4 & 0xff)) + 5 & 0xffff,
               (uVar4 >> 8 & 0xff) + ((int)(uVar4 >> 0x10 & 0xff) >> 1),1,0x10,0xffff);
  uVar1 = uVar4 >> 8 & 0xff;
  FUN_00015dac(uVar4 & 0xff,uVar1,(uint)*DAT_0001aba8 - (uVar4 & 0xff) & 0xffff,
               uVar1 + (uVar4 >> 0x10 & 0xff),0xffff);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015dac(uVar4 & 0xff,(uint)bVar5 + (uint)bVar6 + (uint)bVar7,
               (uint)*DAT_0001aba8 - (uVar4 & 0xff) & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 2 + (uint)bVar7,0x1107);
  uVar2 = 0x1107;
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015dac((uVar4 & 0xff) + 0x23,(uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 4,
               ((uint)*DAT_0001aba8 - (uVar4 & 0xff)) - 0x23 & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 4 + 0x14);
  return CONCAT44(uVar3,uVar2);
}



/* 0001abac */

undefined8 draw_auto_power_menu(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  byte bStack_17;
  byte bStack_16;
  byte bStack_15;
  
  uVar3 = DAT_0001afa4;
  uVar2 = DAT_0001afa0;
  FUN_00015fde(0,0,0xf0,0x11c,0,param_2);
  uVar4 = uVar2 >> 8 & 0xff;
  FUN_00015fde(uVar2 & 0xff,uVar4,(uint)*DAT_0001afa8 - (uVar2 & 0xff) & 0xffff,
               uVar4 + (uVar2 >> 0x10 & 0xff),0x1107);
  bStack_17 = (byte)(uVar2 >> 8);
  bStack_16 = (byte)(uVar2 >> 0x10);
  bStack_15 = (byte)(uVar2 >> 0x18);
  FUN_00015fde(uVar2 & 0xff,(uint)bStack_17 + (uint)bStack_16 + (uint)bStack_15,
               (uint)*DAT_0001afa8 - (uVar2 & 0xff) & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15,0x1107);
  FUN_00015fde(uVar2 & 0xff,(uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2,
               (uint)*DAT_0001afa8 - (uVar2 & 0xff) & 0xffff,
               (uint)bStack_16 * 3 + (uint)bStack_17 + (uint)bStack_15 * 2,0x1107);
  FUN_00015fde(uVar2 & 0xff,(uint)bStack_17 + (uint)bStack_16 * 3 + (uint)bStack_15 * 3,
               (uint)*DAT_0001afa8 - (uVar2 & 0xff) & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 3,0x1107);
  FUN_00015fde((uVar2 & 0xff) + 0x23,(uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4,
               ((uint)*DAT_0001afa8 - (uVar2 & 0xff)) - 0x23 & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 0x14,0x1107);
  if (*(char *)(DAT_0001afac + 0x18) == '\0') {
    FUN_00016a4c(0,*DAT_0001afa8 - 0x14,5,&DAT_0001afb0,0xffff,0);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),(uint)bStack_17 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001afc0,0xffff,0x1107,0x18);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001afc8,0xffff,0x1107,0x18);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 + (uVar3 >> 8 & 0xff) +
                 5,s_10min_0001afd0,0xffff,0x1107,0x18);
    FUN_000162a0((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_17 + (uint)bStack_16 * 3 + (uint)bStack_15 * 3 + (uVar3 >> 8 & 0xff),
                 &DAT_0001afd8,0xffff,0x1107);
    uVar6 = 0x1107;
    FUN_00016a4c((uVar2 & 0xff) + 0x23,((uint)*DAT_0001afa8 - (uVar2 & 0xff)) - 0x23 & 0xffff,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 3,&DAT_0001afe0,
                 0xffff);
  }
  else {
    FUN_00016a4c(0,*DAT_0001afa8 - 0x32,5,s_Automatic_power_0001afe8,0xffff,0);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),(uint)bStack_17 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001afc0,0xffff,0x1107,0x18);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001afc8,0xffff,0x1107,0x18);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 + (uVar3 >> 8 & 0xff) +
                 5,s_10min_0001afd0,0xffff,0x1107,0x18);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_17 + (uint)bStack_16 * 3 + (uint)bStack_15 * 3 + (uVar3 >> 8 & 0xff),
                 s_Never_0001aff8,0xffff,0x1107,0x18);
    uVar6 = 0x10;
    FUN_000163d4((uVar2 & 0xff) + 0x41,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 1,&DAT_0001b000,
                 0xffff,0x1107);
  }
  cVar1 = *(char *)(DAT_0001afac + 0x1a);
  if (cVar1 == '\0') {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001b108 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_17 + (uint)bStack_16 * 3 + (uint)bStack_15 * 3 +
                 ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  else if (cVar1 == '\x01') {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001afa8 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_17 + ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  else if (cVar1 == '\x05') {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001b108 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + ((int)(uint)bStack_16 >> 1),
                 0x7e0,5);
  }
  else if (cVar1 == '\n') {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001b108 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 +
                 ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  else {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001b108 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_17 + (uint)bStack_16 * 3 + (uint)bStack_15 * 3 +
                 ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  return CONCAT44(uVar6,uVar5);
}



/* 0001b2a0 */

undefined8
draw_default_home_menu(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  byte bVar5;
  byte bVar6;
  uint uVar4;
  byte bVar7;
  uint uVar8;
  
  FUN_00015fde(0,0,0xf0,0x11c,0,param_2,param_3,param_4);
  uVar1 = DAT_0001b6a8 >> 8 & 0xff;
  uVar4 = DAT_0001b6a8;
  uVar8 = DAT_0001b6ac;
  FUN_00015fde(DAT_0001b6a8 & 0xff,uVar1,(uint)*DAT_0001b6b0 - (DAT_0001b6a8 & 0xff) & 0xffff,
               uVar1 + (DAT_0001b6a8 >> 0x10 & 0xff),0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde(uVar4 & 0xff,(uint)bVar5 + (uint)bVar6 + (uint)bVar7,
               (uint)*DAT_0001b6b0 - (uVar4 & 0xff) & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 2 + (uint)bVar7,0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde(uVar4 & 0xff,(uint)bVar5 + (uint)bVar6 * 2 + (uint)bVar7 * 2,
               (uint)*DAT_0001b6b0 - (uVar4 & 0xff) & 0xffff,
               (uint)bVar6 * 3 + (uint)bVar5 + (uint)bVar7 * 2,0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde(uVar4 & 0xff,(uint)bVar5 + (uint)bVar6 * 3 + (uint)bVar7 * 3,
               (uint)*DAT_0001b6b0 - (uVar4 & 0xff) & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 3,0x1107);
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  bVar7 = (byte)(uVar4 >> 0x18);
  FUN_00015fde((uVar4 & 0xff) + 0x23,(uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 4,
               ((uint)*DAT_0001b6b0 - (uVar4 & 0xff)) - 0x23 & 0xffff,
               (uint)bVar5 + (uint)bVar6 * 4 + (uint)bVar7 * 4 + 0x14,0x1107);
  if (*(char *)(DAT_0001b6b4 + 0x18) == '\0') {
    FUN_00016a4c(0,*DAT_0001b6b0 - 0x32,5,&DAT_0001b6b8,0xffff,0);
    FUN_000162a0(((uVar4 & 0xff) + (uVar8 & 0xff)) - 10 & 0xffff,
                 (uVar4 >> 8 & 0xff) + (uVar8 >> 8 & 0xff),&LAB_0001b6c8,0xffff,0x1107);
    FUN_000162a0(((uVar4 & 0xff) + (uVar8 & 0xff)) - 10 & 0xffff,
                 (uVar4 >> 0x18) + (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) +
                 (uVar8 >> 8 & 0xff),&DAT_0001b6d4,0xffff,0x1107);
    FUN_000162a0(((uVar4 & 0xff) + (uVar8 & 0xff)) - 10 & 0xffff,
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 2 + (uVar4 >> 0x18) * 2 +
                 (uVar8 >> 8 & 0xff),&DAT_0001b6e4,0xffff,0x1107);
    FUN_000162a0(((uVar4 & 0xff) + (uVar8 & 0xff)) - 10 & 0xffff,
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 3 + (uVar4 >> 0x18) * 3 +
                 (uVar8 >> 8 & 0xff),&DAT_0001b6f0,0xffff,0x1107);
    uVar3 = 0x1107;
    FUN_00016a4c((uVar4 & 0xff) + 0x23,((uint)*DAT_0001b6b0 - (uVar4 & 0xff)) - 0x23 & 0xffff,
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 4 + (uVar4 >> 0x18) * 4 + 3,
                 &DAT_0001b700,0xffff);
  }
  else {
    FUN_00016a4c(0,*DAT_0001b6b0 - 0x32,5,s_Default_Home_0001b708,0xffff,0);
    FUN_000163d4((uVar4 & 0xff) + (uVar8 & 0xff),(uVar4 >> 8 & 0xff) + (uVar8 >> 8 & 0xff),
                 s_TailDetec_0001b718,0xffff,0x1107,0x18);
    FUN_000163d4((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 0x18) + (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) +
                 (uVar8 >> 8 & 0xff),s_PowerDetec_0001b724,0xffff,0x1107,0x18);
    FUN_000163d4((uVar4 & 0xff) + (uVar8 & 0xff),
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 2 + (uVar4 >> 0x18) * 2 +
                 (uVar8 >> 8 & 0xff),s_CurveDetec_0001b730,0xffff,0x1107,0x18);
    FUN_000163d4(((uVar4 & 0xff) + (uVar8 & 0xff)) - 0xf & 0xffff,
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 3 + (uVar4 >> 0x18) * 3 +
                 (uVar8 >> 8 & 0xff),s_MaticRecovery_0001b73c,0xffff,0x1107,0x18);
    uVar3 = 0x10;
    FUN_000163d4((uVar4 & 0xff) + 0x41,
                 (uVar4 >> 8 & 0xff) + (uVar4 >> 0x10 & 0xff) * 4 + (uVar4 >> 0x18) * 4 + 1,
                 &DAT_0001b74c,0xffff,0x1107);
  }
  bVar5 = (byte)(uVar4 >> 8);
  bVar6 = (byte)(uVar4 >> 0x10);
  if (*(char *)(DAT_0001b6b4 + 0x1b) == '\x01') {
    uVar2 = 1;
    FUN_00015e40(((uint)*DAT_0001b6b0 - (uVar4 & 0xff)) + -7,(uint)bVar5 + ((int)(uint)bVar6 >> 1),
                 0x7e0,5);
  }
  else {
    bVar7 = (byte)(uVar4 >> 0x18);
    if (*(char *)(DAT_0001b6b4 + 0x1b) == '\x03') {
      uVar2 = 1;
      FUN_00015e40(((uint)*DAT_0001b7b4 - (uVar4 & 0xff)) + -7,
                   (uint)bVar7 + (uint)bVar5 + (uint)bVar6 + ((int)(uint)bVar6 >> 1),0x7e0,5);
    }
    else {
      uVar2 = 1;
      FUN_00015e40(((uint)*DAT_0001b7b4 - (uVar4 & 0xff)) + -7,
                   (uint)bVar5 + (uint)bVar6 * 3 + (uint)bVar7 * 3 + ((int)(uint)bVar6 >> 1),0x7e0,5
                  );
    }
  }
  return CONCAT44(uVar3,uVar2);
}



/* 0001b7e8 */

undefined8 draw_rotation_menu(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  byte bStack_17;
  byte bStack_16;
  byte bStack_15;
  
  uVar3 = DAT_0001bbd8;
  uVar2 = DAT_0001bbd4;
  FUN_00015fde(0,0,0xf0,0x11c,0,param_2);
  uVar4 = uVar2 >> 8 & 0xff;
  FUN_00015fde(uVar2 & 0xff,uVar4,(uint)*DAT_0001bbdc - (uVar2 & 0xff) & 0xffff,
               uVar4 + (uVar2 >> 0x10 & 0xff),0x1107);
  bStack_17 = (byte)(uVar2 >> 8);
  bStack_16 = (byte)(uVar2 >> 0x10);
  bStack_15 = (byte)(uVar2 >> 0x18);
  FUN_00015fde(uVar2 & 0xff,(uint)bStack_17 + (uint)bStack_16 + (uint)bStack_15,
               (uint)*DAT_0001bbdc - (uVar2 & 0xff) & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15,0x1107);
  FUN_00015fde(uVar2 & 0xff,(uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2,
               (uint)*DAT_0001bbdc - (uVar2 & 0xff) & 0xffff,
               (uint)bStack_16 * 3 + (uint)bStack_17 + (uint)bStack_15 * 2,0x1107);
  FUN_00015fde((uVar2 & 0xff) + 0x23,(uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4,
               ((uint)*DAT_0001bbdc - (uVar2 & 0xff)) - 0x23 & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 0x14,0x1107);
  if (*(char *)(DAT_0001bbe0 + 0x18) == '\0') {
    FUN_00016a4c(0,*DAT_0001bbdc,5,&DAT_0001bbe4,0xffff,0);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),(uint)bStack_17 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bbf0,0xffff,0x1107,0x18);
    FUN_000162a0((uVar2 & 0xff) + (uVar3 & 0xff) + 0xc,(uint)bStack_17 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bbf4,0xffff,0x1107);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bbfc,0xffff,0x1107,0x18);
    FUN_000162a0((uVar2 & 0xff) + (uVar3 & 0xff) + 0x24,
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bbf4,0xffff,0x1107);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 + (uVar3 >> 8 & 0xff) +
                 5,&DAT_0001bc00,0xffff,0x1107,0x18);
    uVar6 = 0x1107;
    FUN_00016a4c((uVar2 & 0xff) + 0x23,((uint)*DAT_0001bbdc - (uVar2 & 0xff)) - 0x23 & 0xffff,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 3,&DAT_0001bc08,
                 0xffff);
  }
  else {
    FUN_00016a4c(0,*DAT_0001bbdc - 0x32,5,s_Screen_rotation_0001bc10,0xffff,0);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),(uint)bStack_17 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bbf0,0xffff,0x1107,0x18);
    FUN_000162a0((uVar2 & 0xff) + (uVar3 & 0xff) + 0xc,(uint)bStack_17 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bc20,0xffff,0x1107);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bbfc,0xffff,0x1107,0x18);
    FUN_000162a0((uVar2 & 0xff) + (uVar3 & 0xff) + 0x24,
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar3 >> 8 & 0xff) + 5,
                 &DAT_0001bc20,0xffff,0x1107);
    FUN_000163d4((uVar2 & 0xff) + (uVar3 & 0xff),
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 + (uVar3 >> 8 & 0xff) +
                 5,&DAT_0001bc00,0xffff,0x1107,0x18);
    uVar6 = 0x10;
    FUN_000163d4((uVar2 & 0xff) + 0x41,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 1,&DAT_0001bc24,
                 0xffff,0x1107);
  }
  cVar1 = *(char *)(DAT_0001bbe0 + 0x1c);
  if (cVar1 == '\0') {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001bbdc - (uVar2 & 0xff)) + -7,
                 (uint)bStack_17 + ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  else if (cVar1 == '\x01') {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001bce8 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + ((int)(uint)bStack_16 >> 1),
                 0x7e0,5);
  }
  else if (cVar1 == '\x02') {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001bce8 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 +
                 ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  else {
    uVar5 = 1;
    FUN_00015e40(((uint)*DAT_0001bce8 - (uVar2 & 0xff)) + -7,
                 (uint)bStack_17 + (uint)bStack_16 * 3 + (uint)bStack_15 * 3 +
                 ((int)(uint)bStack_16 >> 1),0x7e0,5);
  }
  return CONCAT44(uVar6,uVar5);
}



/* 0001bd0c */

undefined8 draw_display_settings_menu(undefined4 param_1,undefined4 param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  byte bStack_17;
  byte bStack_16;
  byte bStack_15;
  
  uVar2 = DAT_0001bff4;
  uVar1 = DAT_0001bff0;
  FUN_00015fde(0,0,0xf0,0x11c,0,param_2);
  uVar3 = uVar1 >> 8 & 0xff;
  FUN_00015fde(uVar1 & 0xff,uVar3,(uint)*DAT_0001bff8 - (uVar1 & 0xff) & 0xffff,
               uVar3 + (uVar1 >> 0x10 & 0xff),0x1107);
  bStack_17 = (byte)(uVar1 >> 8);
  bStack_16 = (byte)(uVar1 >> 0x10);
  bStack_15 = (byte)(uVar1 >> 0x18);
  FUN_00015fde(uVar1 & 0xff,(uint)bStack_17 + (uint)bStack_16 + (uint)bStack_15,
               (uint)*DAT_0001bff8 - (uVar1 & 0xff) & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15,0x1107);
  FUN_00015fde(uVar1 & 0xff,(uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2,
               (uint)*DAT_0001bff8 - (uVar1 & 0xff) & 0xffff,
               (uint)bStack_16 * 3 + (uint)bStack_17 + (uint)bStack_15 * 2,0x1107);
  FUN_00015fde((uVar1 & 0xff) + 0x23,(uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4,
               ((uint)*DAT_0001bff8 - (uVar1 & 0xff)) - 0x23 & 0xffff,
               (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 0x14,0x1107);
  if (*(char *)(DAT_0001bffc + 0x18) == '\0') {
    FUN_00016a4c(0,*DAT_0001bff8,5,0x1c000,0xffff,0);
    FUN_000162a0((uVar1 & 0xff) + (uVar2 & 0xff),(uint)bStack_17 + (uVar2 >> 8 & 0xff),&DAT_0001c00c
                 ,0xffff,0x1107);
    FUN_000162a0((uVar1 & 0xff) + (uVar2 & 0xff),
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar2 >> 8 & 0xff),
                 &DAT_0001c01c,0xffff,0x1107);
    FUN_000162a0((uVar1 & 0xff) + (uVar2 & 0xff),
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 + (uVar2 >> 8 & 0xff),
                 &DAT_0001c028,0xffff,0x1107);
    uVar4 = 0xffff;
    uVar5 = 0x1107;
    FUN_00016a4c((uVar1 & 0xff) + 0x23,((uint)*DAT_0001bff8 - (uVar1 & 0xff)) - 0x23 & 0xffff,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 3,&DAT_0001c038);
  }
  else {
    FUN_00016a4c(0,*DAT_0001bff8 - 0x14,5,s_Set_Display_0001c040,0xffff,0);
    FUN_000163d4(((uVar1 & 0xff) + (uVar2 & 0xff)) - 10 & 0xffff,
                 (uint)bStack_17 + (uVar2 >> 8 & 0xff),s_ShutdownTime_0001c04c,0xffff,0x1107,0x18);
    FUN_000163d4(((uVar1 & 0xff) + (uVar2 & 0xff)) - 0x11 & 0xffff,
                 (uint)bStack_15 + (uint)bStack_17 + (uint)bStack_16 + (uVar2 >> 8 & 0xff),
                 s_ScreenRotation_0001c05c,0xffff,0x1107,0x18);
    FUN_000163d4(((uVar1 & 0xff) + (uVar2 & 0xff)) - 10 & 0xffff,
                 (uint)bStack_17 + (uint)bStack_16 * 2 + (uint)bStack_15 * 2 + (uVar2 >> 8 & 0xff),
                 s_DefaultHome_0001c06c,0xffff,0x1107,0x18);
    uVar4 = 0x1107;
    uVar5 = 0x10;
    FUN_000163d4((uVar1 & 0xff) + 0x41,
                 (uint)bStack_17 + (uint)bStack_16 * 4 + (uint)bStack_15 * 4 + 1,&LAB_0001c078,
                 0xffff);
  }
  return CONCAT44(uVar5,uVar4);
}



/* 0001c1bc */

void FUN_0001c1bc(void)

{
  int iVar1;
  uint uVar2;
  undefined4 local_18;
  undefined4 uStack_14;
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = DAT_0001c2e8;
  uStack_c = DAT_0001c2ec;
  local_18 = DAT_0001c2f0;
  uStack_14 = DAT_0001c2f4;
  GPIO_ResetPins(2,0x20);
  GPIO_ResetPins(2,0x200);
  GPIO_ResetPins(1,4);
  FUN_0000f9fc();
  iVar1 = DAT_0001c2f8;
  *(undefined4 *)(DAT_0001c2f8 + 8) = 0;
  *(undefined *)(iVar1 + 1) = 1;
  FUN_000156ec();
  FUN_00015fde(0,0,0xf0,0x11c,0);
  FUN_00015fde(0x29,0x28,0xc9,0xfd,0x1107);
  FUN_00016378(0x5a,0x1e,0x3f,0xe9,DAT_0001c2fc);
  FUN_000163d4(0x32,5,&local_10,0x2dab,0,0x10);
  FUN_000163d4(0x6e,5,&local_18,0x2dab,0,0x10);
  for (uVar2 = 0; uVar2 < 0x18; uVar2 = uVar2 + 1 & 0xff) {
    if (uVar2 < 0xc) {
      FUN_000163d4(8,uVar2 * 0x11 + 0x2e,*(undefined4 *)(DAT_0001c300 + uVar2 * 8 + 4),0xffff,0,0x10
                  );
    }
    else {
      FUN_000163d4(0xcb,(uVar2 - 0xc) * 0x11 + 0x2e & 0xffff,
                   *(undefined4 *)(DAT_0001c300 + uVar2 * 8 + 4),0xffff,0,0x10);
    }
  }
  FUN_000161e4(0x5a,0x107,&DAT_0001c304,0x2ee8,0);
  FUN_00016a4c(0,*DAT_0001c310,0x107,&DAT_0001c308,0x2ee8,0);
  return;
}



/* 0001c314 */

void FUN_0001c314(void)

{
  undefined4 *puVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  float fVar5;
  undefined4 local_10;
  undefined4 uStack_c;
  
  puVar1 = DAT_0001c6f8;
  local_10 = DAT_0001c6ec;
  uStack_c = DAT_0001c6f0;
  uVar2 = *DAT_0001c6f4;
  uVar3 = DAT_0001c6f4[1];
  uVar4 = DAT_0001c6f4[2];
  fVar5 = (float)DAT_0001c6f8[4];
  if (fVar5 != 3.0 && fVar5 < 3.0 == NAN(fVar5)) {
    fVar5 = (float)DAT_0001c6f8[3];
    if (fVar5 != 3.0 && fVar5 < 3.0 == NAN(fVar5)) {
      fVar5 = (float)DAT_0001c6f8[0xd];
      if (fVar5 != 3.0 && fVar5 < 3.0 == NAN(fVar5)) {
        fVar5 = (float)DAT_0001c6f8[0xc];
        if (fVar5 != 3.0 && fVar5 < 3.0 == NAN(fVar5)) {
          DAT_0001c6f8[4] = (float)DAT_0001c6f8[4] + 10.0;
          puVar1[3] = (float)puVar1[3] + 10.0;
          puVar1[0xc] = (float)puVar1[0xc] + 10.0;
          puVar1[0xd] = (float)puVar1[0xd] + 10.0;
        }
      }
    }
  }
  FUN_000163d4(uVar2 & 0xffff,uVar3 & 0xffff,&local_10,0,0x2ee8,0x10);
  FUN_00015258(DAT_0001c6f8[9],DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 + uVar3);
  FUN_00015258(DAT_0001c6f8[8],DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 * 2 + uVar3);
  FUN_000155e0(DAT_0001c6f8[0x12],DAT_0001c700,DAT_0001c704,uVar2,uVar4 * 3 + uVar3);
  FUN_00015258(DAT_0001c6f8[0x10],DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 * 4 + uVar3);
  FUN_000154d4(DAT_0001c6f8[4],DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 * 5 + uVar3);
  FUN_000154d4(DAT_0001c6f8[3],DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 * 6 + uVar3);
  FUN_00015258(DAT_0001c6f8[2],DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 * 7 + uVar3);
  FUN_000155e0(DAT_0001c6f8[0x12],DAT_0001c700,DAT_0001c704,uVar2,uVar4 * 8 + uVar3);
  FUN_00015258(DAT_0001c6f8[1],DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 * 9 + uVar3);
  FUN_00015258(*DAT_0001c6f8,DAT_0001c700,DAT_0001c6fc,uVar2,uVar4 * 10 + uVar3);
  FUN_000163d4(uVar2 & 0xffff,uVar4 * 0xb + uVar3 & 0xffff,&local_10,0,0x2ee8,0x10);
  FUN_000163d4(0x2c,uVar3 & 0xffff,&local_10,0,0x2ee8,0x10);
  FUN_00015258(DAT_0001c6f8[10],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 + uVar3);
  FUN_00015258(DAT_0001c6f8[0xb],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 * 2 + uVar3);
  FUN_000155e0(DAT_0001c6f8[0x12],DAT_0001c700,DAT_0001c704,0x2c,uVar4 * 3 + uVar3);
  FUN_00015258(DAT_0001c6f8[0xe],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 * 4 + uVar3);
  FUN_000154d4(DAT_0001c6f8[0xd],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 * 5 + uVar3);
  FUN_000154d4(DAT_0001c6f8[0xc],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 * 6 + uVar3);
  FUN_00015258(DAT_0001c6f8[0x11],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 * 7 + uVar3);
  FUN_000155e0(DAT_0001c6f8[0x12],DAT_0001c700,DAT_0001c704,0x2c,uVar4 * 8 + uVar3);
  FUN_00015258(DAT_0001c6f8[6],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 * 9 + uVar3);
  FUN_00015258(DAT_0001c6f8[5],DAT_0001c700,DAT_0001c6fc,0x2c,uVar4 * 10 + uVar3);
  FUN_000163d4(0x2c,uVar4 * 0xb + uVar3 & 0xffff,&local_10,0,0x2ee8,0x10);
  return;
}



/* 0001c708 */

void FUN_0001c708(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    GPIO_ResetPins(2,0x8000);
    GPIO_ResetPins(2,0x4000);
    GPIO_ResetPins(2,0x2000);
    break;
  case 1:
    GPIO_ResetPins(2,0x8000);
    GPIO_ResetPins(2,0x4000);
    GPIO_SetPins(2,0x2000);
    break;
  case 2:
    GPIO_ResetPins(2,0x8000);
    GPIO_SetPins(2,0x4000);
    GPIO_ResetPins(2,0x2000);
    break;
  case 3:
    GPIO_ResetPins(2,0x8000);
    GPIO_SetPins(2,0x4000);
    GPIO_SetPins(2,0x2000);
    break;
  case 4:
    GPIO_SetPins(2,0x8000);
    GPIO_ResetPins(2,0x4000);
    GPIO_ResetPins(2,0x2000);
    break;
  case 5:
    GPIO_SetPins(2,0x8000);
    GPIO_ResetPins(2,0x4000);
    GPIO_SetPins(2,0x2000);
    break;
  case 6:
    GPIO_SetPins(2,0x8000);
    GPIO_SetPins(2,0x4000);
    GPIO_ResetPins(2,0x2000);
    break;
  case 7:
    GPIO_SetPins(2,0x8000);
    GPIO_SetPins(2,0x4000);
    GPIO_SetPins(2,0x2000);
  }
  return;
}



/* 0001c824 */

void FUN_0001c824(void)

{
  uint uVar1;
  
  if ((*DAT_0001c8d4 & 1) == 0) {
    *DAT_0001c8dc = DAT_0001c8e0;
  }
  else {
    *DAT_0001c8dc = DAT_0001c8d8;
  }
  switch(*DAT_0001c8e4 & 7) {
  case 0:
    *DAT_0001c8e8 = *DAT_0001c8dc;
    break;
  case 1:
    *DAT_0001c8e8 = DAT_0001c8ec;
    break;
  case 2:
    *DAT_0001c8e8 = 0x8000;
    break;
  case 3:
    *DAT_0001c8e8 = DAT_0001c8ec;
    break;
  case 4:
    *DAT_0001c8e8 = 0x8000;
    break;
  case 5:
    uVar1 = DAT_0001c8ec;
    if ((*(uint *)(DAT_0001c8e4 + 0xda) & 0x80) != 0) {
      uVar1 = *DAT_0001c8dc;
    }
    *DAT_0001c8e8 =
         ((((uint)(*(int *)(DAT_0001c8e4 + 0xda) << 0xf) >> 0x17) + 1) *
         (uVar1 / ((*(uint *)(DAT_0001c8e4 + 0xda) & 0x1f) + 1))) /
         ((*(uint *)(DAT_0001c8e4 + 0xda) >> 0x1c) + 1);
  }
  return;
}



/* 0001c8f0 */

void FUN_0001c8f0(void)

{
  *DAT_0001c910 = *DAT_0001c910 | 0xf00000;
  FUN_0001c824();
  DAT_0001c910[-0x20] = 0xe000;
  return;
}



/* 0001c914 */

void TMRA_ClearStatus(int param_1,uint param_2)

{
  if ((((((param_1 != DAT_0001c978) && (param_1 != DAT_0001c97c)) && (param_1 != DAT_0001c980)) &&
       ((param_1 != DAT_0001c984 && (param_1 != DAT_0001c988)))) && (param_1 != DAT_0001c98c)) ||
     ((param_2 == 0 || ((DAT_0001c990 | param_2) != DAT_0001c990)))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_tm_0001c994,0x416);
  }
  *(byte *)(param_1 + 0x81) = *(byte *)(param_1 + 0x81) & ~((byte)param_2 & 0xc0);
  *(ushort *)(param_1 + 0x9c) = *(ushort *)(param_1 + 0x9c) & ~(ushort)(param_2 >> 0x10);
  return;
}



/* 0001c9bc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 TMRA_Init(int param_1,char *param_2)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if (((((param_1 != DAT_0001cb18) && (param_1 != DAT_0001cb1c)) && (param_1 != DAT_0001cb20)) &&
      ((param_1 != DAT_0001cb24 && (param_1 != DAT_0001cb28)))) && (param_1 != _DAT_0001cb2c)) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cb2f + 1,0x108);
  }
  if (param_2 != (char *)0x0) {
    if ((*param_2 != '\0') && (*param_2 != '\x01')) {
      FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cb2f + 1,0x10a);
    }
    if (*param_2 == '\0') {
      if ((param_2[2] != '\0') && (param_2[2] != '\x04')) {
        FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cb2f + 1,0x10d);
      }
      if ((param_2[3] != '\0') && (param_2[3] != '\x02')) {
        FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cb2f + 1,0x10e);
      }
      if ((((((param_2[1] != '\0') && (param_2[1] != '\x10')) && (param_2[1] != ' ')) &&
           (((param_2[1] != '0' && (param_2[1] != '@')) &&
            ((param_2[1] != 'P' && ((param_2[1] != '`' && (param_2[1] != 'p')))))))) &&
          (param_2[1] != -0x80)) && ((param_2[1] != -0x70 && (param_2[1] != -0x60)))) {
        FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cb2f + 1,0x10f);
      }
      *(char *)(param_1 + 0x80) = param_2[2] | param_2[3] | param_2[1];
    }
    else {
      if (((*(short *)(param_2 + 4) == 0) || ((*(ushort *)(param_2 + 4) | 0x1fff) != 0x1fff)) &&
         (*(short *)(param_2 + 4) != 0)) {
        FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cb2f + 1,0x115);
      }
      if (((*(short *)(param_2 + 6) == 0) || ((*(ushort *)(param_2 + 6) | 0x1fff) != 0x1fff)) &&
         (*(short *)(param_2 + 6) != 0)) {
        FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cb2f + 1,0x117);
      }
      *(undefined2 *)(param_1 + 0x88) = *(undefined2 *)(param_2 + 4);
      *(undefined2 *)(param_1 + 0x8c) = *(undefined2 *)(param_2 + 6);
    }
    TMRA_SetPeriodValue(param_1,*(undefined4 *)(param_2 + 8));
    uVar1 = 0;
  }
  return uVar1;
}



/* 0001cb58 */

void TMRA_IntCmd(int param_1,uint param_2,int param_3)

{
  byte bVar1;
  ushort uVar2;
  
  if ((((((param_1 != DAT_0001cbfc) && (param_1 != DAT_0001cc00)) && (param_1 != DAT_0001cc04)) &&
       ((param_1 != DAT_0001cc08 && (param_1 != DAT_0001cc0c)))) && (param_1 != DAT_0001cc10)) ||
     ((param_2 == 0 || ((DAT_0001cc14 | param_2) != DAT_0001cc14)))) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_tm_0001cc18,0x42b);
  }
  if ((param_3 != 0) && (param_3 != 1)) {
    FUN_0001159c(s____hc32_ll_driver_src_hc32_ll_tm_0001cc18,0x42c);
  }
  bVar1 = (byte)param_2 & 0x30;
  uVar2 = (ushort)(param_2 >> 0x10);
  if (param_3 == 1) {
    *(byte *)(param_1 + 0x81) = *(byte *)(param_1 + 0x81) | bVar1;
    *(ushort *)(param_1 + 0x90) = *(ushort *)(param_1 + 0x90) | uVar2;
  }
  else {
    *(byte *)(param_1 + 0x81) = *(byte *)(param_1 + 0x81) & ~bVar1;
    *(ushort *)(param_1 + 0x90) = *(ushort *)(param_1 + 0x90) & ~uVar2;
  }
  return;
}



/* 0001ccc0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void TMRA_SetPeriodValue(int param_1,undefined2 param_2)

{
  if ((((param_1 != DAT_0001cd00) && (param_1 != DAT_0001cd04)) && (param_1 != DAT_0001cd08)) &&
     (((param_1 != DAT_0001cd0c && (param_1 != DAT_0001cd10)) && (param_1 != _DAT_0001cd14)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cd17 + 1,0x33e);
  }
  *(undefined2 *)(param_1 + 4) = param_2;
  return;
}



/* 0001cd40 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void TMRA_Start(int param_1)

{
  if ((((param_1 != DAT_0001cd88) && (param_1 != DAT_0001cd8c)) && (param_1 != DAT_0001cd90)) &&
     (((param_1 != DAT_0001cd94 && (param_1 != DAT_0001cd98)) && (param_1 != _DAT_0001cd9c)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001cd9f + 1,0x458);
  }
  *(byte *)(param_1 + 0x80) = *(byte *)(param_1 + 0x80) | 1;
  return;
}



/* 0001cdc8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void TMRA_Stop(int param_1)

{
  if ((((param_1 != DAT_0001ce10) && (param_1 != DAT_0001ce14)) && (param_1 != DAT_0001ce18)) &&
     (((param_1 != DAT_0001ce1c && (param_1 != DAT_0001ce20)) && (param_1 != _DAT_0001ce24)))) {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_t_0001ce27 + 1,0x465);
  }
  *(byte *)(param_1 + 0x80) = *(byte *)(param_1 + 0x80) & 0xfe;
  return;
}



/* 0001ce50 */

undefined4 FUN_0001ce50(undefined *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xfffffffd;
  if (param_1 != (undefined *)0x0) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 2;
    *(undefined2 *)(param_1 + 4) = 0;
    *(undefined2 *)(param_1 + 6) = 0;
    *(undefined4 *)(param_1 + 8) = 0xffff;
    uVar1 = 0;
  }
  return uVar1;
}



/* 0001ce74 */

void FUN_0001ce74(void)

{
  undefined4 in_r3;
  
  FUN_000156ec();
  FUN_00015fde(((*DAT_0001cf2c - 100) - ((int)(*DAT_0001cf2c - 100) >> 0x1f)) * 0x8000 >> 0x10,
               ((*DAT_0001cf28 - 0x32) - ((int)(*DAT_0001cf28 - 0x32) >> 0x1f)) * 0x8000 >> 0x10,
               (int)(*DAT_0001cf2c - 100) / 2 + 100U & 0xffff,
               (int)(*DAT_0001cf28 - 0x32) / 2 + 0x32U & 0xffff,0x5458,in_r3);
  FUN_00016a4c(((*DAT_0001cf2c - 100) - ((int)(*DAT_0001cf2c - 100) >> 0x1f)) * 0x8000 >> 0x10,
               (int)(*DAT_0001cf2c - 100) / 2 + 100U & 0xffff,
               (int)(*DAT_0001cf28 - 0x32) / 2 + 0x11U & 0xffff,s_Test____0001cf30,0,0x5458);
  return;
}



/* 0001cf38 */

void FUN_0001cf38(undefined4 param_1)

{
  undefined4 local_24;
  uint local_20;
  undefined4 local_1c;
  undefined uStack_18;
  undefined local_17;
  undefined local_16;
  undefined local_15;
  undefined4 local_10;
  
  FCG_Fcg2PeriphClockCmd(4,1);
  FUN_0001ce50(&uStack_18);
  local_17 = 0x40;
  local_16 = 0;
  local_15 = 0;
  local_10 = param_1;
  TMRA_Init(DAT_0001cfe8,&uStack_18);
  local_24 = 0x101;
  local_20 = 0x50;
  local_1c = DAT_0001cfec;
  INTC_IrqSignIn(&local_24);
  if (-1 < (int)local_20) {
    *(int *)(DAT_0001cff0 + (local_20 >> 5) * 4) = 1 << (local_20 & 0x1f);
  }
  if ((int)local_20 < 0) {
    *(undefined *)(DAT_0001cff8 + ((local_20 & 0xf) - 4)) = 0x30;
  }
  else {
    *(undefined *)(DAT_0001cff4 + local_20) = 0x30;
  }
  if (-1 < (int)local_20) {
    *(int *)((local_20 >> 5) * 4 + -0x1fff1f00) = 1 << (local_20 & 0x1f);
  }
  TMRA_IntCmd(DAT_0001cfe8,0x20,1);
  return;
}



/* 0001cffc */

void FUN_0001cffc(int param_1)

{
  if (param_1 == 1) {
    *DAT_0001d044 = 0;
  }
  else if (param_1 == 2) {
    FUN_000172bc();
  }
  else if (param_1 == 3) {
    DAT_0001d044[1] = DAT_0001d044[1] + '\x01';
  }
  else if (param_1 == 4) {
    DAT_0001d044[1] = 4;
    FUN_000156ec();
    draw_settings_menu();
  }
  return;
}



/* 0001d048 */

void FUN_0001d048(void)

{
  FUN_0001ecb4(DAT_0001d054);
  return;
}



/* 0001d058 */

void FUN_0001d058(void)

{
  undefined2 local_18;
  undefined2 local_16;
  
  GPIO_StructInit(&local_18);
  local_18 = 0;
  local_16 = 2;
  GPIO_Init(2,0x1000,&local_18);
  GPIO_Init(2,0x400,&local_18);
  GPIO_Init(2,0x800,&local_18);
  return;
}



/* 0001d094 */

undefined4 check_packet_bcc(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  *(int *)(DAT_0001d0f0 + 0x10) = param_1 + 8;
  iVar1 = DAT_0001d0f0;
  *(uint *)(DAT_0001d0f0 + 4) = (uint)*(ushort *)(param_1 + 1);
  *(undefined *)(iVar1 + 8) = *(undefined *)(param_1 + 3);
  *(undefined *)(iVar1 + 9) = *(undefined *)(param_1 + 4);
  *(undefined *)(iVar1 + 10) = *(undefined *)(param_1 + 5);
  *(undefined *)(iVar1 + 0xb) = *(undefined *)(param_1 + 6);
  *(undefined *)(iVar1 + 0xc) = *(undefined *)(param_1 + 7);
  uVar2 = FUN_000102ec(*(undefined4 *)(iVar1 + 4),param_1 + 8);
  if (*(byte *)(DAT_0001d0f0 + 0xc) == uVar2) {
    uVar3 = 0;
  }
  else {
    FUN_0000e4b0(s_bcc_error_0001d0f4);
    FUN_0000e4b0(s_bcc_error__d__d_0001d100,uVar2,*(undefined *)(DAT_0001d0f0 + 0xc));
    uVar3 = 4;
  }
  return uVar3;
}



/* 0001d114 */

void FUN_0001d114(int param_1)

{
  GPIO_ResetPins(2,0x1000);
  if (param_1 == 0) {
    GPIO_ResetPins(2,0x400);
    GPIO_ResetPins(2,0x800);
  }
  else if (param_1 == 1) {
    GPIO_ResetPins(2,0x400);
    GPIO_SetPins(2,0x800);
  }
  else if (param_1 == 2) {
    GPIO_SetPins(2,0x400);
    GPIO_ResetPins(2,0x800);
  }
  else if (param_1 == 3) {
    GPIO_SetPins(2,0x400);
    GPIO_SetPins(2,0x800);
  }
  else {
    FUN_0001352c();
  }
  return;
}



/* 0001d194 */

void FUN_0001d194(int param_1,undefined param_2)

{
  undefined *puVar1;
  undefined uVar2;
  char cVar3;
  
  if (param_1 == 0) {
    cVar3 = '\x01';
    DAT_0001d210[8] = 0x4e;
  }
  else if (param_1 == 1) {
    cVar3 = '\x01';
    DAT_0001d210[8] = 0x59;
  }
  else if (param_1 == 2) {
    cVar3 = '\x03';
    FUN_0000e818(DAT_0001d210 + 8,&DAT_0001d214,3);
  }
  else {
    cVar3 = '\x01';
    DAT_0001d210[8] = 0x4e;
  }
  puVar1 = DAT_0001d210;
  *DAT_0001d210 = 0xda;
  puVar1[1] = cVar3;
  puVar1[2] = 0;
  puVar1[3] = *(undefined *)(DAT_0001d218 + 8);
  puVar1[4] = *(undefined *)(DAT_0001d218 + 9);
  puVar1[5] = param_2;
  puVar1[6] = 1;
  uVar2 = FUN_000102ec(cVar3,puVar1 + 8);
  DAT_0001d210[7] = uVar2;
  FUN_0001f1fc(DAT_0001d210,cVar3 + '\b');
  return;
}



/* 0001d21c */

void FUN_0001d21c(int param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined uVar2;
  
  puVar1 = DAT_0001d264;
  *DAT_0001d264 = 0xda;
  puVar1[1] = (char)param_1;
  puVar1[2] = (char)((uint)param_1 >> 8);
  puVar1[3] = 4;
  puVar1[4] = 5;
  puVar1[5] = 0;
  puVar1[6] = 0;
  uVar2 = FUN_000102ec(param_1,param_2);
  DAT_0001d264[7] = uVar2;
  FUN_0000e78e(DAT_0001d264 + 8,param_2,param_1);
  FUN_0001f1fc(DAT_0001d264,param_1 + 8U & 0xffff);
  return;
}



/* 0001d268 */

void FUN_0001d268(int param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined uVar2;
  
  puVar1 = DAT_0001d2b8;
  *DAT_0001d2b8 = 0xda;
  puVar1[1] = (char)param_1;
  puVar1[2] = (char)((uint)param_1 >> 8);
  puVar1[3] = *(undefined *)(DAT_0001d2bc + 8);
  puVar1[4] = *(undefined *)(DAT_0001d2bc + 9);
  puVar1[5] = *(undefined *)(DAT_0001d2bc + 10);
  puVar1[6] = 0;
  uVar2 = FUN_000102ec(param_1,param_2);
  DAT_0001d2b8[7] = uVar2;
  FUN_0000e78e(DAT_0001d2b8 + 8,param_2,param_1);
  FUN_0001f1fc(DAT_0001d2b8,param_1 + 8U & 0xffff);
  return;
}



/* 0001d2c0 */

void FUN_0001d2c0(undefined4 param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  uint local_10;
  undefined4 local_c;
  
  local_10 = param_3;
  local_c = param_4;
  FUN_00010dc0(&local_10);
  local_10 = local_10 & 0xffffff00;
  local_c = 0x66605301;
  FUN_00010d88(&local_10);
  CLK_SetUSBClockSrc(0xb0);
  return;
}



/* 0001d318 */

undefined FUN_0001d318(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined uVar1;
  uint uVar2;
  uint uVar3;
  undefined4 local_20;
  undefined4 uStack_1c;
  char acStack_1a [2];
  
  uStack_1c = param_4;
  local_20 = param_3;
  uVar3 = DAT_0001d374;
  for (uVar2 = 0; uVar2 < 7; uVar2 = uVar2 + 1 & 0xff) {
    *(char *)((int)&local_20 + (6 - uVar2)) = (char)uVar3 + (char)(uVar3 / 10) * -10 + '0';
    uVar3 = uVar3 / 10;
  }
  uVar3 = 0;
  while( true ) {
    if (6 < uVar3) {
      return 0;
    }
    if (*(char *)((int)&local_20 + uVar3) != *(char *)(param_1 + uVar3)) break;
    uVar3 = uVar3 + 1 & 0xff;
  }
  uVar1 = FUN_00012928(0,&local_20,7);
  return uVar1;
}



/* 0001d378 */

uint FUN_0001d378(uint param_1,int param_2)

{
  param_1 = param_1 | param_2 << 0xc;
  if (param_1 != 0) {
    param_1 = 4;
  }
  if ((uint)(param_2 << 1) >> 0x15 != 0) {
    param_1 = param_1 | 1;
  }
  if ((uint)(param_2 << 1) >> 0x15 == 0x7ff) {
    param_1 = param_1 | 2;
  }
  if (param_1 == 1) {
    param_1 = 5;
  }
  return param_1;
}



/* 0001d3a8 */

void FUN_0001d3a8(short param_1,short param_2,short param_3,short param_4,undefined4 param_5)

{
  FUN_00015d90(param_1 + param_3,param_2 + param_4,param_5);
  FUN_00015d90(param_1 - param_3,param_2 + param_4,param_5);
  FUN_00015d90(param_1 + param_3,param_2 - param_4,param_5);
  FUN_00015d90(param_1 - param_3,param_2 - param_4,param_5);
  FUN_00015d90(param_1 + param_4,param_2 + param_3,param_5);
  FUN_00015d90(param_1 - param_4,param_2 + param_3,param_5);
  FUN_00015d90(param_1 + param_4,param_2 - param_3,param_5);
  FUN_00015d90(param_1 - param_4,param_2 - param_3,param_5);
  return;
}



/* 0001d42c */

undefined4 FUN_0001d42c(int param_1)

{
  if (param_1 - 0x30U < 10) {
    return 1;
  }
  return 0;
}



/* 0001d43a */

void FUN_0001d43a(void)

{
  return;
}



/* 0001d43e */

void FUN_0001d43e(void)

{
  return;
}



/* 0001d442 */

undefined4 FUN_0001d442(undefined4 param_1,undefined4 param_2)

{
  undefined4 local_10;
  undefined4 uStack_c;
  
  local_10 = param_1;
  uStack_c = param_2;
  FUN_0001f1fc(&local_10,1);
  return local_10;
}



/* 0001d454 */

void FUN_0001d454(int param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  char cVar5;
  uint in_fpscr;
  float fVar6;
  float fVar7;
  undefined8 uVar8;
  
  iVar2 = FUN_000111c0(param_1);
  if ((iVar2 != 0) && (param_1 != 0)) {
    if (param_1 == 1) {
      FUN_0001ce74();
      GPIO_ResetPins(0,0x100);
      DDL_DelayMS(500);
      for (uVar4 = 0; uVar4 < 7; uVar4 = uVar4 + 1 & 0xff) {
        FUN_0001c708(uVar4);
        DDL_DelayMS(0x32);
        uVar3 = FUN_000130bc(6);
        fVar7 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x15) & 3);
        *(float *)(DAT_0001d730 + uVar4 * 4) =
             ((fVar7 * DAT_0001d724) / DAT_0001d728) * DAT_0001d72c;
      }
      GPIO_SetPins(0,0x100);
      GPIO_ResetPins(1,0x8000);
      DDL_DelayMS(400);
      for (uVar4 = 0; uVar4 < 7; uVar4 = uVar4 + 1 & 0xff) {
        FUN_0001c708(uVar4);
        DDL_DelayMS(0x32);
        uVar3 = FUN_000130bc(6);
        fVar7 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x15) & 3);
        *(float *)(DAT_0001d730 + (uVar4 + 8) * 4) =
             ((fVar7 * DAT_0001d724) / DAT_0001d728) * DAT_0001d72c;
      }
      GPIO_SetPins(1,0x8000);
      GPIO_ResetPins(1,0x4000);
      DDL_DelayMS(400);
      FUN_0001c708(3);
      DDL_DelayMS(100);
      uVar3 = FUN_000130bc(6);
      fVar7 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x15) & 3);
      *(float *)(DAT_0001d730 + 0x40) = ((fVar7 * DAT_0001d724) / DAT_0001d728) * DAT_0001d72c;
      FUN_0001c708(6);
      DDL_DelayMS(100);
      uVar3 = FUN_000130bc(6);
      fVar7 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x15) & 3);
      *(float *)(DAT_0001d730 + 0x44) = ((fVar7 * DAT_0001d724) / DAT_0001d728) * DAT_0001d72c;
      fVar7 = DAT_0001d734;
      for (bVar1 = 0; cVar5 = 3 < bVar1, bVar1 < 4; bVar1 = bVar1 + 1) {
        FUN_0001c708(2);
        DDL_DelayMS(0x32);
        uVar3 = FUN_000130bc(6);
        fVar6 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x15) & 3);
        fVar7 = fVar7 + ((fVar6 * DAT_0001d724) / DAT_0001d728) * DAT_0001d72c;
        FUN_000130bc(7);
      }
      uVar8 = FUN_000204b0(fVar7 / 4.0);
      FUN_00020270((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),(int)DAT_0001d738,
                   (int)((ulonglong)DAT_0001d738 >> 0x20));
      if (cVar5 == '\0') {
        uVar8 = FUN_000204b0(fVar7 / 4.0);
        FUN_000202dc((int)uVar8,(int)((ulonglong)uVar8 >> 0x20),(int)DAT_0001d738,
                     (int)((ulonglong)DAT_0001d738 >> 0x20));
        uVar3 = FUN_0001fb58();
        *(undefined4 *)(DAT_0001d730 + 0x48) = uVar3;
      }
      else {
        *(float *)(DAT_0001d730 + 0x48) = fVar7 / 4.0;
      }
      GPIO_SetPins(1,0x4000);
      FUN_0001c1bc();
      FUN_0001c314();
    }
    else if (param_1 == 2) {
      FUN_0001ce74();
      GPIO_ResetPins(1,0x4000);
      DDL_DelayMS(500);
      for (uVar4 = 0; uVar4 < 7; uVar4 = uVar4 + 1 & 0xff) {
        FUN_0001c708(uVar4);
        DDL_DelayMS(0x32);
        uVar3 = FUN_000130bc(7);
        fVar7 = (float)VectorUnsignedToFloat(uVar3,(byte)(in_fpscr >> 0x15) & 3);
        *(float *)(DAT_0001d740 + uVar4 * 4) =
             ((fVar7 * DAT_0001d724) / DAT_0001d728) * DAT_0001d72c;
      }
      GPIO_SetPins(1,0x4000);
      draw_lightning_label();
      FUN_00018f18();
    }
  }
  return;
}



/* 0001d744 */

void app_main_loop(void)

{
  undefined uVar1;
  int iVar2;
  uint uVar3;
  undefined4 in_r3;
  undefined4 local_c;
  
  local_c = in_r3;
  FUN_00016544(0xff);
  FUN_00010490();
  FUN_000170c0();
  FUN_00010812();
  init_lcd_spi3_dma();
  init_lcd_gpio_and_panel();
  init_button_gpio();
  FUN_00015118();
  FUN_00012ab2();
  FUN_0000fabc();
  FUN_0000fc34();
  FUN_0001cf38(0xf423);
  local_c = 0;
  FUN_0001e128(DAT_0001d834,&local_c,DAT_0001d830,DAT_0001d82c,DAT_0001d828);
  FUN_000151cc(DAT_0001d838);
  do {
    iVar2 = EFM_GetStatus(0x100);
  } while (iVar2 != 1);
  EFM_FWMC_Cmd();
  FUN_00016aba();
  FUN_000166a4();
  FUN_000145cc();
  FUN_0001d058();
  enableIRQinterrupts();
  FUN_00013350();
  TMRA_Start(DAT_0001d83c);
  DDL_DelayMS(0x32);
  draw_splash_screen();
  DDL_DelayMS(100);
  FUN_00018cb8();
  FUN_000107e4();
  FUN_0000fbc4();
  FUN_000133c8();
  FUN_0000f9fc();
  DDL_DelayMS(0x32);
  do {
    FUN_00018958();
    uVar1 = FUN_00011870();
    FUN_0001d454(uVar1);
    FUN_00013328();
    uVar3 = read_button_event();
    FUN_0001031c();
    if (uVar3 != 0) {
      FUN_000107e4();
      *(undefined4 *)(DAT_0001d840 + 8) = 0;
      FUN_000166fc(uVar3 & 0xff);
    }
    FUN_00017afc();
  } while( true );
}



/* 0001d844 */

void FUN_0001d844(undefined4 param_1)

{
  ushort uVar1;
  uint uVar2;
  
  if (*DAT_0001d8fc != '\x01') {
    if (*DAT_0001d900 == 0x800) {
      *DAT_0001d900 = 0;
    }
    if (*DAT_0001d900 == *DAT_0001d904) {
      *DAT_0001d8fc = '\0';
    }
    else {
      if (*DAT_0001d904 < *DAT_0001d900) {
        *DAT_0001d908 = 0x800 - *DAT_0001d900;
      }
      else {
        *DAT_0001d908 = *DAT_0001d904 - *DAT_0001d900;
      }
      if (*DAT_0001d908 < 0x40) {
        uVar1 = *(ushort *)DAT_0001d900;
        uVar2 = (uint)*(ushort *)DAT_0001d908;
        *DAT_0001d900 = *DAT_0001d900 + *DAT_0001d908;
        *DAT_0001d908 = 0;
      }
      else {
        uVar1 = *(ushort *)DAT_0001d900;
        uVar2 = 0x3f;
        *DAT_0001d900 = *DAT_0001d900 + 0x3f;
        *DAT_0001d908 = *DAT_0001d908 - 0x3f;
      }
      *DAT_0001d8fc = '\x01';
      FUN_0001e328(param_1,0x82,DAT_0001d90c + (uint)uVar1,uVar2);
      *DAT_0001d910 = uVar2;
    }
  }
  return;
}



/* 0001d914 */

void FUN_0001d914(int *param_1)

{
  *(undefined4 *)(*param_1 + 0x24) = 0x80;
  *(undefined4 *)(*param_1 + 0x28) = DAT_0001d958;
  *(undefined4 *)(*param_1 + 0x104) = 0xc0;
  *(undefined4 *)(*param_1 + 0x108) = 0x2000c0;
  *(undefined4 *)(*param_1 + 0x10c) = 0xe0;
  *(undefined4 *)(*param_1 + 0x110) = 0xe0;
  *(undefined4 *)(*param_1 + 0x114) = 0x2000e0;
  return;
}



/* 0001d95c */

void FUN_0001d95c(int param_1,uint param_2)

{
  **(uint **)(param_1 + 0xc) = **(uint **)(param_1 + 0xc) & 0xfffff80f | (param_2 & 0x7f) << 4;
  return;
}



/* 0001d96e */

void FUN_0001d96e(void)

{
  undefined auStack_20 [16];
  undefined2 local_10;
  
  FUN_00016544(199);
  FUN_00010490();
  FUN_00010688();
  FUN_0001d2c0();
  GPIO_StructInit(auStack_20);
  local_10 = 0x8000;
  GPIO_Init(0,0x800,auStack_20);
  GPIO_Init(0,0x1000,auStack_20);
  GPIO_SetFunc(0,0x200,10);
  FCG_Fcg1PeriphClockCmd(0x100);
  return;
}



/* 0001d9c4 */

void FUN_0001d9c4(void)

{
  undefined4 local_18;
  uint local_14;
  undefined4 local_10;
  
  local_14 = 0x1e;
  local_18 = 0x113;
  local_10 = DAT_0001da3c;
  INTC_IrqSignIn(&local_18);
  if (-1 < (int)local_14) {
    *(int *)(DAT_0001da40 + (local_14 >> 5) * 4) = 1 << (local_14 & 0x1f);
  }
  if ((int)local_14 < 0) {
    *(undefined *)(DAT_0001da48 + ((local_14 & 0xf) - 4)) = 0xf0;
  }
  else {
    *(undefined *)(DAT_0001da44 + local_14) = 0xf0;
  }
  if (-1 < (int)local_14) {
    *(int *)((local_14 >> 5) * 4 + -0x1fff1f00) = 1 << (local_14 & 0x1f);
  }
  return;
}



/* 0001da4c */

void FUN_0001da4c(int param_1,byte *param_2)

{
  uint *puVar1;
  uint uVar2;
  
  if (param_2[1] == 1) {
    puVar1 = *(uint **)(param_1 + 0xc + (uint)*param_2 * 4);
  }
  else {
    puVar1 = *(uint **)(param_1 + 0x3c + (uint)*param_2 * 4);
  }
  uVar2 = *puVar1 & 0xffdfffff;
  if ((param_2[2] == 3) || (param_2[2] == 2)) {
    uVar2 = uVar2 | 0x10000000;
  }
  *puVar1 = uVar2;
  return;
}



/* 0001da86 */

void FUN_0001da86(int param_1,int param_2)

{
  if ((*(char *)(param_1 + 0xe0) == '\x02') || (*(char *)(param_1 + 0xe0) == '\x03')) {
    if (*(short *)(param_2 + 2) == 1) {
      *(undefined *)(param_1 + 0xe2) = 0;
      (**(code **)(*(int *)(param_1 + 0x4bc) + 8))(param_1,param_2);
      FUN_0001dc9c(param_1);
    }
  }
  else {
    FUN_0001dc66(param_1);
  }
  return;
}



/* 0001dac8 */

void FUN_0001dac8(int param_1,uint param_2)

{
  uint uVar1;
  undefined *puVar2;
  undefined local_18;
  char local_14;
  
  uVar1 = param_2 & 0x7f;
  local_14 = (char)((int)param_2 >> 7);
  local_18 = (undefined)uVar1;
  if (local_14 == '\0') {
    puVar2 = (undefined *)(param_1 + 0x2c4 + uVar1 * 0x28);
  }
  else {
    puVar2 = (undefined *)(param_1 + 0xe4 + uVar1 * 0x28);
  }
  puVar2[3] = 0;
  *puVar2 = local_18;
  if (local_14 == '\0') {
    puVar2[1] = 0;
  }
  else {
    puVar2[1] = 1;
  }
  FUN_0001da4c(param_1 + 8,puVar2);
  return;
}



/* 0001db26 */

void FUN_0001db26(int param_1,undefined4 param_2)

{
  FUN_0001dc3c(param_1 + 8,param_2);
  return;
}



/* 0001db38 */

void FUN_0001db38(int *param_1)

{
  bool bVar1;
  uint uVar2;
  uint local_18;
  
  bVar1 = false;
  local_18 = 0;
  do {
    FUN_0001f988(1);
    local_18 = local_18 + 1;
    if (DAT_0001dbb8 < local_18) {
      bVar1 = true;
    }
  } while ((*(uint *)(*param_1 + 0x10) & 0x80000000) == 0);
  if (!bVar1) {
    local_18 = 0;
    *(uint *)(*param_1 + 0x10) = *(uint *)(*param_1 + 0x10) | 1;
    do {
      uVar2 = *(uint *)(*param_1 + 0x10);
      if (DAT_0001dbb8 < local_18) break;
      local_18 = local_18 + 1;
      FUN_0001f988(1);
    } while ((uVar2 & 1) != 0);
    FUN_0001f988(3);
  }
  return;
}



/* 0001dc18 */

void FUN_0001dc18(int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0xf4) = param_3;
  *(undefined4 *)(param_1 + 0xf0) = param_3;
  *(undefined *)(param_1 + 0xde) = 2;
  FUN_0001e328(param_1,0,param_2,param_3);
  return;
}



/* 0001dc3c */

void FUN_0001dc3c(int param_1,int param_2)

{
  if (param_2 == 0) {
    *(uint *)(*(int *)(param_1 + 4) + 4) = *(uint *)(*(int *)(param_1 + 4) + 4) & 0xfffffffd;
  }
  else {
    *(uint *)(*(int *)(param_1 + 4) + 4) = *(uint *)(*(int *)(param_1 + 4) + 4) | 2;
  }
  FUN_0001ed76(3);
  return;
}



/* 0001dc66 */

void FUN_0001dc66(undefined4 param_1)

{
  FUN_0001f5d4(param_1,0x80);
  FUN_0001f5d4(param_1,0);
  FUN_0001e4a8(param_1);
  return;
}



/* 0001dc82 */

void FUN_0001dc82(int param_1)

{
  *(undefined *)(param_1 + 0xde) = 5;
  FUN_0001f03a(param_1,0,param_1 + 0x4a4);
  return;
}



/* 0001dc9c */

void FUN_0001dc9c(int param_1)

{
  *(undefined *)(param_1 + 0xde) = 4;
  FUN_0001e328(param_1,0,param_1 + 0x4a4);
  return;
}



/* 0001dcb8 */

void FUN_0001dcb8(int param_1,int param_2)

{
  if (param_2 == 0) {
    if (*(char *)(param_1 + 0xde) == '\x02') {
      if (*(uint *)(param_1 + 0xec) < *(uint *)(param_1 + 0xf0)) {
        *(int *)(param_1 + 0xf0) = *(int *)(param_1 + 0xf0) - *(int *)(param_1 + 0xec);
        if (*(char *)(param_1 + 2) == '\x01') {
          *(int *)(param_1 + 0x108) = *(int *)(param_1 + 0x108) + *(int *)(param_1 + 0xec);
        }
        FUN_0001e328(param_1,0,*(undefined4 *)(param_1 + 0x108),*(undefined4 *)(param_1 + 0xf0));
      }
      else if (((*(uint *)(param_1 + 0xf4) ==
                 *(uint *)(param_1 + 0xec) * (*(uint *)(param_1 + 0xf4) / *(uint *)(param_1 + 0xec))
                ) && (*(uint *)(param_1 + 0xec) <= *(uint *)(param_1 + 0xf4))) &&
              (*(uint *)(param_1 + 0xf4) < *(uint *)(param_1 + 0xf8))) {
        FUN_0001e328(param_1,0,0);
        *(undefined4 *)(param_1 + 0xf8) = 0;
      }
      else {
        if ((*(char *)(param_1 + 0xe0) == '\x03') &&
           (*(int *)(*(int *)(param_1 + 0x4bc) + 0xc) != 0)) {
          (**(code **)(*(int *)(param_1 + 0x4bc) + 0xc))(param_1);
        }
        FUN_0001dc82(param_1);
      }
    }
    if (*(char *)(param_1 + 0xe3) == '\x01') {
      *(undefined4 *)(*(int *)(param_1 + 0xc) + 4) = *DAT_0001dd84;
      *(undefined *)(param_1 + 0xe3) = 0;
    }
  }
  else if ((*(char *)(param_1 + 0xe0) == '\x03') &&
          (*(int *)(*(int *)(param_1 + 0x4bc) + 0x1c) != 0)) {
    (**(code **)(*(int *)(param_1 + 0x4bc) + 0x1c))(param_1,param_2);
  }
  return;
}



/* 0001dd88 */

void FUN_0001dd88(int param_1,int param_2)

{
  undefined2 uVar1;
  
  if (param_2 == 0) {
    if (*(char *)(param_1 + 0xde) == '\x03') {
      if (*(uint *)(param_1 + 0x2cc) < *(uint *)(param_1 + 0x2d0)) {
        *(int *)(param_1 + 0x2d0) = *(int *)(param_1 + 0x2d0) - *(int *)(param_1 + 0x2cc);
        if (*(char *)(param_1 + 2) == '\x01') {
          *(int *)(param_1 + 0x2e8) = *(int *)(param_1 + 0x2e8) + *(int *)(param_1 + 0x2cc);
        }
        if (*(uint *)(param_1 + 0x2d0) < *(uint *)(param_1 + 0x2cc)) {
          uVar1 = (undefined2)*(undefined4 *)(param_1 + 0x2d0);
        }
        else {
          uVar1 = (undefined2)*(undefined4 *)(param_1 + 0x2cc);
        }
        FUN_0001f03a(param_1,0,*(undefined4 *)(param_1 + 0x2e8),uVar1);
      }
      else {
        *(undefined4 *)(param_1 + 0x2d0) = 0;
        if ((*(char *)(param_1 + 0xe0) == '\x03') &&
           (*(int *)(*(int *)(param_1 + 0x4bc) + 0x10) != 0)) {
          (**(code **)(*(int *)(param_1 + 0x4bc) + 0x10))(param_1);
        }
        FUN_0001dc9c(param_1);
      }
    }
  }
  else if ((*(char *)(param_1 + 0xe0) == '\x03') &&
          (*(int *)(*(int *)(param_1 + 0x4bc) + 0x20) != 0)) {
    (**(code **)(*(int *)(param_1 + 0x4bc) + 0x20))(param_1,param_2);
  }
  return;
}



/* 0001de1c */

void FUN_0001de1c(void)

{
  if (*DAT_0001de40 != 0xff) {
    FUN_0001fa90(*DAT_0001de40,DAT_0001de48,*DAT_0001de44);
    *DAT_0001de40 = 0xff;
  }
  return;
}



/* 0001de4c */

void FUN_0001de4c(undefined4 param_1)

{
  ushort uVar1;
  uint uVar2;
  
  if (*DAT_0001dee4 == '\x01') {
    if (*DAT_0001dee8 == 0) {
      if (*DAT_0001deec == 0x40) {
        FUN_0001e328(param_1,0x82,0);
        *DAT_0001deec = 0;
      }
      else {
        *DAT_0001dee4 = '\0';
      }
    }
    else {
      if (*DAT_0001dee8 < 0x40) {
        uVar1 = *(ushort *)DAT_0001def0;
        uVar2 = (uint)*(ushort *)DAT_0001dee8;
        *DAT_0001def0 = *DAT_0001def0 + *DAT_0001dee8;
        *DAT_0001dee8 = 0;
      }
      else {
        uVar1 = *(ushort *)DAT_0001def0;
        uVar2 = 0x3f;
        *DAT_0001def0 = *DAT_0001def0 + 0x3f;
        *DAT_0001dee8 = *DAT_0001dee8 - 0x3f;
      }
      FUN_0001e328(param_1,0x82,DAT_0001def4 + (uint)uVar1,uVar2);
      *DAT_0001deec = uVar2;
    }
  }
  return;
}



/* 0001def8 */

void FUN_0001def8(int param_1,int param_2)

{
  ushort uVar1;
  uint uVar2;
  
  uVar1 = *(ushort *)(param_1 + param_2 * 0x28 + 0x2e4);
  FUN_0001f03a(param_1,1,DAT_0001df38,0x40);
  for (uVar2 = 0; uVar2 < uVar1; uVar2 = uVar2 + 1 & 0xffff) {
    FUN_00012248(DAT_0001df3c,*(undefined *)(DAT_0001df38 + uVar2));
  }
  return;
}



/* 0001df40 */

void FUN_0001df40(undefined4 param_1)

{
  FUN_0001f54e(param_1,0x82);
  FUN_0001f54e(param_1,1);
  FUN_0001f54e(param_1,0x85);
  return;
}



/* 0001e0e0 */

void FUN_0001e0e0(int param_1,undefined4 param_2,char param_3)

{
  if (param_3 == '\x01') {
    (***(code ***)(param_1 + 0x4bc))(param_1);
    (**(code **)(*(int *)(param_1 + 0x4c0) + 8))();
  }
  else if (param_3 == '\0') {
    (**(code **)(*(int *)(param_1 + 0x4bc) + 4))(param_1);
  }
  return;
}



/* 0001e128 */

void FUN_0001e128(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5)

{
  FUN_0001d96e(param_1,param_2);
  *(undefined4 *)(param_1 + 0x4bc) = param_4;
  *(undefined4 *)(param_1 + 0x4c0) = param_5;
  *(undefined4 *)(param_1 + 0x4c4) = param_3;
  FUN_0001eb3c(param_1,param_2);
  (***(code ***)(param_1 + 0x4c0))();
  *(undefined *)(param_1 + 0xde) = 0;
  FUN_0001d9c4(param_1);
  return;
}



/* 0001e16c */

undefined4 init_cdc_interface(undefined4 param_1)

{
  FUN_0001e9e8(s_CDC_Interface_0001e184,DAT_0001e180,param_1);
  return DAT_0001e180;
}



/* 0001e1ec */

void FUN_0001e1ec(int param_1)

{
  (**(code **)(*(int *)(param_1 + 0x4c0) + 0x10))();
  *(undefined *)(param_1 + 0xe0) = *(undefined *)(param_1 + 0xdf);
  return;
}



/* 0001e202 */

void FUN_0001e202(int param_1)

{
  FUN_0001edbc(param_1,0,0x40);
  FUN_0001edbc(param_1,0x80,0x40,0);
  *(undefined *)(param_1 + 0xe0) = 1;
  (**(code **)(*(int *)(param_1 + 0x4c0) + 4))();
  return;
}



/* 0001e230 */

undefined4 FUN_0001e230(undefined4 param_1)

{
  FUN_0001e9e8(s_00000000050C_0001e248,DAT_0001e244,param_1);
  return DAT_0001e244;
}



/* 0001e282 */

void FUN_0001e282(int param_1,int param_2)

{
  uint uVar1;
  
  for (uVar1 = 0; (int)uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
    if ((**(uint **)(param_1 + 0xc + uVar1 * 4) & 0x80000000) == 0) {
      **(undefined4 **)(param_1 + 0xc + uVar1 * 4) = 0;
    }
    else {
      **(undefined4 **)(param_1 + 0xc + uVar1 * 4) = 0x48000000;
    }
    *(undefined4 *)(*(int *)(param_1 + 0xc + uVar1 * 4) + 0x10) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0xc + uVar1 * 4) + 8) = 0xff;
  }
  for (uVar1 = 0; (int)uVar1 < param_2; uVar1 = uVar1 + 1 & 0xff) {
    if ((**(uint **)(param_1 + 0x3c + uVar1 * 4) & 0x80000000) == 0) {
      **(undefined4 **)(param_1 + 0x3c + uVar1 * 4) = 0;
    }
    else {
      **(undefined4 **)(param_1 + 0x3c + uVar1 * 4) = 0x48000000;
    }
    *(undefined4 *)(*(int *)(param_1 + 0x3c + uVar1 * 4) + 0x10) = 0;
    *(undefined4 *)(*(int *)(param_1 + 0x3c + uVar1 * 4) + 8) = 0xff;
  }
  return;
}



/* 0001e328 */

void FUN_0001e328(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  char local_20;
  
  local_20 = (char)(param_2 & 0x7f);
  pcVar1 = (char *)(param_1 + 0xe4 + (param_2 & 0x7f) * 0x28);
  pcVar1[1] = '\x01';
  *pcVar1 = local_20;
  *(undefined4 *)(pcVar1 + 0x24) = param_3;
  *(undefined4 *)(pcVar1 + 0x18) = param_3;
  *(undefined4 *)(pcVar1 + 0x20) = 0;
  *(undefined4 *)(pcVar1 + 0x1c) = param_4;
  if (local_20 == '\0') {
    FUN_0001e4f0(param_1 + 8,pcVar1,*(undefined *)(param_1 + 2));
  }
  else {
    FUN_0001e6b0(param_1 + 8,pcVar1,*(undefined *)(param_1 + 2));
  }
  return;
}



/* 0001e384 */

void FUN_0001e384(int *param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = 0;
  *(undefined4 *)(*param_1 + 0x18) = 0;
  *(undefined4 *)(*param_1 + 0x14) = 0xbfffffff;
  *(undefined4 *)(*param_1 + 0x14) = 0xbfffffff;
  *(undefined4 *)(*param_1 + 0x18) = DAT_0001e3c0;
  if (param_2 == 0) {
    uVar1 = 0x10;
  }
  *(uint *)(*param_1 + 0x18) = *(uint *)(*param_1 + 0x18) | uVar1 | DAT_0001e3c4 | 0x40000000;
  return;
}



/* 0001e3c8 */

void FUN_0001e3c8(int param_1,int param_2)

{
  **(uint **)(param_1 + 4) = **(uint **)(param_1 + 4) & 0xffffe7ff;
  if (*(char *)(param_2 + 4) == '\x01') {
    **(uint **)(param_1 + 4) = **(uint **)(param_1 + 4) & 0xfffffffc;
  }
  else {
    **(uint **)(param_1 + 4) = **(uint **)(param_1 + 4) | 3;
  }
  if (*(char *)(param_2 + 5) == '\0') {
    FUN_0001d914(param_1);
  }
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x10) = 0;
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x14) = 0;
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x18) = 0xffffffff;
  *(undefined4 *)(*(int *)(param_1 + 4) + 0x1c) = 0;
  FUN_0001e282(param_1,*(undefined *)(param_2 + 1));
  *(uint *)(*(int *)(param_1 + 4) + 4) = *(uint *)(*(int *)(param_1 + 4) + 4) & 0xfffffffd;
  FUN_0001e384(param_1,*(undefined *)(param_2 + 2));
  return;
}



/* 0001e446 */

void FUN_0001e446(int param_1)

{
  FUN_0001e46c(param_1 + 8);
  *(uint *)(*(int *)(param_1 + 8) + 0xc) = *(uint *)(*(int *)(param_1 + 8) + 0xc) | 0x3c00;
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0x2000;
  return;
}



/* 0001e46c */

void FUN_0001e46c(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = *(uint *)(*(int *)(param_1 + 4) + 8) & 6;
  uVar2 = **(uint **)(param_1 + 0xc);
  if (((uVar1 == 0) || (uVar1 == 2)) || (uVar1 == 6)) {
    uVar2 = uVar2 & 0xfffff800;
  }
  else if (uVar1 == 4) {
    uVar2 = uVar2 & 0xfffff800 | 3;
  }
  **(uint **)(param_1 + 0xc) = uVar2;
  *(uint *)(*(int *)(param_1 + 4) + 4) = *(uint *)(*(int *)(param_1 + 4) + 4) | 0x100;
  return;
}



/* 0001e4a8 */

void FUN_0001e4a8(int param_1)

{
  *(undefined4 *)(param_1 + 0x2e0) = 0x40;
  *(undefined4 *)(param_1 + 0x2d0) = 0x40;
  *(undefined4 *)(param_1 + 0x2d4) = 0x40;
  FUN_0001e4cc(param_1 + 8,*(undefined *)(param_1 + 2),param_1 + 0x4a4);
  return;
}



/* 0001e4cc */

void FUN_0001e4cc(int param_1,int param_2,undefined4 param_3)

{
  *(undefined4 *)(*(int *)(param_1 + 0x3c) + 0x10) = DAT_0001e4ec;
  if (param_2 == 1) {
    *(undefined4 *)(*(int *)(param_1 + 0x3c) + 0x14) = param_3;
    **(uint **)(param_1 + 0x3c) = **(uint **)(param_1 + 0x3c) | 0x80008000;
  }
  return;
}



/* 0001e4f0 */

void FUN_0001e4f0(int param_1,byte *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (param_2[1] == 1) {
    uVar2 = **(uint **)(param_1 + 0xc);
    if (*(int *)(param_2 + 0x1c) == 0) {
      uVar1 = 0x80000;
    }
    else {
      if (*(uint *)(param_2 + 8) < *(uint *)(param_2 + 0x1c)) {
        *(undefined4 *)(param_2 + 0x1c) = *(undefined4 *)(param_2 + 8);
        uVar1 = *(uint *)(param_2 + 8);
      }
      else {
        uVar1 = *(uint *)(param_2 + 0x1c);
      }
      uVar1 = uVar1 | 0x80000;
    }
    *(uint *)(*(int *)(param_1 + 0xc) + 0x10) =
         *(uint *)(*(int *)(param_1 + 0xc) + 0x10) & 0xe0000000 | uVar1 & 0x1fffffff;
    if (param_3 == 1) {
      *(undefined4 *)(*(int *)(param_1 + 0xc + (uint)*param_2 * 4) + 0x14) =
           *(undefined4 *)(param_2 + 0x18);
    }
    **(uint **)(param_1 + 0xc) = uVar2 | 0x84000000;
    if ((param_3 == 0) && (*(int *)(param_2 + 0x1c) != 0)) {
      *(uint *)(*(int *)(param_1 + 4) + 0x34) =
           *(uint *)(*(int *)(param_1 + 4) + 0x34) | 1 << *param_2;
    }
  }
  else {
    uVar2 = **(uint **)(param_1 + 0x3c);
    if (*(int *)(param_2 + 0x1c) == 0) {
      uVar1 = 0;
    }
    else {
      if (*(uint *)(param_2 + 0xc) < *(uint *)(param_2 + 8)) {
        uVar3 = *(undefined4 *)(param_2 + 0xc);
      }
      else {
        uVar3 = *(undefined4 *)(param_2 + 8);
      }
      *(undefined4 *)(param_2 + 0x1c) = uVar3;
      uVar1 = *(uint *)(param_2 + 0x1c);
    }
    *(uint *)(*(int *)(param_1 + 0x3c + (uint)*param_2 * 4) + 0x10) =
         *(uint *)(*(int *)(param_1 + 0x3c + (uint)*param_2 * 4) + 0x10) & 0xe0000000 |
         uVar1 & 0x1fffffff | 0x80000;
    if (param_3 == 1) {
      *(undefined4 *)(*(int *)(param_1 + 0x3c + (uint)*param_2 * 4) + 0x14) =
           *(undefined4 *)(param_2 + 0x18);
    }
    **(uint **)(param_1 + 0x3c + (uint)*param_2 * 4) = uVar2 | 0x84000000;
  }
  return;
}



/* 0001e5f4 */

void FUN_0001e5f4(int param_1,byte *param_2)

{
  uint *puVar1;
  uint uVar2;
  
  if (param_2[1] == 1) {
    puVar1 = *(uint **)(param_1 + 0xc + (uint)*param_2 * 4);
    uVar2 = (uint)*param_2;
  }
  else {
    puVar1 = *(uint **)(param_1 + 0x3c + (uint)*param_2 * 4);
    uVar2 = *param_2 + 0x10 & 0xff;
  }
  if ((*puVar1 & 0x8000) == 0) {
    *puVar1 = *(uint *)(param_2 + 8) | (uint)param_2[2] << 0x12 |
              (uint)*(ushort *)(param_2 + 6) << 0x16 | 0x10008000;
  }
  *(uint *)(*(int *)(param_1 + 4) + 0x1c) = *(uint *)(*(int *)(param_1 + 4) + 0x1c) | 1 << uVar2;
  return;
}



/* 0001e650 */

void FUN_0001e650(int param_1,byte *param_2)

{
  uint uVar1;
  
  if (param_2[1] == 1) {
    **(uint **)(param_1 + 0xc + (uint)*param_2 * 4) =
         **(uint **)(param_1 + 0xc + (uint)*param_2 * 4) & 0xffff7fff;
    uVar1 = (uint)*param_2;
  }
  else {
    **(uint **)(param_1 + 0x3c + (uint)*param_2 * 4) =
         **(uint **)(param_1 + 0x3c + (uint)*param_2 * 4) & 0xffff7fff;
    uVar1 = *param_2 + 0x10 & 0xff;
  }
  *(uint *)(*(int *)(param_1 + 4) + 0x1c) = *(uint *)(*(int *)(param_1 + 4) + 0x1c) & ~(1 << uVar1);
  return;
}



/* 0001e6b0 */

void FUN_0001e6b0(int param_1,byte *param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_2[1] == 1) {
    uVar1 = **(uint **)(param_1 + 0xc + (uint)*param_2 * 4);
    if (*(int *)(param_2 + 0x1c) == 0) {
      uVar3 = 0x80000;
    }
    else {
      uVar3 = *(uint *)(param_2 + 0x1c) |
              (*(int *)(param_2 + 0x1c) + -1 + *(uint *)(param_2 + 8)) / *(uint *)(param_2 + 8) <<
              0x13;
    }
    *(uint *)(*(int *)(param_1 + 0xc + (uint)*param_2 * 4) + 0x10) =
         *(uint *)(*(int *)(param_1 + 0xc + (uint)*param_2 * 4) + 0x10) & 0xe0000000 |
         uVar3 & 0x1fffffff;
    if (param_3 == 1) {
      *(undefined4 *)(*(int *)(param_1 + 0xc + (uint)*param_2 * 4) + 0x14) =
           *(undefined4 *)(param_2 + 0x18);
    }
    else if ((param_2[2] != 1) && (*(int *)(param_2 + 0x1c) != 0)) {
      *(uint *)(*(int *)(param_1 + 4) + 0x34) =
           *(uint *)(*(int *)(param_1 + 4) + 0x34) | 1 << *param_2;
    }
    if (param_2[2] == 1) {
      if (*(int *)(*(int *)(param_1 + 4) + 8) << 0x17 < 0) {
        uVar1 = uVar1 | 0x10000000;
      }
      else {
        uVar1 = uVar1 | 0x20000000;
      }
    }
    **(uint **)(param_1 + 0xc + (uint)*param_2 * 4) = uVar1 | 0x84000000;
    if (param_2[2] == 1) {
      FUN_0001fa5c(param_1,*(undefined4 *)(param_2 + 0x24),*param_2,*(undefined2 *)(param_2 + 0x1c),
                   param_3);
    }
  }
  else {
    uVar1 = **(uint **)(param_1 + 0x3c + (uint)*param_2 * 4);
    if (*(int *)(param_2 + 0x1c) == 0) {
      uVar3 = *(uint *)(param_2 + 8) | 0x80000;
    }
    else {
      uVar3 = (uint)(*(int *)(param_2 + 8) + -1 + *(int *)(param_2 + 0x1c)) / *(uint *)(param_2 + 8)
      ;
      uVar2 = *(int *)(param_2 + 8) * uVar3;
      uVar3 = uVar2 | uVar3 << 0x13;
      *(uint *)(param_2 + 0x1c) = uVar2;
    }
    *(uint *)(*(int *)(param_1 + 0x3c + (uint)*param_2 * 4) + 0x10) =
         *(uint *)(*(int *)(param_1 + 0x3c + (uint)*param_2 * 4) + 0x10) & 0xe0000000 |
         uVar3 & 0x1fffffff;
    if (param_3 == 1) {
      *(undefined4 *)(*(int *)(param_1 + 0x3c + (uint)*param_2 * 4) + 0x14) =
           *(undefined4 *)(param_2 + 0x18);
    }
    if (param_2[2] == 1) {
      if (param_2[5] == 0) {
        uVar1 = uVar1 | 0x10000000;
      }
      else {
        uVar1 = uVar1 | 0x20000000;
      }
    }
    **(uint **)(param_1 + 0x3c + (uint)*param_2 * 4) = uVar1 | 0x84000000;
  }
  return;
}



/* 0001e810 */

void FUN_0001e810(int param_1,int param_2)

{
  if (*(short *)(param_2 + 6) == 1) {
    if (*(char *)(param_1 + 0xe0) == '\x02') {
      FUN_0001dc18(param_1,DAT_0001e858,1);
    }
    else if (*(char *)(param_1 + 0xe0) == '\x03') {
      FUN_0001dc18(param_1,param_1 + 0xdc,1);
    }
    else {
      FUN_0001dc66(param_1);
    }
  }
  else {
    FUN_0001dc66(param_1);
  }
  return;
}



/* 0001e85c */

void FUN_0001e85c(int param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  uint local_18;
  
  local_18 = 0;
  iVar2 = 0;
  bVar1 = false;
  switch((int)(uint)*(ushort *)(param_2 + 2) >> 8) {
  default:
    FUN_0001dc66(param_1);
    bVar1 = true;
    break;
  case 1:
    iVar2 = (***(code ***)(param_1 + 0x4c4))(&local_18);
    break;
  case 2:
    iVar2 = (**(code **)(*(int *)(param_1 + 0x4bc) + 0x14))(&local_18);
    *(undefined *)(iVar2 + 1) = 2;
    break;
  case 3:
    switch(*(undefined *)(param_2 + 2)) {
    case 0:
      iVar2 = (**(code **)(*(int *)(param_1 + 0x4c4) + 4))(&local_18);
      break;
    case 1:
      iVar2 = (**(code **)(*(int *)(param_1 + 0x4c4) + 8))(&local_18);
      break;
    case 2:
      iVar2 = (**(code **)(*(int *)(param_1 + 0x4c4) + 0xc))(&local_18);
      break;
    case 3:
      iVar2 = (**(code **)(*(int *)(param_1 + 0x4c4) + 0x10))(&local_18);
      break;
    case 4:
      iVar2 = (**(code **)(*(int *)(param_1 + 0x4c4) + 0x14))(&local_18);
      break;
    case 5:
      iVar2 = (**(code **)(*(int *)(param_1 + 0x4c4) + 0x18))(&local_18);
      break;
    default:
      FUN_0001dc66(param_1);
      bVar1 = true;
    }
    break;
  case 6:
    FUN_0001dc66(param_1);
    bVar1 = true;
    break;
  case 7:
    FUN_0001dc66(param_1);
    bVar1 = true;
  }
  if (((!bVar1) && ((ushort)local_18 != 0)) && (*(short *)(param_2 + 6) != 0)) {
    if (*(ushort *)(param_2 + 6) <= (ushort)local_18) {
      local_18._0_2_ = *(ushort *)(param_2 + 6);
    }
    local_18 = (uint)(ushort)local_18;
    FUN_0001dc18(param_1,iVar2,local_18);
  }
  return;
}



/* 0001e960 */

void FUN_0001e960(undefined4 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0001e974;
  *DAT_0001e974 = 0;
  FUN_0001dc18(param_1,puVar1,1);
  return;
}



/* 0001e978 */

char FUN_0001e978(char *param_1)

{
  char cVar1;
  
  cVar1 = '\0';
  for (; *param_1 != '\0'; param_1 = param_1 + 1) {
    cVar1 = cVar1 + '\x01';
  }
  return cVar1;
}



/* 0001e98c */

uint FUN_0001e98c(int param_1,int param_2)

{
  return *(uint *)(*(int *)(param_1 + 0x3c + param_2 * 4) + 8) &
         *(uint *)(*(int *)(param_1 + 4) + 0x14);
}



/* 0001e9a0 */

void FUN_0001e9a0(int param_1)

{
  uint *puVar1;
  
  puVar1 = DAT_0001e9e4;
  if ((*(char *)(param_1 + 0xe0) == '\x02') || (*(char *)(param_1 + 0xe0) == '\x03')) {
    *DAT_0001e9e4 = 0;
    if (*(char *)(param_1 + 0xe2) != '\0') {
      *puVar1 = *puVar1 | 2;
    }
    FUN_0001dc18(param_1,DAT_0001e9e4,2);
  }
  else {
    FUN_0001dc66(param_1);
  }
  return;
}



/* 0001e9e8 */

void FUN_0001e9e8(char *param_1,undefined *param_2,short *param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_1 != (char *)0x0) {
    iVar1 = FUN_0001e978(param_1);
    *param_3 = (short)(iVar1 << 1) + 2;
    *param_2 = *(undefined *)param_3;
    uVar2 = 2;
    param_2[1] = 3;
    for (; *param_1 != '\0'; param_1 = param_1 + 1) {
      uVar3 = uVar2 + 1 & 0xff;
      param_2[uVar2] = *param_1;
      uVar2 = uVar3 + 1 & 0xff;
      param_2[uVar3] = 0;
    }
  }
  return;
}



/* 0001ea38 */

void FUN_0001ea38(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = *(uint *)(*(int *)(param_1 + 0xc) + 0x18) & *(uint *)(*(int *)(param_1 + 0xc) + 0x1c) &
          0xffff;
  for (uVar3 = 0; (uVar2 != 0 && (uVar3 < 0xc)); uVar3 = uVar3 + 1 & 0xff) {
    if ((uVar2 & 1) != 0) {
      uVar1 = FUN_0001efd8(param_1,uVar3);
      if ((uVar1 & 1) != 0) {
        *(uint *)(*(int *)(param_1 + 0xc) + 0x34) =
             *(uint *)(*(int *)(param_1 + 0xc) + 0x34) & ~(1 << uVar3);
        *(undefined4 *)(*(int *)(param_1 + 0x14 + uVar3 * 4) + 8) = 1;
        (**(code **)(*DAT_0001eb38 + 0x1c))(param_1,uVar3);
        if (((*(char *)(param_1 + 2) == '\x01') && (*(char *)(param_1 + 0xde) == '\x04')) &&
           (uVar3 == 0)) {
          *(undefined4 *)(param_1 + 0x2e0) = 0x40;
          *(undefined4 *)(param_1 + 0x2d0) = 0x40;
          *(undefined4 *)(param_1 + 0x2d4) = 0x40;
          FUN_0001e4cc(param_1 + 8,*(undefined *)(param_1 + 2),param_1 + 0x4a4);
          *(undefined *)(param_1 + 0xde) = 0;
        }
      }
      if ((uVar1 & 2) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x14 + uVar3 * 4) + 8) = 2;
      }
      if ((uVar1 & 8) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x14 + uVar3 * 4) + 8) = 8;
      }
      if ((uVar1 & 0x10) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x14 + uVar3 * 4) + 8) = 0x10;
      }
      if ((uVar1 & 0x40) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x14 + uVar3 * 4) + 8) = 0x40;
      }
      if ((uVar1 & 0x80) != 0) {
        FUN_0001f9c8(param_1,uVar3);
        *(undefined4 *)(*(int *)(param_1 + 0x14 + uVar3 * 4) + 8) = 0x80;
      }
    }
    uVar2 = uVar2 >> 1;
  }
  return;
}



/* 0001eb3c */

void FUN_0001eb3c(int param_1,undefined4 param_2)

{
  undefined *puVar1;
  undefined *puVar2;
  uint uVar3;
  
  usb_setregaddr(param_1 + 8,param_2,param_1);
  *(undefined *)(param_1 + 0xe0) = 1;
  *(undefined *)(param_1 + 0xdd) = 0;
  uVar3 = 0;
  do {
    puVar1 = (undefined *)(param_1 + 0xe4 + uVar3 * 0x28);
    puVar2 = (undefined *)(param_1 + 0x2c4 + uVar3 * 0x28);
    puVar1[1] = 1;
    puVar2[1] = 0;
    *puVar1 = (char)uVar3;
    *puVar2 = *puVar1;
    *(short *)(puVar1 + 6) = (short)uVar3;
    *(undefined2 *)(puVar2 + 6) = *(undefined2 *)(puVar1 + 6);
    puVar1[2] = 0;
    puVar2[2] = puVar1[2];
    *(undefined4 *)(puVar1 + 8) = 0x40;
    *(undefined4 *)(puVar2 + 8) = *(undefined4 *)(puVar1 + 8);
    *(undefined4 *)(puVar1 + 0x24) = 0;
    *(undefined4 *)(puVar2 + 0x24) = *(undefined4 *)(puVar1 + 0x24);
    *(undefined4 *)(puVar1 + 0x1c) = 0;
    *(undefined4 *)(puVar2 + 0x1c) = *(undefined4 *)(puVar1 + 0x1c);
    uVar3 = uVar3 + 1;
  } while (uVar3 < *(byte *)(param_1 + 1));
  *(uint *)(*(int *)(param_1 + 8) + 8) = *(uint *)(*(int *)(param_1 + 8) + 8) & 0xfffffffe;
  FUN_0001ebf6(param_1 + 8,param_1);
  FUN_0001ed88(param_1 + 8,0);
  FUN_0001e3c8(param_1 + 8,param_1);
  *(uint *)(*(int *)(param_1 + 8) + 8) = *(uint *)(*(int *)(param_1 + 8) + 8) | 1;
  return;
}



/* 0001ebf6 */

void FUN_0001ebf6(int *param_1,int param_2)

{
  FUN_0001db38(param_1);
  if (*(char *)(param_2 + 4) == '\x01') {
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0xffffffbf;
  }
  else {
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) | 0x40;
  }
  FUN_0001db38(param_1);
  FUN_0001ed76(0x14);
  if (*(char *)(param_2 + 2) == '\x01') {
    *(uint *)(*param_1 + 8) = *(uint *)(*param_1 + 8) & 0xffffffe1 | 10;
    *(uint *)(*param_1 + 8) = *(uint *)(*param_1 + 8) & 0xffffffdf | 0x20;
  }
  return;
}



/* 0001ec5c */

void FUN_0001ec5c(int param_1)

{
  (**(code **)(*DAT_0001ec74 + 0x20))(param_1);
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0x100000;
  return;
}



/* 0001ec78 */

void FUN_0001ec78(int param_1)

{
  (**(code **)(*(int *)(param_1 + 0x4bc) + 0x24))(param_1);
  return;
}



/* 0001ec88 */

void FUN_0001ec88(int param_1)

{
  (**(code **)(*DAT_0001eca0 + 0x24))(param_1);
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0x200000;
  return;
}



/* 0001eca4 */

void FUN_0001eca4(int param_1)

{
  (**(code **)(*(int *)(param_1 + 0x4bc) + 0x28))(param_1);
  return;
}



/* 0001ecb4 */

void FUN_0001ecb4(int param_1)

{
  uint uVar1;
  
  if (((*(uint *)(*(int *)(param_1 + 8) + 0x14) & 1) == 0) &&
     (uVar1 = *(uint *)(*(int *)(param_1 + 8) + 0x14) & *(uint *)(*(int *)(param_1 + 8) + 0x18),
     uVar1 != 0)) {
    if ((uVar1 & 0x80000) != 0) {
      FUN_0001ee34(param_1);
    }
    if ((uVar1 & 0x40000) != 0) {
      FUN_0001ea38(param_1);
    }
    if ((uVar1 & 2) != 0) {
      *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 2;
    }
    if ((uVar1 & 0x80000000) != 0) {
      FUN_0001f134(param_1);
    }
    if ((uVar1 & 0x800) != 0) {
      FUN_0001f8d8(param_1);
    }
    if ((uVar1 & 8) != 0) {
      FUN_0001f5a0(param_1);
    }
    if ((uVar1 & 0x10) != 0) {
      FUN_0001f170(param_1);
    }
    if ((uVar1 & 0x1000) != 0) {
      FUN_0001f09c(param_1);
    }
    if ((uVar1 & 0x2000) != 0) {
      FUN_0001e446(param_1);
    }
    if ((uVar1 & 0x100000) != 0) {
      FUN_0001ec5c(param_1);
    }
    if ((uVar1 & 0x200000) != 0) {
      FUN_0001ec88(param_1);
    }
    if ((uVar1 & 0x40000000) != 0) {
      FUN_0001f238(param_1);
    }
  }
  return;
}



/* 0001ed76 */

void FUN_0001ed76(int param_1)

{
  FUN_0001f988(param_1 * 1000);
  return;
}



/* 0001ed88 */

void FUN_0001ed88(int *param_1,int param_2)

{
  if (param_2 == 1) {
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0x9fffffff | 0x20000000;
  }
  else {
    *(uint *)(*param_1 + 0xc) = *(uint *)(*param_1 + 0xc) & 0x9fffffff | 0x40000000;
  }
  FUN_0001ed76(0x32);
  return;
}



/* 0001edbc */

void FUN_0001edbc(int param_1,uint param_2,undefined4 param_3,int param_4)

{
  uint uVar1;
  byte *pbVar2;
  byte local_20;
  byte local_1c;
  
  uVar1 = param_2 & 0x7f;
  local_1c = (byte)((int)param_2 >> 7);
  local_20 = (byte)uVar1;
  if (local_1c == 1) {
    pbVar2 = (byte *)(param_1 + 0xe4 + uVar1 * 0x28);
  }
  else {
    pbVar2 = (byte *)(param_1 + 0x2c4 + uVar1 * 0x28);
  }
  *pbVar2 = local_20;
  pbVar2[1] = local_1c;
  *(undefined4 *)(pbVar2 + 8) = param_3;
  pbVar2[2] = (byte)param_4;
  if (local_1c == 1) {
    *(ushort *)(pbVar2 + 6) = (ushort)local_20;
  }
  if (param_4 == 2) {
    pbVar2[4] = 0;
  }
  FUN_0001e5f4(param_1 + 8,pbVar2);
  return;
}



/* 0001ee34 */

void FUN_0001ee34(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  uVar3 = (*(uint *)(*(int *)(param_1 + 0xc) + 0x18) & *(uint *)(*(int *)(param_1 + 0xc) + 0x1c)) >>
          0x10;
  for (uVar4 = 0; (uVar3 != 0 && (uVar4 < 0xc)); uVar4 = uVar4 + 1 & 0xff) {
    if ((uVar3 & 1) != 0) {
      uVar1 = FUN_0001e98c(param_1 + 8,uVar4);
      if ((uVar1 & 1) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x44 + uVar4 * 4) + 8) = 1;
        if (*(char *)(param_1 + 2) == '\x01') {
          uVar5 = *(uint *)(*(int *)(param_1 + 0x44 + uVar4 * 4) + 0x10) & 0x7ffff;
          if (*(uint *)(param_1 + uVar4 * 0x28 + 0x2cc) < *(uint *)(param_1 + uVar4 * 0x28 + 0x2e0))
          {
            iVar2 = *(int *)(param_1 + uVar4 * 0x28 + 0x2cc);
          }
          else {
            iVar2 = *(int *)(param_1 + uVar4 * 0x28 + 0x2e0);
          }
          *(uint *)(param_1 + uVar4 * 0x28 + 0x2e4) = iVar2 - uVar5;
          if (uVar4 != 0) {
            *(uint *)(param_1 + uVar4 * 0x28 + 0x2e4) =
                 *(int *)(param_1 + uVar4 * 0x28 + 0x2e0) - uVar5;
          }
        }
        (**(code **)(*DAT_0001ef90 + 0x18))(param_1,uVar4);
        if (((*(char *)(param_1 + 2) == '\x01') && (*(char *)(param_1 + 0xde) == '\x05')) &&
           (uVar4 == 0)) {
          *(undefined4 *)(param_1 + 0x2e0) = 0x40;
          *(undefined4 *)(param_1 + 0x2d0) = 0x40;
          *(undefined4 *)(param_1 + 0x2d4) = 0x40;
          FUN_0001e4cc(param_1 + 8,*(undefined *)(param_1 + 2),param_1 + 0x4a4);
          *(undefined *)(param_1 + 0xde) = 0;
        }
      }
      if ((uVar1 & 2) != 0) {
        *(undefined4 *)(*(int *)(param_1 + 0x44 + uVar4 * 4) + 8) = 2;
      }
      if ((uVar4 == 0) && (uVar1 = FUN_0001e98c(param_1 + 8,0), (uVar1 & 8) != 0)) {
        (**(code **)(*DAT_0001ef90 + 0x14))(param_1);
        *(undefined4 *)(*(int *)(param_1 + 0x44) + 8) = 8;
      }
    }
    uVar3 = uVar3 >> 1;
  }
  return;
}



/* 0001efd8 */

uint FUN_0001efd8(int param_1,uint param_2)

{
  return *(uint *)(*(int *)(param_1 + 0x14 + param_2 * 4) + 8) &
         (*(uint *)(*(int *)(param_1 + 0xc) + 0x10) |
         (*(uint *)(*(int *)(param_1 + 0xc) + 0x34) >> (param_2 & 0xff) & 1) << 7);
}



/* 0001effe */

uint FUN_0001effe(int param_1,int param_2)

{
  return *(uint *)(*(int *)(param_1 + 0x14 + param_2 * 4) + 0x18) & 0xffff;
}



/* 0001f00e */

void FUN_0001f00e(int param_1,undefined4 *param_2,int param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  
  puVar2 = *(undefined4 **)(param_1 + 0xa0);
  for (uVar1 = 0; uVar1 < param_3 + 3U >> 2; uVar1 = uVar1 + 1) {
    *param_2 = *puVar2;
    param_2 = param_2 + 1;
  }
  return;
}



/* 0001f03a */

void FUN_0001f03a(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  char local_20;
  
  local_20 = (char)(param_2 & 0x7f);
  pcVar1 = (char *)(param_1 + 0x2c4 + (param_2 & 0x7f) * 0x28);
  *(undefined4 *)(pcVar1 + 0x24) = param_3;
  *(undefined4 *)(pcVar1 + 0x1c) = param_4;
  *(undefined4 *)(pcVar1 + 0x20) = 0;
  pcVar1[1] = '\0';
  *pcVar1 = local_20;
  if (*(char *)(param_1 + 2) == '\x01') {
    *(undefined4 *)(pcVar1 + 0x18) = param_3;
  }
  if (local_20 == '\0') {
    FUN_0001e4f0(param_1 + 8,pcVar1,*(undefined *)(param_1 + 2));
  }
  else {
    FUN_0001e6b0(param_1 + 8,pcVar1,*(undefined *)(param_1 + 2));
  }
  return;
}



/* 0001f09c */

void FUN_0001f09c(int param_1)

{
  uint uVar1;
  
  *(uint *)(*(int *)(param_1 + 0xc) + 4) = *(uint *)(*(int *)(param_1 + 0xc) + 4) & 0xfffffffe;
  FUN_0001f934(param_1 + 8,0);
  for (uVar1 = 0; uVar1 < *(byte *)(param_1 + 1); uVar1 = uVar1 + 1) {
    *(undefined4 *)(*(int *)(param_1 + 0x14 + uVar1 * 4) + 8) = 0xff;
    *(undefined4 *)(*(int *)(param_1 + 0x44 + uVar1 * 4) + 8) = 0xff;
  }
  *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x18) = 0xffffffff;
  *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x1c) = 0x10001;
  *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x14) = 0xb;
  *(undefined4 *)(*(int *)(param_1 + 0xc) + 0x10) = 0xb;
  **(uint **)(param_1 + 0xc) = **(uint **)(param_1 + 0xc) & 0xfffff80f;
  *(undefined4 *)(param_1 + 0x2e0) = 0x40;
  *(undefined4 *)(param_1 + 0x2d0) = 0x40;
  *(undefined4 *)(param_1 + 0x2d4) = 0x40;
  FUN_0001e4cc(param_1 + 8,*(undefined *)(param_1 + 2),param_1 + 0x4a4);
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0x1000;
  (**(code **)*DAT_0001f130)(param_1);
  return;
}



/* 0001f134 */

void FUN_0001f134(int param_1)

{
  if (*(char *)(param_1 + 3) != '\0') {
    **(uint **)(param_1 + 0xd8) = **(uint **)(param_1 + 0xd8) & 0xfffffffc;
  }
  *(uint *)(*(int *)(param_1 + 0xc) + 4) = *(uint *)(*(int *)(param_1 + 0xc) + 4) & 0xfffffffe;
  (**(code **)(*DAT_0001f16c + 0xc))(param_1);
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0x80000000;
  return;
}



/* 0001f170 */

void FUN_0001f170(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  *(uint *)(*(int *)(param_1 + 8) + 0x18) = *(uint *)(*(int *)(param_1 + 8) + 0x18) & 0xffffffef;
  uVar3 = *(uint *)(*(int *)(param_1 + 8) + 0x20);
  uVar2 = (uVar3 << 0x11) >> 0x15;
  iVar1 = param_1 + 0x2c4 + (uVar3 & 0xf) * 0x28;
  switch((uVar3 << 0xb) >> 0x1c) {
  case 1:
  case 3:
  case 4:
    break;
  case 2:
    if (uVar2 != 0) {
      FUN_0001f00e(param_1 + 8,*(undefined4 *)(iVar1 + 0x24),uVar2);
      *(uint *)(iVar1 + 0x24) = *(int *)(iVar1 + 0x24) + uVar2;
      *(uint *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + uVar2;
    }
    break;
  case 6:
    FUN_0001f00e(param_1 + 8,param_1 + 0x4a4,8);
    *(uint *)(iVar1 + 0x20) = *(int *)(iVar1 + 0x20) + uVar2;
  }
  *(uint *)(*(int *)(param_1 + 8) + 0x18) = *(uint *)(*(int *)(param_1 + 8) + 0x18) | 0x10;
  return;
}



/* 0001f1fc */

void FUN_0001f1fc(int param_1,int param_2)

{
  uint *puVar1;
  int iVar2;
  
  for (iVar2 = 0; iVar2 < param_2; iVar2 = iVar2 + 1) {
    *(undefined *)(DAT_0001f230 + *DAT_0001f234) = *(undefined *)(param_1 + iVar2);
    puVar1 = DAT_0001f234;
    *DAT_0001f234 = *DAT_0001f234 + 1;
    if (0x7ff < *puVar1) {
      *puVar1 = 0;
    }
  }
  return;
}



/* 0001f238 */

void FUN_0001f238(int param_1)

{
  (**(code **)(*DAT_0001f268 + 4))(param_1,1);
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0x40000000;
  if (*(char *)(param_1 + 3) != '\0') {
    **(uint **)(param_1 + 0xd8) = **(uint **)(param_1 + 0xd8) & 0xfffffffc;
  }
  return;
}



/* 0001f26c */

void FUN_0001f26c(int param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  
  if ((*(short *)(param_2 + 4) == 0) && (*(short *)(param_2 + 6) == 0)) {
    bVar1 = *(byte *)(param_2 + 2);
    bVar2 = bVar1 & 0x7f;
    if (*(char *)(param_1 + 0xe0) == '\x03') {
      FUN_0001dc66(param_1);
    }
    else {
      *(byte *)(param_1 + 0xdd) = bVar2;
      FUN_0001d95c(param_1,bVar2);
      FUN_0001dc9c(param_1);
      if ((bVar1 & 0x7f) == 0) {
        *(undefined *)(param_1 + 0xe0) = 1;
      }
      else {
        *(undefined *)(param_1 + 0xe0) = 2;
      }
    }
  }
  else {
    FUN_0001dc66(param_1);
  }
  return;
}



/* 0001f2bc */

void FUN_0001f2bc(int param_1,int param_2)

{
  char cVar1;
  byte *pbVar2;
  
  pbVar2 = DAT_0001f38c;
  *DAT_0001f38c = *(byte *)(param_2 + 2);
  if (*pbVar2 < 2) {
    cVar1 = *(char *)(param_1 + 0xe0);
    if (cVar1 == '\x02') {
      if (*DAT_0001f38c == 0) {
        FUN_0001dc9c(param_1);
      }
      else {
        *(byte *)(param_1 + 0xdc) = *DAT_0001f38c;
        *(undefined *)(param_1 + 0xe0) = 3;
        FUN_0001e0e0(param_1,*DAT_0001f38c,1);
        FUN_0001dc9c(param_1);
      }
    }
    else if (cVar1 == '\x03') {
      if (*DAT_0001f38c == 0) {
        *(undefined *)(param_1 + 0xe0) = 2;
        *(byte *)(param_1 + 0xdc) = *DAT_0001f38c;
        FUN_0001e0e0(param_1,*DAT_0001f38c,0);
        FUN_0001dc9c(param_1);
      }
      else if (*(byte *)(param_1 + 0xdc) == *DAT_0001f38c) {
        FUN_0001dc9c(param_1);
      }
      else {
        FUN_0001e0e0(param_1,*(undefined *)(param_1 + 0xdc),0);
        *(byte *)(param_1 + 0xdc) = *DAT_0001f38c;
        FUN_0001e0e0(param_1,*DAT_0001f38c,1);
        FUN_0001dc9c(param_1);
      }
    }
    else if (cVar1 != '\x04') {
      FUN_0001dc66(param_1);
    }
  }
  else {
    FUN_0001dc66(param_1);
  }
  return;
}



/* 0001f390 */

void FUN_0001f390(int param_1,byte *param_2)

{
  uint uVar1;
  
  if (param_2[1] == 1) {
    uVar1 = **(uint **)(param_1 + 0xc + (uint)*param_2 * 4);
    if ((uVar1 & 0x80000000) != 0) {
      uVar1 = uVar1 | 0x40000000;
    }
    **(uint **)(param_1 + 0xc + (uint)*param_2 * 4) = uVar1 | 0x200000;
  }
  else {
    **(uint **)(param_1 + 0x3c + (uint)*param_2 * 4) =
         **(uint **)(param_1 + 0x3c + (uint)*param_2 * 4) | 0x200000;
  }
  return;
}



/* 0001f3e0 */

void FUN_0001f3e0(int param_1,int param_2)

{
  if (*(short *)(param_2 + 2) == 1) {
    *(undefined *)(param_1 + 0xe2) = 1;
    (**(code **)(*(int *)(param_1 + 0x4bc) + 8))(param_1,param_2);
    FUN_0001dc9c(param_1);
  }
  else if ((*(short *)(param_2 + 2) == 2) && (*(char *)(param_2 + 4) == '\0')) {
    *DAT_0001f434 = 0;
    *(undefined *)(param_1 + 0xe3) = 1;
    FUN_0001dc9c(param_1);
  }
  return;
}



/* 0001f438 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void usb_setregaddr(int *param_1,char *param_2,undefined *param_3)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = _DAT_0001f4d4;
  uVar1 = 0;
  if (*param_2 != '\0') {
    FUN_0001159c(s_____hc32_ll_driver_src_hc32_ll_u_0001f4d7 + 1,0xb9);
  }
  param_3[2] = 0;
  *param_3 = 0xc;
  param_3[1] = 6;
  param_3[5] = *param_2;
  param_3[4] = 0;
  if (*param_2 == '\0') {
    iVar2 = _DAT_0001f4d4;
  }
  *param_1 = iVar2;
  param_1[1] = iVar2 + 0x800;
  for (; uVar1 < (byte)param_3[1]; uVar1 = uVar1 + 1) {
    param_1[uVar1 + 3] = iVar2 + 0x900 + uVar1 * 0x20;
    param_1[uVar1 + 0xf] = iVar2 + 0xb00 + uVar1 * 0x20;
  }
  for (uVar1 = 0; uVar1 < (byte)param_3[1]; uVar1 = uVar1 + 1) {
    param_1[uVar1 + 0x28] = iVar2 + 0x1000 + uVar1 * 0x1000;
  }
  param_1[0x34] = iVar2 + 0xe00;
  return;
}



/* 0001f54e */

void FUN_0001f54e(int param_1,uint param_2)

{
  uint uVar1;
  undefined *puVar2;
  undefined local_18;
  char local_14;
  
  uVar1 = param_2 & 0x7f;
  local_14 = (char)((int)param_2 >> 7);
  local_18 = (undefined)uVar1;
  if (local_14 == '\x01') {
    puVar2 = (undefined *)(param_1 + 0xe4 + uVar1 * 0x28);
  }
  else {
    puVar2 = (undefined *)(param_1 + 0x2c4 + uVar1 * 0x28);
  }
  *puVar2 = local_18;
  puVar2[1] = local_14;
  FUN_0001e650(param_1 + 8,puVar2);
  return;
}



/* 0001f5a0 */

void FUN_0001f5a0(int param_1)

{
  (**(code **)(*DAT_0001f5b8 + 0x10))(param_1);
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 8;
  return;
}



/* 0001f5bc */

void FUN_0001f5bc(int param_1)

{
  if (*(int *)(*(int *)(param_1 + 0x4bc) + 0x18) != 0) {
    (**(code **)(*(int *)(param_1 + 0x4bc) + 0x18))(param_1);
  }
  return;
}



/* 0001f5d4 */

void FUN_0001f5d4(int param_1,uint param_2)

{
  uint uVar1;
  undefined *puVar2;
  undefined local_18;
  char local_14;
  
  uVar1 = param_2 & 0x7f;
  local_14 = (char)((int)param_2 >> 7);
  local_18 = (undefined)uVar1;
  if (local_14 == '\0') {
    puVar2 = (undefined *)(param_1 + 0x2c4 + uVar1 * 0x28);
  }
  else {
    puVar2 = (undefined *)(param_1 + 0xe4 + uVar1 * 0x28);
  }
  puVar2[3] = 1;
  *puVar2 = local_18;
  if (local_14 == '\0') {
    puVar2[1] = 0;
  }
  else {
    puVar2[1] = 1;
  }
  FUN_0001f390(param_1 + 8,puVar2);
  return;
}



/* 0001f632 */

void FUN_0001f632(int param_1,int param_2)

{
  int iVar1;
  
  if (*(char *)(param_2 + 1) == '\x06') {
    FUN_0001e85c(param_1,param_2);
  }
  else if (*(char *)(param_2 + 1) == '\x05') {
    FUN_0001f26c(param_1,param_2);
  }
  else if (*(char *)(param_2 + 1) == '\t') {
    FUN_0001f2bc(param_1,param_2);
  }
  else if (*(char *)(param_2 + 1) == '\b') {
    FUN_0001e810(param_1,param_2);
  }
  else if (*(char *)(param_2 + 1) == '\0') {
    FUN_0001e9a0(param_1,param_2);
  }
  else if (*(char *)(param_2 + 1) == '\x03') {
    FUN_0001f3e0(param_1,param_2);
  }
  else if (*(char *)(param_2 + 1) == '\x01') {
    FUN_0001da86(param_1,param_2);
  }
  else {
    iVar1 = (**(code **)(*(int *)(param_1 + 0x4bc) + 8))(param_1,param_2);
    if (iVar1 != 0) {
      FUN_0001dc66(param_1);
    }
  }
  return;
}



/* 0001f6bc */

void FUN_0001f6bc(int param_1,int param_2)

{
  byte bVar1;
  char cVar2;
  uint uVar3;
  
  bVar1 = *(byte *)(param_2 + 4);
  uVar3 = (uint)bVar1;
  cVar2 = *(char *)(param_2 + 1);
  if (cVar2 == '\0') {
    if (*(char *)(param_1 + 0xe0) == '\x02') {
      if ((bVar1 != 0) && (bVar1 != 0x80)) {
        FUN_0001f5d4(param_1,uVar3);
      }
    }
    else if (*(char *)(param_1 + 0xe0) == '\x03') {
      if ((uVar3 & 0x80) == 0x80) {
        if (*(char *)(param_1 + ((uVar3 & 0x7f) % 0xc) * 0x28 + 0xe7) == '\0') {
          *DAT_0001f85c = 0;
        }
        else {
          *DAT_0001f85c = 1;
        }
      }
      else if ((bVar1 & 0x80) == 0) {
        if (*(char *)(param_1 + ((uVar3 & 0x7f) % 0xc) * 0x28 + 0x2c7) == '\0') {
          *DAT_0001f85c = 0;
        }
        else {
          *DAT_0001f85c = 1;
        }
      }
      FUN_0001dc18(param_1,DAT_0001f85c,2);
    }
    else {
      FUN_0001dc66(param_1);
    }
  }
  else if (cVar2 == '\x01') {
    if (*(char *)(param_1 + 0xe0) == '\x02') {
      if ((bVar1 != 0) && (bVar1 != 0x80)) {
        FUN_0001f5d4(param_1,uVar3);
      }
    }
    else if (*(char *)(param_1 + 0xe0) == '\x03') {
      if (*(short *)(param_2 + 2) == 0) {
        if ((bVar1 != 0) && (bVar1 != 0x80)) {
          FUN_0001dac8(param_1,uVar3);
          (**(code **)(*(int *)(param_1 + 0x4bc) + 8))(param_1,param_2);
        }
        FUN_0001dc9c(param_1);
      }
    }
    else {
      FUN_0001dc66(param_1);
    }
  }
  else if (cVar2 == '\x03') {
    if (*(char *)(param_1 + 0xe0) == '\x02') {
      if ((bVar1 != 0) && (bVar1 != 0x80)) {
        FUN_0001f5d4(param_1,uVar3);
      }
    }
    else if (*(char *)(param_1 + 0xe0) == '\x03') {
      if (((*(short *)(param_2 + 2) == 0) && (bVar1 != 0)) && (bVar1 != 0x80)) {
        FUN_0001f5d4(param_1,uVar3);
      }
      (**(code **)(*(int *)(param_1 + 0x4bc) + 8))(param_1,param_2);
      FUN_0001dc9c(param_1);
    }
    else {
      FUN_0001dc66(param_1);
    }
  }
  return;
}



/* 0001f860 */

void FUN_0001f860(int param_1,char *param_2)

{
  bool bVar1;
  
  bVar1 = false;
  if (param_2[1] == '\0') {
    FUN_0001e9a0(param_1,param_2);
    bVar1 = true;
  }
  else if (param_2[1] == '\n') {
    if (*param_2 != '!') {
      FUN_0001e960(param_1);
      bVar1 = true;
    }
  }
  else if (param_2[1] == -2) {
    FUN_0001e960(param_1);
    bVar1 = true;
  }
  if (!bVar1) {
    if (*(char *)(param_1 + 0xe0) == '\x03') {
      if ((byte)param_2[4] < 2) {
        (**(code **)(*(int *)(param_1 + 0x4bc) + 8))(param_1,param_2);
        if (*(short *)(param_2 + 6) == 0) {
          FUN_0001dc9c(param_1);
        }
      }
      else {
        FUN_0001dc66(param_1);
      }
    }
    else {
      FUN_0001dc66(param_1);
    }
  }
  return;
}



/* 0001f8d8 */

void FUN_0001f8d8(int param_1)

{
  uint uVar1;
  
  (**(code **)(*DAT_0001f930 + 8))(param_1);
  uVar1 = *(uint *)(*(int *)(param_1 + 0xc) + 8);
  *(undefined4 *)(*(int *)(param_1 + 8) + 0x14) = 0x800;
  if ((((*(char *)(param_1 + 0xe1) == '\x01') && (*(char *)(param_1 + 0xdf) == '\x03')) &&
      (*(char *)(param_1 + 3) != '\0')) && ((uVar1 & 1) != 0)) {
    **(uint **)(param_1 + 0xd8) = **(uint **)(param_1 + 0xd8) | 1;
    **(uint **)(param_1 + 0xd8) = **(uint **)(param_1 + 0xd8) | 2;
  }
  return;
}



/* 0001f934 */

void FUN_0001f934(int *param_1,uint param_2)

{
  uint uVar1;
  uint local_18;
  
  local_18 = 0;
  *(uint *)(*param_1 + 0x10) = (param_2 & 0x1f) << 6 | 0x20;
  do {
    uVar1 = *(uint *)(*param_1 + 0x10);
    if (DAT_0001f984 < local_18) break;
    local_18 = local_18 + 1;
    FUN_0001f988(1);
  } while ((uVar1 & 0x20) != 0);
  FUN_0001f988(3);
  return;
}



/* 0001f988 */

void FUN_0001f988(int param_1)

{
  uint local_8;
  
  for (local_8 = 0;
      local_8 < ((((*DAT_0001f9c0 >> ((uint)(*(int *)(DAT_0001f9bc + 0x20) << 5) >> 0x1d)) +
                  DAT_0001f9c4) - 1) / DAT_0001f9c4) * param_1; local_8 = local_8 + 1) {
  }
  return;
}



/* 0001f9c8 */

void FUN_0001f9c8(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  iVar2 = param_1 + 0xe4 + param_2 * 0x28;
  uVar3 = *(int *)(iVar2 + 0x1c) - *(int *)(iVar2 + 0x20);
  if (*(uint *)(iVar2 + 8) < uVar3) {
    uVar3 = *(uint *)(iVar2 + 8);
  }
  uVar1 = FUN_0001effe(param_1,param_2,param_3,param_4,param_4);
  while ((uVar3 + 3 >> 2 <= uVar1 && (*(uint *)(iVar2 + 0x20) < *(uint *)(iVar2 + 0x1c)))) {
    uVar3 = *(int *)(iVar2 + 0x1c) - *(int *)(iVar2 + 0x20);
    if (*(uint *)(iVar2 + 8) < uVar3) {
      uVar3 = *(uint *)(iVar2 + 8);
    }
    FUN_0001fa5c(param_1 + 8,*(undefined4 *)(iVar2 + 0x24),param_2 & 0xff,uVar3 & 0xffff,
                 *(undefined *)(param_1 + 2));
    *(uint *)(iVar2 + 0x24) = *(int *)(iVar2 + 0x24) + uVar3;
    *(uint *)(iVar2 + 0x20) = *(int *)(iVar2 + 0x20) + uVar3;
    uVar1 = FUN_0001effe(param_1,param_2);
  }
  if (uVar3 == 0) {
    *(uint *)(*(int *)(param_1 + 0xc) + 0x34) =
         *(uint *)(*(int *)(param_1 + 0xc) + 0x34) & ~(1 << (param_2 & 0xff));
  }
  return;
}



/* 0001fa5c */

void FUN_0001fa5c(int param_1,undefined4 *param_2,int param_3,int param_4,int param_5)

{
  uint uVar1;
  undefined4 *puVar2;
  
  if (param_5 == 0) {
    puVar2 = *(undefined4 **)(param_1 + 0xa0 + param_3 * 4);
    for (uVar1 = 0; uVar1 < param_4 + 3U >> 2; uVar1 = uVar1 + 1) {
      *puVar2 = *param_2;
      param_2 = param_2 + 1;
    }
  }
  return;
}



/* 0001fa90 */

void FUN_0001fa90(int param_1,undefined4 *param_2)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_0001fb28;
  if ((param_1 != 4) && (4 < param_1)) {
    if (param_1 == 0x20) {
      *DAT_0001fb28 = *param_2;
      *(undefined *)(puVar1 + 1) = *(undefined *)(param_2 + 1);
      *(undefined *)((int)puVar1 + 5) = *(undefined *)((int)param_2 + 5);
      *(undefined *)((int)puVar1 + 6) = *(undefined *)((int)param_2 + 6);
    }
    else if (param_1 == 0x21) {
      *(undefined *)param_2 = *(undefined *)DAT_0001fb28;
      *(char *)((int)param_2 + 1) = (char)((ushort)*(undefined2 *)DAT_0001fb28 >> 8);
      *(char *)((int)param_2 + 2) = (char)((uint)*DAT_0001fb28 >> 0x10);
      *(char *)((int)param_2 + 3) = (char)((uint)*DAT_0001fb28 >> 0x18);
      *(undefined *)(param_2 + 1) = *(undefined *)(DAT_0001fb28 + 1);
      *(undefined *)((int)param_2 + 5) = *(undefined *)((int)DAT_0001fb28 + 5);
      *(undefined *)((int)param_2 + 6) = *(undefined *)((int)DAT_0001fb28 + 6);
    }
  }
  return;
}



/* 0001fb2c */

int FUN_0001fb2c(undefined4 param_1,char *param_2)

{
  int iVar1;
  
  if (((param_2 != (char *)0x0) && (*param_2 != '\0')) &&
     (iVar1 = FUN_0000f1b8(DAT_0001fb50 + 0x1fb3e), iVar1 != 0)) {
    return 0;
  }
  return DAT_0001fb54 + 0x1fb4e;
}



/* 0001fb58 */

uint FUN_0001fb58(uint param_1,uint param_2)

{
  uint extraout_r1;
  uint uVar1;
  bool bVar2;
  
  uVar1 = (param_2 & 0x7fffffff) + 0xc8000000;
  bVar2 = uVar1 == 0x100000;
  if (0xfffff < uVar1) {
    bVar2 = uVar1 == 0xff00000;
  }
  if ((0xfffff < uVar1 && uVar1 < 0xff00001) && !bVar2) {
    bVar2 = (param_1 & 0x10000000) != 0;
    uVar1 = (param_2 & 0x80000000 | uVar1 * 8) + (param_1 >> 0x1d) + (uint)bVar2;
    if ((param_1 & 0xfffffff) != 0) {
      return uVar1;
    }
    if (bVar2) {
      uVar1 = uVar1 & 0xfffffffe;
    }
    return uVar1;
  }
  if ((int)uVar1 < 0x100000) {
    param_1 = param_2 & 0x80000000;
  }
  if ((int)((param_2 & 0x7fffffff) + 0xc7f00000) < 0 != SBORROW4(uVar1,0x100000)) {
    return param_1;
  }
  if (0xffdfffff < param_2 << 1) {
    FUN_000201c8(param_1);
    param_2 = extraout_r1;
  }
  return (param_2 >> 0x17 | 0xff) << 0x17;
}



/* 0001fd24 */

longlong FUN_0001fd24(uint param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  ulonglong uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  bool bVar13;
  
  bVar13 = (DAT_0001ffcc & ~(param_2 >> 4)) == 0;
  if (!bVar13) {
    bVar13 = (DAT_0001ffcc & ~(param_4 >> 4)) == 0;
  }
  if (bVar13) {
    FUN_000201c8();
  }
  else {
    uVar7 = param_2 ^ param_4;
    uVar4 = DAT_0001ffcc & param_2 >> 4;
    bVar13 = uVar4 == 0;
    uVar6 = uVar7 >> 0x1f;
    if (!bVar13) {
      uVar7 = DAT_0001ffcc & param_4 >> 4;
      bVar13 = uVar7 == 0;
    }
    if (bVar13) {
      if ((param_2 & DAT_0001ffcc << 4) == 0) {
        if ((param_4 & DAT_0001ffcc << 4) == 0) {
          return (ulonglong)DAT_0001ffd0 << 0x20;
        }
        return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
      }
      param_4 = param_2 ^ param_4;
    }
    else {
      iVar5 = (uVar4 | uVar6) - uVar7;
      uVar7 = param_4 << 0xb | 0x80000000;
      uVar4 = param_2 << 0xb | 0x80000000 | param_1 >> 0x15;
      uVar3 = uVar7 | param_3 >> 0x15;
      uVar6 = iVar5 + 0x3fe0000;
      if (uVar4 == uVar3 && param_1 * 0x800 == param_3 * 0x800) {
        uVar3 = 0x100000;
        uVar4 = 0;
      }
      else {
        uVar9 = (uint)*(byte *)((uVar7 >> 0x18) + 0x1fecc);
        uVar9 = uVar9 * (0x1000000 - uVar9 * (uVar7 >> 0x10)) >> 0xf;
        iVar10 = (int)((ulonglong)uVar9 * (ulonglong)uVar3);
        iVar8 = -(int)((ulonglong)uVar9 * (ulonglong)uVar3 >> 0x20);
        iVar11 = iVar8 + 0x10000;
        if (iVar10 != 0) {
          iVar11 = iVar8 + 0xffff;
        }
        uVar9 = uVar9 * iVar11 + (int)((ulonglong)uVar9 * (ulonglong)(uint)-iVar10 >> 0x20);
        lVar1 = (ulonglong)uVar9 * (ulonglong)uVar3 +
                ((ulonglong)uVar9 * (ulonglong)(param_3 * 0x800) >> 0x20);
        iVar10 = (int)lVar1;
        iVar8 = -(int)((ulonglong)lVar1 >> 0x20);
        uVar3 = iVar8 + 0x80000000;
        if (iVar10 != 0) {
          uVar3 = iVar8 + 0x7fffffff;
        }
        uVar2 = (ulonglong)uVar9 * (ulonglong)uVar3 +
                ((ulonglong)uVar9 * (ulonglong)(uint)-iVar10 >> 0x20);
        uVar9 = (uint)(uVar2 >> 0x20);
        uVar3 = (uint)((ulonglong)uVar4 * (uVar2 & 0xffffffff) >> 0x20);
        uVar12 = (uint)((ulonglong)(param_1 * 0x800) * (ulonglong)uVar9 >> 0x20);
        uVar2 = (ulonglong)uVar4 * (ulonglong)uVar9 +
                (ulonglong)CONCAT14(CARRY4(uVar3,uVar12),uVar3 + uVar12);
        iVar8 = (int)(uVar2 >> 0x20);
        if (SCARRY4(iVar8,0x70000000) == false) {
          uVar6 = iVar5 + 0x3fd0000;
          uVar2 = CONCAT44(iVar8 * 2 + (uint)((uVar2 & 0x80000000) != 0),(int)uVar2 << 1);
        }
        uVar3 = (uint)(uVar2 + 0x80 >> 0x20);
        uVar4 = (uint)(uVar2 + 0x80) >> 8 | uVar3 * 0x1000000;
        uVar3 = uVar3 >> 8;
        if ((int)uVar2 * 0x1000000 + 0x91000000U < 0x10000001) {
          iVar5 = uVar3 * param_3 +
                  uVar4 * (uVar7 >> 0xb) + (int)((ulonglong)uVar4 * (ulonglong)param_3 >> 0x20);
          if (-1 < iVar8 + 0x70000000) {
            iVar5 = iVar5 + (param_1 & 0x1fffff) * -0x100000;
          }
          if ((int)(iVar5 + (param_1 & 0x1fffff) * -0x100000 +
                   (uVar7 >> 0xc) +
                   (uint)CARRY4((uint)((ulonglong)uVar4 * (ulonglong)param_3),
                                param_3 >> 1 | (uVar7 >> 0xb) << 0x1f)) < 0) {
            bVar13 = 0xfffffffe < uVar4;
            uVar4 = uVar4 + 1;
            uVar3 = uVar3 + bVar13;
          }
        }
      }
      iVar5 = uVar3 + uVar6 * -0x80000000 + (uVar6 & 0xfffffffe) * 0x10;
      if ((uVar6 & 0xfffffffe) < 0x7f00001) {
        return CONCAT44(iVar5,uVar4);
      }
      bVar13 = (int)uVar6 < 0;
      if (!bVar13) {
        bVar13 = (int)(iVar5 + 0x100000U ^ uVar6 << 0x1f) < 0;
      }
      if (!bVar13) {
        return CONCAT44(iVar5,uVar4);
      }
      if ((int)uVar6 < 0) {
        return (ulonglong)(iVar5 + 0x60000000U & 0x80000000) << 0x20;
      }
      param_4 = iVar5 + 0xa0000000;
    }
  }
  return (ulonglong)((uint)((int)param_4 < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* 0001ffd4 */

undefined8 FUN_0001ffd4(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 << LZCOUNT(param_1);
  if (uVar1 != 0) {
    return CONCAT44((0x41d - LZCOUNT(param_1)) * 0x100000 + (uVar1 >> 0xb),uVar1 << 0x15);
  }
  return 0;
}



/* 0001fffc */

void FUN_0001fffc(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar2;
  bool bVar3;
  byte in_Q;
  
  uVar1 = param_2 | param_4;
  if ((int)uVar1 < 0) {
    if ((int)(uVar1 + 0x100000) < 0) {
      if (-1 < (int)(uVar1 - 0x100000)) {
        return;
      }
      if (param_4 != param_2) {
        return;
      }
      return;
    }
    bVar2 = 0xffdfffff < param_2 << 1;
    if (!bVar2) {
      bVar2 = 0xffdfffff < param_4 << 1;
    }
    if (!bVar2) {
      return;
    }
  }
  else {
    bVar3 = SCARRY4(uVar1,0x100000);
    bVar2 = (int)(uVar1 + 0x100000) < 0;
    if (!bVar2) {
      bVar3 = SBORROW4(uVar1,0x100000);
      bVar2 = (int)(uVar1 - 0x100000) < 0;
    }
    if (!bVar2) {
      if (param_2 != param_4) {
        return;
      }
      return;
    }
    if (bVar3 == false) {
      return;
    }
    bVar2 = (int)(param_2 + 0x100000) < 0;
    if (!bVar2) {
      bVar2 = (int)(param_4 + 0x100000) < 0;
    }
    if (!bVar2) {
      return;
    }
  }
  UNRECOVERED_JUMPTABLE = (code *)0x20064;
  FUN_000201c8();
                    /* WARNING: Could not recover jumptable at 0x0001fd22. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)((uint)(in_Q | 4) << 0x1b);
  return;
}



/* 00020074 */

longlong FUN_00020074(uint param_1,uint param_2,uint param_3,uint param_4)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  uint uVar6;
  int extraout_r1;
  int iVar7;
  uint uVar8;
  uint unaff_r5;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  int iVar15;
  bool bVar16;
  
  uVar13 = DAT_000201c0 & param_2 >> 4;
  bVar16 = uVar13 == 0;
  if (!bVar16) {
    unaff_r5 = DAT_000201c0 & param_4 >> 4;
    bVar16 = unaff_r5 == 0;
  }
  if (!bVar16) {
    bVar16 = uVar13 == DAT_000201c0;
  }
  if (!bVar16) {
    bVar16 = unaff_r5 == DAT_000201c0;
  }
  if (bVar16) {
    if (uVar13 != DAT_000201c0 && (DAT_000201c0 & param_4 >> 4) != DAT_000201c0) {
      return (ulonglong)((param_2 ^ param_4) & 0x80000000) << 0x20;
    }
    FUN_000201c8();
    param_4 = extraout_r1 << 2 ^ param_4;
  }
  else {
    uVar6 = param_2 & ~(DAT_000201c0 << 5) | 0x100000;
    uVar8 = param_4 & ~(DAT_000201c0 << 5) | 0x100000;
    iVar14 = (uVar13 | (param_2 ^ param_4) >> 0x1f) + unaff_r5;
    lVar1 = (ulonglong)uVar6 * (ulonglong)param_3;
    uVar11 = (uint)((ulonglong)lVar1 >> 0x20);
    lVar2 = (ulonglong)param_1 * (ulonglong)uVar8;
    uVar9 = (uint)((ulonglong)lVar2 >> 0x20);
    iVar15 = iVar14 + -0x3fc0000;
    lVar4 = lVar1 + lVar2;
    uVar10 = (uint)((ulonglong)lVar4 >> 0x20);
    lVar3 = (ulonglong)uVar6 * (ulonglong)uVar8;
    uVar13 = (uint)lVar3;
    uVar12 = (uint)((ulonglong)param_1 * (ulonglong)param_3 >> 0x20);
    lVar5 = lVar4 + CONCAT44(uVar13,uVar12);
    uVar8 = (uint)lVar5;
    uVar6 = (uint)((ulonglong)lVar5 >> 0x20);
    uVar13 = (int)((ulonglong)lVar3 >> 0x20) +
             (uint)(CARRY4(uVar9,uVar11) ||
                   CARRY4(uVar9 + uVar11,(uint)CARRY4((uint)lVar2,(uint)lVar1))) +
             (uint)(CARRY4(uVar10,uVar13) ||
                   CARRY4(uVar10 + uVar13,(uint)CARRY4((uint)lVar4,uVar12)));
    if ((int)((ulonglong)param_1 * (ulonglong)param_3) != 0) {
      uVar8 = uVar8 | 1;
    }
    if ((uVar13 & 0x200) == 0) {
      uVar10 = uVar8 << 0xc;
      uVar9 = uVar13 * 0x1000 | uVar6 >> 0x14;
      uVar13 = uVar6 << 0xc | uVar8 >> 0x14;
      iVar7 = -4;
    }
    else {
      uVar10 = uVar8 << 0xb;
      uVar9 = uVar13 * 0x800 | uVar6 >> 0x15;
      uVar13 = uVar6 << 0xb | uVar8 >> 0x15;
      iVar7 = -3;
    }
    uVar6 = iVar7 + (iVar15 >> 0x10);
    param_4 = uVar9 + uVar6 * 0x100000 ^ iVar14 * -0x80000000;
    if (uVar10 != 0) {
      bVar16 = (uVar10 & 0x80000000) != 0;
      if ((uVar10 & 0x7fffffff) != 0) {
        uVar10 = 0;
      }
      param_4 = param_4 + CARRY4(uVar13,(uint)bVar16);
      uVar13 = uVar13 + bVar16 & ~(uVar10 >> 0x1f);
    }
    if (uVar6 < 0x7fe) {
      return CONCAT44(param_4,uVar13);
    }
    if (0x3ffffff < iVar15) {
      param_4 = param_4 + 0xa0000000;
    }
    if (iVar14 + -0x7fc0000 < 0 != SBORROW4(iVar15,0x4000000)) {
      return (ulonglong)(param_4 + 0x60000000 & 0x80000000) << 0x20;
    }
  }
  return (ulonglong)((uint)((int)param_4 < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* 000201c8 */

int FUN_000201c8(int param_1,uint param_2,int param_3,uint param_4)

{
  int iVar1;
  uint unaff_r5;
  uint uVar2;
  uint uVar3;
  int in_lr;
  uint *puVar4;
  bool bVar5;
  
  puVar4 = (uint *)(in_lr + 2U & 0xfffffffc);
  uVar2 = *puVar4;
  if ((((int)uVar2 < 0) || (unaff_r5 = param_4 * 2 + (uint)(param_3 != 0), unaff_r5 < 0xffe00001))
     && (uVar3 = param_2 * 2 + (uint)(param_1 != 0), uVar3 < 0xffe00001)) {
    if (uVar3 == 0xffe00000) {
      uVar3 = ((int)param_2 >> 0x1f) * -3 + 2;
      if (unaff_r5 == 0xffe00000) {
        uVar3 = uVar3 + ((uint)(0xffdfffff < unaff_r5) - ((int)param_4 >> 0x1f));
      }
    }
    else {
      uVar3 = param_4 >> 0x1f;
    }
  }
  else {
    uVar3 = 8;
  }
  uVar2 = uVar2 >> (uVar3 * 3 & 0xff) & 7;
  switch(uVar2) {
  case 4:
    param_1 = param_3;
    param_2 = param_4;
switchD_00020234_caseD_5:
    bVar5 = CARRY4(param_2,param_2) || CARRY4(param_2 * 2,(uint)(param_1 != 0));
    uVar2 = param_2 * 2 + (uint)(param_1 != 0);
    if (uVar2 != 0) {
      bVar5 = uVar2 < 0x200001;
    }
    if (bVar5 && (uVar2 != 0 && uVar2 != 0x200000)) {
      param_1 = 0;
    }
    return param_1;
  case 5:
    goto switchD_00020234_caseD_5;
  case 6:
  case 7:
    return 0;
  default:
                    /* WARNING: Could not recover jumptable at 0x00020232. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    iVar1 = (*(code *)(puVar4 + uVar2 + 1))();
    return iVar1;
  }
}



/* 00020270 */

void FUN_00020270(undefined4 param_1,uint param_2,undefined4 param_3,uint param_4)

{
  uint uVar1;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar2;
  bool bVar3;
  byte in_Q;
  
  uVar1 = param_4 | param_2;
  if ((int)uVar1 < 0) {
    if ((int)(uVar1 + 0x100000) < 0) {
      if (-1 < (int)(uVar1 - 0x100000)) {
        return;
      }
      if (param_2 != param_4) {
        return;
      }
      return;
    }
    bVar2 = 0xffdfffff < param_4 << 1;
    if (!bVar2) {
      bVar2 = 0xffdfffff < param_2 << 1;
    }
    if (!bVar2) {
      return;
    }
  }
  else {
    bVar3 = SCARRY4(uVar1,0x100000);
    bVar2 = (int)(uVar1 + 0x100000) < 0;
    if (!bVar2) {
      bVar3 = SBORROW4(uVar1,0x100000);
      bVar2 = (int)(uVar1 - 0x100000) < 0;
    }
    if (!bVar2) {
      if (param_4 != param_2) {
        return;
      }
      return;
    }
    if (bVar3 == false) {
      return;
    }
    bVar2 = (int)(param_4 + 0x100000) < 0;
    if (!bVar2) {
      bVar2 = (int)(param_2 + 0x100000) < 0;
    }
    if (!bVar2) {
      return;
    }
  }
  UNRECOVERED_JUMPTABLE = (code *)0x20064;
  FUN_000201c8(param_3,param_4,param_1,param_2);
                    /* WARNING: Could not recover jumptable at 0x0001fd22. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)((uint)(in_Q | 4) << 0x1b);
  return;
}



/* 000202dc */

/* WARNING: Control flow encountered bad instruction data */

ulonglong FUN_000202dc(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  code *UNRECOVERED_JUMPTABLE;
  bool bVar11;
  bool bVar12;
  byte bVar13;
  ulonglong uVar14;
  
  if (-1 < (int)(param_2 ^ param_4)) {
    bVar11 = param_3 <= param_1;
    uVar7 = param_1 - param_3;
    if (param_2 <= param_4 && (uint)bVar11 <= param_2 - param_4) {
      bVar12 = CARRY4(param_3,uVar7);
      param_3 = param_3 + uVar7;
      uVar8 = (param_2 - param_4) - (uint)!bVar11 ^ 0x80000000;
      param_4 = param_4 + uVar8 + bVar12;
      bVar11 = param_1 < uVar7;
      param_1 = param_1 - uVar7;
      param_2 = (param_2 - uVar8) - (uint)bVar11;
    }
    uVar8 = param_2 >> 0x14;
    uVar7 = uVar8 - (param_4 >> 0x14);
    bVar11 = (DAT_000204ac & param_4 << 1) == 0;
    if (!bVar11) {
      bVar11 = DAT_000204ac == uVar8 << 0x15;
    }
    if (bVar11) {
      if (DAT_000204ac != uVar8 << 0x15) {
        if ((param_2 & DAT_000204ac >> 1) == 0) {
          param_2 = 0;
          param_1 = 0;
        }
        return CONCAT44(param_2,param_1);
      }
      UNRECOVERED_JUMPTABLE = (code *)0x2049e;
      FUN_000201c8();
      software_interrupt(0x40);
                    /* WARNING: Could not recover jumptable at 0x000204aa. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar14 = (*UNRECOVERED_JUMPTABLE)(param_3,param_4 ^ 0x80000000);
      return uVar14;
    }
    uVar5 = -param_3;
    uVar2 = param_2 & ~(param_2 & 0xfff00000);
    iVar6 = ((int)DAT_000204ac >> 1) - (param_4 & ~((int)DAT_000204ac >> 1));
    if (param_3 != 0) {
      iVar6 = iVar6 + -1;
    }
    if (uVar7 < 0x21) {
      uVar10 = uVar5 >> (uVar7 & 0xff);
      uVar1 = param_1 + uVar10;
      uVar2 = uVar2 + (iVar6 >> (uVar7 & 0xff)) + (uint)CARRY4(param_1,uVar10);
      uVar10 = iVar6 << (0x20 - uVar7 & 0xff);
      bVar12 = CARRY4(uVar1,uVar10);
      uVar1 = uVar1 + uVar10;
      bVar11 = CARRY4(uVar2,(uint)bVar12);
      iVar6 = uVar2 + bVar12;
      uVar7 = 0x20 - uVar7;
    }
    else {
      param_3 = param_3 * -2;
      if (param_3 != 0) {
        param_3 = 1;
      }
      uVar5 = param_3 | (iVar6 * 2 + (uint)CARRY4(uVar5,uVar5)) * 2;
      uVar7 = uVar7 - 0x20;
      if (0x1d < uVar7) {
        return CONCAT44(uVar2 + (param_2 & 0xfff00000),param_1);
      }
      uVar1 = iVar6 >> (uVar7 & 0xff);
      bVar12 = CARRY4(param_1,uVar1);
      uVar1 = param_1 + uVar1;
      bVar11 = uVar2 != 0 || CARRY4(uVar2 - 1,(uint)bVar12);
      iVar6 = (uVar2 - 1) + (uint)bVar12;
      uVar7 = 0x1e - uVar7;
    }
    if (-1 < iVar6) {
      iVar4 = uVar5 << (uVar7 & 0xff);
      iVar6 = iVar6 + (param_2 & 0xfff00000);
      if (-1 < iVar4) {
        return CONCAT44(iVar6,uVar1);
      }
      uVar1 = uVar1 + 1;
      if (uVar1 != 0 && iVar4 != -0x80000000) {
        return CONCAT44(iVar6,uVar1);
      }
      if (uVar1 == 0) {
        iVar6 = iVar6 + 1;
        uVar1 = 0;
      }
      else {
        uVar1 = uVar1 & 0xfffffffe;
      }
      return CONCAT44(iVar6,uVar1);
    }
    uVar2 = uVar7 + 1 & 0xff;
    bVar11 = uVar2 == 0 && bVar11 || uVar2 != 0 && (uVar5 << uVar2 - 1 & 0x80000000) != 0;
    uVar10 = uVar1 * 2 + (uint)bVar11;
    uVar7 = iVar6 * 2 + (uint)(CARRY4(uVar1,uVar1) || CARRY4(uVar1 * 2,(uint)bVar11));
    uVar1 = uVar7 + uVar8 * 0x200000;
    bVar11 = (uVar1 >> 0x14 & 1) != 0;
    if (bVar11 && uVar1 >> 0x15 != 0) {
      uVar8 = -((int)(uVar5 << uVar2) >> 0x1f);
      uVar1 = uVar10 + uVar8;
      bVar11 = uVar1 == 0;
      iVar6 = uVar7 + (param_2 & 0xfff00000);
      if (CARRY4(uVar10,uVar8) == false) {
        bVar11 = uVar5 << uVar2 == -0x80000000;
      }
      if (!bVar11) {
        return CONCAT44(iVar6,uVar1);
      }
      if (uVar1 == 0) {
        iVar6 = iVar6 + 1;
        uVar1 = 0;
      }
      else {
        uVar1 = uVar1 & 0xfffffffe;
      }
      return CONCAT44(iVar6,uVar1);
    }
    if (!bVar11) {
      iVar6 = uVar7 + 0x200000;
      if (iVar6 == 0) {
        uVar7 = uVar10 << LZCOUNT(uVar10);
        if (uVar7 == 0) {
          return (ulonglong)uVar10;
        }
        iVar4 = ((uVar8 & 0xfffff7ff) - LZCOUNT(uVar10)) + -0x17;
        iVar6 = uVar7 << 0x15;
        uVar7 = uVar7 >> 0xb;
      }
      else {
        uVar5 = LZCOUNT(iVar6) - 0xb;
        iVar4 = ((uVar8 & 0xfffff7ff) - uVar5) + -2;
        uVar7 = iVar6 << (uVar5 & 0xff) | uVar10 >> (0x20 - uVar5 & 0xff);
        iVar6 = uVar10 << (uVar5 & 0xff);
      }
      iVar3 = uVar7 + (param_2 & 0x80000000) + iVar4 * 0x100000;
      if (-1 < iVar4) {
        return CONCAT44(iVar3,iVar6);
      }
      return (ulonglong)(iVar3 + 0x60000000U & 0x80000000) << 0x20;
    }
    uVar8 = ((int)uVar7 >> 1) + (param_2 & 0xfff00000);
    uVar7 = (uint)((uVar7 & 1) != 0) << 0x1f | uVar10 >> 1;
    if (uVar8 * 2 == 0 && uVar7 == 0) {
      return (ulonglong)uVar7;
    }
    if (0x1fffff < uVar8 * 2) {
      return CONCAT44(uVar8,uVar7);
    }
    return (ulonglong)(uVar8 & 0x80000000) << 0x20;
  }
  param_4 = param_4 ^ 0x80000000;
  uVar7 = param_1 - param_3;
  iVar6 = (param_2 - param_4) - (uint)(param_3 > param_1);
  if (param_2 <= param_4 && (uint)(param_3 <= param_1) <= param_2 - param_4) {
    bVar11 = CARRY4(param_3,uVar7);
    param_3 = param_3 + uVar7;
    param_4 = param_4 + iVar6 + (uint)bVar11;
    bVar11 = param_1 < uVar7;
    param_1 = param_1 - uVar7;
    param_2 = (param_2 - iVar6) - (uint)bVar11;
  }
  uVar8 = param_2 >> 0x14;
  uVar7 = uVar8 - (param_4 >> 0x14);
  bVar11 = (DAT_0001fd08 & param_4 << 1) == 0;
  if (!bVar11) {
    bVar11 = DAT_0001fd08 == uVar8 << 0x15;
  }
  if (bVar11) {
    if (DAT_0001fd08 != uVar8 << 0x15) {
      if ((param_2 & DAT_0001fd08 >> 1) == 0) {
        param_2 = param_2 & 0x80000000;
        param_1 = 0;
      }
      return CONCAT44(param_2,param_1);
    }
    FUN_000201c8();
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  uVar2 = param_2 & ~(param_2 & 0xfff00000);
  uVar5 = param_4 & ~DAT_0001fd08 | 0x100000;
  if (uVar7 < 0x21) {
    uVar1 = param_3 >> (uVar7 & 0xff);
    uVar8 = param_1 + uVar1;
    uVar9 = uVar5 << (0x20 - uVar7 & 0xff);
    uVar10 = uVar8 + uVar9;
    uVar2 = uVar2 + (uVar5 >> (uVar7 & 0xff)) + (uint)CARRY4(param_1,uVar1) +
            (uint)CARRY4(uVar8,uVar9);
    uVar7 = 0x20 - uVar7;
    if (uVar2 < 0x100000) {
      uVar2 = uVar2 + (param_2 & 0xfff00000);
      goto LAB_0001fc38;
    }
LAB_0001fc9a:
    bVar13 = (byte)uVar10 & 1;
    uVar8 = (uint)((uVar2 + 0x100000 & 1) != 0) << 0x1f | uVar10 >> 1;
    uVar2 = (uVar2 + 0x100000 >> 1) + (param_2 & 0xfff00000);
    if ((uVar10 & 1) == 0) {
LAB_0001fcc8:
      if (uVar2 * 2 < 0xffe00000) {
        return CONCAT44(uVar2,uVar8);
      }
      goto LAB_00020264;
    }
    bVar11 = CARRY4(uVar8,(uint)bVar13);
    uVar8 = uVar8 + bVar13;
    uVar5 = uVar8;
    if (!bVar11) {
      uVar5 = param_3 << (uVar7 & 0xff);
    }
    if (uVar5 != 0) goto LAB_0001fcc8;
  }
  else {
    param_3 = uVar5 * 2 + (uint)(param_3 != 0);
    uVar1 = uVar7 - 0x20;
    uVar7 = 0x1f - uVar1;
    if (uVar1 < 0x20) {
      uVar5 = uVar5 >> (uVar1 & 0xff);
      uVar10 = param_1 + uVar5;
    }
    else {
      uVar7 = 0;
      uVar10 = param_1;
    }
    uVar2 = uVar2 + (param_2 & 0xfff00000) + (uint)(uVar1 < 0x20 && CARRY4(param_1,uVar5));
    if (uVar8 != uVar2 >> 0x14) {
      uVar2 = uVar2 - (param_2 & 0xfff00000);
      goto LAB_0001fc9a;
    }
LAB_0001fc38:
    param_3 = param_3 << (uVar7 & 0xff);
    if (-1 < (int)param_3) {
      return CONCAT44(uVar2,uVar10);
    }
    uVar8 = uVar10 + 1;
    uVar7 = uVar8;
    if (uVar10 != 0xffffffff) {
      uVar7 = param_3 & 0x7fffffff;
    }
    if (uVar7 != 0) {
      return CONCAT44(uVar2,uVar8);
    }
  }
  if (uVar8 == 0) {
    uVar2 = uVar2 + 1;
    uVar8 = 0;
  }
  else {
    uVar8 = uVar8 & 0xfffffffe;
  }
  if (uVar2 << 1 < 0xffe00000) {
    return CONCAT44(uVar2,uVar8);
  }
LAB_00020264:
  return (ulonglong)((uint)((int)(uVar2 + 0xa0000000) < 0) << 0x1f | 0x7ff00000) << 0x20;
}



/* 000204b0 */

longlong FUN_000204b0(uint param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  
  uVar1 = (uint)((param_1 & 0x80000000) != 0) << 0x1f;
  uVar2 = (param_1 << 1) >> 4;
  uVar4 = param_1 << 1 ^ param_1;
  bVar5 = uVar4 == 0;
  if (!bVar5) {
    param_1 = param_1 << 0x1d;
    param_2 = (uVar1 | uVar2) + 0x38000000;
    bVar5 = (uVar4 & 0x7f000000) == 0;
  }
  if (bVar5) {
    if ((uVar2 & 0x8000000) != 0) {
      iVar3 = FUN_00020506(uVar1 | param_1 >> 0x1d | uVar2 << 3,param_2);
      return (ulonglong)((uint)(iVar3 < 0) << 0x1f | 0x7ff00000) << 0x20;
    }
    return (ulonglong)uVar1 << 0x20;
  }
  return CONCAT44(param_2,param_1);
}



/* 00020506 */

uint FUN_00020506(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  uint uVar2;
  int in_lr;
  uint *puVar3;
  bool bVar4;
  
  puVar3 = (uint *)(in_lr + 2U & 0xfffffffc);
  uVar1 = *puVar3;
  if ((((int)uVar1 < 0) || (param_3 = param_2 * 2, param_3 < 0xff000001)) &&
     (param_1 * 2 < 0xff000001)) {
    if (param_1 * 2 == 0xff000000) {
      uVar2 = ((int)param_1 >> 0x1f) * -3 + 2;
      if (param_3 == 0xff000000) {
        uVar2 = uVar2 + ((uint)(0xfeffffff < param_3) - ((int)param_2 >> 0x1f));
      }
    }
    else {
      uVar2 = param_2 >> 0x1f;
    }
  }
  else {
    uVar2 = 8;
  }
  uVar1 = uVar1 >> (uVar2 * 3 & 0xff) & 7;
  switch(uVar1) {
  case 4:
    param_1 = param_2;
switchD_0002056e_caseD_5:
    bVar4 = (param_1 & 0x80000000) != 0;
    uVar1 = param_1 * 2;
    if (uVar1 != 0) {
      bVar4 = uVar1 < 0x1000001;
    }
    if (bVar4 && (uVar1 != 0 && uVar1 != 0x1000000)) {
      param_1 = param_1 & 0x80000000;
    }
    return param_1;
  case 5:
    goto switchD_0002056e_caseD_5;
  case 6:
  case 7:
    return 0x7fc00000;
  default:
                    /* WARNING: Could not recover jumptable at 0x0002056c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (*(code *)(puVar3 + uVar1 + 1))();
    return uVar1;
  }
}



/* 00020592 */

undefined4 FUN_00020592(void)

{
  return 0x3000000;
}



