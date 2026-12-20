#include "kcad_plugin.h"
#include <cstddef>
#include <cstdio>

namespace {
const KcadHostApi *api;
struct Measurement { unsigned count = 0; double length = 0; };

void measure(void *) {
    Measurement result;
    auto collect = [](void *data, uint64_t, double length) {
        auto &sum = *static_cast<Measurement *>(data);
        ++sum.count;
        sum.length += length;
    };
    // Synchronous visitor. A local Measurement lives long enough for this call.
    if (!api->visit_selected_curves(api->host_context, collect, &result)) {
        api->message(api->host_context, "无法读取选中的曲线。");
        return;
    }
    char message[160];
    std::snprintf(message, sizeof message, "已选 %u 条曲线，总长度 %.6f mm",
                  result.count, result.length);
    api->message(api->host_context, message);
}

void draw(void *) {
    // KCAD accepts a single pick at a time. The first point must outlive draw().
    static KcadPoint start;
    auto first = [](void *, int accepted, KcadPoint p) {
        if (!accepted) return;
        start = p;
        auto second = [](void *, int confirmed, KcadPoint end) {
            if (confirmed && !api->add_line(api->host_context, start, end))
                api->message(api->host_context, "无法画线，请检查端点和当前图层。");
        };
        if (!api->request_point(api->host_context, "指定终点", second, nullptr))
            api->message(api->host_context, "当前无法拾取终点。");
    };
    if (!api->request_point(api->host_context, "指定起点", first, nullptr))
        api->message(api->host_context, "当前无法拾取起点。");
}
}

extern "C" KCAD_EXPORT int kcad_plugin_initialize(const KcadHostApi *host) {
    if (!host || host->struct_size < offsetof(KcadHostApi, add_line) + sizeof(host->add_line)
            || host->abi_version != KCAD_ABI_VERSION || !host->register_command
            || !host->message || !host->visit_selected_curves || !host->request_point
            || !host->add_line)
        return 0;
    api = host;
    return api->register_command(api->host_context, "DEMO.LENGTH", "统计所选曲线长度", measure, nullptr)
        && api->register_command(api->host_context, "DEMO.LINE", "两点画线", draw, nullptr);
}
