// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
/*
 * ChangeLog:
 *	10.12.2005 Lesh ripped out everything that refers to MSS
 *	10.12.2005 Lesh added fmod.h
 */ 
#ifndef __JA2_SGP_ALL_H
#define __JA2_SGP_ALL_H

#pragma message("GENERATED PCH FOR JA2 SGP PROJECT.")

//#ifndef INITGUID
//	#define INITGUID
//#endif


#include "WordWrap.h"
#include "video.h"
#include "Button Sound Control.h"
#include "Sound Control.h"
#ifdef _JA2_RENDER_DIRTY
	#include "Font Control.h"
	#include "Render Dirty.h"
	#include "Utilities.h"
#endif
#include "input.h"
#include "MemMan.h"
#include "english.h"
#include "vobject.h"
#include "vobject_blitters.h"
#include "soundman.h"
#include "Button System.h"
#include "line.h"
#include <stdarg.h>
#include "DEBUG.H"
#ifndef NO_ZLIB_COMPRESSION
	#include "ZLIB.H"
	#include "Compression.h"
#endif
#include "Types.h"
#include <stdlib.h>
#include <malloc.h>
#include <stdio.h>
#include "Container.h"
#if _MSC_VER < 1300 //(iostream.h was removed from VC.NET2003)
#include <iostream.h>
#endif
#include "Cursor Control.h"
#include "WCheck.h"
#include "FileMan.h"
#include "DbMan.h"
#include <windows.h>
#include <ddeml.h>
#include "TopicIDs.h"
#include "TopicOps.h"
#include "WizShare.h"
#include "screenids.h"
#include "Sys Globals.h"
#include "jascreens.h"
#include "gameloop.h"
#include "DirectX Common.h"
#include "DirectDraw Calls.h"
#include "video_private.h"
#include <direct.h>
#include "RegInst.h"
#include "LibraryDataBase.h"
#include "io.h"
#include <wchar.h>
#include "sgp.h"
#include "pcx.h"
#include "Font.h"
#include "himage.h"
#include <math.h>
#include <string.h>
#include "impTGA.h"
#include "STCI.h"
#include <memory.h>
#include "local.h"
#include <tchar.h>
#include <assert.h>
#include "Install.h"
#include	"GameSettings.h"
#ifdef _DEBUG
	#include <crtdbg.h>
#endif
#include "mousesystem.h"
#include "Mutex Manager.h"
#include "random.h"
#include <windowsx.h>
#include "vobject_private.h"
#include "shading.h"
#include "imgfmt.h"
#include "timer.h"
#include "renderworld.h"
#include "Isometric Utils.h"
#include "Fade Screen.h"
#include "Timer Control.h"
#include "vsurface.h"
#include "vsurface_private.h"
#include "Timer Control.h"

// Lesh modifications
#include "fmod.h"
#include "fmod_errors.h"

#endif
