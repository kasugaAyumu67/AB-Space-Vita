/*
 * Stubs para imports que libAngryBirdsSpace.so necesita y que el loader no tenía.
 * Cada uno escribe su nombre en el log y devuelve un valor seguro.
 * Si aparece en el log, hay que implementarlo de verdad.
 */
#include "reimpl/missing_stubs.h"
#include "utils/logger.h"

#include <errno.h>
#include <unistd.h>

#define STUB_LOG(name) l_warn("STUB sin implementar: %s\n", name)

int stub_fnmatch(void)                              { STUB_LOG("fnmatch");                              return 1; /* no coincide */ }
int stub_getauxval(void)                            { STUB_LOG("getauxval");                            return 0; }
int stub_geteuid(void)                              { STUB_LOG("geteuid");                              return 0; }
int stub_getpwuid(void)                             { STUB_LOG("getpwuid");                             return 0; /* NULL */ }
int stub_inet_addr(void)                            { STUB_LOG("inet_addr");                            return -1; /* INADDR_NONE */ }
int stub_pathconf(void)                             { STUB_LOG("pathconf");                             return -1; }
int stub_pthread_cond_timedwait_monotonic(void)     { STUB_LOG("pthread_cond_timedwait_monotonic");     return 0; }
int stub_pthread_condattr_destroy(void)             { STUB_LOG("pthread_condattr_destroy");             return 0; }
int stub_pthread_condattr_init(void)                { STUB_LOG("pthread_condattr_init");                return 0; }
int stub_pthread_rwlock_destroy(void)               { STUB_LOG("pthread_rwlock_destroy");               return 0; }
int stub_pthread_rwlock_init(void)                  { STUB_LOG("pthread_rwlock_init");                  return 0; }
int stub_pthread_rwlock_rdlock(void)                { STUB_LOG("pthread_rwlock_rdlock");                return 0; }
int stub_pthread_rwlock_unlock(void)                { STUB_LOG("pthread_rwlock_unlock");                return 0; }
int stub_pthread_rwlock_wrlock(void)                { STUB_LOG("pthread_rwlock_wrlock");                return 0; }
int stub_sigprocmask(void)                          { STUB_LOG("sigprocmask");                          return 0; }
int stub_statfs(void)                               { STUB_LOG("statfs");                               errno = ENOSYS; return -1; }

/* writev real: el Vita no tiene writev, así que se hace con write() por cada bloque. */
int stub_writev(int fd, const struct stub_iovec *iov, int iovcnt) {
    ssize_t total = 0;
    for (int i = 0; i < iovcnt; i++) {
        if (iov[i].iov_len == 0)
            continue;
        ssize_t n = write(fd, iov[i].iov_base, iov[i].iov_len);
        if (n < 0)
            return total > 0 ? (int)total : -1;
        total += n;
        if ((size_t)n < iov[i].iov_len)
            break;
    }
    return (int)total;
}
