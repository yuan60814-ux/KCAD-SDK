# KCAD 2027 · C API

[示例与构建 / Samples and build](README.md) · [kcad_plugin.h](kcad_plugin.h)

## 初始化和命令注册 · Initialization

宿主在加载 DLL 时调用 `kcad_plugin_initialize`。先检查 API 指针和结构大小，再检查 ABI 版本及所需函数指针。注册所有命令后返回非零。返回零时，本次初始化注册的命令全部作废。完整示例见 [hello.cpp](hello.cpp)。

KCAD calls `kcad_plugin_initialize` when loading the DLL. Check the API pointer, structure size, ABI version and required function pointers before use. Return nonzero after registering all commands. A zero return discards the registrations from that initialization.

~~~cpp
#include "kcad_plugin.h"
#include <cstddef>

static const KcadHostApi *api;

static void greet(void *) {
    api->message(api->host_context, "Hello, KCAD!");
}

extern "C" KCAD_EXPORT int kcad_plugin_initialize(const KcadHostApi *host) {
    if (!host || host->struct_size < offsetof(KcadHostApi, message) + sizeof(host->message)
        || host->abi_version != KCAD_ABI_VERSION
        || !host->register_command || !host->message)
        return 0;
    api = host;
    return api->register_command(api->host_context, "MYSHOP.GREET", "My tools · Greet",
                                 greet, nullptr);
}
~~~

- 命令 ID 使用 `命名空间.命令名`，例如 `MYSHOP.GREET`。用英文字母开头，使用英文字母、数字和下划线。命令 ID 忽略大小写，须避免重名。  
  Use a unique, case-insensitive ID such as `MYSHOP.GREET`. Begin with a letter and use ASCII letters, digits and underscores in each component.
- 标签 `My tools · Greet` 会在顶层菜单 My tools 中添加 Greet。中间是带两个空格的分隔符 ` · `，中点字符为 U+00B7。普通标签出现在「插件」菜单下，空字符串只注册命令行命令。  
  The label `My tools · Greet` adds Greet to the My tools menu. Surround the middle dot U+00B7 with one space on each side. Plain labels appear under Plugins. An empty string creates a command-line entry only.

## 数据和生命周期 · Data and lifetimes

在图形界面线程调用 API。把 `api->host_context` 原样作为宿主函数的第一个参数。命令上下文由插件管理，须在命令可调用期间保持有效。异步回调也必须能访问有效的数据，避免传入即将离开作用域的局部变量地址。不要让 C++ 异常跨过 C 接口。字符串使用 UTF-8，长度单位为毫米，角度为弧度。

Call the API on the GUI thread. Pass `api->host_context` unchanged as the first argument to host functions. Keep command contexts alive while commands are registered. Data passed to asynchronous callbacks must outlive the request. Catch C++ exceptions inside the plug-in. Use UTF-8 strings, millimetres for distances and radians for angles.

## 函数速查 · Function reference

下表对应 `KcadHostApi` 的公开回调。每次使用可选扩展前，检查 `struct_size` 是否覆盖对应字段，并确认函数指针有效。  
These public callbacks belong to `KcadHostApi`. Check both `struct_size` and the function pointer before calling an optional extension.

| 回调 / Callback | 用法 | Behavior |
| --- | --- | --- |
| `register_command` | 只在初始化期间注册。成功返回非零。 | Register during initialization. Nonzero means success. |
| `message` | 显示 UTF-8 消息。 | Display a UTF-8 message. |
| `request_point` | 非零表示开始异步拾点。回调的 `accepted` 为零时须取消本次操作。 | Nonzero starts an asynchronous pick. Stop if the callback receives `accepted == 0`. |
| `add_line` | 在当前图层提交一条可撤销线段。失败返回零。 | Add one undoable line to the active layer. Zero means failure. |
| `visit_selected_curves` | 同步回调每条选中曲线的 ID 与长度，跳过点和文字。成功返回非零。 | Visit selected curves and their lengths synchronously. Points and text are skipped. Nonzero indicates success. |
| `request_selection` | 异步请求选择。按 Enter 确认，Esc 取消。 | Request a selection. Enter confirms and Esc cancels. |
| `visit_selected_geometry` | 同步访问选中几何。成功返回数量，空选集返回零，不支持的对象或回调中止返回 −1。 | Read selected geometry synchronously. Returns a count, zero for an empty selection or −1 for unsupported input or a stopped visitor. |
| `preview_polyline` | 显示临时预览。用空指针、零顶点清除。图纸内容保持不变。 | Show an overlay. Pass a null vertex pointer and a zero count to clear it. |
| `add_offline_path` | 仅适用于宿主认可的离线轨迹元数据。来源 ID 必须与当前选集一致。普通绘图请使用 `add_line`。 | Requires host-compatible trajectory metadata and an exact match to the selected source IDs. Use `add_line` for simple drawing. |

`interaction_signature` 和 `active_interaction` 属于保留的内部交互扩展。公共插件应只使用上表所列的 C 接口。  
The `interaction_signature` and `active_interaction` fields are reserved for a separate native integration. Use the public C callbacks above for third-party plug-ins.

## 选择和拾点 · Selection and picking

直线和多段线通过 `vertices` 与 `vertex_count` 提供顶点。每个顶点的 `bulge` 等于下一段有向圆心角四分之一的正切。圆和圆弧使用 `center`、`radius` 和适用的角度字段。几何访问器返回非零以继续。回调结束后，曲线和顶点指针失效，如需留存，请在回调内复制数据。对象 ID 只在所属图纸内有意义。

Lines and polylines expose `vertices` and `vertex_count`. Each vertex's `bulge` equals the tangent of one quarter of the outgoing segment's signed included angle. Circles and arcs expose `center`, `radius` and applicable angle fields. Return nonzero from the geometry visitor to continue. Copy any geometry you want to keep before the callback returns. Entity IDs are local to a drawing.

调用 `request_point` 后立即返回，在回调内处理用户操作。按 Esc 或切换图纸会取消拾点。应用退出时不要依赖取消回调释放资源。[geometry.cpp](geometry.cpp) 演示如何在第一个拾点回调成功后请求第二点。

Return to KCAD after calling `request_point`. Handle the result in the callback. Esc or a drawing change cancels a pending pick. Release resources independently of cancellation callbacks at application exit. See [geometry.cpp](geometry.cpp) for a two-point command.
