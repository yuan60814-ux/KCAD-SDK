#include <stddef.h>
#include "kcad_plugin.h"

static const KcadHostApi *api;

static void picked(void *data, int accepted, KcadPoint start)
{
    (void)data;
    if (!accepted) return;
    KcadPoint end = start;
    end.x += 50.0;
    if (!api->add_line(api->host_context, start, end))
        api->message(api->host_context, "无法画线，请检查当前图层。");
}

static void draw(void *data)
{
    (void)data;
    if (!api->request_point(api->host_context, "指定水平线起点", picked, NULL))
        api->message(api->host_context, "当前无法拾点。");
}

KCAD_EXPORT int kcad_plugin_initialize(const KcadHostApi *host)
{
    /* Only require the ABI through add_line, the last field we use. */
    if (!host || host->struct_size < offsetof(KcadHostApi, add_line) + sizeof(host->add_line)
            || host->abi_version != KCAD_ABI_VERSION || !host->register_command
            || !host->message || !host->request_point || !host->add_line)
        return 0;
    api = host;
    return api->register_command(api->host_context, "EXAMPLE.LINE50",
                                 "绘图示例 · 画 50 mm 水平线", draw, NULL);
}
