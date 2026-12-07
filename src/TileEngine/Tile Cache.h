// Modified 2026-11-09 by the JA2 Native Port contributors: A-D1 format-overflow fix: TILE_CACHE.Filename enlarged 150 to 320 (runtime tile cache, not serialized); see git log.
#ifndef __TILE_CACHE_H
#define __TILE_CACHE_H

#include "tiledef.h"
#include "structure.h"

#define	TILE_CACHE_START_INDEX		36000

typedef struct
{
	CHAR8					zName[ 128 ];			// Name of tile ( filename and directory here )
	CHAR8					zRootName[ 30 ];	// Root name
	TILE_IMAGERY	*pImagery;				// Tile imagery
	INT16					sHits;
	UINT8					ubNumFrames;
	INT16					sStructRefID;

} TILE_CACHE_ELEMENT;

typedef struct
{
	CHAR8										Filename[ 320 ];	// A-D1: enlarged ("TILECACHE\\" + 259-char name + nul needs 271)
	CHAR8										zRootName[ 30 ];	// Root name
	STRUCTURE_FILE_REF *		pStructureFileRef;

} TILE_CACHE_STRUCT;


extern TILE_CACHE_ELEMENT		*gpTileCache;



BOOLEAN InitTileCache( );
void DeleteTileCache( );


INT32 GetCachedTile( const STR8 cFilename );

BOOLEAN RemoveCachedTile( INT32 iCachedTile );

STRUCTURE_FILE_REF *GetCachedTileStructureRefFromFilename( const STR8 cFilename );

HVOBJECT						GetCachedTileVideoObject( INT32 iIndex );
STRUCTURE_FILE_REF *GetCachedTileStructureRef( INT32 iIndex );
void CheckForAndAddTileCacheStructInfo( LEVELNODE *pNode, INT32 sGridNo, UINT16 usIndex, UINT16 usSubIndex );
void CheckForAndDeleteTileCacheStructInfo( LEVELNODE *pNode, UINT16 usIndex );

void GetRootName( STR8 pDestStr, const STR8 pSrcStr );


// OF COURSE, FOR SPEED, WE EXPORT OUR ARRAY 
// ACCESS FUNCTIONS IN RENDERER IS NOT TOO NICE
// ATE



#endif