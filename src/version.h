/* The payload version. This is the only place it lives: the Makefile reads it
 * for the artifact name, http.h for X-Client-Version and User-Agent.
 * Bump it with every change in behaviour on the console. */

#ifndef GOWITHME_VERSION_H
#define GOWITHME_VERSION_H

#define GOWITHME_VERSION "1.6.0"

/* The name people see: in Payload Manager (which splits
 * gowithme.club_v<version>.elf into a name and a version), in notifications,
 * in the process list and in the data folder on the console. */
#define GOWITHME_PRODUCT "gowithme.club"

/* "gowithme.club v1.0.0", as the payload introduces itself in the log. */
#define GOWITHME_PRODUCT_VERSION GOWITHME_PRODUCT " v" GOWITHME_VERSION

#endif /* GOWITHME_VERSION_H */
