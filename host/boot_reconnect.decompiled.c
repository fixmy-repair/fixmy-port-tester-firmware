/* 004ba670 FUN_004ba670 */

void __fastcall FUN_004ba670(QObject *param_1)

{
  QMetaObject::activate(param_1,(QMetaObject *)&DAT_0052c254,0,(void **)0x0);
  return;
}



/* 004ba6a0 FUN_004ba6a0 */

void __cdecl FUN_004ba6a0(QString *param_1,int param_2,undefined4 param_3,undefined4 *param_4)

{
  if (param_2 == 0) {
    switch(param_3) {
    case 0:
                    /* WARNING: Could not recover jumptable at 0x004ba72d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      QMetaObject::activate((QObject *)param_1,(QMetaObject *)&DAT_0052c254,0,(void **)0x0);
      return;
    case 1:
      FUN_004a4630((QObject *)param_1);
      return;
    case 2:
      FUN_004aae50(param_1);
      return;
    case 3:
      FUN_004a64d0((int)param_1);
      return;
    case 4:
      FUN_004aad30();
      return;
    }
  }
  else if (((param_2 == 10) && (*(code **)param_4[1] == FUN_004ba670)) &&
          (((code **)param_4[1])[1] == (code *)0x0)) {
    *(undefined4 *)*param_4 = 0;
  }
  return;
}



