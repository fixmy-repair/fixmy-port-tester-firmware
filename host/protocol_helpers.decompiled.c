/* 004a23e0 FUN_004a23e0 */

void FUN_004a23e0(undefined param_1,undefined4 param_2)

{
  undefined4 local_10 [4];
  
  local_10[0] = param_2;
  FUN_004a1f40(4,param_1,8,0,(byte *)local_10);
  return;
}



/* 004a82a0 FUN_004a82a0 */

void FUN_004a82a0(void)

{
  QLabel::clear();
  QLabel::clear();
  QLabel::clear();
  QLabel::clear();
  QLineEdit::clear();
  QProgressBar::setValue(0);
  return;
}



/* 004a7900 FUN_004a7900 */

void FUN_004a7900(QString *param_1)

{
  int *piVar1;
  int iVar2;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20 [4];
  
  QString::trimmed_helper((QString *)&local_48);
  local_24 = (int *)QString::fromAscii_helper("[1-9]",5);
  QRegExp::QRegExp((QRegExp *)local_20,(QString *)&local_24,1,0);
  iVar2 = QString::indexOf((QRegExp *)local_20,0);
  QRegExp::~QRegExp((QRegExp *)local_20);
  if (*local_24 == 0) {
LAB_004a7ee0:
    QArrayData::deallocate((QArrayData *)local_24,2,4);
  }
  else if (*local_24 != -1) {
    LOCK();
    *local_24 = *local_24 + -1;
    UNLOCK();
    if (*local_24 == 0) goto LAB_004a7ee0;
  }
  if (iVar2 != -1) {
    QString::mid((int)&local_48,iVar2);
    piVar1 = local_48;
    local_48 = local_20[0];
    local_20[0] = piVar1;
    if (*piVar1 == 0) {
LAB_004a7f44:
      QArrayData::deallocate((QArrayData *)piVar1,2,4);
    }
    else if (*piVar1 != -1) {
      LOCK();
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (*piVar1 == 0) goto LAB_004a7f44;
    }
  }
  if (local_48[1] < 6) {
    QLabel::setText(param_1);
LAB_004a7eb5:
    iVar2 = *local_48;
  }
  else {
    QString::mid((int)&local_48,0);
    QString::mid((int)&local_48,1);
    QString::mid((int)&local_48,2);
    QString::mid((int)&local_48,3);
    iVar2 = QString::compare_helper((QChar *)((int)local_44 + local_44[3]),local_44[1],"0",-1,1);
    if (iVar2 == 0) {
      QString::operator=((QString *)&local_44,(QString *)&local_40);
      QString::operator=((QString *)&local_40,(QString *)&local_3c);
      QString::mid((int)&local_48,3);
      piVar1 = local_3c;
      local_3c = local_28;
      local_28 = piVar1;
      if (*piVar1 == 0) {
LAB_004a8140:
        QArrayData::deallocate((QArrayData *)piVar1,2,4);
      }
      else if (*piVar1 != -1) {
        LOCK();
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (*piVar1 == 0) goto LAB_004a8140;
      }
      QString::mid((int)&local_48,6);
      QString::mid((int)&local_48,4);
      local_24 = local_28;
      if (1 < *local_28 + 1U) {
        LOCK();
        *local_28 = *local_28 + 1;
        UNLOCK();
      }
      QString::append((QString *)local_20);
      QString::operator=((QString *)&local_38,(QString *)&local_24);
      if (*local_24 == 0) {
LAB_004a81c0:
        QArrayData::deallocate((QArrayData *)local_24,2,4);
      }
      else if (*local_24 != -1) {
        LOCK();
        *local_24 = *local_24 + -1;
        UNLOCK();
        if (*local_24 == 0) goto LAB_004a81c0;
      }
      if (*local_28 == 0) {
LAB_004a81e0:
        QArrayData::deallocate((QArrayData *)local_28,2,4);
      }
      else if (*local_28 != -1) {
        LOCK();
        *local_28 = *local_28 + -1;
        UNLOCK();
        if (*local_28 == 0) goto LAB_004a81e0;
      }
      if (*local_20[0] != 0) {
        if (*local_20[0] != -1) {
          LOCK();
          *local_20[0] = *local_20[0] + -1;
          UNLOCK();
          if (*local_20[0] == 0) goto LAB_004a8161;
        }
        goto LAB_004a7b8e;
      }
LAB_004a8161:
      QArrayData::deallocate((QArrayData *)local_20[0],2,4);
      iVar2 = *local_44;
    }
    else {
LAB_004a7b8e:
      iVar2 = *local_44;
    }
    if (1 < iVar2 + 1U) {
      LOCK();
      *local_44 = *local_44 + 1;
      UNLOCK();
    }
    local_34 = local_44;
    QString::fromUtf8_helper((char *)local_20,0x53c93b);
    QString::append((QString *)local_20);
    if (*local_20[0] == 0) {
LAB_004a8100:
      QArrayData::deallocate((QArrayData *)local_20[0],2,4);
      iVar2 = *local_34;
    }
    else {
      if (*local_20[0] != -1) {
        LOCK();
        *local_20[0] = *local_20[0] + -1;
        UNLOCK();
        if (*local_20[0] == 0) goto LAB_004a8100;
      }
      iVar2 = *local_34;
    }
    if (1 < iVar2 + 1U) {
      LOCK();
      *local_34 = *local_34 + 1;
      UNLOCK();
    }
    local_30 = local_34;
    QString::append((QString *)&local_40);
    local_2c = local_30;
    if (1 < *local_30 + 1U) {
      LOCK();
      *local_30 = *local_30 + 1;
      UNLOCK();
    }
    QString::fromUtf8_helper((char *)local_20,0x53c93b);
    QString::append((QString *)local_20);
    if (*local_20[0] == 0) {
LAB_004a80c0:
      QArrayData::deallocate((QArrayData *)local_20[0],2,4);
      iVar2 = *local_2c;
    }
    else {
      if (*local_20[0] != -1) {
        LOCK();
        *local_20[0] = *local_20[0] + -1;
        UNLOCK();
        if (*local_20[0] == 0) goto LAB_004a80c0;
      }
      iVar2 = *local_2c;
    }
    if (1 < iVar2 + 1U) {
      LOCK();
      *local_2c = *local_2c + 1;
      UNLOCK();
    }
    local_28 = local_2c;
    QString::append((QString *)&local_3c);
    local_24 = local_28;
    if (1 < *local_28 + 1U) {
      LOCK();
      *local_28 = *local_28 + 1;
      UNLOCK();
    }
    QString::fromUtf8_helper((char *)local_20,0x53c93b);
    QString::append((QString *)local_20);
    if (*local_20[0] == 0) {
LAB_004a8080:
      QArrayData::deallocate((QArrayData *)local_20[0],2,4);
      iVar2 = *local_24;
    }
    else {
      if (*local_20[0] != -1) {
        LOCK();
        *local_20[0] = *local_20[0] + -1;
        UNLOCK();
        if (*local_20[0] == 0) goto LAB_004a8080;
      }
      iVar2 = *local_24;
    }
    if (1 < iVar2 + 1U) {
      LOCK();
      *local_24 = *local_24 + 1;
      UNLOCK();
    }
    local_20[0] = local_24;
    QString::append((QString *)&local_38);
    if (*local_24 == 0) {
LAB_004a8060:
      QArrayData::deallocate((QArrayData *)local_24,2,4);
    }
    else if (*local_24 != -1) {
      LOCK();
      *local_24 = *local_24 + -1;
      UNLOCK();
      if (*local_24 == 0) goto LAB_004a8060;
    }
    if (*local_28 == 0) {
LAB_004a8040:
      QArrayData::deallocate((QArrayData *)local_28,2,4);
    }
    else if (*local_28 != -1) {
      LOCK();
      *local_28 = *local_28 + -1;
      UNLOCK();
      if (*local_28 == 0) goto LAB_004a8040;
    }
    if (*local_2c == 0) {
LAB_004a8020:
      QArrayData::deallocate((QArrayData *)local_2c,2,4);
    }
    else if (*local_2c != -1) {
      LOCK();
      *local_2c = *local_2c + -1;
      UNLOCK();
      if (*local_2c == 0) goto LAB_004a8020;
    }
    if (*local_30 == 0) {
LAB_004a8000:
      QArrayData::deallocate((QArrayData *)local_30,2,4);
    }
    else if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a8000;
    }
    if (*local_34 == 0) {
LAB_004a7fe0:
      QArrayData::deallocate((QArrayData *)local_34,2,4);
    }
    else if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a7fe0;
    }
    QLabel::setText((QString *)local_20);
    if (*local_20[0] == 0) {
LAB_004a7fc0:
      QArrayData::deallocate((QArrayData *)local_20[0],2,4);
    }
    else if (*local_20[0] != -1) {
      LOCK();
      *local_20[0] = *local_20[0] + -1;
      UNLOCK();
      if (*local_20[0] == 0) goto LAB_004a7fc0;
    }
    if (*local_38 == 0) {
LAB_004a7fa1:
      QArrayData::deallocate((QArrayData *)local_38,2,4);
    }
    else if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_004a7fa1;
    }
    if (*local_3c == 0) {
LAB_004a7f83:
      QArrayData::deallocate((QArrayData *)local_3c,2,4);
    }
    else if (*local_3c != -1) {
      LOCK();
      *local_3c = *local_3c + -1;
      UNLOCK();
      if (*local_3c == 0) goto LAB_004a7f83;
    }
    if (*local_40 == 0) {
LAB_004a7f65:
      QArrayData::deallocate((QArrayData *)local_40,2,4);
    }
    else if (*local_40 != -1) {
      LOCK();
      *local_40 = *local_40 + -1;
      UNLOCK();
      if (*local_40 == 0) goto LAB_004a7f65;
    }
    if (*local_44 != 0) {
      if (*local_44 != -1) {
        LOCK();
        *local_44 = *local_44 + -1;
        UNLOCK();
        if (*local_44 == 0) goto LAB_004a7e52;
      }
      goto LAB_004a7eb5;
    }
LAB_004a7e52:
    QArrayData::deallocate((QArrayData *)local_44,2,4);
    iVar2 = *local_48;
  }
  if (iVar2 == 0) {
LAB_004a7e74:
    QArrayData::deallocate((QArrayData *)local_48,2,4);
    return;
  }
  if (iVar2 != -1) {
    LOCK();
    *local_48 = *local_48 + -1;
    UNLOCK();
    if (*local_48 == 0) goto LAB_004a7e74;
  }
  return;
}



/* 004a8300 FUN_004a8300 */

int ** __thiscall FUN_004a8300(void *this,QString *param_1)

{
  int iVar1;
  code *pcVar2;
  int *local_2c;
  int *local_28;
  int *local_24;
  int *local_20 [4];
  
  pcVar2 = tr_exref;
  QMetaObject::tr(&DAT_0052c254,"bin files (*.bin);;hex files(*.hex)",0);
  local_20[0] = (int *)QString::fromAscii_helper("",0);
  (*pcVar2)(&DAT_0052c254,"open file",0,0xffffffff);
  QFileDialog::getOpenFileName
            ((QWidget *)&local_2c,param_1,(QString *)&local_28,(QString *)local_20,
             (QString *)&local_24,0);
  if (*local_28 == 0) {
LAB_004a8480:
    QArrayData::deallocate((QArrayData *)local_28,2,4);
    iVar1 = *local_20[0];
    if (iVar1 != 0) goto LAB_004a83e1;
LAB_004a84a6:
    QArrayData::deallocate((QArrayData *)local_20[0],2,4);
    iVar1 = *local_24;
    if (iVar1 == 0) goto LAB_004a84cc;
LAB_004a8400:
    if (iVar1 != -1) {
      LOCK();
      *local_24 = *local_24 + -1;
      UNLOCK();
      if (*local_24 == 0) goto LAB_004a84cc;
    }
    if (local_2c[1] == 0) goto LAB_004a8443;
LAB_004a841c:
    *(int **)this = local_2c;
    iVar1 = *(int *)shared_null_exref;
    local_2c = (int *)shared_null_exref;
  }
  else {
    if (*local_28 != -1) {
      LOCK();
      *local_28 = *local_28 + -1;
      UNLOCK();
      if (*local_28 == 0) goto LAB_004a8480;
    }
    iVar1 = *local_20[0];
    if (iVar1 == 0) goto LAB_004a84a6;
LAB_004a83e1:
    if (iVar1 != -1) {
      LOCK();
      *local_20[0] = *local_20[0] + -1;
      UNLOCK();
      if (*local_20[0] == 0) goto LAB_004a84a6;
    }
    iVar1 = *local_24;
    if (iVar1 != 0) goto LAB_004a8400;
LAB_004a84cc:
    QArrayData::deallocate((QArrayData *)local_24,2,4);
    if (local_2c[1] != 0) goto LAB_004a841c;
LAB_004a8443:
    *(code **)this = shared_null_exref;
    iVar1 = *local_2c;
  }
  if (iVar1 == 0) {
LAB_004a8451:
    QArrayData::deallocate((QArrayData *)local_2c,2,4);
    return (int **)this;
  }
  if (iVar1 != -1) {
    LOCK();
    *local_2c = *local_2c + -1;
    UNLOCK();
    if (*local_2c == 0) goto LAB_004a8451;
  }
  return (int **)this;
}



/* 004aad70 FUN_004aad70 */

int ** __thiscall FUN_004aad70(void *this,undefined4 param_1,QString *param_2)

{
  int *piVar1;
  char cVar2;
  undefined4 local_18;
  QFile local_14 [8];
  
  *(code **)this = shared_null_exref;
  QFile::QFile(local_14);
  QFile::setFileName(param_2);
  cVar2 = QFile::open(1);
  if (cVar2 == '\0') {
    QByteArray::clear();
    goto LAB_004aadbb;
  }
  QIODevice::readAll();
                    /* WARNING: Load size is inaccurate */
  piVar1 = *this;
  *(undefined4 *)this = local_18;
  if (*piVar1 == 0) {
LAB_004aae10:
    QArrayData::deallocate((QArrayData *)piVar1,1,4);
    QFileDevice::close();
  }
  else {
    if (*piVar1 != -1) {
      LOCK();
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (*piVar1 == 0) goto LAB_004aae10;
    }
    QFileDevice::close();
  }
LAB_004aadbb:
  QFile::~QFile(local_14);
  return (int **)this;
}



/* 004a4800 FUN_004a4800 */

void __fastcall FUN_004a4800(void **param_1)

{
  void **ppvVar1;
  code *pcVar2;
  undefined4 *puVar3;
  Connection local_30 [4];
  code *local_2c;
  undefined4 local_28;
  code *local_24;
  undefined4 local_20;
  
  ppvVar1 = *(void ***)((int)param_1[8] + 4);
  local_28 = 0;
  local_2c = clicked_exref;
  local_24 = FUN_004aae50;
  local_20 = 0;
  puVar3 = (undefined4 *)operator_new(0x10);
  *puVar3 = 1;
  puVar3[2] = local_24;
  puVar3[1] = &LAB_004fee20;
  puVar3[3] = local_20;
  QObject::connectImpl
            ((QObject *)local_30,ppvVar1,(QObject *)&local_2c,param_1,(QSlotObjectBase *)&local_24,
             (ConnectionType)puVar3,(int *)0x0,(QMetaObject *)0x0);
  QMetaObject::Connection::~Connection(local_30);
  local_20 = *(undefined4 *)((int)param_1[8] + 0x14);
  puVar3 = (undefined4 *)operator_new(0x10);
  *puVar3 = 1;
  puVar3[2] = FUN_004a4630;
  pcVar2 = staticMetaObject_exref;
  puVar3[3] = 0;
  puVar3[1] = &LAB_004fee20;
  (*local_24)(local_30,local_20,&local_2c,param_1,&stack0xfffffffc,puVar3,0,0,pcVar2);
  QMetaObject::Connection::~Connection(local_30);
  local_20 = *(undefined4 *)((int)param_1[8] + 8);
  puVar3 = (undefined4 *)operator_new(0x10);
  *puVar3 = 1;
  puVar3[2] = FUN_004a64d0;
  pcVar2 = staticMetaObject_exref;
  puVar3[3] = 0;
  puVar3[1] = &LAB_004fee20;
  (*local_24)(local_30,local_20,&local_2c,param_1,&stack0xfffffffc,puVar3,0,0,pcVar2);
  QMetaObject::Connection::~Connection(local_30);
  return;
}



