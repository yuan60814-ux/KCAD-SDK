#ifndef KCAD_PLUGIN_H
#define KCAD_PLUGIN_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
#define KCAD_ABI_VERSION 1u
#ifdef _WIN32
#define KCAD_EXPORT __declspec(dllexport)
#else
#define KCAD_EXPORT __attribute__((visibility("default")))
#endif
/* C calling convention, UTF-8, GUI thread, coordinates in mm.
   No exceptions across the ABI. The host copies incoming strings.
   API and callback code remain valid until application shutdown. */
typedef void (*KcadCommand)(void *plugin_context);
typedef struct KcadPoint { double x, y; } KcadPoint;
typedef void (*KcadPointResult)(void *data, int accepted, KcadPoint point);
typedef void (*KcadCurveVisitor)(void *data, uint64_t id, double length_mm);
/* Selected contours in world millimetres. Pointers live only for the visitor.
   LINE and POLYLINE use vertices. Arcs use centre/radius and angles in radians.
   A vertex bulge is tan(signed included angle / 4) for its outgoing segment. */
enum KcadCurveType { KCAD_LINE=1, KCAD_CIRCLE=2, KCAD_ARC=3, KCAD_POLYLINE=4 };
typedef struct KcadVertex { KcadPoint point; double bulge; } KcadVertex;
typedef struct KcadCurveGeometry {
  uint64_t id;
  int32_t type, layer, closed, clockwise;
  KcadPoint center;
  double radius, start_angle, end_angle;
  const KcadVertex *vertices;
  uint32_t vertex_count;
} KcadCurveGeometry;
typedef int (*KcadGeometryVisitor)(void *data, const KcadCurveGeometry *curve);
typedef void (*KcadSelectionResult)(void *data, int accepted);
typedef struct KcadHostApi {
  uint32_t struct_size;
  uint32_t abi_version;
  void *host_context;
  /* Only during initialization. IDs are case-insensitive and namespaced.
     Since 0.3.2, "Menu · Item" (UTF-8, spaces around U+00B7) adds an item
     to a top-level plugin menu. Plain labels remain under Plugins.
     Since 0.4, an empty label registers a command line alias without a menu. */
  int (*register_command)(void *, const char *id, const char *label, KcadCommand, void *);
  void (*message)(void *, const char *text);
  /* Check struct_size before using this extension. Visitor runs synchronously. */
  int (*visit_selected_curves)(void *, KcadCurveVisitor, void *);
  /* One asynchronous pick. Esc and document changes cancel the request. */
  int (*request_point)(void *, const char *prompt, KcadPointResult, void *);
  /* Creates one undoable line on the active layer. Returns zero on failure. */
  int (*add_line)(void *, KcadPoint start, KcadPoint end);
  /* KCAD 0.3.1, optional ABI-1 tail. Check struct_size before access. */
  int (*request_selection)(void *, const char *prompt, KcadSelectionResult, void *);
  /* Returns count, 0 if empty or -1 if unsuitable. Visitor returns 0 to abort. */
  int (*visit_selected_geometry)(void *, KcadGeometryVisitor, void *);
  /* Null vertices with count 0 clears the overlay. Does not edit the drawing. */
  int (*preview_polyline)(void *, const KcadVertex *, uint32_t count, int closed);
  /* Commits one protected offline path with KCAD trajectory JSON. The source
     IDs must exactly match the current selection. One undo releases the links. */
  int (*add_offline_path)(void *, const KcadVertex *, uint32_t count, int closed,
                          const char *metadata_utf8);
  /* Optional ABI-1 tail, KCAD 0.4. Build-matched trusted C++ modules only.
     Compare interaction_signature before requesting a borrowed document.
     For other plugins use the portable C callbacks above. */
  uint64_t interaction_signature;
  void *(*active_interaction)(void *, uint64_t signature);
} KcadHostApi;
typedef int (*KcadPluginInitialize)(const KcadHostApi *);
#ifndef KCAD_HOST
KCAD_EXPORT int kcad_plugin_initialize(const KcadHostApi *host);
#endif
#ifdef __cplusplus
}
#endif
#endif
