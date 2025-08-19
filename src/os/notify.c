#include "notify.h"

#include "../log.h"

notification_id notification_send(
    const char *text, const char *icon, const int *value)
{
    (void)icon, (void)value;
    LOG_ERR("compiled without libnotify support, ignoring notification: ", 0);
    log_err("text: \"%s\", icon: \"%s\", value: ", text, icon);
    value ?  log_err("%d\n", *value) : log_err("%p\n", value);
    return 1;
}

bool notification_update(
    notification_id id, const char *text, const char *icon, const int *value)
{
    (void)id;
    return notification_send(text, icon, value);
}
