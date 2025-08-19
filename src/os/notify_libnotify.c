#include "notify.h"

#include <assert.h>

#include <libnotify/notify.h>

#include "../log.h"

static void init(void) {
    if(!notify_is_initted())
        notify_init("servus");
}

static notification_id send(
    notification_id id, const char *text, const char *icon, const int *value)
{
    assert(-1 <= id);
    NotifyNotification *const n = notify_notification_new(text, NULL, NULL);
    if(!n)
        return LOG_ERR("notify_notification_new\n", 0), -1;
    if(icon)
        notify_notification_set_app_icon(n, icon);
    GVariant *const v = value ? g_variant_new("i", *value) : NULL;
    if(v)
        notify_notification_set_hint(n, "value", v);
    notification_id ret = -1;
    GError *err = NULL;
    GValue id_v = G_VALUE_INIT;
    if(id != -1) {
        g_value_init(&id_v, G_TYPE_INT);
        g_value_set_int(&id_v, id);
        g_object_set_property((GObject*)n, "id", &id_v);
        notify_notification_update(n, text, NULL, icon);
    }
    notify_notification_show(n, &err);
    if(err) {
        LOG_ERR("notify_notification_show: %s\n", err->message);
        g_error_free(err);
        goto end;
    }
    if(id == -1) {
        g_object_get_property((GObject*)n, "id", &id_v);
        assert(G_VALUE_HOLDS_INT(&id_v));
        ret = g_value_get_int(&id_v);
    } else
        ret = id;
end:
    if(v)
        g_variant_unref(v);
    return ret;
}

notification_id notification_send(
    const char *text, const char *icon, const int *value)
{
    init();
    return send(-1, text, icon, value);
}

bool notification_update(
    notification_id id, const char *text, const char *icon, const int *value)
{
    if(id < 0)
        return LOG_ERR("invalid ID: %d\n", id), false;
    return 0 <= send(id, text, icon, value);
}
