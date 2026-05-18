#include "types.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "x86.h"
#include "syscall.h"

// Simple hash function for passwords
static uint
hash_password(char *password)
{
  uint hash = 5381;
  int c;
  while((c = *password++))
    hash = ((hash << 5) + hash) + c;
  return hash;
}

// Users table
#define MAX_USERS 10

struct user_entry {
  char username[16];
  uint password_hash;
  int  uid;
  int  gid;
  int  active;
};

static struct user_entry users[MAX_USERS] = {
  {"admin",   0, 0, 0, 1},
  {"patient", 0, 1, 1, 1},
  {"doctor",  0, 2, 2, 1},
};

// initialize default password hashes at boot
void
auth_init(void)
{
  users[0].password_hash = hash_password("admin123");
  users[1].password_hash = hash_password("patient123");
  users[2].password_hash = hash_password("doctor123");
}

// verify username and password, return uid or -1
int
authenticate(char *username, char *password)
{
  uint h = hash_password(password);
  for(int i = 0; i < MAX_USERS; i++){
    if(!users[i].active) continue;
    if(strncmp(users[i].username, username, 16) == 0 &&
       users[i].password_hash == h){
      return users[i].uid;
    }
  }
  return -1;
}

int
sys_whoami(void)
{
  struct proc *p = myproc();
  return p->uid;
}

int
sys_setuid(void)
{
  int uid;
  if(argint(0, &uid) < 0)
    return -1;
  myproc()->uid = uid;
  return 0;
}

int
sys_useradd(void)
{
  // only admin can add users
  if(myproc()->uid != 0)
    return -1;

  char *username, *password;
  int uid;
  if(argstr(0, &username) < 0 || argstr(1, &password) < 0 || argint(2, &uid) < 0)
    return -1;

  for(int i = 0; i < MAX_USERS; i++){
    if(!users[i].active){
      strncpy(users[i].username, username, 16);
      users[i].password_hash = hash_password(password);
      users[i].uid = uid;
      users[i].gid = uid;
      users[i].active = 1;
      return 0;
    }
  }
  return -1; // table full
}

int
sys_userdel(void)
{
  // only admin can delete users
  if(myproc()->uid != 0)
    return -1;

  char *username;
  if(argstr(0, &username) < 0)
    return -1;

  for(int i = 0; i < MAX_USERS; i++){
    if(users[i].active && strncmp(users[i].username, username, 16) == 0){
      users[i].active = 0;
      return 0;
    }
  }
  return -1;
}

int
sys_passwd(void)
{
  char *username, *newpass;
  if(argstr(0, &username) < 0 || argstr(1, &newpass) < 0)
    return -1;

  struct proc *p = myproc();

  for(int i = 0; i < MAX_USERS; i++){
    if(users[i].active && strncmp(users[i].username, username, 16) == 0){
      // only admin or same user can change password
      if(p->uid != 0 && p->uid != users[i].uid)
        return -1;
      users[i].password_hash = hash_password(newpass);
      return 0;
    }
  }
  return -1;
}
