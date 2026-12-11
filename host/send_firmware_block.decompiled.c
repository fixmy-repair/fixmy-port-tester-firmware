/* 004aa290 send_firmware_block */

void __thiscall send_firmware_block(QObject *param_1,int param_2)

{
  code *pcVar1;
  char *_Str;
  int iVar2;
  int **ppiVar3;
  undefined2 uVar4;
  undefined4 in_stack_ffffff7c;
  uint uVar5;
  undefined2 uVar7;
  QTextStream *pQVar6;
  uint *puStack_70;
  QTextStream *pQStack_6c;
  int *piStack_68;
  int *piStack_64;
  QString aQStack_60 [4];
  int *piStack_5c;
  int *piStack_58;
  int *piStack_54;
  int *piStack_50;
  int *piStack_4c;
  int *piStack_48;
  int *piStack_44;
  int *piStack_40;
  uint *puStack_3c;
  int *piStack_38;
  int *piStack_34;
  uint *puStack_30;
  undefined4 uStack_2c;
  undefined4 uStack_28;
  undefined4 uStack_24;
  char *pcStack_20;
  
  pcVar1 = shared_null_exref;
  uVar7 = (undefined2)((uint)in_stack_ffffff7c >> 0x10);
  puStack_70 = (uint *)shared_null_exref;
  if (param_2 == 0) {
    uVar7 = (undefined2)((uint)*(undefined4 *)(*(int *)(param_1 + 0x20) + 0x40) >> 0x10);
    QMetaObject::tr(&DAT_0052c254,&DAT_0053c9a8,0);
    QLabel::setText((QString *)&puStack_30);
    if (*puStack_30 == 0) {
LAB_004aaa20:
      QArrayData::deallocate((QArrayData *)puStack_30,2,4);
    }
    else if (*puStack_30 != 0xffffffff) {
      LOCK();
      *puStack_30 = *puStack_30 - 1;
      UNLOCK();
      if (*puStack_30 == 0) goto LAB_004aaa20;
    }
    QWidget::setEnabled(false);
    iVar2 = *(int *)(param_1 + 0x2c);
    if (iVar2 < 1) goto LAB_004aa4c3;
LAB_004aa2c0:
    if (iVar2 + -1 == param_2) {
      iVar2 = param_2 * 0x400;
      uVar5 = *(int *)(*(int *)(param_1 + 0x28) + 4) + param_2 * -0x400;
      QByteArray::resize(uVar5);
      QByteArray::mid((int)(param_1 + 0x28),iVar2);
      puStack_70 = puStack_3c;
      puStack_3c = (uint *)pcVar1;
      if (*(int *)pcVar1 == 0) {
LAB_004aa9e0:
        QArrayData::deallocate((QArrayData *)pcVar1,1,4);
      }
      else if (*(int *)pcVar1 != -1) {
        LOCK();
        *(int *)pcVar1 = *(int *)pcVar1 + -1;
        UNLOCK();
        if (*(int *)pcVar1 == 0) goto LAB_004aa9e0;
      }
      uVar5 = uVar5 & 0xffff;
    }
    else {
      QByteArray::resize(0x400);
      QByteArray::mid((int)(param_1 + 0x28),param_2 << 10);
      puStack_70 = puStack_30;
      puStack_30 = (uint *)pcVar1;
      if (*(int *)pcVar1 == 0) {
LAB_004aa3d0:
        QArrayData::deallocate((QArrayData *)pcVar1,1,4);
      }
      else if (*(int *)pcVar1 != -1) {
        LOCK();
        *(int *)pcVar1 = *(int *)pcVar1 + -1;
        UNLOCK();
        if (*(int *)pcVar1 == 0) goto LAB_004aa3d0;
      }
      uVar5 = 0x400;
    }
    puStack_30 = puStack_70;
    if (1 < *puStack_70 + 1) {
      LOCK();
      *puStack_70 = *puStack_70 + 1;
      UNLOCK();
    }
    FUN_004a20c0(uVar5,param_1[0x30],3,(char)param_2,&puStack_30);
    if (*puStack_30 == 0) {
LAB_004aa414:
      QArrayData::deallocate((QArrayData *)puStack_30,1,4);
    }
    else if (*puStack_30 != 0xffffffff) {
      LOCK();
      *puStack_30 = *puStack_30 - 1;
      UNLOCK();
      if (*puStack_30 == 0) goto LAB_004aa414;
    }
    QProgressBar::setValue(param_2);
  }
  else {
    iVar2 = *(int *)(param_1 + 0x2c);
    if (param_2 < iVar2) goto LAB_004aa2c0;
LAB_004aa4c3:
    QProgressBar::setValue(iVar2);
    QMetaObject::tr(&DAT_0052c254,&DAT_0053c9f4,0);
    QLabel::setText((QString *)&puStack_30);
    if (*puStack_30 == 0) {
LAB_004aaa00:
      QArrayData::deallocate((QArrayData *)puStack_30,2,4);
    }
    else if (*puStack_30 != 0xffffffff) {
      LOCK();
      *puStack_30 = *puStack_30 - 1;
      UNLOCK();
      if (*puStack_30 == 0) goto LAB_004aaa00;
    }
    puStack_30 = (uint *)0x2;
    uStack_2c = 0;
    uStack_28 = 0;
    uStack_24 = 0;
    pcStack_20 = "default";
    QMessageLogger::info();
    uVar4 = 0x53;
    piStack_68 = (int *)QString::fromAscii_helper("%1|[INFO] [%2] [%3:%4:%5]:",0x1a);
    QString::arg(&piStack_68,1,0,0,10,CONCAT22(uVar7,0x20));
    QDateTime::currentDateTime();
    piStack_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
    QDateTime::toString(aQStack_60);
    ppiVar3 = &piStack_58;
    QString::arg(&piStack_64,ppiVar3,0,CONCAT22(uVar4,0x20));
    uVar7 = (undefined2)((uint)ppiVar3 >> 0x10);
    piStack_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
    ppiVar3 = &piStack_50;
    QString::arg(&piStack_54,ppiVar3,0,CONCAT22(uVar7,0x20));
    uVar7 = (undefined2)((uint)ppiVar3 >> 0x10);
    piStack_48 = (int *)QString::fromAscii_helper("DeviceSendUpdateDataSlots",0x19);
    QString::arg(&piStack_4c,&piStack_48,0,CONCAT22(uVar7,0x20));
    QString::arg(&piStack_44,300,0,0,10,0x20);
    iVar2 = 0;
    if (piStack_40 != (int *)shared_null_exref) {
      iVar2 = (int)piStack_40 + piStack_40[3];
    }
    QString::toLocal8Bit_helper((QChar *)&puStack_3c,iVar2);
    pQVar6 = pQStack_6c;
    _Str = (char *)((int)puStack_3c + puStack_3c[3]);
    if (_Str != (char *)0x0) {
      strlen(_Str);
    }
    QString::fromUtf8_helper((char *)&piStack_38,(int)_Str);
    QTextStream::operator<<(pQVar6,(QString *)&piStack_38);
    if (*piStack_38 == 0) {
LAB_004aaa40:
      QArrayData::deallocate((QArrayData *)piStack_38,2,4);
    }
    else if (*piStack_38 != -1) {
      LOCK();
      *piStack_38 = *piStack_38 + -1;
      UNLOCK();
      if (*piStack_38 == 0) goto LAB_004aaa40;
    }
    if (pQStack_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(pQStack_6c,' ');
    }
    pQVar6 = pQStack_6c;
    QString::fromUtf8_helper((char *)&piStack_34,0x53ca01);
    QTextStream::operator<<(pQVar6,(QString *)&piStack_34);
    if (*piStack_34 == 0) {
LAB_004aabc0:
      QArrayData::deallocate((QArrayData *)piStack_34,2,4);
    }
    else if (*piStack_34 != -1) {
      LOCK();
      *piStack_34 = *piStack_34 + -1;
      UNLOCK();
      if (*piStack_34 == 0) goto LAB_004aabc0;
    }
    if (pQStack_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(pQStack_6c,' ');
    }
    if (*puStack_3c == 0) {
LAB_004aaba0:
      QArrayData::deallocate((QArrayData *)puStack_3c,1,4);
    }
    else if (*puStack_3c != 0xffffffff) {
      LOCK();
      *puStack_3c = *puStack_3c - 1;
      UNLOCK();
      if (*puStack_3c == 0) goto LAB_004aaba0;
    }
    if (*piStack_40 == 0) {
LAB_004aab80:
      QArrayData::deallocate((QArrayData *)piStack_40,2,4);
    }
    else if (*piStack_40 != -1) {
      LOCK();
      *piStack_40 = *piStack_40 + -1;
      UNLOCK();
      if (*piStack_40 == 0) goto LAB_004aab80;
    }
    if (*piStack_44 == 0) {
LAB_004aab60:
      QArrayData::deallocate((QArrayData *)piStack_44,2,4);
    }
    else if (*piStack_44 != -1) {
      LOCK();
      *piStack_44 = *piStack_44 + -1;
      UNLOCK();
      if (*piStack_44 == 0) goto LAB_004aab60;
    }
    if (*piStack_48 == 0) {
LAB_004aab40:
      QArrayData::deallocate((QArrayData *)piStack_48,2,4);
    }
    else if (*piStack_48 != -1) {
      LOCK();
      *piStack_48 = *piStack_48 + -1;
      UNLOCK();
      if (*piStack_48 == 0) goto LAB_004aab40;
    }
    if (*piStack_4c == 0) {
LAB_004aab20:
      QArrayData::deallocate((QArrayData *)piStack_4c,2,4);
    }
    else if (*piStack_4c != -1) {
      LOCK();
      *piStack_4c = *piStack_4c + -1;
      UNLOCK();
      if (*piStack_4c == 0) goto LAB_004aab20;
    }
    if (*piStack_50 == 0) {
LAB_004aaac0:
      QArrayData::deallocate((QArrayData *)piStack_50,2,4);
    }
    else if (*piStack_50 != -1) {
      LOCK();
      *piStack_50 = *piStack_50 + -1;
      UNLOCK();
      if (*piStack_50 == 0) goto LAB_004aaac0;
    }
    if (*piStack_54 == 0) {
LAB_004aaaa0:
      QArrayData::deallocate((QArrayData *)piStack_54,2,4);
    }
    else if (*piStack_54 != -1) {
      LOCK();
      *piStack_54 = *piStack_54 + -1;
      UNLOCK();
      if (*piStack_54 == 0) goto LAB_004aaaa0;
    }
    if (*piStack_58 == 0) {
LAB_004aaa80:
      QArrayData::deallocate((QArrayData *)piStack_58,2,4);
    }
    else if (*piStack_58 != -1) {
      LOCK();
      *piStack_58 = *piStack_58 + -1;
      UNLOCK();
      if (*piStack_58 == 0) goto LAB_004aaa80;
    }
    if (*piStack_5c == 0) {
LAB_004aaa60:
      QArrayData::deallocate((QArrayData *)piStack_5c,2,4);
    }
    else if (*piStack_5c != -1) {
      LOCK();
      *piStack_5c = *piStack_5c + -1;
      UNLOCK();
      if (*piStack_5c == 0) goto LAB_004aaa60;
    }
    QDateTime::~QDateTime((QDateTime *)aQStack_60);
    if (*piStack_64 == 0) {
LAB_004aab00:
      QArrayData::deallocate((QArrayData *)piStack_64,2,4);
    }
    else if (*piStack_64 != -1) {
      LOCK();
      *piStack_64 = *piStack_64 + -1;
      UNLOCK();
      if (*piStack_64 == 0) goto LAB_004aab00;
    }
    if (*piStack_68 == 0) {
LAB_004aaae0:
      QArrayData::deallocate((QArrayData *)piStack_68,2,4);
    }
    else if (*piStack_68 != -1) {
      LOCK();
      *piStack_68 = *piStack_68 + -1;
      UNLOCK();
      if (*piStack_68 == 0) goto LAB_004aaae0;
    }
    QDebug::~QDebug((QDebug *)&pQStack_6c);
    QLineEdit::clear();
    QWidget::setEnabled(true);
    FUN_004a82a0();
    FUN_004ba670(param_1);
  }
  if (*puStack_70 != 0) {
    if (*puStack_70 != 0xffffffff) {
      LOCK();
      *puStack_70 = *puStack_70 - 1;
      UNLOCK();
      if (*puStack_70 == 0) goto LAB_004aa3f1;
    }
    return;
  }
LAB_004aa3f1:
  QArrayData::deallocate((QArrayData *)puStack_70,1,4);
  return;
}

