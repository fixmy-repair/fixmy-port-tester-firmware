/* Selected mAi.exe updater routines, decompiled by Ghidra. */

/* 0040fa20 FUN_0040fa20 */

char FUN_0040fa20(void)

{
  char cVar1;
  char cVar2;
  QDir *this;
  int iVar3;
  int iVar4;
  char *pcVar5;
  char *pcVar6;
  int ***pppiVar7;
  code *pcVar8;
  code *pcVar9;
  code *pcVar10;
  QTextStream *this_00;
  int *piVar11;
  undefined4 uVar12;
  code *pcVar13;
  int *piVar14;
  undefined2 uVar16;
  int **ppiVar15;
  QStringList *pQVar17;
  int *local_7c;
  int *local_78;
  QTextStream *local_74;
  int *local_70;
  int *local_6c;
  int *local_68;
  int *local_64;
  int *local_60;
  int *local_5c;
  int **local_58;
  int **local_54;
  int **local_50;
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
  
  local_7c = (int *)shared_null_exref;
  QCoreApplication::applicationDirPath();
  local_78 = local_34;
  if (1 < *local_34 + 1U) {
    LOCK();
    *local_34 = *local_34 + 1;
    UNLOCK();
  }
  QString::fromUtf8_helper((char *)&local_30,0x52e6be);
  ppiVar15 = &local_78;
  QString::append((QString *)&local_30);
  if (*local_30 == 0) {
LAB_00410270:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
    iVar4 = *local_34;
    if (iVar4 != 0) goto LAB_0040fab9;
LAB_00410296:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
    iVar4 = *local_78;
  }
  else {
    if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_00410270;
    }
    iVar4 = *local_34;
    if (iVar4 == 0) goto LAB_00410296;
LAB_0040fab9:
    if (iVar4 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_00410296;
    }
    iVar4 = *local_78;
  }
  if (1 < iVar4 + 1U) {
    LOCK();
    *local_78 = *local_78 + 1;
    UNLOCK();
  }
  local_34 = local_78;
  QString::fromUtf8_helper((char *)&local_30,0x52e6d4);
  QString::append((QString *)&local_30);
  if (*local_30 == 0) {
LAB_004102f0:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
  }
  else if (*local_30 != -1) {
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 == 0) goto LAB_004102f0;
  }
  cVar2 = QFile::exists((QString *)&local_34);
  if (*local_34 == 0) {
LAB_004102d0:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
  }
  else if (*local_34 != -1) {
    LOCK();
    *local_34 = *local_34 + -1;
    UNLOCK();
    if (*local_34 == 0) goto LAB_004102d0;
  }
  local_30 = (int *)0x2;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = "default";
  if (cVar2 == '\0') {
    QMessageLogger::debug();
    piVar11 = local_34;
    QString::fromUtf8_helper((char *)&local_4c,0x52e6e1);
    QTextStream::operator<<((QTextStream *)piVar11,(QString *)&local_4c);
    if (*local_4c == 0) {
LAB_004104a0:
      QArrayData::deallocate((QArrayData *)local_4c,2,4);
      cVar1 = *(char *)(local_34 + 5);
    }
    else {
      if (*local_4c != -1) {
        LOCK();
        *local_4c = *local_4c + -1;
        UNLOCK();
        if (*local_4c == 0) goto LAB_004104a0;
      }
      cVar1 = *(char *)(local_34 + 5);
    }
    if (cVar1 != '\0') {
      QTextStream::operator<<((QTextStream *)local_34,' ');
    }
    QDebug::~QDebug((QDebug *)&local_34);
  }
  else {
    QMessageLogger::debug();
    piVar11 = local_34;
    QString::fromUtf8_helper((char *)&local_48,0x52e6fb);
    QTextStream::operator<<((QTextStream *)piVar11,(QString *)&local_48);
    if (*local_48 == 0) {
LAB_00410230:
      QArrayData::deallocate((QArrayData *)local_48,2,4);
      cVar2 = *(char *)(local_34 + 5);
    }
    else {
      if (*local_48 != -1) {
        LOCK();
        *local_48 = *local_48 + -1;
        UNLOCK();
        if (*local_48 == 0) goto LAB_00410230;
      }
      cVar2 = *(char *)(local_34 + 5);
    }
    if (cVar2 != '\0') {
      QTextStream::operator<<((QTextStream *)local_34,' ');
    }
    QDebug::putString((QChar *)putString_exref,local_78[1]);
    if (*(char *)(local_34 + 5) != '\0') {
      QTextStream::operator<<((QTextStream *)local_34,' ');
    }
    QDebug::~QDebug((QDebug *)&local_34);
    this = (QDir *)operator_new(4);
    QDir::QDir(this,(QString *)ppiVar15);
    cVar2 = QDir::exists((QString *)ppiVar15);
    if (cVar2 == '\0') {
      ppiVar15 = &local_38;
      local_30 = (int *)0x2;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = "default";
      QMessageLogger::debug();
      piVar11 = local_38;
      QString::fromUtf8_helper((char *)&local_34,0x52e779);
      QTextStream::operator<<((QTextStream *)piVar11,(QString *)&local_34);
      if (*local_34 == 0) {
LAB_00410710:
        ppiVar15 = (int **)0x4;
        QArrayData::deallocate((QArrayData *)local_34,2,4);
        cVar1 = *(char *)(local_38 + 5);
      }
      else {
        if (*local_34 != -1) {
          LOCK();
          *local_34 = *local_34 + -1;
          UNLOCK();
          if (*local_34 == 0) goto LAB_00410710;
        }
        cVar1 = *(char *)(local_38 + 5);
      }
      if (cVar1 != '\0') {
        ppiVar15 = (int **)0x410743;
        QTextStream::operator<<((QTextStream *)local_38,' ');
      }
      QDebug::~QDebug((QDebug *)ppiVar15);
    }
    else {
      local_30 = (int *)QString::fromAscii_helper("*.zip",5);
      FUN_004ec8c0(&local_7c,&local_30);
      if (*local_30 == 0) {
LAB_004106f0:
        QArrayData::deallocate((QArrayData *)local_30,2,4);
      }
      else if (*local_30 != -1) {
        LOCK();
        *local_30 = *local_30 + -1;
        UNLOCK();
        if (*local_30 == 0) goto LAB_004106f0;
      }
      pQVar17 = (QStringList *)0x40fcd4;
      operator_new(4);
      QDir::entryInfoList(pQVar17,(QFlags)&local_7c,0xffffffff);
      local_30 = (int *)0x2;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = "default";
      QMessageLogger::info();
      uVar16 = 0x52;
      local_6c = (int *)QString::fromAscii_helper("%1|[INFO] [%2] [%3:%4:%5]:",0x1a);
      QString::arg(&local_6c,5,0,0,10,0x20);
      QDateTime::currentDateTime();
      local_60 = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
      QDateTime::toString((QString *)&local_64);
      ppiVar15 = &local_5c;
      QString::arg(&local_68,ppiVar15,0,CONCAT22(uVar16,0x20),arg_exref);
      uVar16 = (undefined2)((uint)ppiVar15 >> 0x10);
      local_54 = (int **)QString::fromAscii_helper("main.cpp",8);
      piVar11 = (int *)CONCAT22(uVar16,0x20);
      uVar16 = 0;
      QString::arg(&local_58,&local_54,0);
      local_4c = (int *)QString::fromAscii_helper("FindUpdataFile",0xe);
      QString::arg(&local_50,&local_4c,0,&local_4c);
      QString::arg(&local_48,0x59,0,0,10,0x20);
      iVar4 = 0;
      if (local_40 != (int *)shared_null_exref) {
        iVar4 = (int)local_40 + local_40[3];
      }
      QString::toLocal8Bit_helper((QChar *)&local_3c,iVar4);
      pcVar5 = (char *)((int)local_3c + local_3c[3]);
      piVar14 = local_70;
      if (pcVar5 != (char *)0x0) {
        strlen(pcVar5);
      }
      QString::fromUtf8_helper((char *)&local_44,(int)pcVar5);
      QTextStream::operator<<((QTextStream *)piVar14,(QString *)&local_44);
      if (*local_44 == 0) {
LAB_00410690:
        QArrayData::deallocate((QArrayData *)local_44,2,4);
        cVar2 = *(char *)(local_70 + 5);
      }
      else {
        if (*local_44 != -1) {
          LOCK();
          *local_44 = *local_44 + -1;
          UNLOCK();
          if (*local_44 == 0) goto LAB_00410690;
        }
        cVar2 = *(char *)(local_70 + 5);
      }
      if (cVar2 != '\0') {
        QTextStream::operator<<((QTextStream *)local_70,' ');
      }
      pcVar5 = "zip file count:%1";
      local_38 = (int *)QString::fromAscii_helper("zip file count:%1",0x11);
      iVar4 = *(int *)(*piVar11 + 0xc) - *(int *)(*piVar11 + 8);
      iVar3 = iVar4 >> 0x1f;
      ppiVar15 = &local_38;
      pcVar10 = (code *)CONCAT22(uVar16,0x20);
      pcVar9 = (code *)0x41000f;
      QString::arg(ppiVar15,iVar4,iVar3,0,10);
      (*pcVar10)((int)local_34 + local_34[3],local_34[1]);
      if (*(char *)(local_70 + 5) != '\0') {
        QTextStream::operator<<((QTextStream *)local_70,' ');
      }
      if (*local_34 == 0) {
LAB_004105b0:
        QArrayData::deallocate((QArrayData *)local_34,2,4);
        iVar4 = *local_38;
        if (iVar4 != 0) goto LAB_00410069;
LAB_004105d6:
        QArrayData::deallocate((QArrayData *)local_38,2,4);
        iVar4 = *local_3c;
        if (iVar4 == 0) goto LAB_004105fc;
LAB_00410088:
        if (iVar4 != -1) {
          LOCK();
          *local_3c = *local_3c + -1;
          UNLOCK();
          if (*local_3c == 0) goto LAB_004105fc;
        }
        iVar4 = *local_40;
        if (iVar4 != 0) goto LAB_004100a7;
LAB_00410622:
        QArrayData::deallocate((QArrayData *)local_40,2,4);
        iVar4 = *local_48;
        if (iVar4 == 0) goto LAB_00410648;
LAB_004100c6:
        if (iVar4 != -1) {
          LOCK();
          *local_48 = *local_48 + -1;
          UNLOCK();
          if (*local_48 == 0) goto LAB_00410648;
        }
        iVar4 = *local_4c;
        if (iVar4 != 0) goto LAB_004100e5;
LAB_0041066e:
        pcVar9 = (code *)0x4;
        pcVar5 = (char *)0x2;
        QArrayData::deallocate((QArrayData *)local_4c,2,4);
      }
      else {
        if (*local_34 != -1) {
          LOCK();
          *local_34 = *local_34 + -1;
          UNLOCK();
          if (*local_34 == 0) goto LAB_004105b0;
        }
        iVar4 = *local_38;
        if (iVar4 == 0) goto LAB_004105d6;
LAB_00410069:
        if (iVar4 != -1) {
          LOCK();
          *local_38 = *local_38 + -1;
          UNLOCK();
          if (*local_38 == 0) goto LAB_004105d6;
        }
        iVar4 = *local_3c;
        if (iVar4 != 0) goto LAB_00410088;
LAB_004105fc:
        QArrayData::deallocate((QArrayData *)local_3c,1,4);
        iVar4 = *local_40;
        if (iVar4 == 0) goto LAB_00410622;
LAB_004100a7:
        if (iVar4 != -1) {
          LOCK();
          *local_40 = *local_40 + -1;
          UNLOCK();
          if (*local_40 == 0) goto LAB_00410622;
        }
        iVar4 = *local_48;
        if (iVar4 != 0) goto LAB_004100c6;
LAB_00410648:
        QArrayData::deallocate((QArrayData *)local_48,2,4);
        iVar4 = *local_4c;
        if (iVar4 == 0) goto LAB_0041066e;
LAB_004100e5:
        if (iVar4 != -1) {
          LOCK();
          *local_4c = *local_4c + -1;
          UNLOCK();
          if (*local_4c == 0) goto LAB_0041066e;
        }
      }
      if (*local_50 == (int *)0x0) {
LAB_00410590:
        iVar3 = 4;
        pcVar9 = (code *)0x4105a9;
        ppiVar15 = local_50;
        QArrayData::deallocate((QArrayData *)local_50,2,4);
      }
      else if (*local_50 != (int *)0xffffffff) {
        LOCK();
        *local_50 = (int *)((int)*local_50 + -1);
        UNLOCK();
        if (*local_50 == (int *)0x0) goto LAB_00410590;
      }
      if (*local_54 == (int *)0x0) {
LAB_00410500:
        iVar3 = 4;
        pcVar9 = (code *)0x410519;
        ppiVar15 = local_54;
        QArrayData::deallocate((QArrayData *)local_54,2,4);
        piVar11 = *local_58;
        if (piVar11 != (int *)0x0) goto LAB_00410142;
LAB_00410526:
        iVar3 = 4;
        pcVar9 = (code *)0x41053f;
        ppiVar15 = local_58;
        QArrayData::deallocate((QArrayData *)local_58,2,4);
        iVar4 = *local_5c;
        if (iVar4 == 0) goto LAB_0041054c;
LAB_00410161:
        if (iVar4 != -1) {
          LOCK();
          *local_5c = *local_5c + -1;
          UNLOCK();
          if (*local_5c == 0) goto LAB_0041054c;
        }
        iVar4 = *local_60;
        if (iVar4 != 0) goto LAB_00410180;
LAB_00410572:
        QArrayData::deallocate((QArrayData *)local_60,2,4);
      }
      else {
        if (*local_54 != (int *)0xffffffff) {
          LOCK();
          *local_54 = (int *)((int)*local_54 + -1);
          UNLOCK();
          if (*local_54 == (int *)0x0) goto LAB_00410500;
        }
        piVar11 = *local_58;
        if (piVar11 == (int *)0x0) goto LAB_00410526;
LAB_00410142:
        if (piVar11 != (int *)0xffffffff) {
          LOCK();
          *local_58 = (int *)((int)*local_58 + -1);
          UNLOCK();
          if (*local_58 == (int *)0x0) goto LAB_00410526;
        }
        iVar4 = *local_5c;
        if (iVar4 != 0) goto LAB_00410161;
LAB_0041054c:
        iVar3 = 0x410565;
        QArrayData::deallocate((QArrayData *)local_5c,2,4);
        iVar4 = *local_60;
        if (iVar4 == 0) goto LAB_00410572;
LAB_00410180:
        if (iVar4 != -1) {
          LOCK();
          *local_60 = *local_60 + -1;
          UNLOCK();
          if (*local_60 == 0) goto LAB_00410572;
        }
      }
      QDateTime::~QDateTime((QDateTime *)&local_64);
      if (*local_68 == 0) {
LAB_004106d0:
        QArrayData::deallocate((QArrayData *)local_68,2,4);
      }
      else if (*local_68 != -1) {
        LOCK();
        *local_68 = *local_68 + -1;
        UNLOCK();
        if (*local_68 == 0) goto LAB_004106d0;
      }
      if (*local_6c == 0) {
LAB_004104e0:
        QArrayData::deallocate((QArrayData *)local_6c,2,4);
      }
      else if (*local_6c != -1) {
        LOCK();
        *local_6c = *local_6c + -1;
        UNLOCK();
        if (*local_6c == 0) goto LAB_004104e0;
      }
      QDebug::~QDebug((QDebug *)&local_70);
      if (iVar3 == 1) {
        local_30 = (int *)0x2;
        local_2c = 0;
        local_28 = 0;
        local_24 = 0;
        local_20 = "default";
        (*(code *)pcVar5)(&local_30);
        pcVar5 = "%1|[INFO] [%2] [%3:%4:%5]:";
        local_70 = (int *)QString::fromAscii_helper("%1|[INFO] [%2] [%3:%4:%5]:",0x1a);
        cVar2 = ' ';
        QString::arg(&local_70,5,0,0,10);
        (*pcVar9)(&local_68);
        local_64 = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
        (*(code *)ppiVar15)(&local_68,&local_64);
        ppiVar15 = &local_60;
        piVar14 = (int *)0x0;
        QString::arg(&local_6c,ppiVar15,0,0x20);
        uVar16 = (undefined2)((uint)ppiVar15 >> 0x10);
        local_58 = (int **)QString::fromAscii_helper("main.cpp",8);
        pppiVar7 = &local_58;
        pcVar13 = (code *)CONCAT22(uVar16,0x20);
        uVar12 = 0;
        QString::arg(&local_5c,pppiVar7,0);
        uVar16 = (undefined2)((uint)pppiVar7 >> 0x10);
        local_50 = (int **)QString::fromAscii_helper("FindUpdataFile",0xe);
        piVar11 = (int *)CONCAT22(uVar16,0x20);
        pppiVar7 = &local_50;
        QString::arg(&local_54,pppiVar7,0);
        pcVar10 = (code *)CONCAT22((short)((uint)pppiVar7 >> 0x10),0x20);
        uVar16 = 0;
        pcVar9 = (code *)&DAT_0000005c;
        QString::arg(uVar12,0x5c,0,0,10);
        iVar4 = 0;
        if (local_48 != piVar11) {
          iVar4 = (int)local_48 + local_48[3];
        }
        (*pcVar9)(&local_44,iVar4,local_48[1]);
        pcVar6 = (char *)((int)local_44 + local_44[3]);
        this_00 = local_74;
        if (pcVar6 != (char *)0x0) {
          strlen(pcVar6);
        }
        QString::fromUtf8_helper((char *)&local_40,(int)pcVar6);
        QTextStream::operator<<(this_00,(QString *)&local_40);
        if (*local_40 == 0) {
LAB_00411190:
          QArrayData::deallocate((QArrayData *)local_40,2,4);
        }
        else if (*local_40 != -1) {
          LOCK();
          *local_40 = *local_40 + -1;
          UNLOCK();
          if (*local_40 == 0) goto LAB_00411190;
        }
        if (local_74[0x14] != (QTextStream)0x0) {
          QTextStream::operator<<(local_74,' ');
        }
        local_3c = (int *)QString::fromAscii_helper("%1",2);
        pcVar9 = fileName_exref;
        QFileInfo::fileName();
        pcVar8 = (code *)0x0;
        QString::arg(&local_3c,pcVar5,0,CONCAT22(uVar16,0x20));
        (*pcVar13)((int)local_34 + local_34[3],local_34[1]);
        if (local_74[0x14] != (QTextStream)0x0) {
          QTextStream::operator<<(local_74,' ');
        }
        if (*local_34 == 0) {
LAB_00411520:
          QArrayData::deallocate((QArrayData *)local_34,2,4);
        }
        else if (*local_34 != -1) {
          LOCK();
          *local_34 = *local_34 + -1;
          UNLOCK();
          if (*local_34 == 0) goto LAB_00411520;
        }
        if (*local_38 == 0) {
LAB_00411500:
          QArrayData::deallocate((QArrayData *)local_38,2,4);
        }
        else if (*local_38 != -1) {
          LOCK();
          *local_38 = *local_38 + -1;
          UNLOCK();
          if (*local_38 == 0) goto LAB_00411500;
        }
        if (*local_3c == 0) {
LAB_004114e0:
          QArrayData::deallocate((QArrayData *)local_3c,2,4);
        }
        else if (*local_3c != -1) {
          LOCK();
          *local_3c = *local_3c + -1;
          UNLOCK();
          if (*local_3c == 0) goto LAB_004114e0;
        }
        if (*local_44 == 0) {
LAB_004114c0:
          QArrayData::deallocate((QArrayData *)local_44,1,4);
        }
        else if (*local_44 != -1) {
          LOCK();
          *local_44 = *local_44 + -1;
          UNLOCK();
          if (*local_44 == 0) goto LAB_004114c0;
        }
        if (*local_48 == 0) {
LAB_004114a0:
          QArrayData::deallocate((QArrayData *)local_48,2,4);
        }
        else if (*local_48 != -1) {
          LOCK();
          *local_48 = *local_48 + -1;
          UNLOCK();
          if (*local_48 == 0) goto LAB_004114a0;
        }
        if (*local_4c == 0) {
LAB_00411480:
          QArrayData::deallocate((QArrayData *)local_4c,2,4);
        }
        else if (*local_4c != -1) {
          LOCK();
          *local_4c = *local_4c + -1;
          UNLOCK();
          if (*local_4c == 0) goto LAB_00411480;
        }
        if (*local_50 == (int *)0x0) {
LAB_00411460:
          QArrayData::deallocate((QArrayData *)local_50,2,4);
        }
        else if (*local_50 != (int *)0xffffffff) {
          LOCK();
          *local_50 = (int *)((int)*local_50 + -1);
          UNLOCK();
          if (*local_50 == (int *)0x0) goto LAB_00411460;
        }
        if (*local_54 == (int *)0x0) {
LAB_00411440:
          QArrayData::deallocate((QArrayData *)local_54,2,4);
        }
        else if (*local_54 != (int *)0xffffffff) {
          LOCK();
          *local_54 = (int *)((int)*local_54 + -1);
          UNLOCK();
          if (*local_54 == (int *)0x0) goto LAB_00411440;
        }
        if (*local_58 == (int *)0x0) {
LAB_00411420:
          QArrayData::deallocate((QArrayData *)local_58,2,4);
        }
        else if (*local_58 != (int *)0xffffffff) {
          LOCK();
          *local_58 = (int *)((int)*local_58 + -1);
          UNLOCK();
          if (*local_58 == (int *)0x0) goto LAB_00411420;
        }
        if (*local_5c == 0) {
LAB_00411400:
          QArrayData::deallocate((QArrayData *)local_5c,2,4);
        }
        else if (*local_5c != -1) {
          LOCK();
          *local_5c = *local_5c + -1;
          UNLOCK();
          if (*local_5c == 0) goto LAB_00411400;
        }
        if (*local_60 == 0) {
LAB_004113e0:
          QArrayData::deallocate((QArrayData *)local_60,2,4);
        }
        else if (*local_60 != -1) {
          LOCK();
          *local_60 = *local_60 + -1;
          UNLOCK();
          if (*local_60 == 0) goto LAB_004113e0;
        }
        if (*local_64 == 0) {
LAB_00411290:
          QArrayData::deallocate((QArrayData *)local_64,2,4);
        }
        else if (*local_64 != -1) {
          LOCK();
          *local_64 = *local_64 + -1;
          UNLOCK();
          if (*local_64 == 0) goto LAB_00411290;
        }
        (*pcVar10)();
        if (*local_6c == 0) {
LAB_00411270:
          QArrayData::deallocate((QArrayData *)local_6c,2,4);
        }
        else if (*local_6c != -1) {
          LOCK();
          *local_6c = *local_6c + -1;
          UNLOCK();
          if (*local_6c == 0) goto LAB_00411270;
        }
        if (*local_70 == 0) {
LAB_00411250:
          QArrayData::deallocate((QArrayData *)local_70,2,4);
        }
        else if (*local_70 != -1) {
          LOCK();
          *local_70 = *local_70 + -1;
          UNLOCK();
          if (*local_70 == 0) goto LAB_00411250;
        }
        QDebug::~QDebug((QDebug *)&local_74);
        (*pcVar9)(*piVar14 + 0x10 + *(int *)(*piVar14 + 8) * 4);
        uVar16 = (undefined2)((uint)piVar14 >> 0x10);
        iVar4 = QString::compare_helper
                          ((QChar *)((int)local_30 + local_30[3]),local_30[1],"LTUpdata.zip",-1,1);
        if (*local_30 == 0) {
LAB_004112b0:
          pcVar8 = (code *)0x2;
          QArrayData::deallocate((QArrayData *)local_30,2,4);
        }
        else if (*local_30 != -1) {
          LOCK();
          *local_30 = *local_30 + -1;
          UNLOCK();
          if (*local_30 == 0) goto LAB_004112b0;
        }
        if (iVar4 == 0) {
          local_30 = local_78;
          if (1 < *local_78 + 1U) {
            LOCK();
            *local_78 = *local_78 + 1;
            UNLOCK();
          }
          QFileInfo::filePath();
          pcVar8 = (code *)0x410cdf;
          FUN_0040f600((int *)&local_34,&local_30);
          if (*local_34 == 0) {
LAB_004115e0:
            pcVar8 = (code *)0x4115f9;
            QArrayData::deallocate((QArrayData *)local_34,2,4);
          }
          else if (*local_34 != -1) {
            LOCK();
            *local_34 = *local_34 + -1;
            UNLOCK();
            if (*local_34 == 0) goto LAB_004115e0;
          }
          if (*local_30 == 0) {
LAB_004115c0:
            QArrayData::deallocate((QArrayData *)local_30,2,4);
          }
          else if (*local_30 != -1) {
            LOCK();
            *local_30 = *local_30 + -1;
            UNLOCK();
            if (*local_30 == 0) goto LAB_004115c0;
          }
        }
        local_30 = (int *)0x2;
        local_2c = 0;
        local_28 = 0;
        local_24 = 0;
        local_20 = "default";
        (*pcVar8)(&local_30);
        pcVar6 = "%1|[INFO] [%2] [%3:%4:%5]:";
        local_68 = (int *)QString::fromAscii_helper("%1|[INFO] [%2] [%3:%4:%5]:",0x1a);
        piVar14 = (int *)CONCAT22(uVar16,0x20);
        ppiVar15 = &local_68;
        uVar12 = 0;
        piVar11 = (int *)0x0;
        pcVar9 = (code *)0x410da9;
        QString::arg(ppiVar15,5,0,0,10);
        (*(code *)pcVar6)(&local_60);
        local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
        (*pcVar9)(&local_60,&local_5c);
        pppiVar7 = &local_58;
        pcVar9 = (code *)0x0;
        QString::arg(&local_64,pppiVar7,0,0x20);
        uVar16 = (undefined2)((uint)pppiVar7 >> 0x10);
        local_50 = (int **)QString::fromAscii_helper("main.cpp",8);
        pppiVar7 = &local_50;
        QString::arg(&local_54,pppiVar7,0,CONCAT22(uVar16,0x20));
        uVar16 = (undefined2)((uint)pppiVar7 >> 0x10);
        local_48 = (int *)QString::fromAscii_helper("FindUpdataFile",0xe);
        QString::arg(uVar12,&local_48,0,CONCAT22(uVar16,0x20));
        QString::arg(&local_44,0x61,0,0,10,0x20);
        iVar4 = 0;
        if (local_40 != piVar11) {
          iVar4 = (int)local_40 + local_40[3];
        }
        (*pcVar9)(&local_34,iVar4,local_40[1]);
        piVar11 = local_6c;
        pcVar6 = (char *)((int)local_34 + local_34[3]);
        if (pcVar6 != (char *)0x0) {
          strlen(pcVar6);
        }
        QString::fromUtf8_helper((char *)&local_3c,(int)pcVar6);
        QTextStream::operator<<((QTextStream *)piVar11,(QString *)&local_3c);
        if (*local_3c == 0) {
LAB_00411230:
          QArrayData::deallocate((QArrayData *)local_3c,2,4);
        }
        else if (*local_3c != -1) {
          LOCK();
          *local_3c = *local_3c + -1;
          UNLOCK();
          if (*local_3c == 0) goto LAB_00411230;
        }
        if (*(char *)(local_6c + 5) != '\0') {
          QTextStream::operator<<((QTextStream *)local_6c,' ');
        }
        piVar11 = local_6c;
        QString::fromUtf8_helper(pcVar5,0x52e765);
        QTextStream::operator<<((QTextStream *)piVar11,(QString *)pcVar5);
        if (*local_38 == 0) {
LAB_00411210:
          QArrayData::deallocate((QArrayData *)local_38,2,4);
        }
        else if (*local_38 != -1) {
          LOCK();
          *local_38 = *local_38 + -1;
          UNLOCK();
          if (*local_38 == 0) goto LAB_00411210;
        }
        if (*(char *)(local_6c + 5) != '\0') {
          QTextStream::operator<<((QTextStream *)local_6c,' ');
        }
        QTextStream::operator<<
                  ((QTextStream *)local_6c,*(int *)(*piVar14 + 0xc) - *(int *)(*piVar14 + 8));
        if (*(char *)(local_6c + 5) != '\0') {
          QTextStream::operator<<((QTextStream *)local_6c,' ');
        }
        if (*local_34 == 0) {
LAB_004111f0:
          QArrayData::deallocate((QArrayData *)local_34,1,4);
        }
        else if (*local_34 != -1) {
          LOCK();
          *local_34 = *local_34 + -1;
          UNLOCK();
          if (*local_34 == 0) goto LAB_004111f0;
        }
        if (*local_40 == 0) {
LAB_004111d0:
          QArrayData::deallocate((QArrayData *)local_40,2,4);
        }
        else if (*local_40 != -1) {
          LOCK();
          *local_40 = *local_40 + -1;
          UNLOCK();
          if (*local_40 == 0) goto LAB_004111d0;
        }
        if (*local_44 == 0) {
LAB_004113c0:
          QArrayData::deallocate((QArrayData *)local_44,2,4);
        }
        else if (*local_44 != -1) {
          LOCK();
          *local_44 = *local_44 + -1;
          UNLOCK();
          if (*local_44 == 0) goto LAB_004113c0;
        }
        if (*local_48 == 0) {
LAB_004113a0:
          QArrayData::deallocate((QArrayData *)local_48,2,4);
        }
        else if (*local_48 != -1) {
          LOCK();
          *local_48 = *local_48 + -1;
          UNLOCK();
          if (*local_48 == 0) goto LAB_004113a0;
        }
        if (*local_4c == 0) {
LAB_00411380:
          QArrayData::deallocate((QArrayData *)local_4c,2,4);
        }
        else if (*local_4c != -1) {
          LOCK();
          *local_4c = *local_4c + -1;
          UNLOCK();
          if (*local_4c == 0) goto LAB_00411380;
        }
        if (*local_50 == (int *)0x0) {
LAB_00411360:
          QArrayData::deallocate((QArrayData *)local_50,2,4);
        }
        else if (*local_50 != (int *)0xffffffff) {
          LOCK();
          *local_50 = (int *)((int)*local_50 + -1);
          UNLOCK();
          if (*local_50 == (int *)0x0) goto LAB_00411360;
        }
        if (*local_54 == (int *)0x0) {
LAB_00411340:
          QArrayData::deallocate((QArrayData *)local_54,2,4);
        }
        else if (*local_54 != (int *)0xffffffff) {
          LOCK();
          *local_54 = (int *)((int)*local_54 + -1);
          UNLOCK();
          if (*local_54 == (int *)0x0) goto LAB_00411340;
        }
        if (*local_58 == (int *)0x0) {
LAB_00411320:
          QArrayData::deallocate((QArrayData *)local_58,2,4);
        }
        else if (*local_58 != (int *)0xffffffff) {
          LOCK();
          *local_58 = (int *)((int)*local_58 + -1);
          UNLOCK();
          if (*local_58 == (int *)0x0) goto LAB_00411320;
        }
        if (*local_5c == 0) {
LAB_00411300:
          QArrayData::deallocate((QArrayData *)local_5c,2,4);
        }
        else if (*local_5c != -1) {
          LOCK();
          *local_5c = *local_5c + -1;
          UNLOCK();
          if (*local_5c == 0) goto LAB_00411300;
        }
        (*(code *)ppiVar15)();
        if (*local_64 == 0) {
LAB_004112e0:
          QArrayData::deallocate((QArrayData *)local_64,2,4);
        }
        else if (*local_64 != -1) {
          LOCK();
          *local_64 = *local_64 + -1;
          UNLOCK();
          if (*local_64 == 0) goto LAB_004112e0;
        }
        if (*local_68 == 0) {
LAB_004111b0:
          QArrayData::deallocate((QArrayData *)local_68,2,4);
        }
        else if (*local_68 != -1) {
          LOCK();
          *local_68 = *local_68 + -1;
          UNLOCK();
          if (*local_68 == 0) goto LAB_004111b0;
        }
        QDebug::~QDebug((QDebug *)&local_6c);
      }
      else {
        cVar2 = '\0';
      }
    }
  }
  if (*local_78 != 0) {
    if (*local_78 == -1) goto LAB_0041021b;
    LOCK();
    *local_78 = *local_78 + -1;
    UNLOCK();
    if (*local_78 != 0) goto LAB_0041021b;
  }
  QArrayData::deallocate((QArrayData *)local_78,2,4);
LAB_0041021b:
  FUN_004eca10(&local_7c);
  return cVar2;
}



/* 004a12a0 FUN_004a12a0 */

void __fastcall FUN_004a12a0(void **param_1)

{
  code *pcVar1;
  undefined4 *puVar2;
  char *_Str;
  size_t sVar3;
  int iVar4;
  uint uVar5;
  void **ppvVar6;
  code *pcVar7;
  code *local_30;
  int *local_2c;
  undefined4 local_28;
  int *local_24;
  undefined4 local_20;
  
  QMetaObject::normalizedType((char *)&local_2c);
  pcVar1 = staticMetaObject_exref;
  iVar4 = DAT_0052c2f8;
  if (DAT_0052c2f8 == 0) {
    _Str = (char *)QMetaObject::className();
    local_24 = (int *)shared_null_exref;
    sVar3 = strlen(_Str);
    uVar5 = sVar3 + 0x11;
    if ((*(uint *)shared_null_exref < 2) &&
       (sVar3 + 0x12 <= (*(uint *)(shared_null_exref + 8) & 0x7fffffff))) {
      shared_null_exref[0xb] = (code)((byte)shared_null_exref[0xb] | 0x80);
    }
    else {
      if (uVar5 <= *(uint *)(shared_null_exref + 4)) {
        uVar5 = *(uint *)(shared_null_exref + 4);
      }
      QByteArray::reallocData(uVar5 + 1,1);
    }
    pcVar7 = append_exref;
    QByteArray::append(_Str);
    (*pcVar7)(&DAT_0053c13b);
    (*pcVar7)("SerialPortError");
    iVar4 = QMetaType::registerNormalizedType
                      ((QByteArray *)&local_24,(_func_void_void_ptr *)&DAT_004e24d0,
                       (_func_void_ptr_void_ptr_void_ptr *)&LAB_004e24e0,4,0x114,
                       (QMetaObject *)pcVar1);
    DAT_0052c2f8 = iVar4;
    if (*local_24 == 0) {
LAB_004a1573:
      QArrayData::deallocate((QArrayData *)local_24,1,4);
    }
    else if (*local_24 != -1) {
      LOCK();
      *local_24 = *local_24 + -1;
      UNLOCK();
      if (*local_24 == 0) goto LAB_004a1573;
    }
  }
  if (iVar4 == -1) {
    QMetaType::registerNormalizedType
              ((QByteArray *)&local_2c,(_func_void_void_ptr *)&DAT_004e24d0,
               (_func_void_ptr_void_ptr_void_ptr *)&LAB_004e24e0,4,0x114,
               (QMetaObject *)staticMetaObject_exref);
  }
  else {
    QMetaType::registerNormalizedTypedef((QByteArray *)&local_2c,iVar4);
  }
  if (*local_2c != 0) {
    if (*local_2c == -1) goto LAB_004a132b;
    LOCK();
    *local_2c = *local_2c + -1;
    UNLOCK();
    if (*local_2c != 0) goto LAB_004a132b;
  }
  QArrayData::deallocate((QArrayData *)local_2c,1,4);
LAB_004a132b:
  ppvVar6 = (void **)param_1[4];
  local_28 = 0;
  local_2c = (int *)errorOccurred_exref;
  local_24 = (int *)&LAB_004b9ec0;
  local_20 = 0;
  puVar2 = (undefined4 *)operator_new(0x10);
  *puVar2 = 1;
  puVar2[2] = local_24;
  puVar2[1] = &LAB_004fdac0;
  puVar2[3] = local_20;
  QObject::connectImpl
            ((QObject *)&local_30,ppvVar6,(QObject *)&local_2c,param_1,(QSlotObjectBase *)&local_24,
             (ConnectionType)puVar2,(int *)0x0,(QMetaObject *)0x0);
  QMetaObject::Connection::~Connection((Connection *)&local_30);
  ppvVar6 = (void **)param_1[4];
  local_28 = 0;
  local_2c = (int *)readyRead_exref;
  local_24 = (int *)FUN_004a2530;
  local_20 = 0;
  puVar2 = (undefined4 *)operator_new(0x10);
  *puVar2 = 1;
  puVar2[2] = local_24;
  local_30 = staticMetaObject_exref;
  puVar2[3] = local_20;
  puVar2[1] = &LAB_004fdb60;
  QObject::connectImpl
            ((QObject *)&local_30,ppvVar6,(QObject *)&local_2c,param_1,(QSlotObjectBase *)&local_24,
             (ConnectionType)puVar2,(int *)0x0,(QMetaObject *)0x0);
  (*(code *)param_1)();
  return;
}



/* 004a49e0 FUN_004a49e0 */

void __thiscall FUN_004a49e0(void *this,void *param_1,QWidget *param_2)

{
  QTextStream QVar1;
  void *this_00;
  undefined4 *puVar2;
  int iVar3;
  char *pcVar4;
  int **ppiVar5;
  undefined2 uVar7;
  code *pcVar6;
  QTextStream *pQVar8;
  undefined *puVar9;
  code *pcVar10;
  int **ppiVar11;
  undefined4 in_stack_ffffff80;
  int **ppiVar12;
  undefined2 uVar14;
  int *piVar13;
  int **ppiVar15;
  int *piVar16;
  QDebug *pQVar17;
  QTextStream *in_stack_ffffff94;
  QTextStream *pQVar18;
  int *in_stack_ffffff98;
  int *in_stack_ffffff9c;
  int *in_stack_ffffffa0;
  int *local_5c;
  int *local_58;
  int *local_54;
  int *local_50;
  int *local_4c;
  int local_48;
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
  
  uVar14 = (undefined2)((uint)in_stack_ffffff80 >> 0x10);
  QDialog::QDialog((QDialog *)this,param_2,0);
  pcVar6 = shared_null_exref;
  *(undefined ***)this = &PTR_LAB_00557970;
  *(undefined ***)((int)this + 8) = &PTR_LAB_00557a5c;
  *(code **)((int)this + 0x18) = pcVar6;
  *(code **)((int)this + 0x1c) = shared_null_exref;
  this_00 = operator_new(0x44);
  pcVar6 = shared_null_exref;
  *(void **)((int)this + 0x20) = this_00;
  *(code **)((int)this + 0x28) = pcVar6;
  FUN_004d7230(this_00,(QWidget *)this);
  piVar16 = *(int **)((int)this + 0x1c);
  *(undefined2 *)((int)this + 0x30) = 0;
  if (piVar16 != (int *)shared_null_exref) {
    *(code **)((int)this + 0x1c) = shared_null_exref;
    if (*piVar16 == 0) {
LAB_004a5590:
      QArrayData::deallocate((QArrayData *)piVar16,2,4);
    }
    else if (*piVar16 != -1) {
      LOCK();
      *piVar16 = *piVar16 + -1;
      UNLOCK();
      if (*piVar16 == 0) goto LAB_004a5590;
    }
  }
  puVar2 = FUN_00401650();
  QCoreApplication::applicationDirPath();
  local_38 = local_34;
  if (1 < *local_34 + 1U) {
    LOCK();
    *local_34 = *local_34 + 1;
    UNLOCK();
  }
  QString::fromUtf8_helper((char *)&local_30,0x53c732);
  ppiVar15 = &local_38;
  QString::append((QString *)&local_30);
  if (*local_30 == 0) {
LAB_004a55f0:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
  }
  else if (*local_30 != -1) {
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 == 0) goto LAB_004a55f0;
  }
  FUN_00401720(puVar2,(QString *)ppiVar15);
  if (*local_38 == 0) {
LAB_004a55d0:
    QArrayData::deallocate((QArrayData *)local_38,2,4);
  }
  else if (*local_38 != -1) {
    LOCK();
    *local_38 = *local_38 + -1;
    UNLOCK();
    if (*local_38 == 0) goto LAB_004a55d0;
  }
  if (*local_34 == 0) {
LAB_004a55b0:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
  }
  else if (*local_34 != -1) {
    LOCK();
    *local_34 = *local_34 + -1;
    UNLOCK();
    if (*local_34 == 0) goto LAB_004a55b0;
  }
  puVar2 = FUN_00401650();
  local_30 = (int *)QString::fromAscii_helper("TailDetect",10);
  FUN_004018a0(&local_44,(int)puVar2,(QVariant *)&local_30);
  piVar16 = *(int **)((int)this + 0x1c);
  *(int **)((int)this + 0x1c) = local_44;
  local_44 = piVar16;
  if (*piVar16 == 0) {
LAB_004a5640:
    QArrayData::deallocate((QArrayData *)piVar16,2,4);
  }
  else if (*piVar16 != -1) {
    LOCK();
    *piVar16 = *piVar16 + -1;
    UNLOCK();
    if (*piVar16 == 0) goto LAB_004a5640;
  }
  if (*local_30 == 0) {
LAB_004a5610:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
    if (*(int *)(*(int *)((int)this + 0x1c) + 4) == 0) goto LAB_004a5070;
LAB_004a4bd3:
    pQVar17 = (QDebug *)&stack0xffffff94;
    pcVar6 = info_exref;
  }
  else {
    if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a5610;
    }
    if (*(int *)(*(int *)((int)this + 0x1c) + 4) != 0) goto LAB_004a4bd3;
LAB_004a5070:
    pQVar17 = (QDebug *)&stack0xffffff94;
    local_30 = (int *)0x2;
    local_2c = 0;
    local_28 = 0;
    local_24 = 0;
    local_20 = "default";
    QMessageLogger::info();
    uVar7 = 0x53;
    local_50 = (int *)QString::fromAscii_helper("%1|[WARNING] [%2] [%3:%4:%5]:",0x1d);
    pcVar10 = arg_exref;
    QString::arg(&local_50,1,arg_exref,0,10,CONCAT22(uVar14,0x20));
    piVar16 = &local_48;
    QDateTime::currentDateTime();
    local_44 = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
    ppiVar5 = &local_4c;
    QDateTime::toString((QString *)piVar16);
    ppiVar11 = &local_58;
    pcVar6 = (code *)CONCAT22(uVar7,0x20);
    QString::arg(&local_54,ppiVar5,0);
    uVar14 = (undefined2)((uint)ppiVar5 >> 0x10);
    local_38 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
    ppiVar5 = &local_5c;
    ppiVar12 = ppiVar15;
    QString::arg(ppiVar11,ppiVar15,0,CONCAT22(uVar14,0x20));
    uVar14 = (undefined2)((uint)ppiVar15 >> 0x10);
    local_34 = (int *)QString::fromAscii_helper("UpdateMenu",10);
    puVar9 = &stack0xffffffa0;
    QString::arg(ppiVar5,&local_34,0,CONCAT22(uVar14,0x20));
    uVar14 = (undefined2)((uint)ppiVar5 >> 0x10);
    (*pcVar10)(puVar9,0x1a,0,0,10,0x20);
    iVar3 = 0;
    if (in_stack_ffffff9c != (int *)shared_null_exref) {
      iVar3 = (int)in_stack_ffffff9c + in_stack_ffffff9c[3];
    }
    QString::toLocal8Bit_helper((QChar *)&stack0xffffff98,iVar3);
    pcVar4 = (char *)((int)in_stack_ffffff98 + in_stack_ffffff98[3]);
    pQVar8 = in_stack_ffffff94;
    if (pcVar4 != (char *)0x0) {
      strlen(pcVar4);
    }
    ppiVar15 = &local_40;
    QString::fromUtf8_helper((char *)ppiVar15,(int)pcVar4);
    QTextStream::operator<<(in_stack_ffffff94,(QString *)ppiVar15);
    if (*local_40 == 0) {
LAB_004a5680:
      QArrayData::deallocate((QArrayData *)local_40,2,4);
      QVar1 = pQVar8[0x14];
    }
    else {
      if (*local_40 != -1) {
        LOCK();
        *local_40 = *local_40 + -1;
        UNLOCK();
        if (*local_40 == 0) goto LAB_004a5680;
      }
      QVar1 = pQVar8[0x14];
    }
    if (QVar1 != (QTextStream)0x0) {
      QTextStream::operator<<(pQVar8,' ');
    }
    ppiVar15 = &local_3c;
    pQVar18 = pQVar8;
    QString::fromUtf8_helper((char *)ppiVar15,0x53c7a4);
    QTextStream::operator<<(pQVar8,(QString *)ppiVar15);
    if (*local_3c == 0) {
LAB_004a5810:
      QArrayData::deallocate((QArrayData *)local_3c,2,4);
      QVar1 = pQVar18[0x14];
      ppiVar15 = ppiVar12;
    }
    else {
      if (*local_3c != -1) {
        LOCK();
        *local_3c = *local_3c + -1;
        UNLOCK();
        if (*local_3c == 0) goto LAB_004a5810;
      }
      QVar1 = pQVar18[0x14];
      ppiVar15 = ppiVar12;
    }
    if (QVar1 != (QTextStream)0x0) {
      QTextStream::operator<<(pQVar18,' ');
    }
    if (*in_stack_ffffff98 == 0) {
LAB_004a57f0:
      QArrayData::deallocate((QArrayData *)in_stack_ffffff98,1,4);
    }
    else if (*in_stack_ffffff98 != -1) {
      LOCK();
      *in_stack_ffffff98 = *in_stack_ffffff98 + -1;
      UNLOCK();
      if (*in_stack_ffffff98 == 0) goto LAB_004a57f0;
    }
    uVar7 = (undefined2)((uint)in_stack_ffffff98 >> 0x10);
    if (*in_stack_ffffff9c == 0) {
LAB_004a57d2:
      QArrayData::deallocate((QArrayData *)in_stack_ffffff9c,2,4);
    }
    else if (*in_stack_ffffff9c != -1) {
      LOCK();
      *in_stack_ffffff9c = *in_stack_ffffff9c + -1;
      UNLOCK();
      if (*in_stack_ffffff9c == 0) goto LAB_004a57d2;
    }
    if (*in_stack_ffffffa0 == 0) {
LAB_004a56d0:
      QArrayData::deallocate((QArrayData *)in_stack_ffffffa0,2,4);
      iVar3 = *local_34;
      if (iVar3 != 0) goto LAB_004a53d1;
LAB_004a56f6:
      QArrayData::deallocate((QArrayData *)local_34,2,4);
      iVar3 = *local_5c;
      if (iVar3 == 0) goto LAB_004a571c;
LAB_004a53f0:
      if (iVar3 != -1) {
        LOCK();
        *local_5c = *local_5c + -1;
        UNLOCK();
        if (*local_5c == 0) goto LAB_004a571c;
      }
      iVar3 = *local_38;
      if (iVar3 != 0) goto LAB_004a540f;
LAB_004a5742:
      pcVar6 = (code *)0x4a575b;
      QArrayData::deallocate((QArrayData *)local_38,2,4);
      iVar3 = *local_58;
      if (iVar3 == 0) goto LAB_004a5768;
LAB_004a542e:
      if (iVar3 != -1) {
        LOCK();
        *local_58 = *local_58 + -1;
        UNLOCK();
        if (*local_58 == 0) goto LAB_004a5768;
      }
      iVar3 = *local_4c;
      if (iVar3 != 0) goto LAB_004a544d;
LAB_004a578e:
      ppiVar15 = (int **)0x2;
      piVar13 = local_4c;
      QArrayData::deallocate((QArrayData *)local_4c,2,4);
      uVar14 = (undefined2)((uint)piVar13 >> 0x10);
      iVar3 = *local_44;
      if (iVar3 == 0) goto LAB_004a57b4;
LAB_004a546c:
      if (iVar3 != -1) {
        LOCK();
        *local_44 = *local_44 + -1;
        UNLOCK();
        if (*local_44 == 0) goto LAB_004a57b4;
      }
    }
    else {
      if (*in_stack_ffffffa0 != -1) {
        LOCK();
        *in_stack_ffffffa0 = *in_stack_ffffffa0 + -1;
        UNLOCK();
        if (*in_stack_ffffffa0 == 0) goto LAB_004a56d0;
      }
      iVar3 = *local_34;
      if (iVar3 == 0) goto LAB_004a56f6;
LAB_004a53d1:
      if (iVar3 != -1) {
        LOCK();
        *local_34 = *local_34 + -1;
        UNLOCK();
        if (*local_34 == 0) goto LAB_004a56f6;
      }
      iVar3 = *local_5c;
      if (iVar3 != 0) goto LAB_004a53f0;
LAB_004a571c:
      pcVar6 = (code *)0x4;
      QArrayData::deallocate((QArrayData *)local_5c,2,4);
      iVar3 = *local_38;
      if (iVar3 == 0) goto LAB_004a5742;
LAB_004a540f:
      if (iVar3 != -1) {
        LOCK();
        *local_38 = *local_38 + -1;
        UNLOCK();
        if (*local_38 == 0) goto LAB_004a5742;
      }
      iVar3 = *local_58;
      if (iVar3 != 0) goto LAB_004a542e;
LAB_004a5768:
      QArrayData::deallocate((QArrayData *)local_58,2,4);
      iVar3 = *local_4c;
      if (iVar3 == 0) goto LAB_004a578e;
LAB_004a544d:
      if (iVar3 != -1) {
        LOCK();
        *local_4c = *local_4c + -1;
        UNLOCK();
        if (*local_4c == 0) goto LAB_004a578e;
      }
      iVar3 = *local_44;
      if (iVar3 != 0) goto LAB_004a546c;
LAB_004a57b4:
      pQVar17 = (QDebug *)0x2;
      piVar16 = local_44;
      QArrayData::deallocate((QArrayData *)local_44,2,4);
    }
    QDateTime::~QDateTime((QDateTime *)piVar16);
    if (*local_54 == 0) {
LAB_004a5870:
      in_stack_ffffffa0 = (int *)0x4;
      in_stack_ffffff9c = (int *)0x2;
      piVar16 = local_54;
      QArrayData::deallocate((QArrayData *)local_54,2,4);
      uVar7 = (undefined2)((uint)piVar16 >> 0x10);
    }
    else if (*local_54 != -1) {
      LOCK();
      *local_54 = *local_54 + -1;
      UNLOCK();
      if (*local_54 == 0) goto LAB_004a5870;
    }
    if (*local_50 == 0) {
LAB_004a5850:
      in_stack_ffffffa0 = (int *)0x4;
      in_stack_ffffff9c = (int *)0x2;
      piVar16 = local_50;
      QArrayData::deallocate((QArrayData *)local_50,2,4);
      uVar7 = (undefined2)((uint)piVar16 >> 0x10);
    }
    else if (*local_50 != -1) {
      LOCK();
      *local_50 = *local_50 + -1;
      UNLOCK();
      if (*local_50 == 0) goto LAB_004a5850;
    }
    QDebug::~QDebug(pQVar17);
    in_stack_ffffff98 = (int *)CONCAT22(uVar7,0x51);
    uVar7 = 0x4a;
    QString::operator=((QString *)((int)this + 0x1c));
    FUN_00401650();
    in_stack_ffffff94 = (QTextStream *)CONCAT22(uVar7,0x51);
    pQVar17 = (QDebug *)0x4a54fc;
    QString::QString((QString *)&local_30);
    local_34 = (int *)QString::fromAscii_helper("TailDetect",10);
    FUN_00401a60((QString *)&local_34,(QString *)&local_30);
    if (*local_34 == 0) {
LAB_004a5661:
      pcVar6 = (code *)0x4;
      QArrayData::deallocate((QArrayData *)local_34,2,4);
    }
    else if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a5661;
    }
    if (*local_30 == 0) {
LAB_004a5570:
      pcVar6 = (code *)0x4a5589;
      QArrayData::deallocate((QArrayData *)local_30,2,4);
    }
    else if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a5570;
    }
  }
  local_30 = (int *)0x2;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = "default";
  (*pcVar6)(&local_30);
  uVar7 = 0x53;
  local_50 = (int *)QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
  pcVar6 = arg_exref;
  QString::arg(&local_50,1,arg_exref,0,10,CONCAT22(uVar14,0x20));
  piVar16 = &local_48;
  QDateTime::currentDateTime();
  local_44 = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
  ppiVar5 = &local_4c;
  QDateTime::toString((QString *)piVar16);
  ppiVar11 = &local_58;
  QString::arg(&local_54,ppiVar5,0,CONCAT22(uVar7,0x20));
  uVar14 = (undefined2)((uint)ppiVar5 >> 0x10);
  local_40 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
  ppiVar5 = &local_40;
  ppiVar12 = &local_5c;
  QString::arg(ppiVar11,ppiVar5,0,CONCAT22(uVar14,0x20));
  uVar14 = (undefined2)((uint)ppiVar5 >> 0x10);
  local_3c = (int *)QString::fromAscii_helper("UpdateMenu",10);
  QString::arg(ppiVar12,&local_3c,0,CONCAT22(uVar14,0x20));
  (*pcVar6)(&stack0xffffffa0,0x1e,0,0,10,0x20);
  iVar3 = 0;
  if (in_stack_ffffff9c != (int *)shared_null_exref) {
    iVar3 = (int)in_stack_ffffff9c + in_stack_ffffff9c[3];
  }
  QString::toLocal8Bit_helper((QChar *)&stack0xffffff98,iVar3);
  pcVar4 = (char *)((int)in_stack_ffffff98 + in_stack_ffffff98[3]);
  pQVar8 = in_stack_ffffff94;
  if (pcVar4 != (char *)0x0) {
    strlen(pcVar4);
  }
  QString::fromUtf8_helper((char *)ppiVar15,(int)pcVar4);
  QTextStream::operator<<(in_stack_ffffff94,(QString *)ppiVar15);
  if (*local_38 == 0) {
LAB_004a5950:
    QArrayData::deallocate((QArrayData *)local_38,2,4);
    QVar1 = pQVar8[0x14];
  }
  else {
    if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_004a5950;
    }
    QVar1 = pQVar8[0x14];
  }
  if (QVar1 != (QTextStream)0x0) {
    QTextStream::operator<<(pQVar8,' ');
  }
  pQVar18 = pQVar8;
  QString::fromUtf8_helper((char *)&local_34,0x53c800);
  QTextStream::operator<<(pQVar8,(QString *)&local_34);
  if (*local_34 == 0) {
LAB_004a5910:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
    QVar1 = pQVar18[0x14];
  }
  else {
    if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a5910;
    }
    QVar1 = pQVar18[0x14];
  }
  if (QVar1 != (QTextStream)0x0) {
    QTextStream::operator<<(pQVar18,' ');
  }
  iVar3 = *(int *)((int)this + 0x1c);
  QDebug::putString((QChar *)(iVar3 + *(int *)(iVar3 + 0xc)),*(uint *)(iVar3 + 4));
  if (pQVar18[0x14] != (QTextStream)0x0) {
    QTextStream::operator<<(pQVar18,' ');
  }
  if (*in_stack_ffffff98 == 0) {
LAB_004a5a50:
    QArrayData::deallocate((QArrayData *)in_stack_ffffff98,1,4);
  }
  else if (*in_stack_ffffff98 != -1) {
    LOCK();
    *in_stack_ffffff98 = *in_stack_ffffff98 + -1;
    UNLOCK();
    if (*in_stack_ffffff98 == 0) goto LAB_004a5a50;
  }
  if (*in_stack_ffffff9c == 0) {
LAB_004a5a30:
    QArrayData::deallocate((QArrayData *)in_stack_ffffff9c,2,4);
  }
  else if (*in_stack_ffffff9c != -1) {
    LOCK();
    *in_stack_ffffff9c = *in_stack_ffffff9c + -1;
    UNLOCK();
    if (*in_stack_ffffff9c == 0) goto LAB_004a5a30;
  }
  if (*in_stack_ffffffa0 == 0) {
LAB_004a5a10:
    QArrayData::deallocate((QArrayData *)in_stack_ffffffa0,2,4);
  }
  else if (*in_stack_ffffffa0 != -1) {
    LOCK();
    *in_stack_ffffffa0 = *in_stack_ffffffa0 + -1;
    UNLOCK();
    if (*in_stack_ffffffa0 == 0) goto LAB_004a5a10;
  }
  if (*local_3c == 0) {
LAB_004a59f0:
    QArrayData::deallocate((QArrayData *)local_3c,2,4);
  }
  else if (*local_3c != -1) {
    LOCK();
    *local_3c = *local_3c + -1;
    UNLOCK();
    if (*local_3c == 0) goto LAB_004a59f0;
  }
  if (*local_5c == 0) {
LAB_004a59d0:
    QArrayData::deallocate((QArrayData *)local_5c,2,4);
  }
  else if (*local_5c != -1) {
    LOCK();
    *local_5c = *local_5c + -1;
    UNLOCK();
    if (*local_5c == 0) goto LAB_004a59d0;
  }
  if (*local_40 == 0) {
LAB_004a59b0:
    QArrayData::deallocate((QArrayData *)local_40,2,4);
  }
  else if (*local_40 != -1) {
    LOCK();
    *local_40 = *local_40 + -1;
    UNLOCK();
    if (*local_40 == 0) goto LAB_004a59b0;
  }
  if (*local_58 == 0) {
LAB_004a5992:
    QArrayData::deallocate((QArrayData *)local_58,2,4);
  }
  else if (*local_58 != -1) {
    LOCK();
    *local_58 = *local_58 + -1;
    UNLOCK();
    if (*local_58 == 0) goto LAB_004a5992;
  }
  if (*local_4c == 0) {
LAB_004a58f0:
    QArrayData::deallocate((QArrayData *)local_4c,2,4);
  }
  else if (*local_4c != -1) {
    LOCK();
    *local_4c = *local_4c + -1;
    UNLOCK();
    if (*local_4c == 0) goto LAB_004a58f0;
  }
  if (*local_44 == 0) {
LAB_004a58d0:
    QArrayData::deallocate((QArrayData *)local_44,2,4);
  }
  else if (*local_44 != -1) {
    LOCK();
    *local_44 = *local_44 + -1;
    UNLOCK();
    if (*local_44 == 0) goto LAB_004a58d0;
  }
  QDateTime::~QDateTime((QDateTime *)piVar16);
  if (*local_54 == 0) {
LAB_004a58b0:
    QArrayData::deallocate((QArrayData *)local_54,2,4);
  }
  else if (*local_54 != -1) {
    LOCK();
    *local_54 = *local_54 + -1;
    UNLOCK();
    if (*local_54 == 0) goto LAB_004a58b0;
  }
  if (*local_50 != 0) {
    if (*local_50 == -1) goto LAB_004a5039;
    LOCK();
    *local_50 = *local_50 + -1;
    UNLOCK();
    if (*local_50 != 0) goto LAB_004a5039;
  }
  QArrayData::deallocate((QArrayData *)local_50,2,4);
LAB_004a5039:
  QDebug::~QDebug(pQVar17);
  QWidget::setWindowFlags(0x4801);
  *(void **)((int)this + 0x24) = param_1;
  FUN_004a4800((void **)this);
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



/* 004a8520 FUN_004a8520 */

/* WARNING: Exceeded maximum restarts with more pending */

void __thiscall FUN_004a8520(void *this,int *param_1)

{
  char cVar1;
  QTextStream *pQVar2;
  undefined2 extraout_var;
  int iVar3;
  undefined4 uVar4;
  int *piVar5;
  char *pcVar6;
  int iVar7;
  int iVar8;
  bool bVar9;
  undefined2 uVar10;
  undefined2 uVar11;
  undefined2 uVar12;
  undefined2 uVar13;
  undefined2 uVar14;
  int **ppiVar15;
  int **ppiVar16;
  QTextStream **ppQVar17;
  code *pcVar18;
  code *local_78;
  QDateTime *local_74;
  int local_70;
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
  
  if (*(int *)(*param_1 + 4) == 0) {
    FUN_004a82a0();
    return;
  }
  QByteArray::mid((int)param_1,0x18);
  local_70 = 0;
  pcVar6 = (char *)((int)local_34 + local_34[3]);
  if ((pcVar6 != (char *)0x0) && (iVar8 = local_34[1], iVar8 != 0)) {
    cVar1 = *pcVar6;
    local_70 = 0;
    while ((cVar1 != '\0' && (iVar7 = local_70 + 1, local_70 = iVar8, iVar8 != iVar7))) {
      cVar1 = pcVar6[iVar7];
      local_70 = iVar7;
    }
  }
  local_30 = (int *)QString::fromAscii_helper(pcVar6,local_70);
  uVar10 = (undefined2)((uint)pcVar6 >> 0x10);
  uVar11 = 0x4a;
  QLabel::setText((QString *)&local_30);
  if (*local_30 == 0) {
LAB_004a8f80:
    uVar11 = 0x4a;
    QArrayData::deallocate((QArrayData *)local_30,2,4);
    iVar8 = *local_34;
    if (iVar8 != 0) goto LAB_004a85fc;
LAB_004a8fa6:
    QArrayData::deallocate((QArrayData *)local_34,1,4);
  }
  else {
    if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a8f80;
    }
    iVar8 = *local_34;
    if (iVar8 == 0) goto LAB_004a8fa6;
LAB_004a85fc:
    if (iVar8 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a8fa6;
    }
  }
  QByteArray::mid((int)param_1,0x30);
  pcVar6 = (char *)((int)local_34 + local_34[3]);
  iVar8 = 0;
  if ((pcVar6 != (char *)0x0) && (iVar7 = local_34[1], iVar7 != 0)) {
    cVar1 = *pcVar6;
    iVar8 = 0;
    while ((cVar1 != '\0' && (iVar3 = iVar8 + 1, iVar8 = iVar7, iVar7 != iVar3))) {
      cVar1 = pcVar6[iVar3];
      iVar8 = iVar3;
    }
  }
  local_30 = (int *)QString::fromAscii_helper(pcVar6,iVar8);
  QLabel::setText((QString *)&local_30);
  if (*local_30 == 0) {
LAB_004a9690:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
    iVar8 = *local_34;
    if (iVar8 != 0) goto LAB_004a86b5;
LAB_004a96b6:
    QArrayData::deallocate((QArrayData *)local_34,1,4);
  }
  else {
    if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a9690;
    }
    iVar8 = *local_34;
    if (iVar8 == 0) goto LAB_004a96b6;
LAB_004a86b5:
    if (iVar8 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a96b6;
    }
  }
  iVar8 = 0;
  piVar5 = param_1;
  QByteArray::mid((int)param_1,0x38);
  uVar14 = (undefined2)((uint)piVar5 >> 0x10);
  pcVar6 = (char *)((int)local_34 + local_34[3]);
  if ((pcVar6 != (char *)0x0) && (iVar7 = local_34[1], iVar7 != 0)) {
    cVar1 = *pcVar6;
    while ((cVar1 != '\0' && (iVar3 = iVar8 + 1, iVar8 = iVar7, iVar7 != iVar3))) {
      cVar1 = pcVar6[iVar3];
      iVar8 = iVar3;
    }
  }
  local_30 = (int *)QString::fromAscii_helper(pcVar6,iVar8);
  FUN_004a7900((QString *)&local_30);
  if (*local_30 == 0) {
LAB_004a96f2:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
  }
  else if (*local_30 != -1) {
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 == 0) goto LAB_004a96f2;
  }
  if (*local_34 == 0) {
LAB_004a96d4:
    QArrayData::deallocate((QArrayData *)local_34,1,4);
  }
  else if (*local_34 != -1) {
    LOCK();
    *local_34 = *local_34 + -1;
    UNLOCK();
    if (*local_34 == 0) goto LAB_004a96d4;
  }
  iVar8 = 0;
  QByteArray::mid((int)param_1,0x40);
  pcVar6 = (char *)((int)local_34 + local_34[3]);
  if ((pcVar6 != (char *)0x0) && (iVar7 = local_34[1], iVar7 != 0)) {
    cVar1 = *pcVar6;
    while ((cVar1 != '\0' && (iVar3 = iVar8 + 1, iVar8 = iVar7, iVar7 != iVar3))) {
      cVar1 = pcVar6[iVar3];
      iVar8 = iVar3;
    }
  }
  local_30 = (int *)QString::fromAscii_helper(pcVar6,iVar8);
  QString::toInt((bool *)0x0,10);
  uVar13 = extraout_var;
  if (*local_30 == 0) {
LAB_004a9710:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
    iVar8 = *local_34;
    if (iVar8 != 0) goto LAB_004a881c;
LAB_004a9736:
    QArrayData::deallocate((QArrayData *)local_34,1,4);
  }
  else {
    if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a9710;
    }
    iVar8 = *local_34;
    if (iVar8 == 0) goto LAB_004a9736;
LAB_004a881c:
    if (iVar8 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a9736;
    }
  }
  QByteArray::mid((int)param_1,0x44);
  pcVar6 = (char *)((int)local_34 + local_34[3]);
  iVar8 = 0;
  if ((pcVar6 != (char *)0x0) && (iVar7 = local_34[1], iVar7 != 0)) {
    cVar1 = *pcVar6;
    iVar8 = 0;
    while ((cVar1 != '\0' && (iVar3 = iVar8 + 1, iVar8 = iVar7, iVar7 != iVar3))) {
      cVar1 = pcVar6[iVar3];
      iVar8 = iVar3;
    }
  }
  local_30 = (int *)QString::fromAscii_helper(pcVar6,iVar8);
  QLabel::setText((QString *)&local_30);
  if (*local_30 == 0) {
LAB_004a9670:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
  }
  else if (*local_30 != -1) {
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 == 0) goto LAB_004a9670;
  }
  if (*local_34 == 0) {
LAB_004a9650:
    QArrayData::deallocate((QArrayData *)local_34,1,4);
  }
  else if (*local_34 != -1) {
    LOCK();
    *local_34 = *local_34 + -1;
    UNLOCK();
    if (*local_34 == 0) goto LAB_004a9650;
  }
  if (*(char *)((int)this + 0x31) == '\0') {
    QLabel::text();
    uVar10 = 0x4a;
    iVar8 = QString::compare_helper((QChar *)((int)local_30 + local_30[3]),local_30[1],"Tail",-1,1);
    if (*local_30 == 0) {
LAB_004a9c72:
      QArrayData::deallocate((QArrayData *)local_30,2,4);
    }
    else if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a9c72;
    }
    if (iVar8 != 0) {
      return;
    }
    uVar4 = 0;
    QByteArray::mid((int)param_1,0);
    uVar11 = (undefined2)((uint)param_1 >> 0x10);
    pcVar6 = (char *)((int)local_30 + local_30[3]);
    local_78 = (code *)0;
    if ((pcVar6 != (char *)0x0) && (iVar8 = local_30[1], iVar8 != 0)) {
      cVar1 = *pcVar6;
      local_78 = (code *)0;
      while ((cVar1 != '\0' && (iVar7 = (int)local_78 + 1, local_78 = (code *)iVar8, iVar8 != iVar7)
             )) {
        cVar1 = pcVar6[iVar7];
        local_78 = (code *)iVar7;
      }
    }
    piVar5 = (int *)QString::fromAscii_helper(pcVar6,(int)local_78);
    uVar14 = (undefined2)((uint)pcVar6 >> 0x10);
    bVar9 = false;
    if (piVar5[1] == 1) {
      bVar9 = *(short *)((int)piVar5 + piVar5[3]) == 0x59;
    }
    if (*piVar5 == 0) {
LAB_004a90d0:
      QArrayData::deallocate((QArrayData *)piVar5,2,4);
      uVar14 = (undefined2)((uint)piVar5 >> 0x10);
    }
    else if (*piVar5 != -1) {
      LOCK();
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (*piVar5 == 0) goto LAB_004a90d0;
    }
    if (*local_30 == 0) {
LAB_004a9100:
      piVar5 = local_30;
      QArrayData::deallocate((QArrayData *)local_30,1,4);
      uVar14 = (undefined2)((uint)piVar5 >> 0x10);
    }
    else if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a9100;
    }
    if (!bVar9) {
      return;
    }
    QString::operator=((QString *)((int)this + 0x1c),CONCAT22(uVar14,0x59));
    FUN_00401650();
    local_30 = *(int **)((int)this + 0x1c);
    if (1 < *local_30 + 1U) {
      LOCK();
      *local_30 = *local_30 + 1;
      UNLOCK();
    }
    local_34 = (int *)QString::fromAscii_helper("TailDetect",10);
    FUN_00401a60((QString *)&local_34,(QString *)&local_30);
    if (*local_34 == 0) {
LAB_004aa050:
      QArrayData::deallocate((QArrayData *)local_34,2,4);
    }
    else if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004aa050;
    }
    if (*local_30 == 0) {
LAB_004aa030:
      QArrayData::deallocate((QArrayData *)local_30,2,4);
    }
    else if (*local_30 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004aa030;
    }
    ppQVar17 = &local_6c;
    local_30 = (int *)0x2;
    local_2c = 0;
    local_28 = 0;
    local_24 = 0;
    local_20 = "default";
    QMessageLogger::info();
    local_68 = (int *)QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
    ppiVar16 = &local_64;
    QString::arg(&local_68,1,0,0,10,CONCAT22(uVar11,0x20),uVar4,&local_68);
    QDateTime::currentDateTime();
    local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
    QDateTime::toString(local_60);
    ppiVar15 = &local_54;
    uVar11 = 0x4a;
    QString::arg(ppiVar16,&local_58,0,CONCAT22(uVar10,0x20));
    local_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
    ppiVar16 = &local_4c;
    uVar10 = 0x4a;
    QString::arg(ppiVar15,&local_50,0,CONCAT22(uVar11,0x20));
    local_48 = (int *)QString::fromAscii_helper("DeviceInformationShow",0x15);
    ppiVar15 = &local_44;
    QString::arg(ppiVar16,&local_48,0,CONCAT22(uVar10,0x20));
    QString::arg(ppiVar15,0x117,0,0,10,0x20);
    iVar8 = 0;
    if (local_40 != (int *)shared_null_exref) {
      iVar8 = (int)local_40 + local_40[3];
    }
    QString::toLocal8Bit_helper((QChar *)&local_3c,iVar8);
    pQVar2 = local_6c;
    pcVar6 = (char *)((int)local_3c + local_3c[3]);
    if (pcVar6 != (char *)0x0) {
      strlen(pcVar6);
    }
    pcVar18 = fromUtf8_helper_exref;
    QString::fromUtf8_helper((char *)&local_38,(int)pcVar6);
    QTextStream::operator<<(pQVar2,(QString *)&local_38);
    if (*local_38 == 0) {
LAB_004a9f90:
      QArrayData::deallocate((QArrayData *)local_38,2,4);
    }
    else if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_004a9f90;
    }
    if (local_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(local_6c,' ');
    }
    (*pcVar18)(&local_34,"The Tail uboot mode is :",0x18);
    QTextStream::operator<<(&local_34);
    if (*local_34 == 0) {
LAB_004a9f70:
      QArrayData::deallocate((QArrayData *)local_34,2,4);
    }
    else if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a9f70;
    }
    if (local_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(local_6c,' ');
    }
    iVar8 = *(int *)((int)this + 0x1c);
    QDebug::putString((QChar *)(iVar8 + *(int *)(iVar8 + 0xc)),*(uint *)(iVar8 + 4));
    if (local_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(local_6c,' ');
    }
    if (*local_3c == 0) {
LAB_004a9f50:
      QArrayData::deallocate((QArrayData *)local_3c,1,4);
    }
    else if (*local_3c != -1) {
      LOCK();
      *local_3c = *local_3c + -1;
      UNLOCK();
      if (*local_3c == 0) goto LAB_004a9f50;
    }
    if (*local_40 == 0) {
LAB_004a9f30:
      QArrayData::deallocate((QArrayData *)local_40,2,4);
    }
    else if (*local_40 != -1) {
      LOCK();
      *local_40 = *local_40 + -1;
      UNLOCK();
      if (*local_40 == 0) goto LAB_004a9f30;
    }
    if (*local_44 == 0) {
LAB_004a9f10:
      QArrayData::deallocate((QArrayData *)local_44,2,4);
    }
    else if (*local_44 != -1) {
      LOCK();
      *local_44 = *local_44 + -1;
      UNLOCK();
      if (*local_44 == 0) goto LAB_004a9f10;
    }
    if (*local_48 == 0) {
LAB_004a9ef0:
      QArrayData::deallocate((QArrayData *)local_48,2,4);
    }
    else if (*local_48 != -1) {
      LOCK();
      *local_48 = *local_48 + -1;
      UNLOCK();
      if (*local_48 == 0) goto LAB_004a9ef0;
    }
    if (*local_4c == 0) {
LAB_004a9ed0:
      QArrayData::deallocate((QArrayData *)local_4c,2,4);
    }
    else if (*local_4c != -1) {
      LOCK();
      *local_4c = *local_4c + -1;
      UNLOCK();
      if (*local_4c == 0) goto LAB_004a9ed0;
    }
    if (*local_50 == 0) {
LAB_004a9eb0:
      QArrayData::deallocate((QArrayData *)local_50,2,4);
    }
    else if (*local_50 != -1) {
      LOCK();
      *local_50 = *local_50 + -1;
      UNLOCK();
      if (*local_50 == 0) goto LAB_004a9eb0;
    }
    if (*local_54 == 0) {
LAB_004aa010:
      QArrayData::deallocate((QArrayData *)local_54,2,4);
    }
    else if (*local_54 != -1) {
      LOCK();
      *local_54 = *local_54 + -1;
      UNLOCK();
      if (*local_54 == 0) goto LAB_004aa010;
    }
    if (*local_58 == 0) {
LAB_004a9ff0:
      QArrayData::deallocate((QArrayData *)local_58,2,4);
    }
    else if (*local_58 != -1) {
      LOCK();
      *local_58 = *local_58 + -1;
      UNLOCK();
      if (*local_58 == 0) goto LAB_004a9ff0;
    }
    if (*local_5c == 0) {
LAB_004a9fd0:
      QArrayData::deallocate((QArrayData *)local_5c,2,4);
    }
    else if (*local_5c != -1) {
      LOCK();
      *local_5c = *local_5c + -1;
      UNLOCK();
      if (*local_5c == 0) goto LAB_004a9fd0;
    }
    QDateTime::~QDateTime((QDateTime *)local_60);
    if (*local_64 == 0) {
LAB_004a9fb0:
      QArrayData::deallocate((QArrayData *)local_64,2,4);
    }
    else if (*local_64 != -1) {
      LOCK();
      *local_64 = *local_64 + -1;
      UNLOCK();
      if (*local_64 == 0) goto LAB_004a9fb0;
    }
    if (*local_68 != 0) {
      if (*local_68 == -1) goto LAB_004a963e;
      LOCK();
      *local_68 = *local_68 + -1;
      UNLOCK();
      if (*local_68 != 0) goto LAB_004a963e;
    }
    QArrayData::deallocate((QArrayData *)local_68,2,4);
LAB_004a963e:
    QDebug::~QDebug((QDebug *)ppQVar17);
    return;
  }
  iVar8 = 0;
  QByteArray::mid((int)param_1,0);
  uVar12 = (undefined2)((uint)param_1 >> 0x10);
  pcVar6 = (char *)((int)local_30 + local_30[3]);
  if ((pcVar6 != (char *)0x0) && (iVar7 = local_30[1], iVar7 != 0)) {
    cVar1 = *pcVar6;
    while ((cVar1 != '\0' && (iVar3 = iVar8 + 1, iVar8 = iVar7, iVar7 != iVar3))) {
      cVar1 = pcVar6[iVar3];
      iVar8 = iVar3;
    }
  }
  uVar4 = QString::fromAscii_helper(pcVar6,iVar8);
  piVar5 = *(int **)((int)this + 0x1c);
  *(undefined4 *)((int)this + 0x1c) = uVar4;
  if (*piVar5 == 0) {
LAB_004a9c20:
    QArrayData::deallocate((QArrayData *)piVar5,2,4);
    iVar8 = *local_30;
    if (iVar8 != 0) goto LAB_004a897b;
LAB_004a9c46:
    QArrayData::deallocate((QArrayData *)local_30,1,4);
    if (*(int *)(*(int *)((int)this + 0x1c) + 4) != 0) goto LAB_004a899b;
LAB_004a97a0:
    QString::operator=((QString *)((int)this + 0x1c),CONCAT22(uVar12,0x51));
    ppQVar17 = &local_6c;
    local_30 = (int *)0x2;
    local_2c = 0;
    local_28 = 0;
    local_24 = 0;
    local_20 = "default";
    QMessageLogger::info();
    local_68 = (int *)QString::fromAscii_helper("%1|[WARNING] [%2] [%3:%4:%5]:",0x1d);
    ppiVar16 = &local_64;
    QString::arg(&local_68,1,0,0,10,CONCAT22(uVar13,0x20));
    QDateTime::currentDateTime();
    local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
    QDateTime::toString(local_60);
    ppiVar15 = &local_54;
    uVar11 = 0x4a;
    QString::arg(ppiVar16,&local_58,0,CONCAT22(uVar10,0x20));
    local_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
    ppiVar16 = &local_4c;
    uVar10 = 0x4a;
    QString::arg(ppiVar15,&local_50,0,CONCAT22(uVar11,0x20));
    local_48 = (int *)QString::fromAscii_helper("DeviceInformationShow",0x15);
    ppiVar15 = &local_44;
    QString::arg(ppiVar16,&local_48,0,CONCAT22(uVar10,0x20));
    QString::arg(ppiVar15,0x109,0,0,10,0x20);
    iVar8 = 0;
    if (local_40 != (int *)shared_null_exref) {
      iVar8 = (int)local_40 + local_40[3];
    }
    QString::toLocal8Bit_helper((QChar *)&local_3c,iVar8);
    pQVar2 = local_6c;
    pcVar6 = (char *)((int)local_3c + local_3c[3]);
    if (pcVar6 != (char *)0x0) {
      strlen(pcVar6);
    }
    pcVar18 = fromUtf8_helper_exref;
    QString::fromUtf8_helper((char *)&local_38,(int)pcVar6);
    local_78 = operator<<_exref;
    QTextStream::operator<<(pQVar2,(QString *)&local_38);
    if (*local_38 == 0) {
LAB_004a9df0:
      QArrayData::deallocate((QArrayData *)local_38,2,4);
    }
    else if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_004a9df0;
    }
    if (local_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(local_6c,' ');
    }
    (*pcVar18)(&local_34,"The config file TailDetect mode is empty! Reset the mode is Q",0x3d);
    QTextStream::operator<<(&local_34);
    if (*local_34 == 0) {
LAB_004a9d90:
      QArrayData::deallocate((QArrayData *)local_34,2,4);
    }
    else if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a9d90;
    }
    if (local_6c[0x14] == (QTextStream)0x0) goto LAB_004a8cbc;
    QTextStream::operator<<(local_6c,' ');
LAB_004a9aba:
    iVar8 = *local_3c;
    if (iVar8 == 0) goto LAB_004a9aca;
LAB_004a8cc9:
    if (iVar8 != -1) {
      LOCK();
      *local_3c = *local_3c + -1;
      UNLOCK();
      if (*local_3c == 0) goto LAB_004a9aca;
    }
    iVar8 = *local_40;
    if (iVar8 != 0) goto LAB_004a8ce8;
LAB_004a9af0:
    QArrayData::deallocate((QArrayData *)local_40,2,4);
    iVar8 = *local_44;
    if (iVar8 == 0) goto LAB_004a9b16;
LAB_004a8d07:
    if (iVar8 != -1) {
      LOCK();
      *local_44 = *local_44 + -1;
      UNLOCK();
      if (*local_44 == 0) goto LAB_004a9b16;
    }
    iVar8 = *local_48;
    if (iVar8 != 0) goto LAB_004a8d26;
LAB_004a9b3c:
    QArrayData::deallocate((QArrayData *)local_48,2,4);
    iVar8 = *local_4c;
    if (iVar8 == 0) goto LAB_004a9b62;
LAB_004a8d45:
    if (iVar8 != -1) {
      LOCK();
      *local_4c = *local_4c + -1;
      UNLOCK();
      if (*local_4c == 0) goto LAB_004a9b62;
    }
    iVar8 = *local_50;
    if (iVar8 != 0) goto LAB_004a8d64;
LAB_004a9b88:
    QArrayData::deallocate((QArrayData *)local_50,2,4);
    iVar8 = *local_54;
    if (iVar8 == 0) goto LAB_004a9bae;
LAB_004a8d83:
    if (iVar8 != -1) {
      LOCK();
      *local_54 = *local_54 + -1;
      UNLOCK();
      if (*local_54 == 0) goto LAB_004a9bae;
    }
    iVar8 = *local_58;
    if (iVar8 != 0) goto LAB_004a8da2;
LAB_004a9bd4:
    QArrayData::deallocate((QArrayData *)local_58,2,4);
    iVar8 = *local_5c;
    if (iVar8 == 0) goto LAB_004a9bfa;
LAB_004a8dc1:
    if (iVar8 != -1) {
      LOCK();
      *local_5c = *local_5c + -1;
      UNLOCK();
      if (*local_5c == 0) goto LAB_004a9bfa;
    }
  }
  else {
    if (*piVar5 != -1) {
      LOCK();
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (*piVar5 == 0) goto LAB_004a9c20;
    }
    iVar8 = *local_30;
    if (iVar8 == 0) goto LAB_004a9c46;
LAB_004a897b:
    if (iVar8 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a9c46;
    }
    if (*(int *)(*(int *)((int)this + 0x1c) + 4) == 0) goto LAB_004a97a0;
LAB_004a899b:
    ppQVar17 = &local_6c;
    local_30 = (int *)0x2;
    local_2c = 0;
    local_28 = 0;
    local_24 = 0;
    local_20 = "default";
    QMessageLogger::info();
    local_68 = (int *)QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
    ppiVar16 = &local_64;
    QString::arg(&local_68,1,0,0,10,CONCAT22(uVar14,0x20));
    QDateTime::currentDateTime();
    local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
    QDateTime::toString(local_60);
    ppiVar15 = &local_54;
    uVar14 = 0x4a;
    QString::arg(ppiVar16,&local_58,0,CONCAT22(uVar11,0x20));
    local_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
    ppiVar16 = &local_4c;
    uVar10 = 0x4a;
    QString::arg(ppiVar15,&local_50,0,CONCAT22(uVar14,0x20));
    local_48 = (int *)QString::fromAscii_helper("DeviceInformationShow",0x15);
    ppiVar15 = &local_44;
    QString::arg(ppiVar16,&local_48,0,CONCAT22(uVar10,0x20));
    QString::arg(ppiVar15,0x10c,0,0,10,0x20);
    iVar8 = 0;
    if (local_40 != (int *)shared_null_exref) {
      iVar8 = (int)local_40 + local_40[3];
    }
    QString::toLocal8Bit_helper((QChar *)&local_3c,iVar8);
    pQVar2 = local_6c;
    pcVar6 = (char *)((int)local_3c + local_3c[3]);
    if (pcVar6 != (char *)0x0) {
      strlen(pcVar6);
    }
    pcVar18 = fromUtf8_helper_exref;
    QString::fromUtf8_helper((char *)&local_38,(int)pcVar6);
    local_78 = operator<<_exref;
    QTextStream::operator<<(pQVar2,(QString *)&local_38);
    if (*local_38 == 0) {
LAB_004a9dd0:
      QArrayData::deallocate((QArrayData *)local_38,2,4);
    }
    else if (*local_38 != -1) {
      LOCK();
      *local_38 = *local_38 + -1;
      UNLOCK();
      if (*local_38 == 0) goto LAB_004a9dd0;
    }
    if (local_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(local_6c,' ');
    }
    (*pcVar18)(&local_34,"The app mode is :",0x11);
    QTextStream::operator<<(&local_34);
    if (*local_34 == 0) {
LAB_004a9db0:
      QArrayData::deallocate((QArrayData *)local_34,2,4);
    }
    else if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a9db0;
    }
    if (local_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(local_6c,' ');
    }
    iVar8 = *(int *)((int)this + 0x1c);
    QDebug::putString((QChar *)(iVar8 + *(int *)(iVar8 + 0xc)),*(uint *)(iVar8 + 4));
    if (local_6c[0x14] != (QTextStream)0x0) {
      QTextStream::operator<<(local_6c,' ');
      goto LAB_004a9aba;
    }
LAB_004a8cbc:
    iVar8 = *local_3c;
    if (iVar8 != 0) goto LAB_004a8cc9;
LAB_004a9aca:
    QArrayData::deallocate((QArrayData *)local_3c,1,4);
    iVar8 = *local_40;
    if (iVar8 == 0) goto LAB_004a9af0;
LAB_004a8ce8:
    if (iVar8 != -1) {
      LOCK();
      *local_40 = *local_40 + -1;
      UNLOCK();
      if (*local_40 == 0) goto LAB_004a9af0;
    }
    iVar8 = *local_44;
    if (iVar8 != 0) goto LAB_004a8d07;
LAB_004a9b16:
    QArrayData::deallocate((QArrayData *)local_44,2,4);
    iVar8 = *local_48;
    if (iVar8 == 0) goto LAB_004a9b3c;
LAB_004a8d26:
    if (iVar8 != -1) {
      LOCK();
      *local_48 = *local_48 + -1;
      UNLOCK();
      if (*local_48 == 0) goto LAB_004a9b3c;
    }
    iVar8 = *local_4c;
    if (iVar8 != 0) goto LAB_004a8d45;
LAB_004a9b62:
    QArrayData::deallocate((QArrayData *)local_4c,2,4);
    iVar8 = *local_50;
    if (iVar8 == 0) goto LAB_004a9b88;
LAB_004a8d64:
    if (iVar8 != -1) {
      LOCK();
      *local_50 = *local_50 + -1;
      UNLOCK();
      if (*local_50 == 0) goto LAB_004a9b88;
    }
    iVar8 = *local_54;
    if (iVar8 != 0) goto LAB_004a8d83;
LAB_004a9bae:
    QArrayData::deallocate((QArrayData *)local_54,2,4);
    iVar8 = *local_58;
    if (iVar8 == 0) goto LAB_004a9bd4;
LAB_004a8da2:
    if (iVar8 != -1) {
      LOCK();
      *local_58 = *local_58 + -1;
      UNLOCK();
      if (*local_58 == 0) goto LAB_004a9bd4;
    }
    iVar8 = *local_5c;
    if (iVar8 != 0) goto LAB_004a8dc1;
LAB_004a9bfa:
    QArrayData::deallocate((QArrayData *)local_5c,2,4);
  }
  local_74 = (QDateTime *)local_60;
  QDateTime::~QDateTime(local_74);
  if (*local_64 == 0) {
LAB_004a9d02:
    QArrayData::deallocate((QArrayData *)local_64,2,4);
  }
  else if (*local_64 != -1) {
    LOCK();
    *local_64 = *local_64 + -1;
    UNLOCK();
    if (*local_64 == 0) goto LAB_004a9d02;
  }
  if (*local_68 == 0) {
LAB_004a9ce4:
    QArrayData::deallocate((QArrayData *)local_68,2,4);
  }
  else if (*local_68 != -1) {
    LOCK();
    *local_68 = *local_68 + -1;
    UNLOCK();
    if (*local_68 == 0) goto LAB_004a9ce4;
  }
  QDebug::~QDebug((QDebug *)ppQVar17);
  FUN_00401650();
  local_30 = *(int **)((int)this + 0x1c);
  if (1 < *local_30 + 1U) {
    LOCK();
    *local_30 = *local_30 + 1;
    UNLOCK();
  }
  local_34 = (int *)QString::fromAscii_helper("TailDetect",10);
  FUN_00401a60((QString *)&local_34,(QString *)&local_30);
  if (*local_34 == 0) {
LAB_004a9ca0:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
    iVar8 = *local_30;
    if (iVar8 != 0) goto LAB_004a8e9c;
LAB_004a9cc6:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
  }
  else {
    if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a9ca0;
    }
    iVar8 = *local_30;
    if (iVar8 == 0) goto LAB_004a9cc6;
LAB_004a8e9c:
    if (iVar8 != -1) {
      LOCK();
      *local_30 = *local_30 + -1;
      UNLOCK();
      if (*local_30 == 0) goto LAB_004a9cc6;
    }
  }
  local_30 = (int *)0x2;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = "default";
  QMessageLogger::debug();
  (*pcVar18)(&local_34,"Devicemodel:",0xc);
  (*local_78)(&local_34);
  if (*local_34 == 0) {
LAB_004a9d20:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
    cVar1 = *(char *)(local_38 + 5);
  }
  else {
    if (*local_34 != -1) {
      LOCK();
      *local_34 = *local_34 + -1;
      UNLOCK();
      if (*local_34 == 0) goto LAB_004a9d20;
    }
    cVar1 = *(char *)(local_38 + 5);
  }
  if (cVar1 != '\0') {
    QTextStream::operator<<((QTextStream *)local_38,' ');
  }
  iVar8 = *(int *)((int)this + 0x1c);
  QDebug::putString((QChar *)(iVar8 + *(int *)(iVar8 + 0xc)),*(uint *)(iVar8 + 4));
  if (*(char *)(local_38 + 5) != '\0') {
    QTextStream::operator<<((QTextStream *)local_38,' ');
  }
  QDebug::~QDebug((QDebug *)&local_38);
  return;
}



/* 004aae50 FUN_004aae50 */

void __fastcall FUN_004aae50(QString *param_1)

{
  QTextStream QVar1;
  int *piVar2;
  QTextStream *pQVar3;
  int *piVar4;
  int iVar5;
  char *pcVar6;
  int **ppiVar7;
  undefined2 uVar8;
  undefined4 in_stack_ffffff48;
  undefined2 uVar9;
  code *pcVar10;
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
  
  uVar9 = (undefined2)((uint)in_stack_ffffff48 >> 0x10);
  local_70 = (int *)shared_null_exref;
  QLabel::clear();
  FUN_004a8300(&local_44,param_1);
  piVar4 = local_44;
  piVar2 = local_70;
  local_70 = local_44;
  local_44 = piVar2;
  if (*piVar2 == 0) {
LAB_004aaed2:
    QArrayData::deallocate((QArrayData *)piVar2,2,4);
    iVar5 = local_70[1];
  }
  else {
    if (*piVar2 != -1) {
      LOCK();
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (*piVar2 == 0) goto LAB_004aaed2;
    }
    iVar5 = piVar4[1];
    local_70 = piVar4;
  }
  if (iVar5 == 0) {
    iVar5 = *local_70;
    goto joined_r0x004ab948;
  }
  local_30 = (int *)0x2;
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = "default";
  QMessageLogger::info();
  uVar8 = 0x53;
  local_68 = (int *)QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
  QString::arg(&local_68,5,0,0,10,CONCAT22(uVar9,0x20));
  QDateTime::currentDateTime();
  local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
  QDateTime::toString(local_60);
  ppiVar7 = &local_58;
  QString::arg(&local_64,ppiVar7,0,CONCAT22(uVar8,0x20));
  uVar9 = (undefined2)((uint)ppiVar7 >> 0x10);
  local_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
  ppiVar7 = &local_50;
  QString::arg(&local_54,ppiVar7,0,CONCAT22(uVar9,0x20));
  uVar9 = (undefined2)((uint)ppiVar7 >> 0x10);
  local_48 = (int *)QString::fromAscii_helper("GetUpdateFileDataSlots",0x16);
  QString::arg(&local_4c,&local_48,0,CONCAT22(uVar9,0x20));
  QString::arg(&local_44,0xad,0,0,10,0x20);
  iVar5 = 0;
  if (local_38 != (int *)shared_null_exref) {
    iVar5 = (int)local_38 + local_38[3];
  }
  QString::toLocal8Bit_helper((QChar *)&local_34,iVar5);
  pQVar3 = local_6c;
  pcVar6 = (char *)((int)local_34 + local_34[3]);
  if (pcVar6 != (char *)0x0) {
    strlen(pcVar6);
  }
  QString::fromUtf8_helper((char *)&local_40,(int)pcVar6);
  QTextStream::operator<<(pQVar3,(QString *)&local_40);
  if (*local_40 == 0) {
LAB_004abb50:
    QArrayData::deallocate((QArrayData *)local_40,2,4);
    QVar1 = local_6c[0x14];
  }
  else {
    if (*local_40 != -1) {
      LOCK();
      *local_40 = *local_40 + -1;
      UNLOCK();
      if (*local_40 == 0) goto LAB_004abb50;
    }
    QVar1 = local_6c[0x14];
  }
  if (QVar1 != (QTextStream)0x0) {
    QTextStream::operator<<(local_6c,' ');
  }
  pQVar3 = local_6c;
  QString::fromUtf8_helper((char *)&local_3c,0x53ca0b);
  QTextStream::operator<<(pQVar3,(QString *)&local_3c);
  if (*local_3c == 0) {
LAB_004abb10:
    QArrayData::deallocate((QArrayData *)local_3c,2,4);
    QVar1 = local_6c[0x14];
  }
  else {
    if (*local_3c != -1) {
      LOCK();
      *local_3c = *local_3c + -1;
      UNLOCK();
      if (*local_3c == 0) goto LAB_004abb10;
    }
    QVar1 = local_6c[0x14];
  }
  if (QVar1 != (QTextStream)0x0) {
    QTextStream::operator<<(local_6c,' ');
  }
  QDebug::putString((QChar *)((int)local_70 + local_70[3]),local_70[1]);
  if (local_6c[0x14] != (QTextStream)0x0) {
    QTextStream::operator<<(local_6c,' ');
  }
  if (*local_34 == 0) {
LAB_004abaf0:
    QArrayData::deallocate((QArrayData *)local_34,1,4);
  }
  else if (*local_34 != -1) {
    LOCK();
    *local_34 = *local_34 + -1;
    UNLOCK();
    if (*local_34 == 0) goto LAB_004abaf0;
  }
  if (*local_38 == 0) {
LAB_004abad0:
    QArrayData::deallocate((QArrayData *)local_38,2,4);
  }
  else if (*local_38 != -1) {
    LOCK();
    *local_38 = *local_38 + -1;
    UNLOCK();
    if (*local_38 == 0) goto LAB_004abad0;
  }
  if (*local_44 == 0) {
LAB_004abab0:
    QArrayData::deallocate((QArrayData *)local_44,2,4);
  }
  else if (*local_44 != -1) {
    LOCK();
    *local_44 = *local_44 + -1;
    UNLOCK();
    if (*local_44 == 0) goto LAB_004abab0;
  }
  if (*local_48 == 0) {
LAB_004aba90:
    QArrayData::deallocate((QArrayData *)local_48,2,4);
  }
  else if (*local_48 != -1) {
    LOCK();
    *local_48 = *local_48 + -1;
    UNLOCK();
    if (*local_48 == 0) goto LAB_004aba90;
  }
  if (*local_4c == 0) {
LAB_004aba70:
    QArrayData::deallocate((QArrayData *)local_4c,2,4);
  }
  else if (*local_4c != -1) {
    LOCK();
    *local_4c = *local_4c + -1;
    UNLOCK();
    if (*local_4c == 0) goto LAB_004aba70;
  }
  if (*local_50 == 0) {
LAB_004aba50:
    QArrayData::deallocate((QArrayData *)local_50,2,4);
  }
  else if (*local_50 != -1) {
    LOCK();
    *local_50 = *local_50 + -1;
    UNLOCK();
    if (*local_50 == 0) goto LAB_004aba50;
  }
  if (*local_54 == 0) {
LAB_004aba30:
    QArrayData::deallocate((QArrayData *)local_54,2,4);
  }
  else if (*local_54 != -1) {
    LOCK();
    *local_54 = *local_54 + -1;
    UNLOCK();
    if (*local_54 == 0) goto LAB_004aba30;
  }
  if (*local_58 == 0) {
LAB_004aba10:
    QArrayData::deallocate((QArrayData *)local_58,2,4);
  }
  else if (*local_58 != -1) {
    LOCK();
    *local_58 = *local_58 + -1;
    UNLOCK();
    if (*local_58 == 0) goto LAB_004aba10;
  }
  if (*local_5c == 0) {
LAB_004ab9f0:
    QArrayData::deallocate((QArrayData *)local_5c,2,4);
  }
  else if (*local_5c != -1) {
    LOCK();
    *local_5c = *local_5c + -1;
    UNLOCK();
    if (*local_5c == 0) goto LAB_004ab9f0;
  }
  pcVar10 = ~QDateTime_exref;
  QDateTime::~QDateTime((QDateTime *)local_60);
  uVar9 = (undefined2)((uint)pcVar10 >> 0x10);
  if (*local_64 == 0) {
LAB_004ab9d0:
    QArrayData::deallocate((QArrayData *)local_64,2,4);
  }
  else if (*local_64 != -1) {
    LOCK();
    *local_64 = *local_64 + -1;
    UNLOCK();
    if (*local_64 == 0) goto LAB_004ab9d0;
  }
  if (*local_68 == 0) {
LAB_004ab9b1:
    QArrayData::deallocate((QArrayData *)local_68,2,4);
  }
  else if (*local_68 != -1) {
    LOCK();
    *local_68 = *local_68 + -1;
    UNLOCK();
    if (*local_68 == 0) goto LAB_004ab9b1;
  }
  QDebug::~QDebug((QDebug *)&local_6c);
  QByteArray::clear();
  local_34 = local_70;
  if (1 < *local_70 + 1U) {
    LOCK();
    *local_70 = *local_70 + 1;
    UNLOCK();
  }
  FUN_004aad70(&local_30,param_1,(QString *)&local_34);
  piVar2 = *(int **)(param_1 + 0x28);
  *(int **)(param_1 + 0x28) = local_30;
  local_30 = piVar2;
  if (*piVar2 == 0) {
LAB_004ab990:
    QArrayData::deallocate((QArrayData *)piVar2,1,4);
  }
  else if (*piVar2 != -1) {
    LOCK();
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (*piVar2 == 0) goto LAB_004ab990;
  }
  if (*local_34 == 0) {
LAB_004ab972:
    QArrayData::deallocate((QArrayData *)local_34,2,4);
  }
  else if (*local_34 != -1) {
    LOCK();
    *local_34 = *local_34 + -1;
    UNLOCK();
    if (*local_34 == 0) goto LAB_004ab972;
  }
  if (*(int *)(*(int *)(param_1 + 0x28) + 4) == 0) goto LAB_004ab930;
  QLabel::text();
  iVar5 = QString::compare_helper((QChar *)((int)local_30 + local_30[3]),local_30[1],"Tail",-1,1);
  if (*local_30 == 0) {
LAB_004abc73:
    QArrayData::deallocate((QArrayData *)local_30,2,4);
  }
  else if (*local_30 != -1) {
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 == 0) goto LAB_004abc73;
  }
  if (iVar5 == 0) {
    QLabel::clear();
    iVar5 = *(int *)(param_1 + 0x1c);
    if ((*(int *)(iVar5 + 4) != 1) ||
       (*(short *)(iVar5 + *(int *)(iVar5 + 0xc)) !=
        (short)*(char *)(*(int *)(param_1 + 0x28) + 0x300 + *(int *)(*(int *)(param_1 + 0x28) + 0xc)
                        ))) {
      local_30 = (int *)0x2;
      local_2c = 0;
      local_28 = 0;
      local_24 = 0;
      local_20 = "default";
      QMessageLogger::info();
      uVar8 = 0x53;
      local_68 = (int *)QString::fromAscii_helper("%1|[DEBUG][%2] [%3:%4:%5]:",0x1a);
      QString::arg(&local_68,1,0,0,10,CONCAT22(uVar9,0x20));
      QDateTime::currentDateTime();
      local_5c = (int *)QString::fromAscii_helper("yyyy-MM-dd HH:mm:ss",0x13);
      QDateTime::toString(local_60);
      ppiVar7 = &local_58;
      QString::arg(&local_64,ppiVar7,0,CONCAT22(uVar8,0x20));
      uVar9 = (undefined2)((uint)ppiVar7 >> 0x10);
      local_50 = (int *)QString::fromAscii_helper("updatemenu.cpp",0xe);
      ppiVar7 = &local_50;
      QString::arg(&local_54,ppiVar7,0,CONCAT22(uVar9,0x20));
      uVar9 = (undefined2)((uint)ppiVar7 >> 0x10);
      local_48 = (int *)QString::fromAscii_helper("GetUpdateFileDataSlots",0x16);
      QString::arg(&local_4c,&local_48,0,CONCAT22(uVar9,0x20));
      QString::arg(&local_44,0xbb,0,0,10,0x20);
      iVar5 = 0;
      if (local_40 != (int *)shared_null_exref) {
        iVar5 = (int)local_40 + local_40[3];
      }
      QString::toLocal8Bit_helper((QChar *)&local_3c,iVar5);
      pQVar3 = local_6c;
      pcVar6 = (char *)((int)local_3c + local_3c[3]);
      if (pcVar6 != (char *)0x0) {
        strlen(pcVar6);
      }
      QString::fromUtf8_helper((char *)&local_38,(int)pcVar6);
      QTextStream::operator<<(pQVar3,(QString *)&local_38);
      if (*local_38 == 0) {
LAB_004abd10:
        QArrayData::deallocate((QArrayData *)local_38,2,4);
      }
      else if (*local_38 != -1) {
        LOCK();
        *local_38 = *local_38 + -1;
        UNLOCK();
        if (*local_38 == 0) goto LAB_004abd10;
      }
      if (local_6c[0x14] != (QTextStream)0x0) {
        QTextStream::operator<<(local_6c,' ');
      }
      pQVar3 = local_6c;
      QString::fromUtf8_helper((char *)&local_34,0x53c8eb);
      QTextStream::operator<<(pQVar3,(QString *)&local_34);
      if (*local_34 == 0) {
LAB_004abd90:
        QArrayData::deallocate((QArrayData *)local_34,2,4);
      }
      else if (*local_34 != -1) {
        LOCK();
        *local_34 = *local_34 + -1;
        UNLOCK();
        if (*local_34 == 0) goto LAB_004abd90;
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
      if (*local_3c == 0) {
LAB_004abd70:
        QArrayData::deallocate((QArrayData *)local_3c,1,4);
      }
      else if (*local_3c != -1) {
        LOCK();
        *local_3c = *local_3c + -1;
        UNLOCK();
        if (*local_3c == 0) goto LAB_004abd70;
      }
      if (*local_40 == 0) {
LAB_004abd50:
        QArrayData::deallocate((QArrayData *)local_40,2,4);
      }
      else if (*local_40 != -1) {
        LOCK();
        *local_40 = *local_40 + -1;
        UNLOCK();
        if (*local_40 == 0) goto LAB_004abd50;
      }
      if (*local_44 == 0) {
LAB_004abd30:
        QArrayData::deallocate((QArrayData *)local_44,2,4);
      }
      else if (*local_44 != -1) {
        LOCK();
        *local_44 = *local_44 + -1;
        UNLOCK();
        if (*local_44 == 0) goto LAB_004abd30;
      }
      if (*local_48 == 0) {
LAB_004abe90:
        QArrayData::deallocate((QArrayData *)local_48,2,4);
      }
      else if (*local_48 != -1) {
        LOCK();
        *local_48 = *local_48 + -1;
        UNLOCK();
        if (*local_48 == 0) goto LAB_004abe90;
      }
      if (*local_4c == 0) {
LAB_004abe70:
        QArrayData::deallocate((QArrayData *)local_4c,2,4);
      }
      else if (*local_4c != -1) {
        LOCK();
        *local_4c = *local_4c + -1;
        UNLOCK();
        if (*local_4c == 0) goto LAB_004abe70;
      }
      if (*local_50 == 0) {
LAB_004abe50:
        QArrayData::deallocate((QArrayData *)local_50,2,4);
      }
      else if (*local_50 != -1) {
        LOCK();
        *local_50 = *local_50 + -1;
        UNLOCK();
        if (*local_50 == 0) goto LAB_004abe50;
      }
      if (*local_54 == 0) {
LAB_004abe30:
        QArrayData::deallocate((QArrayData *)local_54,2,4);
      }
      else if (*local_54 != -1) {
        LOCK();
        *local_54 = *local_54 + -1;
        UNLOCK();
        if (*local_54 == 0) goto LAB_004abe30;
      }
      if (*local_58 == 0) {
LAB_004abe10:
        QArrayData::deallocate((QArrayData *)local_58,2,4);
      }
      else if (*local_58 != -1) {
        LOCK();
        *local_58 = *local_58 + -1;
        UNLOCK();
        if (*local_58 == 0) goto LAB_004abe10;
      }
      if (*local_5c == 0) {
LAB_004abdf0:
        QArrayData::deallocate((QArrayData *)local_5c,2,4);
      }
      else if (*local_5c != -1) {
        LOCK();
        *local_5c = *local_5c + -1;
        UNLOCK();
        if (*local_5c == 0) goto LAB_004abdf0;
      }
      QDateTime::~QDateTime((QDateTime *)local_60);
      if (*local_64 == 0) {
LAB_004abdd0:
        QArrayData::deallocate((QArrayData *)local_64,2,4);
      }
      else if (*local_64 != -1) {
        LOCK();
        *local_64 = *local_64 + -1;
        UNLOCK();
        if (*local_64 == 0) goto LAB_004abdd0;
      }
      if (*local_68 == 0) {
LAB_004abdb0:
        QArrayData::deallocate((QArrayData *)local_68,2,4);
      }
      else if (*local_68 != -1) {
        LOCK();
        *local_68 = *local_68 + -1;
        UNLOCK();
        if (*local_68 == 0) goto LAB_004abdb0;
      }
      QDebug::~QDebug((QDebug *)&local_6c);
      QLineEdit::clear();
      QMetaObject::tr(&DAT_0052c254,&DAT_0053ca1f,0);
      QLabel::setText((QString *)&local_30);
      if (*local_30 == 0) {
LAB_004abca5:
        QArrayData::deallocate((QArrayData *)local_30,2,4);
      }
      else if (*local_30 != -1) {
        LOCK();
        *local_30 = *local_30 + -1;
        UNLOCK();
        if (*local_30 == 0) goto LAB_004abca5;
      }
LAB_004ab930:
      QByteArray::clear();
      iVar5 = *local_70;
joined_r0x004ab948:
      if (iVar5 != 0) {
        if (iVar5 == -1) {
          return;
        }
        LOCK();
        *local_70 = *local_70 + -1;
        UNLOCK();
        if (*local_70 != 0) {
          return;
        }
      }
      QArrayData::deallocate((QArrayData *)local_70,2,4);
      return;
    }
  }
  QMetaObject::tr(&DAT_0052c254,&DAT_0053ca34,0);
  QLabel::setText((QString *)&local_30);
  if (*local_30 != 0) {
    if (*local_30 == -1) goto LAB_004abc22;
    LOCK();
    *local_30 = *local_30 + -1;
    UNLOCK();
    if (*local_30 != 0) goto LAB_004abc22;
  }
  QArrayData::deallocate((QArrayData *)local_30,2,4);
LAB_004abc22:
  QLineEdit::setText((QString *)&local_70);
  if (*local_70 != 0) {
    if (*local_70 == -1) {
      return;
    }
    LOCK();
    *local_70 = *local_70 + -1;
    UNLOCK();
    if (*local_70 != 0) {
      return;
    }
  }
  QArrayData::deallocate((QArrayData *)local_70,2,4);
  return;
}



/* 004c1990 FUN_004c1990 */
/* Exception while decompiling 004c1990: process: timeout
 */

/* 004d7230 FUN_004d7230 */

void __thiscall FUN_004d7230(void *this,QWidget *param_1)

{
  int iVar1;
  QLineEdit *this_00;
  QPushButton *this_01;
  void *pvVar2;
  QProgressBar *this_02;
  QLabel *this_03;
  code *pcVar3;
  code *pcVar4;
  QWidget *pQVar5;
  int *piVar6;
  code *pcVar7;
  char *pcVar8;
  code *pcVar9;
  int *piVar10;
  int *piVar11;
  int *piVar12;
  int *piVar13;
  int *in_stack_ffffffd4;
  int *piVar14;
  int *piVar15;
  int *piVar16;
  int *piVar17;
  int *piVar18;
  int *piVar19;
  
  QObject::objectName();
  iVar1 = in_stack_ffffffd4[1];
  if (*in_stack_ffffffd4 == 0) {
LAB_004d8970:
    QArrayData::deallocate((QArrayData *)in_stack_ffffffd4,2,4);
    pcVar9 = fromUtf8_helper_exref;
  }
  else {
    pcVar9 = fromUtf8_helper_exref;
    if (*in_stack_ffffffd4 != -1) {
      LOCK();
      *in_stack_ffffffd4 = *in_stack_ffffffd4 + -1;
      UNLOCK();
      pcVar9 = fromUtf8_helper_exref;
      if (*in_stack_ffffffd4 == 0) goto LAB_004d8970;
    }
  }
  fromUtf8_helper_exref = pcVar9;
  if (iVar1 == 0) {
    QString::fromUtf8_helper(&stack0xffffffd4,0x53c31c);
    QObject::setObjectName((QString *)&stack0xffffffd4);
    if (*in_stack_ffffffd4 == 0) {
LAB_004d8950:
      QArrayData::deallocate((QArrayData *)in_stack_ffffffd4,2,4);
    }
    else if (*in_stack_ffffffd4 != -1) {
      LOCK();
      *in_stack_ffffffd4 = *in_stack_ffffffd4 + -1;
      UNLOCK();
      if (*in_stack_ffffffd4 == 0) goto LAB_004d8950;
    }
  }
  piVar14 = (int *)&DAT_00000342;
  QWidget::resize((QSize *)&stack0xffffffd4);
  (*pcVar9)(&stack0xffffffd4,"background-color: rgb(23, 27, 30);",0x22);
  pcVar3 = setStyleSheet_exref;
  QWidget::setStyleSheet((QString *)&stack0xffffffd4);
  if (*piVar14 == 0) {
LAB_004d8a80:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8a80;
  }
  this_00 = (QLineEdit *)operator_new(0x18);
  QLineEdit::QLineEdit(this_00,param_1);
  *(QLineEdit **)this = this_00;
  (*pcVar9)(&stack0xffffffd4,"updatepath",10);
  pcVar7 = setObjectName_exref;
  QObject::setObjectName((QString *)&stack0xffffffd4);
  if (*piVar14 == 0) {
LAB_004d8b00:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8b00;
  }
  piVar14 = (int *)&DAT_00000050;
  pcVar4 = setGeometry_exref;
  QWidget::setGeometry((QRect *)&stack0xffffffd4);
  QFont::QFont((QFont *)&stack0xffffffcc);
  QFont::setPointSize(0x10);
  QWidget::setFont((QFont *)&stack0xffffffcc);
  (*pcVar9)(&stack0xffffffd4,"color: rgb(255, 255, 255);",0x1a);
  (*pcVar3)(&stack0xffffffd4);
  if (*piVar14 == 0) {
LAB_004d8ae0:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8ae0;
  }
  QLineEdit::setReadOnly(true);
  this_01 = (QPushButton *)operator_new(0x18);
  QPushButton::QPushButton(this_01,param_1);
  *(QPushButton **)((int)this + 4) = this_01;
  (*pcVar9)(&stack0xffffffd4,"browse",6);
  (*pcVar7)(&stack0xffffffd4);
  if (*piVar14 == 0) {
LAB_004d8ac0:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8ac0;
  }
  piVar14 = (int *)&DAT_00000276;
  (*pcVar4)(&stack0xffffffd4);
  (*pcVar9)(&stack0xffffffd4,"color: rgb(255, 255, 255);\nbackground-color: rgb(54,59,62)",
            *(undefined4 *)((int)this + 4));
  (*pcVar3)(&stack0xffffffd4);
  if (*piVar14 == 0) {
LAB_004d8aa0:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8aa0;
  }
  pcVar4 = (code *)0x4d750c;
  operator_new(0x18);
  pQVar5 = param_1;
  (*pcVar4)();
  *(QWidget **)((int)this + 8) = pQVar5;
  pcVar4 = (code *)&DAT_00000006;
  (*pcVar9)(&stack0xffffffd4,"update");
  (*pcVar7)(&stack0xffffffd4);
  if (*piVar14 == 0) {
LAB_004d8c00:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8c00;
  }
  piVar15 = (int *)&DAT_00000118;
  (*pcVar4)(&stack0xffffffd4);
  (*pcVar9)(&stack0xffffffd4,
            "QPushButton#update:disabled{\ncolor: rgb(99, 99, 99);\nbackground-color: rgb(54,59,62)\n}\nQPushButton#update:!disabled{\ncolor: rgb(255, 255, 255);\nbackground-color: rgb(54,59,62)\n}"
            ,0xb1);
  piVar14 = (int *)0x4d75cc;
  (*pcVar3)(&stack0xffffffd4);
  piVar6 = piVar15;
  if (*piVar15 == 0) {
LAB_004d8be0:
    QArrayData::deallocate((QArrayData *)piVar15,2,4);
    piVar14 = piVar15;
  }
  else if (*piVar15 != -1) {
    LOCK();
    *piVar15 = *piVar15 + -1;
    UNLOCK();
    if (*piVar15 == 0) goto LAB_004d8be0;
  }
  pvVar2 = operator_new(0x18);
  (*(code *)piVar14)(param_1);
  *(void **)((int)this + 0xc) = pvVar2;
  pcVar8 = "checkupdate";
  (*pcVar9)(&stack0xffffffd4,"checkupdate",0xb);
  piVar15 = (int *)&stack0xffffffd4;
  (*(code *)pcVar8)();
  if (*piVar6 == 0) {
LAB_004d8bc0:
    piVar15 = (int *)0x2;
    piVar14 = (int *)0x4d8bd9;
    QArrayData::deallocate((QArrayData *)piVar6,2,4);
  }
  else if (*piVar6 != -1) {
    LOCK();
    *piVar6 = *piVar6 + -1;
    UNLOCK();
    if (*piVar6 == 0) goto LAB_004d8bc0;
  }
  pcVar3 = setEnabled_exref;
  QWidget::setEnabled(false);
  piVar16 = (int *)&DAT_000001d6;
  (*(code *)piVar15)(&stack0xffffffd4);
  pcVar8 = 
  "QPushButton#checkupdate:disabled{\ncolor: rgb(99, 99, 99);\nbackground-color: rgb(54,59,62)\n}\nQPushButton#checkupdate:!disabled{\ncolor: rgb(255, 255, 255);\nbackground-color: rgb(54,59,62)\n}"
  ;
  (*pcVar9)(&stack0xffffffd4,
            "QPushButton#checkupdate:disabled{\ncolor: rgb(99, 99, 99);\nbackground-color: rgb(54,59,62)\n}\nQPushButton#checkupdate:!disabled{\ncolor: rgb(255, 255, 255);\nbackground-color: rgb(54,59,62)\n}"
            ,0xbb);
  piVar6 = (int *)0x4d76d4;
  piVar15 = (int *)&stack0xffffffd4;
  (*(code *)pcVar8)();
  piVar17 = piVar16;
  if (*piVar16 == 0) {
LAB_004d8ba0:
    piVar15 = (int *)0x2;
    QArrayData::deallocate((QArrayData *)piVar16,2,4);
    piVar6 = piVar16;
  }
  else if (*piVar16 != -1) {
    LOCK();
    *piVar16 = *piVar16 + -1;
    UNLOCK();
    if (*piVar16 == 0) goto LAB_004d8ba0;
  }
  this_02 = (QProgressBar *)operator_new(0x18);
  QProgressBar::QProgressBar(this_02,param_1);
  *(QProgressBar **)((int)this + 0x10) = this_02;
  (*pcVar9)(&stack0xffffffd4,"progressBar");
  piVar16 = (int *)0x4d7745;
  (*(code *)piVar15)(&stack0xffffffd4);
  if (*piVar17 == 0) {
LAB_004d8b80:
    piVar15 = (int *)0x4d8b99;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
    piVar16 = piVar17;
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8b80;
  }
  piVar17 = (int *)&DAT_00000064;
  (*(code *)piVar6)();
  (*pcVar9)(&stack0xffffffd4);
  (*(code *)piVar16)(&stack0xffffffd4);
  if (*piVar17 == 0) {
LAB_004d8b60:
    piVar16 = (int *)0x4d8b79;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8b60;
  }
  QProgressBar::setValue(0);
  QProgressBar::setOrientation(1);
  QProgressBar::setTextDirection(0);
  pvVar2 = operator_new(0x18);
  (*(code *)piVar14)();
  *(void **)((int)this + 0x14) = pvVar2;
  (*pcVar9)();
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8b40:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8b40;
  }
  (*pcVar3)();
  piVar17 = (int *)&DAT_00000050;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8b20:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8b20;
  }
  this_03 = (QLabel *)operator_new(0x18);
  pcVar3 = QLabel_exref;
  QLabel::QLabel(this_03,param_1,0);
  *(QLabel **)((int)this + 0x18) = this_03;
  (*pcVar9)();
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d9000:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d9000;
  }
  piVar17 = (int *)&DAT_00000050;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8fe0:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8fe0;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x1c) = pvVar2;
  (*pcVar9)();
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8fc0:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8fc0;
  }
  piVar17 = (int *)&DAT_000000aa;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8fa0:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8fa0;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x20) = pvVar2;
  (*pcVar9)();
  piVar10 = (int *)0x4d7b69;
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8f80:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
    piVar10 = piVar17;
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8f80;
  }
  piVar17 = (int *)&DAT_0000010e;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8f60:
    piVar10 = (int *)0x4d8f79;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8f60;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x24) = pvVar2;
  (*pcVar9)();
  piVar11 = (int *)0x4d7c5f;
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8f40:
    piVar10 = (int *)0x4d8f59;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
    piVar11 = piVar17;
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8f40;
  }
  piVar17 = (int *)&DAT_0000015e;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8f20:
    piVar11 = (int *)0x4d8f39;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8f20;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x28) = pvVar2;
  (*pcVar9)();
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8f00:
    piVar11 = (int *)0x4d8f19;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8f00;
  }
  piVar17 = (int *)&DAT_000001cc;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8ee0:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8ee0;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x2c) = pvVar2;
  (*pcVar9)();
  piVar12 = (int *)0x4d7e4b;
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8ec0:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
    piVar12 = piVar17;
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8ec0;
  }
  piVar17 = (int *)&DAT_0000023a;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8ea0:
    piVar12 = (int *)0x4d8eb9;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8ea0;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x30) = pvVar2;
  (*pcVar9)();
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8e80:
    piVar12 = (int *)0x4d8e99;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8e80;
  }
  piVar17 = (int *)&DAT_0000000a;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8e60:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8e60;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x34) = pvVar2;
  (*pcVar9)();
  piVar13 = (int *)0x4d8037;
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8e40:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
    piVar13 = piVar17;
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8e40;
  }
  piVar17 = (int *)&DAT_00000050;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar17 == 0) {
LAB_004d8e20:
    piVar13 = (int *)0x4d8e39;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8e20;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x38) = pvVar2;
  (*pcVar9)();
  (*(code *)piVar15)();
  if (*piVar17 == 0) {
LAB_004d8e00:
    piVar13 = (int *)0x4d8e19;
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8e00;
  }
  piVar18 = (int *)&DAT_000000aa;
  (*(code *)piVar6)();
  (*pcVar9)();
  piVar17 = (int *)0x4d81a8;
  (*(code *)piVar16)();
  piVar19 = piVar18;
  if (*piVar18 == 0) {
LAB_004d8de0:
    QArrayData::deallocate((QArrayData *)piVar18,2,4);
    piVar17 = piVar18;
  }
  else if (*piVar18 != -1) {
    LOCK();
    *piVar18 = *piVar18 + -1;
    UNLOCK();
    if (*piVar18 == 0) goto LAB_004d8de0;
  }
  pvVar2 = operator_new(0x18);
  (*(code *)piVar14)();
  *(void **)((int)this + 0x3c) = pvVar2;
  (*pcVar9)();
  piVar14 = (int *)0x4d821b;
  (*(code *)piVar15)();
  if (*piVar19 == 0) {
LAB_004d8dc0:
    piVar17 = (int *)0x4d8dd9;
    QArrayData::deallocate((QArrayData *)piVar19,2,4);
    piVar14 = piVar19;
  }
  else if (*piVar19 != -1) {
    LOCK();
    *piVar19 = *piVar19 + -1;
    UNLOCK();
    if (*piVar19 == 0) goto LAB_004d8dc0;
  }
  piVar19 = (int *)&DAT_0000032a;
  (*(code *)piVar6)();
  (*pcVar9)();
  (*(code *)piVar16)();
  if (*piVar19 == 0) {
LAB_004d8da0:
    piVar14 = (int *)0x4d8db9;
    QArrayData::deallocate((QArrayData *)piVar19,2,4);
  }
  else if (*piVar19 != -1) {
    LOCK();
    *piVar19 = *piVar19 + -1;
    UNLOCK();
    if (*piVar19 == 0) goto LAB_004d8da0;
  }
  pvVar2 = operator_new(0x18);
  (*pcVar3)();
  *(void **)((int)this + 0x40) = pvVar2;
  (*pcVar9)();
  piVar18 = (int *)0x4d8311;
  (*(code *)piVar15)();
  if (*piVar19 == 0) {
LAB_004d8d80:
    piVar14 = (int *)0x4d8d99;
    QArrayData::deallocate((QArrayData *)piVar19,2,4);
    piVar18 = piVar19;
  }
  else if (*piVar19 != -1) {
    LOCK();
    *piVar19 = *piVar19 + -1;
    UNLOCK();
    if (*piVar19 == 0) goto LAB_004d8d80;
  }
  piVar19 = (int *)&DAT_00000096;
  (*(code *)piVar6)();
  (*pcVar9)();
  piVar6 = (int *)0x4d8386;
  piVar15 = (int *)&stack0xffffffd4;
  (*(code *)piVar16)();
  if (*piVar19 == 0) {
LAB_004d8d60:
    piVar15 = (int *)0x2;
    piVar18 = (int *)0x4d8d79;
    QArrayData::deallocate((QArrayData *)piVar19,2,4);
    piVar6 = piVar19;
  }
  else if (*piVar19 != -1) {
    LOCK();
    *piVar19 = *piVar19 + -1;
    UNLOCK();
    if (*piVar19 == 0) goto LAB_004d8d60;
  }
  QLabel::setAlignment(0x84);
  pcVar8 = "Dialog";
  pcVar9 = translate_exref;
  QCoreApplication::translate(&stack0xffffffd4,"UpdateMenu","Dialog",0);
  QWidget::setWindowTitle((QString *)&stack0xffffffd4);
  if (*(int *)pcVar8 == 0) {
LAB_004d8d40:
    QArrayData::deallocate((QArrayData *)pcVar8,2,4);
  }
  else if (*(int *)pcVar8 != -1) {
    LOCK();
    *(int *)pcVar8 = *(int *)pcVar8 + -1;
    UNLOCK();
    if (*(int *)pcVar8 == 0) goto LAB_004d8d40;
  }
  piVar16 = (int *)shared_null_exref;
  QLineEdit::setText((QString *)&stack0xffffffc8);
  if (*piVar16 == 0) {
LAB_004d8d20:
    QArrayData::deallocate((QArrayData *)piVar16,2,4);
  }
  else if (*piVar16 != -1) {
    LOCK();
    *piVar16 = *piVar16 + -1;
    UNLOCK();
    if (*piVar16 == 0) goto LAB_004d8d20;
  }
  (*pcVar9)();
  pcVar3 = setText_exref;
  QAbstractButton::setText((QString *)&stack0xffffffc4);
  if (*piVar15 == 0) {
LAB_004d8d00:
    QArrayData::deallocate((QArrayData *)piVar15,2,4);
  }
  else if (*piVar15 != -1) {
    LOCK();
    *piVar15 = *piVar15 + -1;
    UNLOCK();
    if (*piVar15 == 0) goto LAB_004d8d00;
  }
  (*pcVar9)();
  (*pcVar3)();
  if (*piVar6 == 0) {
LAB_004d8ce0:
    QArrayData::deallocate((QArrayData *)piVar6,2,4);
  }
  else if (*piVar6 != -1) {
    LOCK();
    *piVar6 = *piVar6 + -1;
    UNLOCK();
    if (*piVar6 == 0) goto LAB_004d8ce0;
  }
  (*pcVar9)();
  (*pcVar3)();
  if (*piVar18 == 0) {
LAB_004d8cc0:
    QArrayData::deallocate((QArrayData *)piVar18,2,4);
  }
  else if (*piVar18 != -1) {
    LOCK();
    *piVar18 = *piVar18 + -1;
    UNLOCK();
    if (*piVar18 == 0) goto LAB_004d8cc0;
  }
  (*pcVar9)();
  (*pcVar3)();
  if (*piVar14 == 0) {
LAB_004d8ca0:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8ca0;
  }
  (*pcVar9)();
  QLabel::setText((QString *)&stack0xffffffb4);
  if (*piVar17 == 0) {
LAB_004d8c80:
    QArrayData::deallocate((QArrayData *)piVar17,2,4);
  }
  else if (*piVar17 != -1) {
    LOCK();
    *piVar17 = *piVar17 + -1;
    UNLOCK();
    if (*piVar17 == 0) goto LAB_004d8c80;
  }
  piVar14 = (int *)shared_null_exref;
  QLabel::setText((QString *)&stack0xffffffb0);
  if (*piVar14 == 0) {
LAB_004d8c60:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8c60;
  }
  (*pcVar9)();
  QLabel::setText((QString *)&stack0xffffffac);
  if (*piVar13 == 0) {
LAB_004d8c40:
    QArrayData::deallocate((QArrayData *)piVar13,2,4);
  }
  else if (*piVar13 != -1) {
    LOCK();
    *piVar13 = *piVar13 + -1;
    UNLOCK();
    if (*piVar13 == 0) goto LAB_004d8c40;
  }
  piVar14 = (int *)shared_null_exref;
  QLabel::setText((QString *)&stack0xffffffa8);
  if (*piVar14 == 0) {
LAB_004d8c20:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8c20;
  }
  (*pcVar9)();
  QLabel::setText((QString *)&stack0xffffffa4);
  if (*piVar12 == 0) {
LAB_004d8a00:
    QArrayData::deallocate((QArrayData *)piVar12,2,4);
  }
  else if (*piVar12 != -1) {
    LOCK();
    *piVar12 = *piVar12 + -1;
    UNLOCK();
    if (*piVar12 == 0) goto LAB_004d8a00;
  }
  piVar14 = (int *)shared_null_exref;
  QLabel::setText((QString *)&stack0xffffffa0);
  if (*piVar14 == 0) {
LAB_004d89e0:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d89e0;
  }
  (*pcVar9)();
  QLabel::setText((QString *)&stack0xffffff9c);
  if (*piVar11 == 0) {
LAB_004d89c0:
    QArrayData::deallocate((QArrayData *)piVar11,2,4);
  }
  else if (*piVar11 != -1) {
    LOCK();
    *piVar11 = *piVar11 + -1;
    UNLOCK();
    if (*piVar11 == 0) goto LAB_004d89c0;
  }
  (*pcVar9)();
  QLabel::setText((QString *)&stack0xffffff98);
  if (*piVar10 == 0) {
LAB_004d89a0:
    QArrayData::deallocate((QArrayData *)piVar10,2,4);
  }
  else if (*piVar10 != -1) {
    LOCK();
    *piVar10 = *piVar10 + -1;
    UNLOCK();
    if (*piVar10 == 0) goto LAB_004d89a0;
  }
  piVar14 = (int *)shared_null_exref;
  QLabel::setText((QString *)&stack0xffffff94);
  if (*piVar14 == 0) {
LAB_004d8a40:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8a40;
  }
  piVar14 = (int *)shared_null_exref;
  (*pcVar3)();
  if (*piVar14 == 0) {
LAB_004d8a20:
    QArrayData::deallocate((QArrayData *)piVar14,2,4);
  }
  else if (*piVar14 != -1) {
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 == 0) goto LAB_004d8a20;
  }
  param_1 = (QWidget *)0x4d88bb;
  piVar14 = (int *)shared_null_exref;
  QLabel::setText((QString *)&stack0xffffff8c);
  if (*piVar14 != 0) {
    if (*piVar14 == -1) goto LAB_004d88dd;
    LOCK();
    *piVar14 = *piVar14 + -1;
    UNLOCK();
    if (*piVar14 != 0) goto LAB_004d88dd;
  }
  param_1 = (QWidget *)0x4d8a79;
  QArrayData::deallocate((QArrayData *)piVar14,2,4);
LAB_004d88dd:
  QMetaObject::connectSlotsByName((QObject *)param_1);
  QFont::~QFont((QFont *)&stack0xffffffcc);
  return;
}



