#pragma once
#include <stddef.h>
/* Imports que el .so del juego pide y el loader aún no implementa.
 * Los stubs registran su nombre en el log (l_warn) y devuelven un valor seguro.
 * sigsetjmp/siglongjmp no son stubs: apuntan a setjmp/longjmp en dynlib.c. */
/* El SDK de la Vita no trae sys/uio.h: se declara la estructura aquí. */
struct stub_iovec {
    void  *iov_base;
    size_t iov_len;
};

int stub_fnmatch(void);
int stub_getauxval(void);
int stub_geteuid(void);
int stub_getpwuid(void);
int stub_inet_addr(void);
int stub_pathconf(void);
int stub_pthread_cond_timedwait_monotonic(void);
int stub_pthread_condattr_destroy(void);
int stub_pthread_condattr_init(void);
int stub_pthread_rwlock_destroy(void);
int stub_pthread_rwlock_init(void);
int stub_pthread_rwlock_rdlock(void);
int stub_pthread_rwlock_unlock(void);
int stub_pthread_rwlock_wrlock(void);
int stub_sigprocmask(void);
int stub_statfs(void);
int stub_writev(int fd, const struct stub_iovec *iov, int iovcnt);
