#ifndef STRATA_OS_NOTIFY_H
#define STRATA_OS_NOTIFY_H

#include <stdbool.h>

typedef int notification_id;

/**
  * Sends a text notification to the operating system.
  *
  * \p icon and \p value are optional, the latter is usually displayed as a
  * progress bar.
  *
  * Returns the identifier for the notification, \see notification_update.
  */
notification_id notification_send(
    const char *text, const char *icon, const int *value);

/** Updates an existing notification, \see notification_send. */
bool notification_update(
    notification_id id, const char *text, const char *icon, const int *value);

#endif
