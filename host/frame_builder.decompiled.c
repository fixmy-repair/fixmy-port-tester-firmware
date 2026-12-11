/* 004a1f40 FUN_004a1f40 */

void FUN_004a1f40(uint param_1,undefined param_2,undefined param_3,undefined param_4,byte *param_5)

{
  int iVar1;
  code *pcVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *local_20 [4];
  
  pcVar2 = shared_null_exref;
  puVar4 = FUN_004a02b0();
  FUN_004a0b30(local_20,puVar4,0xda,param_1 & 0xffff,param_2,param_3,param_4,0,param_5);
  piVar3 = local_20[0];
  local_20[0] = (int *)pcVar2;
  if (*(int *)pcVar2 == 0) {
LAB_004a2030:
    QArrayData::deallocate((QArrayData *)pcVar2,1,4);
    iVar1 = *piVar3;
  }
  else {
    if (*(int *)pcVar2 != -1) {
      LOCK();
      *(int *)pcVar2 = *(int *)pcVar2 + -1;
      UNLOCK();
      if (*(int *)pcVar2 == 0) goto LAB_004a2030;
    }
    iVar1 = *piVar3;
  }
  if (1 < iVar1 + 1U) {
    LOCK();
    *piVar3 = *piVar3 + 1;
    UNLOCK();
  }
  local_20[0] = piVar3;
  FUN_004a1e10((int *)local_20);
  if (*local_20[0] == 0) {
LAB_004a2093:
    QArrayData::deallocate((QArrayData *)local_20[0],1,4);
  }
  else if (*local_20[0] != -1) {
    LOCK();
    *local_20[0] = *local_20[0] + -1;
    UNLOCK();
    if (*local_20[0] == 0) goto LAB_004a2093;
  }
  if (*piVar3 == 0) {
LAB_004a2070:
    QArrayData::deallocate((QArrayData *)piVar3,1,4);
    return;
  }
  if (*piVar3 != -1) {
    LOCK();
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (*piVar3 == 0) goto LAB_004a2070;
  }
  return;
}



