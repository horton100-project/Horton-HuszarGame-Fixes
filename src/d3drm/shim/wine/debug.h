#ifndef SHIM_WINE_DEBUG_H
#define SHIM_WINE_DEBUG_H
#define WINE_DEFAULT_DEBUG_CHANNEL(x)
#define WINE_DECLARE_DEBUG_CHANNEL(x)
#define TRACE(...) do{}while(0)
#define WARN(...) do{}while(0)
#define FIXME(...) do{}while(0)
#define ERR(...) do{}while(0)
#define TRACE_(x) TRACE
#define WARN_(x) WARN
#define FIXME_(x) FIXME
#define ERR_(x) ERR
#define TRACE_ON(x) 0
#define WARN_ON(x) 0
static inline const char *debugstr_guid(const void *g){(void)g;return "";}
static inline const char *debugstr_a(const char *s){(void)s;return "";}
static inline const char *debugstr_w(const void *s){(void)s;return "";}
static inline const char *debugstr_an(const char *s,int n){(void)s;(void)n;return "";}
static inline const char *wine_dbg_sprintf(const char *f,...){(void)f;return "";}
#define wine_dbgstr_rect(r) ""
#define wine_dbgstr_point(p) ""
#define debugstr_vector(v) ""
#endif
