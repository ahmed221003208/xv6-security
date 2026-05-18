#include "types.h"
#include "user.h"
#include "fcntl.h"

int passed = 0;
int failed = 0;

void
test(char *name, int condition)
{
  if(condition){
    printf(1, "[PASS] %s\n", name);
    passed++;
  } else {
    printf(1, "[FAIL] %s\n", name);
    failed++;
  }
}

int
main(void)
{
  int fd;
  int uid;

  printf(1, "\n========================================\n");
  printf(1, "  Medical Device Compliance Test Suite  \n");
  printf(1, "========================================\n\n");

  // ========== Phase 1: Authentication Tests ==========
  printf(1, "--- Phase 1: Authentication ---\n");

  // Test 1: whoami returns valid uid
  uid = whoami();
  test("whoami returns valid uid", uid >= 0);

  // Test 2: current user is admin
  test("current user is admin (uid=0)", uid == 0);

  // Test 3: setuid works
  setuid(1);
  test("setuid changes uid", whoami() == 1);

  // restore admin
  setuid(0);
  test("restore admin uid", whoami() == 0);

  // ========== Phase 2: File Permission Tests ==========
  printf(1, "\n--- Phase 2: File Permissions ---\n");

  // Test 5: admin can read config
  fd = open("config", O_RDONLY);
  test("admin can read config", fd >= 0);
  if(fd >= 0) close(fd);

  // Test 6: admin can read records
  fd = open("records", O_RDONLY);
  test("admin can read records", fd >= 0);
  if(fd >= 0) close(fd);

  // Test 7: patient blocked from config
  setuid(1);
  fd = open("config", O_RDONLY);
  test("patient blocked from config", fd < 0);
  if(fd >= 0) close(fd);

  // Test 8: patient can read records
  fd = open("records", O_RDONLY);
  test("patient can read records", fd >= 0);
  if(fd >= 0) close(fd);

  // Test 9: patient blocked from syscall.log
  fd = open("syscall.log", O_RDONLY);
  test("patient blocked from syscall.log", fd < 0);
  if(fd >= 0) close(fd);

  // Test 10: doctor can read insulin.log
  setuid(2);
  fd = open("insulin.log", O_RDONLY);
  test("doctor can read insulin.log", fd >= 0);
  if(fd >= 0) close(fd);

  // Test 11: doctor blocked from config
  fd = open("config", O_RDONLY);
  test("doctor blocked from config", fd < 0);
  if(fd >= 0) close(fd);

  // Test 12: doctor blocked from records
  fd = open("records", O_RDONLY);
  test("doctor blocked from records", fd < 0);
  if(fd >= 0) close(fd);

  // restore admin
  setuid(0);

  // ========== Phase 3: Audit Log Tests ==========
  printf(1, "\n--- Phase 3: Audit Log ---\n");

  // Test 13: admin can read audit log
  char buf[48];
  int n = audit_read(buf);
  test("admin can read audit log", n >= 0);

  // Test 14: audit log has entries
  test("audit log has entries", n > 0);

  // Test 15: patient blocked from audit log
  setuid(1);
  n = audit_read(buf);
  test("patient blocked from audit log", n < 0);

  // restore admin
  setuid(0);

  // Test 16: admin can read audit log after patient attempt
  n = audit_read(buf);
  test("admin audit log still accessible", n >= 0);

  // ========== Results ==========
  printf(1, "\n========================================\n");
  printf(1, "Results: %d passed, %d failed\n", passed, failed);
  printf(1, "========================================\n");

  if(failed == 0){
    printf(1, "STATUS: COMPLIANT - All tests passed!\n");
  } else {
    printf(1, "STATUS: NON-COMPLIANT - %d tests failed!\n", failed);
  }

  exit();
}
