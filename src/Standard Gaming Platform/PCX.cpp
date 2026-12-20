// Modified 2026-12-16 by the JA2 Native Port contributors: validate PCX input and bound RLE decoding.
// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#ifdef JA2_PRECOMPILED_HEADERS
	#include "JA2 SGP ALL.H"
#elif defined( WIZ8_PRECOMPILED_HEADERS )
	#include "WIZ8 SGP ALL.H"
#else
	#include <stdio.h>
	#include "pcx.h"
	#include "MemMan.h"
	#include "FileMan.h"
#endif

// Local typedefs

#define PCX_NORMAL		 1
#define PCX_RLE			2
#define PCX_256COLOR		4
#define PCX_TRANSPARENT	8
#define PCX_CLIPPED		16
#define PCX_REALIZEPALETTE 32
#define PCX_X_CLIPPING	 64
#define PCX_Y_CLIPPING	 128
#define PCX_NOTLOADED		256

#define PCX_ERROROPENING	1
#define PCX_INVALIDFORMAT	2
#define PCX_INVALIDLEN	 4
#define PCX_OUTOFMEMORY	8


BOOLEAN SetPcxPalette( PcxObject *pCurrentPcxObject, HIMAGE hImage );
BOOLEAN BlitPcxToBuffer( PcxObject *pCurrentPcxObject, UINT8 *pBuffer, UINT16 usBufferWidth, UINT16 usBufferHeight, UINT16 usX, UINT16 usY, BOOLEAN fTransp);
PcxObject *LoadPcx(STR8 pFilename);


BOOLEAN LoadPCXFileToImage( HIMAGE hImage, UINT16 fContents )
{
	PcxObject *pPcxObject;

	// First Load a PCX Image
	pPcxObject = LoadPcx( hImage->ImageFile );

	if ( pPcxObject == NULL )
	{
		return( FALSE );
	}

	// Set some header information
	hImage->usWidth = pPcxObject->usWidth;
	hImage->usHeight = pPcxObject->usHeight;
	hImage->ubBitDepth = 8;
	hImage->fFlags = hImage->fFlags | fContents;

	// Read and allocate bitmap block if requested
	if ( fContents & IMAGE_BITMAPDATA )
	{
		// Allocate memory for buffer
		hImage->p8BPPData = (UINT8 *) MemAlloc( (UINT32) hImage->usWidth * hImage->usHeight );

		if ( hImage->p8BPPData == NULL ||
			!BlitPcxToBuffer( pPcxObject, hImage->p8BPPData, hImage->usWidth, hImage->usHeight, 0, 0, FALSE ) )
		{
			if ( hImage->p8BPPData != NULL )
				MemFree( hImage->p8BPPData );
			hImage->p8BPPData = NULL;
			MemFree( pPcxObject->pPcxBuffer );
			MemFree( pPcxObject );
			return( FALSE );
		}
	}

	if ( fContents & IMAGE_PALETTE )
	{
		SetPcxPalette( pPcxObject, hImage );

		// Create 16 BPP palette if flags and BPP justify
		hImage->pui16BPPPalette = Create16BPPPalette( hImage->pPalette );

	}

	// Free and remove pcx object
	MemFree( pPcxObject->pPcxBuffer );
	MemFree( pPcxObject );

	return( TRUE );
}


PcxObject *LoadPcx(STR8 pFilename)
{
	PcxHeader	Header;
	PcxObject *pCurrentPcxObject;
	HWFILE	 hFileHandle;
	UINT32	 uiFileSize;

	// Open and read in the file
	if ((hFileHandle = FileOpen(pFilename, FILE_ACCESS_READ | FILE_OPEN_EXISTING, FALSE)) == 0)
	{ // damn we failed to open the file
	return NULL;
	}

	uiFileSize = FileGetSize(hFileHandle);
	if (uiFileSize <= sizeof(PcxHeader) + 768)
	{
		FileClose( hFileHandle );
		return NULL;
	}

	// Create a PCX object.
	pCurrentPcxObject = (PcxObject *) MemAlloc( sizeof( PcxObject ) );

	if ( pCurrentPcxObject == NULL )
	{
		FileClose( hFileHandle );
		return( NULL );
	}

	pCurrentPcxObject->uiBufferSize = uiFileSize - (sizeof(PcxHeader) + 768);
	pCurrentPcxObject->pPcxBuffer = (UINT8 *) MemAlloc( pCurrentPcxObject->uiBufferSize );

	if ( pCurrentPcxObject->pPcxBuffer == NULL )
	{
		MemFree( pCurrentPcxObject );
		FileClose( hFileHandle );
		return( NULL );
	}

	// Ok we now have a file handle, so let's read in the data
	if ( !FileRead( hFileHandle, &Header, sizeof(PcxHeader), NULL ) ||
		Header.ubManufacturer != 10 || Header.ubEncoding != 1 ||
		!FileRead( hFileHandle, pCurrentPcxObject->pPcxBuffer, pCurrentPcxObject->uiBufferSize, NULL ) ||
		!FileRead( hFileHandle, pCurrentPcxObject->ubPalette, 768, NULL ) )
	{
		MemFree( pCurrentPcxObject->pPcxBuffer );
		MemFree( pCurrentPcxObject );
		FileClose( hFileHandle );
		return( NULL );
	}

	if (Header.ubBitsPerPixel == 8)
	{
	pCurrentPcxObject->usPcxFlags = PCX_256COLOR;
	} else
	{
	pCurrentPcxObject->usPcxFlags	= 0;
	}

	pCurrentPcxObject->usWidth		= 1 + (Header.usRight - Header.usLeft);
	pCurrentPcxObject->usHeight	 = 1 + (Header.usBottom - Header.usTop);

	// Close file
	FileClose( hFileHandle );

	return pCurrentPcxObject;
}

BOOLEAN BlitPcxToBuffer( PcxObject *pCurrentPcxObject, UINT8 *pBuffer, UINT16 usBufferWidth, UINT16 usBufferHeight, UINT16 usX, UINT16 usY, BOOLEAN fTransp)
{
	const UINT8 *pPcxBuffer = pCurrentPcxObject->pPcxBuffer;
	const UINT32 uiBufferSize = pCurrentPcxObject->uiBufferSize;
	const UINT16 usWidth = pCurrentPcxObject->usWidth;
	UINT32 uiMaxX = (UINT32) usX + usWidth;
	UINT32 uiMaxY = (UINT32) usY + pCurrentPcxObject->usHeight;
	UINT32 uiOffset = 0;
	UINT8 ubRepCount = 0;
	UINT8 ubCurrentByte = 0;

	if (uiMaxX > usBufferWidth)
	{
		pCurrentPcxObject->usPcxFlags |= PCX_X_CLIPPING;
		uiMaxX = usBufferWidth;
	}
	if (uiMaxY > usBufferHeight)
	{
		pCurrentPcxObject->usPcxFlags |= PCX_Y_CLIPPING;
		uiMaxY = usBufferHeight;
	}
	if (usX >= uiMaxX || usY >= uiMaxY)
		return( TRUE );

	for (UINT32 uiY = usY; uiY < uiMaxY; ++uiY)
	{
		const UINT32 uiRowOffset = uiY * usBufferWidth;

		// Consume the entire source row, including pixels clipped at the right edge.
		for (UINT32 uiColumn = 0; uiColumn < usWidth; ++uiColumn)
		{
			if (ubRepCount == 0)
			{
				if (uiOffset >= uiBufferSize)
					return( FALSE );

				ubCurrentByte = pPcxBuffer[uiOffset++];
				ubRepCount = 1;
				if (ubCurrentByte >= 0xC0)
				{
					ubRepCount = ubCurrentByte & 0x3F;
					if (ubRepCount == 0 || uiOffset >= uiBufferSize)
						return( FALSE );

					ubCurrentByte = pPcxBuffer[uiOffset++];
				}
			}

			const UINT32 uiX = usX + uiColumn;
			if (uiX < uiMaxX && (!fTransp || ubCurrentByte != 0))
				pBuffer[uiRowOffset + uiX] = ubCurrentByte;
			--ubRepCount;
		}
	}

	return( TRUE );
}

BOOLEAN SetPcxPalette( PcxObject *pCurrentPcxObject, HIMAGE hImage )
{
	UINT16 Index;
	UINT8	*pubPalette;

	pubPalette = &(pCurrentPcxObject->ubPalette[0]);

	// Allocate memory for palette
	hImage->pPalette = (SGPPaletteEntry *) MemAlloc( sizeof( SGPPaletteEntry ) * 256 );

	if ( hImage->pPalette == NULL )
	{
		return( FALSE );
	}

	// Initialize the proper palette entries
	for (Index = 0; Index < 256; Index++)
	{
		hImage->pPalette[ Index ].peRed	= *(pubPalette+(Index*3));
	hImage->pPalette[ Index ].peGreen = *(pubPalette+(Index*3)+1);
	hImage->pPalette[ Index ].peBlue	= *(pubPalette+(Index*3)+2);
	hImage->pPalette[ Index ].peFlags = 0;
	}

	return TRUE;
}
