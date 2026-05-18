#include "types.h"
#include "user.h"
#include "fcntl.h"

int
main(void)
{
  // /records -> uid=1 (patient, read-only)
  chown("records", 1);
  chmod("records", 0x400); // owner read only

  // /insulin.log -> uid=2 (doctor write) / uid=1 (patient read)
  chown("insulin.log", 2);
  chmod("insulin.log", 0x600); // owner read+write

  // /config -> uid=0 (admin only)
  chown("config", 0);
  chmod("config", 0x600); // admin read+write

  // /syscall.log -> uid=0 (admin only)
  chown("syscall.log", 0);
  chmod("syscall.log", 0x600); // admin read+write

  printf(1, "Filesystem permissions set!\n");
  printf(1, "records    -> uid=1 (read-only)\n");
  printf(1, "insulin.log-> uid=2 (read+write)\n");
  printf(1, "config     -> uid=0 (admin only)\n");
  printf(1, "syscall.log-> uid=0 (admin only)\n");
  exit();
}
