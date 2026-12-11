/* 00412820 FUN_00412820 */

void FUN_00412820(void)

{
  byte local_d [13];
  
  local_d[0] = 0;
  FUN_004a1f40(1,1,1,0,local_d);
  return;
}



/* 00412860 FUN_00412860 */

void FUN_00412860(void)

{
  byte local_d [9];
  
  local_d[0] = 0;
  FUN_004a1f40(1,1,1,0,local_d);
  QTimer::start(500);
  return;
}



/* 004a2360 FUN_004a2360 */

void FUN_004a2360(void)

{
  byte local_d [13];
  
  local_d[0] = 0;
  FUN_004a1f40(1,1,4,0,local_d);
  return;
}



/* 004a23a0 FUN_004a23a0 */

void FUN_004a23a0(undefined param_1)

{
  byte local_d [13];
  
  local_d[0] = 0;
  FUN_004a1f40(1,param_1,2,0,local_d);
  return;
}



/* 004174f0 FUN_004174f0 */

void __fastcall FUN_004174f0(QObject *param_1)

{
  int iVar1;
  byte local_2d;
  code *local_2c;
  undefined4 local_28;
  int *local_24;
  undefined4 local_20;
  
  local_2d = 1;
  QMetaObject::tr(&DAT_0052c08c,&DAT_0052ea62,0);
  QAbstractButton::setText((QString *)&local_24);
  if (*local_24 != 0) {
    if (*local_24 == -1) goto LAB_00417562;
    LOCK();
    *local_24 = *local_24 + -1;
    UNLOCK();
    if (*local_24 != 0) goto LAB_00417562;
  }
  QArrayData::deallocate((QArrayData *)local_24,2,4);
LAB_00417562:
  FUN_004a1f40(1,param_1[200],5,0,&local_2d);
  local_2c = FUN_004ac640;
  local_28 = 0;
  local_24 = (int *)FUN_0041b490;
  local_20 = 0;
  QObject::disconnectImpl(param_1,&local_2c,param_1,&local_24,(QMetaObject *)&DAT_0052c08c);
  iVar1 = FUN_004253b0(*(int *)(param_1 + 0x38));
  FUN_00424b20(*(void **)(param_1 + 0x38),(uint)(iVar1 != 0));
  QTimer::stop();
  *(undefined8 *)(param_1 + 0x78) = 0;
  *(undefined8 *)(param_1 + 0x70) = 0;
  FUN_00416780((int)param_1);
  QWidget::setEnabled(true);
  return;
}



/* 0041e770 FUN_0041e770 */

void __fastcall FUN_0041e770(void **param_1)

{
  char cVar1;
  QTextStream **ppQVar2;
  int iVar3;
  undefined4 *puVar4;
  code *pcVar5;
  int **ppiVar6;
  undefined2 uVar7;
  undefined4 in_stack_ffffff74;
  undefined2 uVar8;
  void *pvVar9;
  int *local_64;
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  QDateTime local_40 [4];
  QTextStream *local_3c;
  int *local_38;
  undefined4 local_34;
  int *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  
  uVar8 = (undefined2)((uint)in_stack_ffffff74 >> 0x10);
  param_1[0x38] = (void *)0x0;
  param_1[0x39] = (void *)0x0;
  param_1[0x3a] = (void *)0x0;
  param_1[0x3b] = (void *)0x0;
  QMetaObject::tr(&DAT_0052c08c,&DAT_0052ea62,0);
  QAbstractButton::text();
  cVar1 = operator==((QString *)&local_38,(QString *)&local_30);
  if (*local_38 == 0) {
LAB_0041ed20:
    QArrayData::deallocate((QArrayData *)local_38,2,4);
    iVar3 = *local_30;
  }
  else {
    if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_0041ed20;
    }
    iVar3 = *local_30;
  }
  if (iVar3 != 0) {
    if (iVar3 == -1) goto joined_r0x0041ed6f;
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 != 0) goto joined_r0x0041ed6f;
  }
  QArrayData::deallocate((QArrayData *)local_30,2,4);
joined_r0x0041ed6f:
  if (cVar1 == '\0') {
    FUN_004174f0((QObject *)param_1);
    local_30 = (int *)0x2;
    local_2c = 0;
    local_28 = 0;
    local_24 = 0;
    local_20 = "default";
    QMessageLogger::info();
    uVar7 = 0x52;
    QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
    QString::arg(&stack0xffffff90,6,0,0,10,CONCAT22(uVar8,0x20));
    QDateTime::currentDateTime();
    local_64 = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
    QDateTime::toString((QString *)&stack0xffffff98);
    ppiVar6 = &local_60;
    QString::arg(&stack0xffffff94,ppiVar6,0,CONCAT22(uVar7,0x20));
    uVar8 = (undefined2)((uint)ppiVar6 >> 0x10);
    local_58 = (int *)QString::fromAscii_helper("mainwindow.cpp",0xe);
    ppiVar6 = &local_58;
    QString::arg(&local_5c,ppiVar6,0,CONCAT22(uVar8,0x20));
    uVar8 = (undefined2)((uint)ppiVar6 >> 0x10);
    local_50 = (int *)QString::fromAscii_helper("manualstop_buttonSlots",0x16);
    QString::arg(&local_54,&local_50,0,CONCAT22(uVar8,0x20));
    QString::arg(&local_4c,0x39b,0,0,10,0x20);
    pcVar5 = (code *)0x0;
    if (local_48 != (int *)shared_null_exref) {
      pcVar5 = (code *)((int)local_48 + local_48[3]);
    }
    QString::toLocal8Bit_helper((QChar *)&local_44,(int)pcVar5);
    ppQVar2 = FUN_004f37f0(&stack0xffffff8c,(char *)((int)local_44 + local_44[3]));
    ppQVar2 = FUN_004f37f0(ppQVar2,"Stop collect wave data! Time:");
    local_3c = *ppQVar2;
    *(int *)(local_3c + 0xc) = *(int *)(local_3c + 0xc) + 1;
    QDateTime::currentDateTime();
    operator<<(&local_38,&local_3c,local_40);
    QDebug::~QDebug((QDebug *)&local_38);
    QDateTime::~QDateTime(local_40);
    QDebug::~QDebug((QDebug *)&local_3c);
    FUN_004bd350(&local_44);
    FUN_004f3a50(&local_48);
    FUN_004f3a50(&local_4c);
    FUN_004f3a50(&local_50);
    FUN_004f3a50(&local_54);
    FUN_004f3a50(&local_58);
    FUN_004f3a50(&local_5c);
    FUN_004f3a50(&local_60);
    FUN_004f3a50(&local_64);
    QDateTime::~QDateTime((QDateTime *)&stack0xffffff98);
    FUN_004f3a50((int **)&stack0xffffff94);
    FUN_004f3a50((int **)&stack0xffffff90);
    QDebug::~QDebug((QDebug *)&stack0xffffff8c);
    return;
  }
  iVar3 = FUN_004253b0((int)param_1[0xe]);
  local_30 = (int *)0x2;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = "default";
  QMessageLogger::debug();
  ppQVar2 = FUN_004f37f0(&local_38,&DAT_00533e13);
  QTextStream::operator<<(*ppQVar2,iVar3);
  if ((*ppQVar2)[0x14] != (QTextStream)0x0) {
    QTextStream::operator<<(*ppQVar2,' ');
  }
  QDebug::~QDebug((QDebug *)&local_38);
  if (iVar3 != 0) {
    pvVar9 = param_1[0xd];
    QMetaObject::tr(&DAT_0052c08c,&DAT_00533e1c,0);
    FUN_00422e00(pvVar9,3,(QString *)&local_30);
    FUN_004f3a50(&local_30);
    iVar3 = FUN_00422eb0((int)param_1[0xd]);
    if (iVar3 == 2) {
      return;
    }
    FUN_0041bf40((int)param_1);
  }
  FUN_004a26f0(param_1[8],0);
  local_40[0] = (QDateTime)0x0;
  local_38 = (int *)FUN_004ac640;
  local_34 = 0;
  local_30 = (int *)FUN_0041b490;
  local_2c = 0;
  QObject::disconnectImpl
            ((QObject *)param_1,&local_38,(QObject *)param_1,&local_30,(QMetaObject *)&DAT_0052c08c)
  ;
  local_38 = (int *)FUN_004ac640;
  local_34 = 0;
  local_30 = (int *)FUN_0041b490;
  local_2c = 0;
  puVar4 = (undefined4 *)operator_new(0x10);
  *puVar4 = 1;
  puVar4[2] = local_30;
  puVar4[1] = &LAB_004fdf50;
  puVar4[3] = local_2c;
  QObject::connectImpl
            ((QObject *)&local_3c,param_1,(QObject *)&local_38,param_1,(QSlotObjectBase *)&local_30,
             (ConnectionType)puVar4,(int *)0x0,(QMetaObject *)0x0);
  QMetaObject::Connection::~Connection((Connection *)&local_3c);
  FUN_004a1f40(1,*(undefined *)(param_1 + 0x32),5,0,(byte *)local_40);
  QWidget::setEnabled(false);
  pvVar9 = param_1[0xe];
  QDateTime::currentDateTime();
  FUN_004257e0(pvVar9,(QDateTime *)&local_30);
  QDateTime::~QDateTime((QDateTime *)&local_30);
  return;
}



/* 0041eec0 FUN_0041eec0 */

void __fastcall FUN_0041eec0(void **param_1)

{
  void *pvVar1;
  char cVar2;
  QTextStream **this;
  undefined4 *puVar3;
  int iVar4;
  code *pcVar5;
  int **ppiVar6;
  undefined2 uVar7;
  undefined4 in_stack_ffffff7c;
  undefined2 uVar8;
  int *piVar9;
  int *piVar10;
  QDebug local_68 [4];
  int *local_64;
  int *local_60;
  QDateTime local_5c [4];
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  undefined4 local_34;
  int *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  
  uVar8 = (undefined2)((uint)in_stack_ffffff7c >> 0x10);
  QMetaObject::tr(&DAT_0052c08c,&DAT_0052ea48,0);
  QAbstractButton::text();
  cVar2 = operator==((QString *)&local_38,(QString *)&local_30);
  if (*local_38 == 0) {
LAB_0041f020:
    QArrayData::deallocate((QArrayData *)local_38,2,4);
    iVar4 = *local_30;
    if (iVar4 != 0) goto LAB_0041ef52;
LAB_0041f04d:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
    piVar9 = local_30;
  }
  else {
    if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_0041f020;
    }
    iVar4 = *local_30;
    if (iVar4 == 0) goto LAB_0041f04d;
LAB_0041ef52:
    piVar9 = local_30;
    if (iVar4 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_0041f04d;
    }
  }
  if (cVar2 != '\0') {
    piVar9 = (int *)shared_null_exref;
    QComboBox::currentText();
    piVar10 = local_40;
    local_40 = piVar9;
    FUN_004f3a50(&local_40);
    pvVar1 = param_1[7];
    if (1 < *piVar10 + 1U) {
      LOCK();
      *piVar10 = *piVar10 + 1;
      UNLOCK();
    }
    cVar2 = FUN_004a16d0(pvVar1,(QString *)&local_30,0x1c200);
    FUN_004f3a50(&local_30);
    if (cVar2 == '\0') {
      local_30 = (int *)0x2;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = "default";
      QMessageLogger::debug();
      FUN_004f37f0(&local_38,"open failed");
      QDebug::~QDebug((QDebug *)&local_38);
      local_30 = (int *)0x2;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = "default";
      QMessageLogger::info();
      uVar7 = 0x52;
      local_64 = (int *)QString::fromAscii_helper("%1|[CRITICAL] [%2] [%3:%4:%5]:",0x1e);
      pcVar5 = arg_exref;
      QString::arg(&local_64,1,0,0,10,CONCAT22(uVar8,0x20));
      QDateTime::currentDateTime();
      local_58 = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
      QDateTime::toString((QString *)local_5c);
      ppiVar6 = &local_54;
      QString::arg(&local_60,ppiVar6,0,CONCAT22(uVar7,0x20));
      uVar8 = (undefined2)((uint)ppiVar6 >> 0x10);
      local_4c = (int *)QString::fromAscii_helper("mainwindow.cpp",0xe);
      ppiVar6 = &local_4c;
      QString::arg(&local_50,ppiVar6,0,CONCAT22(uVar8,0x20));
      uVar8 = (undefined2)((uint)ppiVar6 >> 0x10);
      local_44 = (int *)QString::fromAscii_helper("PortOperateSlots",0x10);
      QString::arg(&local_48,&local_44,0,CONCAT22(uVar8,0x20));
      ppiVar6 = &local_3c;
      (*pcVar5)(&local_40,0xee,0,0,10,0x20);
      pcVar5 = (code *)0x0;
      if (local_3c != (int *)shared_null_exref) {
        pcVar5 = (code *)((int)local_3c + local_3c[3]);
      }
      QString::toLocal8Bit_helper((QChar *)&local_38,(int)pcVar5);
      this = FUN_004f37f0(local_68,(char *)((int)local_38 + local_38[3]));
      QDebug::putString((QChar *)((int)piVar10 + piVar10[3]),piVar10[1]);
      if ((*this)[0x14] != (QTextStream)0x0) {
        QTextStream::operator<<(*this,' ');
      }
      FUN_004f37f0(this,"open failed");
      FUN_004bd350(&local_38);
      FUN_004f3a50(ppiVar6);
      FUN_004f3a50(&local_40);
      FUN_004f3a50(&local_44);
      FUN_004f3a50(&local_48);
      FUN_004f3a50(&local_4c);
      FUN_004f3a50(&local_50);
      FUN_004f3a50(&local_54);
      FUN_004f3a50(&local_58);
      QDateTime::~QDateTime(local_5c);
      FUN_004f3a50(&local_60);
      FUN_004f3a50(&local_64);
      QDebug::~QDebug(local_68);
    }
    else {
      FUN_004a26f0(param_1[8],0);
      local_38 = (int *)FUN_004ac640;
      local_34 = 0;
      local_30 = (int *)FUN_0041b490;
      local_2c = 0;
      puVar3 = (undefined4 *)operator_new(0x10);
      *puVar3 = 1;
      puVar3[1] = &LAB_004fdf50;
      puVar3[2] = local_30;
      puVar3[3] = local_2c;
      QObject::connectImpl
                ((QObject *)&local_3c,param_1,(QObject *)&local_38,param_1,
                 (QSlotObjectBase *)&local_30,(ConnectionType)puVar3,(int *)0x0,(QMetaObject *)0x0);
      QMetaObject::Connection::~Connection((Connection *)&local_3c);
      QMetaObject::tr(&DAT_0052c08c,&DAT_00533e5f,0);
      QAbstractButton::setText((QString *)&local_30);
      FUN_004f3a50(&local_30);
      QWidget::setEnabled(true);
      QAbstractButton::setChecked(true);
      local_44 = (int *)((uint)local_44 & 0xffffff00);
      FUN_004a1f40(1,1,1,0,(byte *)&local_44);
      QTimer::start(500);
      QWidget::setEnabled(false);
      QString::operator=((QString *)(param_1 + 0x2e),(QString *)&stack0xffffff94);
    }
    FUN_004f3a50((int **)&stack0xffffff94);
    return;
  }
  local_30 = (int *)param_1[0x2e];
  if (local_30 != (int *)shared_null_exref) {
    param_1[0x2e] = shared_null_exref;
    FUN_004f3a50(&local_30);
    piVar9 = local_30;
  }
  local_30 = piVar9;
  FUN_004174f0((QObject *)param_1);
  QByteArray::clear();
  local_30 = (int *)param_1[0x31];
  pvVar1 = param_1[0x21];
  if (1 < *local_30 + 1U) {
    LOCK();
    *local_30 = *local_30 + 1;
    UNLOCK();
  }
  FUN_004a8520(pvVar1,(int *)&local_30);
  if (*local_30 != 0) {
    if (*local_30 == -1) goto LAB_0041efda;
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 != 0) goto LAB_0041efda;
  }
  QArrayData::deallocate((QArrayData *)local_30,1,4);
LAB_0041efda:
  FUN_004160b0((int)param_1);
  return;
}



