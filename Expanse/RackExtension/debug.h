#define BLAM_DEBUG 0
#define BLAM_MALLOC 0
#define BLAM_CONST 1

#if BLAM_CONST
#define CONST_FLOAT_TYPE TJBox_UInt32
#else
#define CONST_FLOAT_TYPE TJBox_Float32
#endif

#if BLAM_MALLOC
#define MALLOC(arg) _aligned_malloc(arg, alignment)
#else
#define MALLOC(arg) malloc(arg)
#endif

#if BLAM_DEBUG & __APPLE__
#include <asl.h>

#define SetupDebug()
#define WriteDebug(...) asl_log(NULL, NULL, ASL_LEVEL_ERR, __VA_ARGS__)

#elif BLAM_DEBUG
void SetupDebug(void);
void WriteDebug(const char *s, ...);

#else
#define SetupDebug()
#define WriteDebug(...)
#endif
