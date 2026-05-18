#include "types.h"
#include "user.h"
#include "fcntl.h"

struct {
  char *username;
  char *password;
  int   uid;
} users[] = {
  {"admin",   "admin123",   0},
  {"patient", "patient123", 1},
  {"doctor",  "doctor123",  2},
  {0, 0, 0}
};

void
clean(char *s, int max)
{
  for(int i = 0; i < max; i++){
    if(s[i] == '\n' || s[i] == '\r' || s[i] == ' '){
      s[i] = 0;
      return;
    }
  }
}

int
main(void)
{
  char username[16];
  char password[16];

  while(1){
    memset(username, 0, sizeof(username));
    memset(password, 0, sizeof(password));

    printf(1, "\n=== Medical Device Login ===\n");
    printf(1, "Username: ");
    gets(username, sizeof(username));
    clean(username, sizeof(username));

    printf(1, "Password: ");
    gets(password, sizeof(password));
    clean(password, sizeof(password));

    int found = -1;
    for(int i = 0; users[i].username != 0; i++){
      if(strcmp(users[i].username, username) == 0 &&
         strcmp(users[i].password, password) == 0){
        found = users[i].uid;
        break;
      }
    }

    if(found >= 0){
      printf(1, "Login successful! Welcome %s (uid=%d)\n", username, found);
      int pid = fork();
      if(pid == 0){
        setuid(found);
        char *argv[] = { "sh", 0 };
        exec("sh", argv);
        printf(1, "exec failed\n");
        exit();
      } else {
        wait();
      }
    } else {
      printf(1, "Login failed! Invalid credentials.\n");
    }
  }
  exit();
}
