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



/* 004a20c0 FUN_004a20c0 */

void FUN_004a20c0(uint param_1,undefined param_2,undefined param_3,undefined param_4,uint **param_5)

{
  int iVar1;
  code *pcVar2;
  int *piVar3;
  undefined4 *puVar4;
  int *local_20 [4];
  
  pcVar2 = shared_null_exref;
  puVar4 = FUN_004a02b0();
  FUN_004a0480(local_20,puVar4,0xda,param_1 & 0xffff,param_2,param_3,param_4,0,param_5);
  piVar3 = local_20[0];
  local_20[0] = (int *)pcVar2;
  if (*(int *)pcVar2 == 0) {
LAB_004a21b0:
    QArrayData::deallocate((QArrayData *)pcVar2,1,4);
    iVar1 = *piVar3;
  }
  else {
    if (*(int *)pcVar2 != -1) {
      LOCK();
      *(int *)pcVar2 = *(int *)pcVar2 + -1;
      UNLOCK();
      if (*(int *)pcVar2 == 0) goto LAB_004a21b0;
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
LAB_004a2213:
    QArrayData::deallocate((QArrayData *)local_20[0],1,4);
  }
  else if (*local_20[0] != -1) {
    LOCK();
    *local_20[0] = *local_20[0] + -1;
    UNLOCK();
    if (*local_20[0] == 0) goto LAB_004a2213;
  }
  if (*piVar3 == 0) {
LAB_004a21f0:
    QArrayData::deallocate((QArrayData *)piVar3,1,4);
    return;
  }
  if (*piVar3 != -1) {
    LOCK();
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (*piVar3 == 0) goto LAB_004a21f0;
  }
  return;
}



/* 004a5ba0 FUN_004a5ba0 */

void __fastcall FUN_004a5ba0(int param_1)

{
  char cVar1;
  QTextStream QVar2;
  uint uVar3;
  QTextStream *pQVar4;
  int *this;
  uint uVar5;
  int iVar6;
  char *_Str;
  int **ppiVar7;
  undefined2 uVar8;
  QTextStream *local_70;
  int *local_6c;
  int *local_68;
  QString local_64 [4];
  int *local_60;
  int *local_5c;
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  
  uVar3 = *(uint *)(*(int *)(param_1 + 0x28) + 4);
  if (uVar3 == 0) {
    return;
  }
  uVar5 = uVar3 + 0x3ff;
  if (-1 < (int)uVar3) {
    uVar5 = uVar3;
  }
  *(uint *)(param_1 + 0x2c) = (((int)uVar5 >> 10) + 1) - (uint)((uVar3 & 0x3ff) == 0);
  FUN_004a23e0(*(undefined *)(param_1 + 0x30),uVar3);
  local_30 = 2;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = "default";
  QMessageLogger::debug();
  this = local_38;
  QString::fromUtf8_helper((char *)&local_34,0x53c825);
  QTextStream::operator<<((QTextStream *)this,(QString *)&local_34);
  if (*local_34 == 0) {
LAB_004a61a0:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
    cVar1 = *(char *)(local_38 + 5);
  }
  else {
    if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a61a0;
    }
    cVar1 = *(char *)(local_38 + 5);
  }
  if (cVar1 != '\0') {
    QTextStream::operator<<((QTextStream *)local_38,' ');
  }
  QTextStream::operator<<((QTextStream *)local_38,uVar3);
  if (*(char *)(local_38 + 5) != '\0') {
    QTextStream::operator<<((QTextStream *)local_38,' ');
  }
  QDebug::~QDebug((QDebug *)&local_38);
  QProgressBar::setMaximum(*(int *)(param_1 + 0x2c));
  QProgressBar::setValue(0);
  local_30 = 2;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = "default";
  QMessageLogger::info();
  uVar8 = 0x53;
  local_6c = (int *)QString::fromAscii_helper("%1|[INFO] [%2] [%3:%4:%5]:",0x1a);
  QString::arg(&local_6c,1,0,0,10,arg_exref);
  QDateTime::currentDateTime();
  local_60 = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
  QDateTime::toString(local_64);
  ppiVar7 = &local_5c;
  QString::arg(&local_68,ppiVar7,0,CONCAT22(uVar8,0x20));
  uVar8 = (undefined2)((uint)ppiVar7 >> 0x10);
  local_54 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
  ppiVar7 = &local_54;
  QString::arg(&local_58,ppiVar7,0,CONCAT22(uVar8,0x20));
  uVar8 = (undefined2)((uint)ppiVar7 >> 0x10);
  local_4c = (int *)QString::fromAscii_helper("SendFileSize",0xc);
  QString::arg(&local_50,&local_4c,0,CONCAT22(uVar8,0x20));
  QString::arg(&local_48,0x5b,0,0,10,0x20);
  iVar6 = 0;
  if (local_44 != (int *)shared_null_exref) {
    iVar6 = (int)local_44 + local_44[3];
  }
  QString::toLocal8Bit_helper((QChar *)&local_40,iVar6);
  pQVar4 = local_70;
  _Str = (char *)((int)local_40 + local_40[3]);
  if (_Str != (char *)0x0) {
    strlen(_Str);
  }
  QString::fromUtf8_helper((char *)&local_3c,(int)_Str);
  QTextStream::operator<<(pQVar4,(QString *)&local_3c);
  if (*local_3c == 0) {
LAB_004a6220:
    QArrayData::deallocate((QArrayData *)local_3c,2,4);
    QVar2 = local_70[0x14];
  }
  else {
    if (*local_3c != -1) {
      LOCK();
      *local_3c = *local_3c + -1;
      UNLOCK();
      if (*local_3c == 0) goto LAB_004a6220;
    }
    QVar2 = local_70[0x14];
  }
  if (QVar2 != (QTextStream)0x0) {
    QTextStream::operator<<(local_70,' ');
  }
  pQVar4 = local_70;
  QString::fromUtf8_helper((char *)&local_38,0x53c84e);
  QTextStream::operator<<(pQVar4,(QString *)&local_38);
  if (*local_38 == 0) {
LAB_004a61e0:
    QArrayData::deallocate((QArrayData *)local_38,2,4);
    QVar2 = local_70[0x14];
  }
  else {
    if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_004a61e0;
    }
    QVar2 = local_70[0x14];
  }
  if (QVar2 != (QTextStream)0x0) {
    QTextStream::operator<<(local_70,' ');
  }
  QTextStream::operator<<(local_70,(uint)*(byte *)(param_1 + 0x30));
  if (local_70[0x14] != (QTextStream)0x0) {
    QTextStream::operator<<(local_70,' ');
  }
  pQVar4 = local_70;
  QString::fromUtf8_helper((char *)&local_34,0x53c863);
  QTextStream::operator<<(pQVar4,(QString *)&local_34);
  if (*local_34 == 0) {
LAB_004a63c0:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
    QVar2 = local_70[0x14];
  }
  else {
    if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a63c0;
    }
    QVar2 = local_70[0x14];
  }
  if (QVar2 != (QTextStream)0x0) {
    QTextStream::operator<<(local_70,' ');
  }
  QTextStream::operator<<(local_70,uVar3);
  if (local_70[0x14] != (QTextStream)0x0) {
    QTextStream::operator<<(local_70,' ');
  }
  if (*local_40 == 0) {
LAB_004a63a0:
    QArrayData::deallocate((QArrayData *)local_40,1,4);
  }
  else if (*local_40 != -1) {
    LOCK();
    *local_40 = *local_40 + -1;
    UNLOCK();
    if (*local_40 == 0) goto LAB_004a63a0;
  }
  if (*local_44 == 0) {
LAB_004a6380:
    QArrayData::deallocate((QArrayData *)local_44,2,4);
  }
  else if (*local_44 != -1) {
    LOCK();
    *local_44 = *local_44 + -1;
    UNLOCK();
    if (*local_44 == 0) goto LAB_004a6380;
  }
  if (*local_48 == 0) {
LAB_004a6360:
    QArrayData::deallocate((QArrayData *)local_48,2,4);
  }
  else if (*local_48 != -1) {
    LOCK();
    *local_48 = *local_48 + -1;
    UNLOCK();
    if (*local_48 == 0) goto LAB_004a6360;
  }
  if (*local_4c == 0) {
LAB_004a6340:
    QArrayData::deallocate((QArrayData *)local_4c,2,4);
  }
  else if (*local_4c != -1) {
    LOCK();
    *local_4c = *local_4c + -1;
    UNLOCK();
    if (*local_4c == 0) goto LAB_004a6340;
  }
  if (*local_50 == 0) {
LAB_004a6320:
    QArrayData::deallocate((QArrayData *)local_50,2,4);
  }
  else if (*local_50 != -1) {
    LOCK();
    *local_50 = *local_50 + -1;
    UNLOCK();
    if (*local_50 == 0) goto LAB_004a6320;
  }
  if (*local_54 == 0) {
LAB_004a6300:
    QArrayData::deallocate((QArrayData *)local_54,2,4);
  }
  else if (*local_54 != -1) {
    LOCK();
    *local_54 = *local_54 + -1;
    UNLOCK();
    if (*local_54 == 0) goto LAB_004a6300;
  }
  if (*local_58 == 0) {
LAB_004a62e0:
    QArrayData::deallocate((QArrayData *)local_58,2,4);
  }
  else if (*local_58 != -1) {
    LOCK();
    *local_58 = *local_58 + -1;
    UNLOCK();
    if (*local_58 == 0) goto LAB_004a62e0;
  }
  if (*local_5c == 0) {
LAB_004a62c0:
    QArrayData::deallocate((QArrayData *)local_5c,2,4);
  }
  else if (*local_5c != -1) {
    LOCK();
    *local_5c = *local_5c + -1;
    UNLOCK();
    if (*local_5c == 0) goto LAB_004a62c0;
  }
  if (*local_60 == 0) {
LAB_004a62a0:
    QArrayData::deallocate((QArrayData *)local_60,2,4);
  }
  else if (*local_60 != -1) {
    LOCK();
    *local_60 = *local_60 + -1;
    UNLOCK();
    if (*local_60 == 0) goto LAB_004a62a0;
  }
  QDateTime::~QDateTime((QDateTime *)local_64);
  if (*local_68 == 0) {
LAB_004a6280:
    QArrayData::deallocate((QArrayData *)local_68,2,4);
  }
  else if (*local_68 != -1) {
    LOCK();
    *local_68 = *local_68 + -1;
    UNLOCK();
    if (*local_68 == 0) goto LAB_004a6280;
  }
  if (*local_6c != 0) {
    if (*local_6c == -1) goto LAB_004a6187;
    LOCK();
    *local_6c = *local_6c + -1;
    UNLOCK();
    if (*local_6c != 0) goto LAB_004a6187;
  }
  QArrayData::deallocate((QArrayData *)local_6c,2,4);
LAB_004a6187:
  QDebug::~QDebug((QDebug *)&local_70);
  return;
}



/* 004a64d0 FUN_004a64d0 */

void __fastcall FUN_004a64d0(int param_1)

{
  char cVar1;
  QTextStream *pQVar2;
  int *this;
  int iVar3;
  char *pcVar4;
  int **ppiVar5;
  undefined4 uVar6;
  undefined2 uVar8;
  undefined4 uVar7;
  int **ppiVar9;
  undefined4 in_stack_ffffff60;
  undefined2 uVar11;
  int **ppiVar10;
  QFileInfo local_74 [4];
  int *local_70;
  QTextStream *local_6c;
  int *local_68;
  int *local_64;
  QString local_60 [4];
  int *local_5c;
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int *local_48;
  int *local_44;
  int *local_40;
  int *local_3c;
  int *local_38;
  int *local_34;
  int *local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  
  uVar11 = (undefined2)((uint)in_stack_ffffff60 >> 0x10);
  QLabel::clear();
  if (*(int *)(*(int *)(param_1 + 0x28) + 4) == 0) {
    QMetaObject::tr(&DAT_0052c254,&DAT_0053c874,0);
    QLabel::setText((QString *)&local_30);
LAB_004a6d65:
    iVar3 = *local_30;
  }
  else {
    if (*(char *)(param_1 + 0x31) != '\0') {
      QMetaObject::tr(&DAT_0052c254,&DAT_0053c88a,0);
      QLabel::setText((QString *)&local_30);
      goto LAB_004a6d65;
    }
    QLabel::text();
    iVar3 = local_30[1];
    if (*local_30 == 0) {
LAB_004a6c90:
      QArrayData::deallocate((QArrayData *)local_30,2,4);
    }
    else if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a6c90;
    }
    if (iVar3 != 0) {
      QLineEdit::text();
      QFileInfo::QFileInfo(local_74,(QString *)&local_30);
      if (*local_30 == 0) {
LAB_004a72b4:
        QArrayData::deallocate((QArrayData *)local_30,2,4);
      }
      else if (*local_30 != -1) {
        LOCK();
        *local_30 = *local_30 + -1;
        UNLOCK();
        if (*local_30 == 0) goto LAB_004a72b4;
      }
      QFileInfo::fileName();
      local_30 = (int *)0x2;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = "default";
      QMessageLogger::debug();
      this = local_34;
      QString::fromUtf8_helper((char *)&local_44,0x53c8b6);
      QTextStream::operator<<((QTextStream *)this,(QString *)&local_44);
      if (*local_44 == 0) {
LAB_004a72d2:
        QArrayData::deallocate((QArrayData *)local_44,2,4);
        cVar1 = *(char *)(local_34 + 5);
      }
      else {
        if (*local_44 != -1) {
          LOCK();
          *local_44 = *local_44 + -1;
          UNLOCK();
          if (*local_44 == 0) goto LAB_004a72d2;
        }
        cVar1 = *(char *)(local_34 + 5);
      }
      if (cVar1 != '\0') {
        QTextStream::operator<<((QTextStream *)local_34,' ');
      }
      QDebug::putString((QChar *)((int)local_70 + local_70[3]),local_70[1]);
      if (*(char *)(local_34 + 5) != '\0') {
        QTextStream::operator<<((QTextStream *)local_34,' ');
      }
      QDebug::~QDebug((QDebug *)&local_34);
      QLabel::text();
      iVar3 = QString::indexOf((QString *)&local_30,0,0);
      if (*local_30 == 0) {
LAB_004a7310:
        QArrayData::deallocate((QArrayData *)local_30,2,4);
      }
      else if (*local_30 != -1) {
        LOCK();
        *local_30 = *local_30 + -1;
        UNLOCK();
        if (*local_30 == 0) goto LAB_004a7310;
      }
      if (iVar3 == -1) {
        QMetaObject::tr(&DAT_0052c254,&DAT_0053c8c4,0);
        QLabel::setText((QString *)&local_30);
        if (*local_30 == 0) {
LAB_004a7562:
          QArrayData::deallocate((QArrayData *)local_30,2,4);
        }
        else if (*local_30 != -1) {
          LOCK();
          *local_30 = *local_30 + -1;
          UNLOCK();
          if (*local_30 == 0) goto LAB_004a7562;
        }
LAB_004a6c5f:
        iVar3 = *local_70;
      }
      else {
        QLabel::text();
        iVar3 = QString::compare_helper
                          ((QChar *)((int)local_30 + local_30[3]),local_30[1],"Tail",-1,1);
        if (*local_30 == 0) {
LAB_004a6dd2:
          QArrayData::deallocate((QArrayData *)local_30,2,4);
        }
        else if (*local_30 != -1) {
          LOCK();
          *local_30 = *local_30 + -1;
          UNLOCK();
          if (*local_30 == 0) goto LAB_004a6dd2;
        }
        if (iVar3 == 0) {
          QLabel::clear();
          iVar3 = *(int *)(param_1 + 0x1c);
          if ((*(int *)(iVar3 + 4) != 1) ||
             (*(short *)(iVar3 + *(int *)(iVar3 + 0xc)) !=
              (short)*(char *)(*(int *)(param_1 + 0x28) + 0x300 +
                              *(int *)(*(int *)(param_1 + 0x28) + 0xc)))) {
            local_30 = (int *)0x2;
            local_2c = 0;
            local_28 = 0;
            local_24 = 0;
            local_20 = "default";
            QMessageLogger::info();
            uVar8 = 0x53;
            local_68 = (int *)QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
            QString::arg(&local_68,1,0,0,arg_exref,CONCAT22(uVar11,0x20));
            QDateTime::currentDateTime();
            local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
            ppiVar9 = &local_5c;
            ppiVar5 = &local_58;
            QDateTime::toString(local_60);
            uVar7 = CONCAT22(uVar8,0x20);
            uVar6 = 0;
            QString::arg(&local_64,ppiVar5,0,uVar7);
            uVar11 = (undefined2)((uint)ppiVar5 >> 0x10);
            local_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
            ppiVar5 = &local_50;
            ppiVar10 = &local_4c;
            QString::arg(&local_54,ppiVar5,0,CONCAT22(uVar11,0x20),uVar6,uVar7,ppiVar5,ppiVar9);
            uVar11 = (undefined2)((uint)ppiVar5 >> 0x10);
            local_48 = (int *)QString::fromAscii_helper("ReadyToUpdateSlots",0x12);
            QString::arg(ppiVar10,&local_48,0,CONCAT22(uVar11,0x20));
            QString::arg(&local_44,0xed,0,0,10,0x20);
            iVar3 = 0;
            if (local_38 != (int *)shared_null_exref) {
              iVar3 = (int)local_38 + local_38[3];
            }
            QString::toLocal8Bit_helper((QChar *)&local_34,iVar3);
            pQVar2 = local_6c;
            pcVar4 = (char *)((int)local_34 + local_34[3]);
            if (pcVar4 != (char *)0x0) {
              strlen(pcVar4);
            }
            QString::fromUtf8_helper((char *)&local_40,(int)pcVar4);
            QTextStream::operator<<(pQVar2,(QString *)&local_40);
            if (*local_40 == 0) {
LAB_004a7450:
              QArrayData::deallocate((QArrayData *)local_40,2,4);
            }
            else if (*local_40 != -1) {
              LOCK();
              *local_40 = *local_40 + -1;
              UNLOCK();
              if (*local_40 == 0) goto LAB_004a7450;
            }
            if (local_6c[0x14] != (QTextStream)0x0) {
              QTextStream::operator<<(local_6c,' ');
            }
            pQVar2 = local_6c;
            QString::fromUtf8_helper((char *)&local_3c,0x53c8eb);
            QTextStream::operator<<(pQVar2,(QString *)&local_3c);
            if (*local_3c == 0) {
LAB_004a7430:
              QArrayData::deallocate((QArrayData *)local_3c,2,4);
            }
            else if (*local_3c != -1) {
              LOCK();
              *local_3c = *local_3c + -1;
              UNLOCK();
              if (*local_3c == 0) goto LAB_004a7430;
            }
            if (local_6c[0x14] != (QTextStream)0x0) {
              QTextStream::operator<<(local_6c,' ');
            }
            QTextStream::operator<<
                      (local_6c,*(char *)(*(int *)(param_1 + 0x28) + 0x300 +
                                         *(int *)(*(int *)(param_1 + 0x28) + 0xc)));
            if (local_6c[0x14] != (QTextStream)0x0) {
              QTextStream::operator<<(local_6c,' ');
            }
            if (*local_34 == 0) {
LAB_004a74d0:
              QArrayData::deallocate((QArrayData *)local_34,1,4);
            }
            else if (*local_34 != -1) {
              LOCK();
              *local_34 = *local_34 + -1;
              UNLOCK();
              if (*local_34 == 0) goto LAB_004a74d0;
            }
            if (*local_38 == 0) {
LAB_004a74b0:
              QArrayData::deallocate((QArrayData *)local_38,2,4);
            }
            else if (*local_38 != -1) {
              LOCK();
              *local_38 = *local_38 + -1;
              UNLOCK();
              if (*local_38 == 0) goto LAB_004a74b0;
            }
            if (*local_44 == 0) {
LAB_004a7490:
              QArrayData::deallocate((QArrayData *)local_44,2,4);
            }
            else if (*local_44 != -1) {
              LOCK();
              *local_44 = *local_44 + -1;
              UNLOCK();
              if (*local_44 == 0) goto LAB_004a7490;
            }
            if (*local_48 == 0) {
LAB_004a7470:
              QArrayData::deallocate((QArrayData *)local_48,2,4);
            }
            else if (*local_48 != -1) {
              LOCK();
              *local_48 = *local_48 + -1;
              UNLOCK();
              if (*local_48 == 0) goto LAB_004a7470;
            }
            if (*local_4c == 0) {
LAB_004a7410:
              QArrayData::deallocate((QArrayData *)local_4c,2,4);
            }
            else if (*local_4c != -1) {
              LOCK();
              *local_4c = *local_4c + -1;
              UNLOCK();
              if (*local_4c == 0) goto LAB_004a7410;
            }
            if (*local_50 == 0) {
LAB_004a73f0:
              QArrayData::deallocate((QArrayData *)local_50,2,4);
            }
            else if (*local_50 != -1) {
              LOCK();
              *local_50 = *local_50 + -1;
              UNLOCK();
              if (*local_50 == 0) goto LAB_004a73f0;
            }
            if (*local_54 == 0) {
LAB_004a73d0:
              QArrayData::deallocate((QArrayData *)local_54,2,4);
            }
            else if (*local_54 != -1) {
              LOCK();
              *local_54 = *local_54 + -1;
              UNLOCK();
              if (*local_54 == 0) goto LAB_004a73d0;
            }
            if (*local_58 == 0) {
LAB_004a73b0:
              QArrayData::deallocate((QArrayData *)local_58,2,4);
            }
            else if (*local_58 != -1) {
              LOCK();
              *local_58 = *local_58 + -1;
              UNLOCK();
              if (*local_58 == 0) goto LAB_004a73b0;
            }
            if (*local_5c == 0) {
LAB_004a7390:
              QArrayData::deallocate((QArrayData *)local_5c,2,4);
            }
            else if (*local_5c != -1) {
              LOCK();
              *local_5c = *local_5c + -1;
              UNLOCK();
              if (*local_5c == 0) goto LAB_004a7390;
            }
            QDateTime::~QDateTime((QDateTime *)local_60);
            if (*local_64 == 0) {
LAB_004a7370:
              QArrayData::deallocate((QArrayData *)local_64,2,4);
            }
            else if (*local_64 != -1) {
              LOCK();
              *local_64 = *local_64 + -1;
              UNLOCK();
              if (*local_64 == 0) goto LAB_004a7370;
            }
            if (*local_68 == 0) {
LAB_004a7350:
              QArrayData::deallocate((QArrayData *)local_68,2,4);
            }
            else if (*local_68 != -1) {
              LOCK();
              *local_68 = *local_68 + -1;
              UNLOCK();
              if (*local_68 == 0) goto LAB_004a7350;
            }
            QDebug::~QDebug((QDebug *)&local_6c);
            QLineEdit::clear();
            QMetaObject::tr(&DAT_0052c254,&DAT_0053c907,0);
            QLabel::setText((QString *)&local_30);
            if (*local_30 == 0) {
LAB_004a7330:
              QArrayData::deallocate((QArrayData *)local_30,2,4);
            }
            else if (*local_30 != -1) {
              LOCK();
              *local_30 = *local_30 + -1;
              UNLOCK();
              if (*local_30 == 0) goto LAB_004a7330;
            }
            QByteArray::clear();
            goto LAB_004a6c5f;
          }
        }
        local_30 = (int *)0x2;
        local_2c = 0;
        local_28 = 0;
        local_24 = 0;
        local_20 = "default";
        QMessageLogger::info();
        uVar8 = 0x53;
        local_68 = (int *)QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
        QString::arg(&local_68,5,0,0,arg_exref,CONCAT22(uVar11,0x20));
        QDateTime::currentDateTime();
        local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
        ppiVar9 = &local_5c;
        ppiVar5 = &local_58;
        QDateTime::toString(local_60);
        uVar7 = CONCAT22(uVar8,0x20);
        uVar6 = 0;
        QString::arg(&local_64,ppiVar5,0,uVar7);
        uVar11 = (undefined2)((uint)ppiVar5 >> 0x10);
        local_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
        ppiVar5 = &local_50;
        ppiVar10 = &local_4c;
        QString::arg(&local_54,ppiVar5,0,CONCAT22(uVar11,0x20),uVar6,uVar7,ppiVar5,ppiVar9);
        uVar11 = (undefined2)((uint)ppiVar5 >> 0x10);
        local_48 = (int *)QString::fromAscii_helper("ReadyToUpdateSlots",0x12);
        QString::arg(ppiVar10,&local_48,0,CONCAT22(uVar11,0x20));
        QString::arg(&local_44,0xf4,0,0,10,0x20);
        iVar3 = 0;
        if (local_40 != (int *)shared_null_exref) {
          iVar3 = (int)local_40 + local_40[3];
        }
        QString::toLocal8Bit_helper((QChar *)&local_3c,iVar3);
        pQVar2 = local_6c;
        pcVar4 = (char *)((int)local_3c + local_3c[3]);
        if (pcVar4 != (char *)0x0) {
          strlen(pcVar4);
        }
        ppiVar9 = &local_38;
        QString::fromUtf8_helper((char *)ppiVar9,(int)pcVar4);
        QTextStream::operator<<(pQVar2,(QString *)ppiVar9);
        if (*local_38 == 0) {
LAB_004a7580:
          QArrayData::deallocate((QArrayData *)local_38,2,4);
        }
        else if (*local_38 != -1) {
          LOCK();
          *local_38 = *local_38 + -1;
          UNLOCK();
          if (*local_38 == 0) goto LAB_004a7580;
        }
        if (local_6c[0x14] != (QTextStream)0x0) {
          QTextStream::operator<<(local_6c,' ');
        }
        pQVar2 = local_6c;
        QString::fromUtf8_helper((char *)&local_34,0x53c91d);
        QTextStream::operator<<(pQVar2,(QString *)&local_34);
        if (*local_34 == 0) {
LAB_004a7660:
          QArrayData::deallocate((QArrayData *)local_34,2,4);
        }
        else if (*local_34 != -1) {
          LOCK();
          *local_34 = *local_34 + -1;
          UNLOCK();
          if (*local_34 == 0) goto LAB_004a7660;
        }
        if (local_6c[0x14] != (QTextStream)0x0) {
          QTextStream::operator<<(local_6c,' ');
        }
        QTextStream::operator<<(local_6c,*(int *)(*(int *)(param_1 + 0x28) + 4));
        if (local_6c[0x14] != (QTextStream)0x0) {
          QTextStream::operator<<(local_6c,' ');
        }
        if (*local_3c == 0) {
LAB_004a7640:
          QArrayData::deallocate((QArrayData *)local_3c,1,4);
        }
        else if (*local_3c != -1) {
          LOCK();
          *local_3c = *local_3c + -1;
          UNLOCK();
          if (*local_3c == 0) goto LAB_004a7640;
        }
        if (*local_40 == 0) {
LAB_004a7620:
          QArrayData::deallocate((QArrayData *)local_40,2,4);
        }
        else if (*local_40 != -1) {
          LOCK();
          *local_40 = *local_40 + -1;
          UNLOCK();
          if (*local_40 == 0) goto LAB_004a7620;
        }
        if (*local_44 == 0) {
LAB_004a7600:
          QArrayData::deallocate((QArrayData *)local_44,2,4);
        }
        else if (*local_44 != -1) {
          LOCK();
          *local_44 = *local_44 + -1;
          UNLOCK();
          if (*local_44 == 0) goto LAB_004a7600;
        }
        if (*local_48 == 0) {
LAB_004a75e0:
          QArrayData::deallocate((QArrayData *)local_48,2,4);
        }
        else if (*local_48 != -1) {
          LOCK();
          *local_48 = *local_48 + -1;
          UNLOCK();
          if (*local_48 == 0) goto LAB_004a75e0;
        }
        if (*local_4c == 0) {
LAB_004a75c0:
          QArrayData::deallocate((QArrayData *)local_4c,2,4);
        }
        else if (*local_4c != -1) {
          LOCK();
          *local_4c = *local_4c + -1;
          UNLOCK();
          if (*local_4c == 0) goto LAB_004a75c0;
        }
        if (*local_50 == 0) {
LAB_004a75a0:
          QArrayData::deallocate((QArrayData *)local_50,2,4);
        }
        else if (*local_50 != -1) {
          LOCK();
          *local_50 = *local_50 + -1;
          UNLOCK();
          if (*local_50 == 0) goto LAB_004a75a0;
        }
        if (*local_54 == 0) {
LAB_004a76e0:
          QArrayData::deallocate((QArrayData *)local_54,2,4);
        }
        else if (*local_54 != -1) {
          LOCK();
          *local_54 = *local_54 + -1;
          UNLOCK();
          if (*local_54 == 0) goto LAB_004a76e0;
        }
        if (*local_58 == 0) {
LAB_004a76c0:
          QArrayData::deallocate((QArrayData *)local_58,2,4);
        }
        else if (*local_58 != -1) {
          LOCK();
          *local_58 = *local_58 + -1;
          UNLOCK();
          if (*local_58 == 0) goto LAB_004a76c0;
        }
        if (*local_5c == 0) {
LAB_004a76a0:
          QArrayData::deallocate((QArrayData *)local_5c,2,4);
        }
        else if (*local_5c != -1) {
          LOCK();
          *local_5c = *local_5c + -1;
          UNLOCK();
          if (*local_5c == 0) goto LAB_004a76a0;
        }
        QDateTime::~QDateTime((QDateTime *)local_60);
        if (*local_64 == 0) {
LAB_004a7680:
          QArrayData::deallocate((QArrayData *)local_64,2,4);
        }
        else if (*local_64 != -1) {
          LOCK();
          *local_64 = *local_64 + -1;
          UNLOCK();
          if (*local_64 == 0) goto LAB_004a7680;
        }
        if (*local_68 == 0) {
LAB_004a7700:
          QArrayData::deallocate((QArrayData *)local_68,2,4);
        }
        else if (*local_68 != -1) {
          LOCK();
          *local_68 = *local_68 + -1;
          UNLOCK();
          if (*local_68 == 0) goto LAB_004a7700;
        }
        QDebug::~QDebug((QDebug *)&local_6c);
        FUN_004a5ba0(param_1);
        iVar3 = *local_70;
      }
      if (iVar3 != 0) {
        if (iVar3 == -1) goto LAB_004a6c7e;
        LOCK();
        *local_70 = *local_70 + -1;
        UNLOCK();
        if (*local_70 != 0) goto LAB_004a6c7e;
      }
      QArrayData::deallocate((QArrayData *)local_70,2,4);
LAB_004a6c7e:
      QFileInfo::~QFileInfo(local_74);
      return;
    }
    QMetaObject::tr(&DAT_0052c254,&DAT_0053c8a3,0);
    QLabel::setText((QString *)&local_30);
    iVar3 = *local_30;
  }
  if (iVar3 != 0) {
    if (iVar3 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a6d04;
    }
    return;
  }
LAB_004a6d04:
  QArrayData::deallocate((QArrayData *)local_30,2,4);
  return;
}



