
void FUN_001018c7(void)

{
  undefined4 uVar1;
  
  FUN_00101269();
  do {
    FUN_0010184e();
    uVar1 = FUN_00101346();
    switch(uVar1) {
    default:
      puts("Invalid choice");
      break;
    case 1:
      FUN_00101394();
      break;
    case 2:
      FUN_00101665();
      break;
    case 3:
      FUN_0010158d();
      break;
    case 4:
      FUN_0010174d();
      break;
    case 5:
                    /* WARNING: Subroutine does not return */
      exit(0);
    }
  } while( true );
}


void FUN_0010184e(void)

{
  puts("----------------------");
  puts("1. Add User");
  puts("2. Edit Bio");
  puts("3. Delete User");
  puts("4. Print User");
  puts("5. Exit");
  printf("Choice: ");
  return;
}


void FUN_0010174d(void)

{
  int iVar1;
  
  printf("Index: ");
  iVar1 = FUN_00101346();
  if (((iVar1 < 0) || (9 < iVar1)) || (*(long *)(&DAT_00104060 + (long)iVar1 * 8) == 0)) {
    puts("Invalid index");
  }
  else {
    printf("Name: %s\n",*(undefined8 *)(&DAT_00104060 + (long)iVar1 * 8));
    printf("Address: %s\n",*(long *)(&DAT_00104060 + (long)iVar1 * 8) + 0x20);
    printf("Bio: %s\n",*(undefined8 *)(*(long *)(&DAT_00104060 + (long)iVar1 * 8) + 0x60));
  }
  return;
}


void FUN_00101665(void)

{
  int iVar1;
  
  printf("Index: ");
  iVar1 = FUN_00101346();
  if (((iVar1 < 0) || (9 < iVar1)) || (*(long *)(&DAT_00104060 + (long)iVar1 * 8) == 0)) {
    puts("Invalid index");
  }
  else {
    printf("Old Bio: %s\n",*(undefined8 *)(*(long *)(&DAT_00104060 + (long)iVar1 * 8) + 0x60));
    printf("New Bio: ");
    FUN_001012ce(*(void **)(*(long *)(&DAT_00104060 + (long)iVar1 * 8) + 0x60),0x100);
    puts("Bio updated");
  }
  return;
}


void FUN_0010158d(void)

{
  int iVar1;
  
  printf("Index: ");
  iVar1 = FUN_00101346();
  if (((iVar1 < 0) || (9 < iVar1)) || (*(long *)(&DAT_00104060 + (long)iVar1 * 8) == 0)) {
    puts("Invalid index");
  }
  else {
    free(*(void **)(*(long *)(&DAT_00104060 + (long)iVar1 * 8) + 0x60));
    free(*(void **)(&DAT_00104060 + (long)iVar1 * 8));
    *(undefined8 *)(&DAT_00104060 + (long)iVar1 * 8) = 0;
    puts("User deleted");
  }
  return;
}


void FUN_00101394(void)

{
  long lVar1;
  void *pvVar2;
  char *pcVar3;
  long in_FS_OFFSET;
  uint local_130;
  uint local_12c;
  char local_128 [264];
  long local_20;
  
  local_20 = *(long *)(in_FS_OFFSET + 0x28);
  local_12c = 0xffffffff;
  local_130 = 0;
  do {
    if (9 < (int)local_130) {
LAB_00101407:
      if (local_12c == 0xffffffff) {
        puts("User limit reached");
      }
      else {
        pvVar2 = malloc(0x68);
        *(void **)(&DAT_00104060 + (long)(int)local_12c * 8) = pvVar2;
        if (*(long *)(&DAT_00104060 + (long)(int)local_12c * 8) == 0) {
          puts("Malloc failed");
                    /* WARNING: Subroutine does not return */
          exit(-1);
        }
        printf("Name: ");
        FUN_001012ce(*(void **)(&DAT_00104060 + (long)(int)local_12c * 8),0x20);
        printf("Address: ");
        FUN_001012ce((void *)(*(long *)(&DAT_00104060 + (long)(int)local_12c * 8) + 0x20),0x40);
        printf("Bio: ");
        FUN_001012ce(local_128,0x100);
        lVar1 = *(long *)(&DAT_00104060 + (long)(int)local_12c * 8);
        pcVar3 = strdup(local_128);
        *(char **)(lVar1 + 0x60) = pcVar3;
        printf("User added at index %d\n",(ulong)local_12c);
      }
      if (local_20 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return;
    }
    if (*(long *)(&DAT_00104060 + (long)(int)local_130 * 8) == 0) {
      local_12c = local_130;
      goto LAB_00101407;
    }
    local_130 = local_130 + 1;
  } while( true );
}


void FUN_00101346(void)

{
  long in_FS_OFFSET;
  char local_28 [24];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  FUN_001012ce(local_28,0x10);
  atoi(local_28);
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


void FUN_00101346(void)

{
  long in_FS_OFFSET;
  char local_28 [24];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  FUN_001012ce(local_28,0x10);
  atoi(local_28);
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


void FUN_00101269(void)

{
  setvbuf(stdin,(char *)0x0,2,0);
  setvbuf(stdout,(char *)0x0,2,0);
  setvbuf(stderr,(char *)0x0,2,0);
  return;
}

