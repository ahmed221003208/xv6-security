#include "types.h"
#include "defs.h"
#include "param.h"
#include "mmu.h"
#include "x86.h"
#include "spinlock.h"
#include "proc.h"

#define AUDIT_BUF_SIZE 256

struct audit_entry {
  int  pid;
  int  uid;
  int  syscall_num;
  uint tick;
  char desc[32];
};

static struct audit_entry audit_buf[AUDIT_BUF_SIZE];
static int audit_head = 0;
static int audit_count = 0;
static struct spinlock audit_lock;

void
audit_init(void)
{
  initlock(&audit_lock, "audit");
}

void
audit_log(int pid, int uid, int syscall_num, char *desc)
{
  acquire(&audit_lock);
  struct audit_entry *e = &audit_buf[audit_head];
  e->pid = pid;
  e->uid = uid;
  e->syscall_num = syscall_num;
  e->tick = ticks;
  strncpy(e->desc, desc, 31);
  e->desc[31] = 0;
  audit_head = (audit_head + 1) % AUDIT_BUF_SIZE;
  if(audit_count < AUDIT_BUF_SIZE)
    audit_count++;
  release(&audit_lock);
}

int
audit_read(char *buf, int max)
{
  acquire(&audit_lock);
  int entry_size = 48; // fixed size: 3 ints + uint + 32 chars
  int n = audit_count;
  if(n * entry_size > max)
    n = max / entry_size;
  memmove(buf, audit_buf, n * entry_size);
  release(&audit_lock);
  return n;
}

int
sys_audit_read(void)
{
  char *buf;
  if(argptr(0, &buf, 48) < 0)
    return -1;
  if(myproc()->uid != 0)
    return -1;
  // return count only
  return audit_count;
}
