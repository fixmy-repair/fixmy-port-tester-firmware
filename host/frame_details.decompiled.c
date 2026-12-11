/* 004a0b30 FUN_004a0b30 */

uint ** __thiscall
FUN_004a0b30(void *this,undefined4 param_1,undefined param_2,uint param_3,undefined param_4,
            undefined param_5,undefined param_6,undefined param_7,byte *param_8)

{
  int *piVar1;
  byte *pbVar2;
  uint *puVar3;
  byte bVar4;
  uint uVar5;
  int *local_24;
  int *local_20 [4];
  
  local_24 = (int *)shared_null_exref;
  *(code **)this = shared_null_exref;
  QByteArray::resize(7);
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (0 < (int)puVar3[1]) goto LAB_004a0bac;
LAB_004a1145:
    QByteArray::expand(0);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 1) goto LAB_004a1145;
LAB_004a0bac:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(undefined *)((int)puVar3 + uVar5) = param_2;
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (1 < (int)puVar3[1]) goto LAB_004a0c18;
LAB_004a1114:
    QByteArray::expand(1);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 2) goto LAB_004a1114;
LAB_004a0c18:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(char *)((int)puVar3 + uVar5 + 1) = (char)param_3;
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (2 < (int)puVar3[1]) goto LAB_004a0c8b;
LAB_004a10e4:
    QByteArray::expand(2);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 3) goto LAB_004a10e4;
LAB_004a0c8b:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(char *)((int)puVar3 + uVar5 + 2) = (char)(param_3 >> 8);
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (3 < (int)puVar3[1]) goto LAB_004a0cf8;
LAB_004a10b4:
    QByteArray::expand(3);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 4) goto LAB_004a10b4;
LAB_004a0cf8:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(undefined *)((int)puVar3 + uVar5 + 3) = param_4;
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (4 < (int)puVar3[1]) goto LAB_004a0d67;
LAB_004a1084:
    QByteArray::expand(4);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 5) goto LAB_004a1084;
LAB_004a0d67:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(undefined *)((int)puVar3 + uVar5 + 4) = param_5;
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (5 < (int)puVar3[1]) goto LAB_004a0dd6;
LAB_004a1054:
    QByteArray::expand(5);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 6) goto LAB_004a1054;
LAB_004a0dd6:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(undefined *)((int)puVar3 + uVar5 + 5) = param_6;
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (6 < (int)puVar3[1]) goto LAB_004a0e45;
LAB_004a1024:
    QByteArray::expand(6);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 7) goto LAB_004a1024;
LAB_004a0e45:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(undefined *)((int)puVar3 + uVar5 + 6) = param_7;
  bVar4 = *param_8;
  if (1 < (ushort)param_3) {
    pbVar2 = param_8 + 1;
    do {
      bVar4 = bVar4 ^ *pbVar2;
      pbVar2 = pbVar2 + 1;
    } while (param_8 + (param_3 - 2 & 0xffff) + 2 != pbVar2);
  }
                    /* WARNING: Load size is inaccurate */
  puVar3 = *this;
  if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
    if (7 < (int)puVar3[1]) goto LAB_004a0ee8;
LAB_004a0ff0:
    QByteArray::expand(7);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    uVar5 = puVar3[3];
  }
  else {
    QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
    puVar3 = *this;
    if ((int)puVar3[1] < 8) goto LAB_004a0ff0;
LAB_004a0ee8:
    if ((*puVar3 < 2) && (puVar3[3] == 0x10)) {
      uVar5 = 0x10;
    }
    else {
      QByteArray::reallocData(puVar3[1] + 1,(uint)(int)*(char *)((int)puVar3 + 0xb) >> 0x1f);
                    /* WARNING: Load size is inaccurate */
      puVar3 = *this;
      uVar5 = puVar3[3];
    }
  }
  *(byte *)((int)puVar3 + uVar5 + 7) = bVar4;
  QByteArray::QByteArray((QByteArray *)local_20,(char *)param_8,param_3 & 0xffff);
  piVar1 = local_24;
  local_24 = local_20[0];
  local_20[0] = piVar1;
  if (*piVar1 == 0) {
LAB_004a0f90:
    QArrayData::deallocate((QArrayData *)piVar1,1,4);
  }
  else if (*piVar1 != -1) {
    LOCK();
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (*piVar1 == 0) goto LAB_004a0f90;
  }
  QByteArray::append((QByteArray *)&local_24);
  if (*local_24 == 0) {
LAB_004a0fb0:
    QArrayData::deallocate((QArrayData *)local_24,1,4);
    return (uint **)this;
  }
  if (*local_24 != -1) {
    LOCK();
    *local_24 = *local_24 + -1;
    UNLOCK();
    if (*local_24 == 0) goto LAB_004a0fb0;
  }
  return (uint **)this;
}



/* 004a1e10 FUN_004a1e10 */

void FUN_004a1e10(int *param_1)

{
  QTextStream QVar1;
  int iVar2;
  QTextStream *this;
  char cVar3;
  undefined4 in_stack_ffffffd0;
  QTextStream *local_28;
  int *local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  char *local_10;
  
  cVar3 = QIODevice::isOpen();
  if (cVar3 != '\0') {
    iVar2 = *param_1;
    QIODevice::write((char *)(iVar2 + *(int *)(iVar2 + 0xc)),
                     CONCAT44(in_stack_ffffffd0,*(int *)(iVar2 + 4) >> 0x1f));
    return;
  }
  local_20 = 2;
  local_1c = 0;
  local_18 = 0;
  local_14 = 0;
  local_10 = "default";
  QMessageLogger::debug();
  this = local_28;
  QString::fromUtf8_helper((char *)&local_24,0x53c1bc);
  QTextStream::operator<<(this,(QString *)&local_24);
  if (*local_24 == 0) {
LAB_004a1ef0:
    QArrayData::deallocate((QArrayData *)local_24,2,4);
    QVar1 = local_28[0x14];
  }
  else {
    if (*local_24 != -1) {
      LOCK();
      *local_24 = *local_24 + -1;
      UNLOCK();
      if (*local_24 == 0) goto LAB_004a1ef0;
    }
    QVar1 = local_28[0x14];
  }
  if (QVar1 != (QTextStream)0x0) {
    QTextStream::operator<<(local_28,' ');
  }
  QDebug::~QDebug((QDebug *)&local_28);
  return;
}



/* 004a02b0 FUN_004a02b0 */

undefined4 * FUN_004a02b0(void)

{
  undefined4 *this;
  
  if (DAT_0058d0b8 != (undefined4 *)0x0) {
    return DAT_0058d0b8;
  }
  QMutex::lock();
  if (DAT_0058d0b8 == (undefined4 *)0x0) {
    this = (undefined4 *)operator_new(0x2814);
    QObject::QObject((QObject *)this,(QObject *)0x0);
    *this = &PTR_LAB_00557e2c;
    DAT_0058d0b8 = this;
  }
  QMutex::unlock();
  return DAT_0058d0b8;
}



