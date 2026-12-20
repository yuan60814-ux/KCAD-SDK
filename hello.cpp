#include "kcad_plugin.h"
#include <cstddef>

namespace {
const KcadHostApi *api;

void hello(void *) {
    api->message(api->host_context, "Hello from an independently built plugin.");
}
}

extern "C" KCAD_EXPORT int kcad_plugin_initialize(const KcadHostApi *host) {
    if (!host || host->struct_size < offsetof(KcadHostApi, message) + sizeof(host->message)
            || host->abi_version != KCAD_ABI_VERSION
            || !host->register_command || !host->message)
        return 0;

    api = host;
    return api->register_command(api->host_context, "EXAMPLE.HELLO", "Hello plugin", hello, nullptr);
}
