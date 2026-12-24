/* The audit token readers configd and IPConfiguration call (libbsm of the Mac). */
#pragma once
#include <sys/types.h>
#include <mach/message.h>
uid_t audit_token_to_euid(audit_token_t token);
pid_t audit_token_to_pid(audit_token_t token);
void audit_token_to_au32(audit_token_t atoken, uid_t *auidp, uid_t *euidp, gid_t *egidp, uid_t *ruidp, gid_t *rgidp, pid_t *pidp, int32_t *asidp, void *tidp);
