/* 004a4630 FUN_004a4630 */

void __fastcall FUN_004a4630(QObject *param_1)

{
  if (1 < (byte)param_1[0x30]) {
    FUN_004a23a0(param_1[0x30]);
    FUN_004ba670(param_1);
    QLabel::clear();
    QLabel::clear();
    QLabel::clear();
    QLabel::clear();
    QLabel::clear();
    QProgressBar::setValue(0);
    return;
  }
  return;
}



/* 004129f0 FUN_004129f0 */

void __thiscall FUN_004129f0(void *this,uint **param_1)

{
  uint *puVar1;
  uint *puVar2;
  uint uVar3;
  
  puVar1 = *param_1;
  if ((*puVar1 < 2) && (puVar1[3] == 0x10)) {
    uVar3 = 0x10;
  }
  else {
    QByteArray::reallocData(puVar1[1] + 1,(uint)(int)*(char *)((int)puVar1 + 0xb) >> 0x1f);
    puVar1 = *param_1;
    uVar3 = puVar1[3];
  }
  if (*(char *)((int)puVar1 + uVar3) != 'u') {
    puVar2 = *param_1;
    if ((*puVar1 < 2) && (puVar2[3] == 0x10)) {
      puVar1 = (uint *)&DAT_00000010;
    }
    else {
      QByteArray::reallocData(puVar2[1] + 1,(uint)(int)*(char *)((int)puVar2 + 0xb) >> 0x1f);
      puVar2 = *param_1;
      puVar1 = (uint *)puVar2[3];
    }
    if (*(char *)((int)puVar2 + (int)puVar1) != 'U') {
      puVar1 = *param_1;
      if ((*puVar2 < 2) && (puVar1[3] == 0x10)) {
        uVar3 = 0x10;
      }
      else {
        QByteArray::reallocData(puVar1[1] + 1,(uint)(int)*(char *)((int)puVar1 + 0xb) >> 0x1f);
        puVar1 = *param_1;
        uVar3 = puVar1[3];
      }
      if (*(char *)((int)puVar1 + uVar3) == 'o') {
LAB_00412b02:
        FUN_004ac6d0((QObject *)this,(char)uVar3,0);
        FUN_004a2360();
        return;
      }
      puVar2 = *param_1;
      if ((*puVar1 < 2) && (puVar2[3] == 0x10)) {
        uVar3 = 0x10;
      }
      else {
        QByteArray::reallocData(puVar2[1] + 1,(uint)(int)*(char *)((int)puVar2 + 0xb) >> 0x1f);
        puVar2 = *param_1;
        uVar3 = puVar2[3];
      }
      if (*(char *)((int)puVar2 + uVar3) == 'O') goto LAB_00412b02;
      goto LAB_00412a7a;
    }
  }
  FUN_004ac6d0((QObject *)this,(char)puVar1,1);
LAB_00412a7a:
  FUN_004a2360();
  return;
}



