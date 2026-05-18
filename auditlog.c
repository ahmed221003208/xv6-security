#include "types.h"
#include "user.h"

int
main(void)
{
  char buf[48];
  int n = audit_read(buf);
  if(n < 0){
    printf(1, "permission denied\n");
    exit();
  }
  printf(1, "Audit log has %d entries\n", n);
  exit();
}
