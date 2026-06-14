#include <assert.h>

/*                                 COMPILE TIME ASSERTIONS                                                    */
#if STATIC_ASSERTIONS_ENABLED 



#endif

/*                                 RUN TIME ASSERTIONS                                                       */
#if ASSERTIONS_ENABLED

#define ASSERT(expr) \
	if (expr) { } \
	else \
	{ \
		assert(expr); \
		__debugbreak(); \
	}
#else

#define ASSERT(expr) 

#endif

#if CRITICAL_ASSERTIONS_ENABLED

#define CRITICAL_ASSERT(expr) \
	if (expr) { } \
	else \
	{ \
		assert(expr); \
		__debugbreak();\
	} 

#else

#define CRITICAL_ASSERT(expr)

#endif
