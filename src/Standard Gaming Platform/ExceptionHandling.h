// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#ifndef _EXCEPTION_HANDLING__H_
#define _EXCEPTION_HANDLING__H_

#include <windows.h>

//uncomment this line if you want Exceptions to be handled
#ifdef JA2

#ifndef _DEBUG
	#define ENABLE_EXCEPTION_HANDLING
#endif

#else
	//Wizardry 
//#define ENABLE_EXCEPTION_HANDLING
#endif


#ifdef __cplusplus
extern "C" {
#endif



INT32 RecordExceptionInfo( EXCEPTION_POINTERS *pExceptInfo );


#ifdef __cplusplus
}
#endif

#endif