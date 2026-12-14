// Modified 2026-12-11 by the JA2 Native Port contributors: preserve sector-name overlays and correct Tracona's inherited surface labels.
#ifdef PRECOMPILEDHEADERS
	#include "Strategic All.h"
	#include "XML.h"
#else
	#include "builddefines.h"
	#include <stdio.h>
	#include "XML.h"
	#include "expat.h"
	#include "string.h"
	#include "Campaign Types.h"
	#include "FileMan.h"
	#include "MemMan.h"
	#include "Debug Control.h"
	#include "mapscreen.h"
#endif

#if defined(JA2_NATIVE) && defined(JA2UB)
#include "ja2n_lang.h"
#include "tracona_sector_names.h"
#include <vfs/Core/vfs.h>
#include <cctype>
#include <cstdlib>
#endif

#define MAX_CHAR_DATA_LENGTH			500

// Four different sector names, used at different times.
extern CHAR16 gzSectorNames[256][4][MAX_SECTOR_NAME_LENGTH];

// Flugente: external sector data
extern SECTOR_EXT_DATA	SectorExternalData[256][4];

// moved to lua
//extern CHAR16 gzSectorUndergroundNames1[256][4][MAX_SECTOR_NAME_LENGTH]; 
//extern CHAR16 gzSectorUndergroundNames2[256][4][MAX_SECTOR_NAME_LENGTH]; 
//extern CHAR16 gzSectorUndergroundNames3[256][4][MAX_SECTOR_NAME_LENGTH]; 

typedef struct
{
	PARSE_STAGE		curElement;
	CHAR8			szCharData[MAX_CHAR_DATA_LENGTH+1];
	UINT8			sCurSectorX;
	UINT8			sCurSectorY;
	CHAR16			szCurUnexploredName[MAX_SECTOR_NAME_LENGTH];
	CHAR16			szCurDetailedUnexploredName[MAX_SECTOR_NAME_LENGTH];
	CHAR16			szCurExploredName[MAX_SECTOR_NAME_LENGTH];
	CHAR16			szCurDetailedExploredName[MAX_SECTOR_NAME_LENGTH];
	SECTOR_EXT_DATA sectordata;
	UINT8			curSupplyType;
	UINT32			currentDepth;
	UINT32			maxReadDepth;
#if defined(JA2_NATIVE) && defined(JA2UB)
	const char *traconaCampaign;
#endif
} SectorNameParseData;


BOOLEAN SectorName_TextOnly;

INT8 Sector_Level;

#if defined(JA2_NATIVE) && defined(JA2UB)
static const char *InheritedTraconaSectorNames(const char *fileName, bool localized)
{
	const char *campaign = std::getenv("JA2N_CAMPAIGN_ID");
	if (!campaign || (strcmp(campaign, "tracona-ub") != 0 && strcmp(campaign, "tracona-expanded") != 0))
		return nullptr;

	auto *file = getVFS()->getReadFile(vfs::Path(fileName));
	vfs::Path realPath;
	if (!file || !file->_getRealPath(realPath))
		return nullptr;

	std::string owner = realPath.to_string();
	std::string virtualPath = fileName;
	for (auto *path : {&owner, &virtualPath})
	{
		for (char &c : *path)
			c = c == '\\' ? '/' : static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
		if (path->compare(0, 2, "./") == 0)
			path->erase(0, 2);
	}
	if (owner == "data-1.13/" + virtualPath || (localized && owner == "data-ub/" + virtualPath))
		return campaign;
	return nullptr;
}
#endif

static void StoreSurfaceSectorNames(unsigned sector, const SectorNameParseData *data)
{
	const CHAR16 *const names[] = {
		data->szCurUnexploredName, data->szCurDetailedUnexploredName,
		data->szCurExploredName, data->szCurDetailedExploredName
	};
	for (unsigned i = 0; i < 4; ++i)
	{
		if (SectorName_TextOnly && !names[i][0])
			continue;
		CHAR16 *stored = gzSectorNames[sector][i];
#if defined(JA2_NATIVE) && defined(JA2UB)
		const CHAR16 *replacement = ja2_tracona_sector_name(data->traconaCampaign, ja2n_lang_code(),
			sector, i >= 2, names[i]);
		if (replacement)
		{
			// A localized copy of Arulco's table must not replace a campaign-authored base label.
			if (!SectorName_TextOnly || !stored[0])
				wcscpy(stored, replacement);
			continue;
		}
#endif
		wcscpy(stored, names[i]);
	}
}

static void XMLCALL
SectorNameStartElementHandle(void *userData, const XML_Char *name, const char **atts)
{
	SectorNameParseData * pData = (SectorNameParseData *) userData;

	if(pData->currentDepth <= pData->maxReadDepth) //are we reading this element?
	{

		if(strcmp(name, "SECTOR_NAMES") == 0 && pData->curElement == ELEMENT_NONE)
		{
			pData->curElement = ELEMENT_LIST;
			pData->maxReadDepth++; //we are not skipping this element
			if (!SectorName_TextOnly && Sector_Level == 0)
			{
				for (UINT16 x = 0; x < 256; x++)
				{
					gzSectorNames[x][0][0]=0;
					gzSectorNames[x][1][0]=0;
					gzSectorNames[x][2][0]=0;
					gzSectorNames[x][3][0]=0;
				}
			}
		}

		else if(strcmp(name, "SECTOR") == 0 && pData->curElement == ELEMENT_LIST)
		{
			pData->curElement = ELEMENT;
			pData->maxReadDepth++; //we are not skipping this element
			pData->szCurUnexploredName[0] = 0;
			pData->szCurDetailedUnexploredName[0] = 0;
			pData->szCurExploredName[0] = 0;
			pData->szCurDetailedExploredName[0] = 0;
		}

		else if(pData->curElement == ELEMENT &&
				(strcmp(name, "SectorGrid") == 0  ||
				strcmp(name, "szUnexploredName") == 0 ||
				strcmp(name, "szDetailedUnexploredName") == 0 ||
				strcmp(name, "szExploredName") == 0 ||
				strcmp(name, "szDetailedExploredName") == 0 ||
				strcmp(name, "sWaterType") == 0 ||
				strcmp(name, "usNaturalDirt") == 0 ||
				strcmp(name, "usCurfewValue") == 0 ||
				strcmp(name, "sRadioScanModifier") == 0 ||
				strcmp(name, "usPrisonRoomNumber00") == 0 ||
				strcmp(name, "usPrisonRoomNumber01") == 0 ||
				strcmp(name, "usPrisonRoomNumber02") == 0 ||
				strcmp(name, "usPrisonRoomNumber03") == 0 ||
				strcmp(name, "usPrisonRoomNumber04") == 0 ||
				strcmp(name, "usPrisonRoomNumber05") == 0 ||
				strcmp(name, "usPrisonRoomNumber06") == 0 ||
				strcmp(name, "usPrisonRoomNumber07") == 0 ||
				strcmp(name, "usPrisonRoomNumber08") == 0 ||
				strcmp(name, "usPrisonRoomNumber09") == 0 ||
				strcmp(name, "usPrisonRoomNumber10") == 0 ||
				strcmp(name, "usPrisonRoomNumber11") == 0 ||
				strcmp(name, "usPrisonRoomNumber12") == 0 ||
				strcmp(name, "usPrisonRoomNumber13") == 0 ||
				strcmp(name, "usPrisonRoomNumber14") == 0 ||
				strcmp(name, "usPrisonRoomNumber15") == 0 ||
				strcmp(name, "usCivilianPopulation") == 0 ))
		{
			pData->curElement = ELEMENT_PROPERTY;

			pData->maxReadDepth++; //we are not skipping this element
		}

		pData->szCharData[0] = '\0';
	}

	pData->currentDepth++;
}



static void XMLCALL
SectorNameCharacterDataHandle(void *userData, const XML_Char *str, int len)
{
	SectorNameParseData * pData = (SectorNameParseData *) userData;

	if(pData->currentDepth <= pData->maxReadDepth && strlen(pData->szCharData) < MAX_CHAR_DATA_LENGTH)
		strncat(pData->szCharData,str,__min((unsigned int)len,MAX_CHAR_DATA_LENGTH-strlen(pData->szCharData)));
}


static void XMLCALL
SectorNameEndElementHandle(void *userData, const XML_Char *name)
{
	SectorNameParseData * pData = (SectorNameParseData *)userData;

	if(pData->currentDepth <= pData->maxReadDepth) //we're at the end of an element that we've been reading
	{
		if(strcmp(name, "SECTOR_NAMES") == 0)
		{
			pData->curElement = ELEMENT_NONE;
		}
		else if(strcmp(name, "SECTOR") == 0)
		{
			pData->curElement = ELEMENT_LIST;

			UINT8 ubSectorId = SECTOR(pData->sCurSectorX, pData->sCurSectorY);
			if (ubSectorId >= 0 && ubSectorId < 256)
			{
				if (Sector_Level == 0)
					StoreSurfaceSectorNames(ubSectorId, pData);
				if (!SectorName_TextOnly)
				{
					// moved to lua
					//else if (Sector_Level == 1 )
					//{
					//	wcscpy(gzSectorUndergroundNames1[ubSectorId][0], pData->szCurUnexploredName);
					//	wcscpy(gzSectorUndergroundNames1[ubSectorId][1], pData->szCurDetailedUnexploredName);
					//	wcscpy(gzSectorUndergroundNames1[ubSectorId][2], pData->szCurExploredName);
					//	wcscpy(gzSectorUndergroundNames1[ubSectorId][3], pData->szCurDetailedExploredName);					
					//}
					//else if (Sector_Level == 2 )
					//{
					//	wcscpy(gzSectorUndergroundNames2[ubSectorId][0], pData->szCurUnexploredName);
					//	wcscpy(gzSectorUndergroundNames2[ubSectorId][1], pData->szCurDetailedUnexploredName);
					//	wcscpy(gzSectorUndergroundNames2[ubSectorId][2], pData->szCurExploredName);
					//	wcscpy(gzSectorUndergroundNames2[ubSectorId][3], pData->szCurDetailedExploredName);					
					//}
					//else if (Sector_Level == 3 )
					//{
					//	wcscpy(gzSectorUndergroundNames3[ubSectorId][0], pData->szCurUnexploredName);
					//	wcscpy(gzSectorUndergroundNames3[ubSectorId][1], pData->szCurDetailedUnexploredName);
					//	wcscpy(gzSectorUndergroundNames3[ubSectorId][2], pData->szCurExploredName);
					//	wcscpy(gzSectorUndergroundNames3[ubSectorId][3], pData->szCurDetailedExploredName);
					//}

					SectorExternalData[ubSectorId][0].usWaterType = pData->sectordata.usWaterType;
					SectorExternalData[ubSectorId][1].usWaterType = pData->sectordata.usWaterType;
					SectorExternalData[ubSectorId][2].usWaterType = pData->sectordata.usWaterType;
					SectorExternalData[ubSectorId][3].usWaterType = pData->sectordata.usWaterType;

					SectorExternalData[ubSectorId][0].usNaturalDirt = pData->sectordata.usNaturalDirt;
					SectorExternalData[ubSectorId][1].usNaturalDirt = pData->sectordata.usNaturalDirt;
					SectorExternalData[ubSectorId][2].usNaturalDirt = pData->sectordata.usNaturalDirt;
					SectorExternalData[ubSectorId][3].usNaturalDirt = pData->sectordata.usNaturalDirt;

					SectorExternalData[ubSectorId][0].usCurfewValue = pData->sectordata.usCurfewValue;
					SectorExternalData[ubSectorId][1].usCurfewValue = pData->sectordata.usCurfewValue;
					SectorExternalData[ubSectorId][2].usCurfewValue = pData->sectordata.usCurfewValue;
					SectorExternalData[ubSectorId][3].usCurfewValue = pData->sectordata.usCurfewValue;

					INT8 radioscanmod = max( -3, pData->sectordata.sRadioScanModifier );
					radioscanmod = min( 3, pData->sectordata.sRadioScanModifier );
					SectorExternalData[ubSectorId][0].sRadioScanModifier = pData->sectordata.sRadioScanModifier;
					SectorExternalData[ubSectorId][1].sRadioScanModifier = pData->sectordata.sRadioScanModifier;
					SectorExternalData[ubSectorId][2].sRadioScanModifier = pData->sectordata.sRadioScanModifier;
					SectorExternalData[ubSectorId][3].sRadioScanModifier = pData->sectordata.sRadioScanModifier;

					SectorExternalData[ubSectorId][0].usCivilianPopulation = pData->sectordata.usCivilianPopulation;
					SectorExternalData[ubSectorId][1].usCivilianPopulation = pData->sectordata.usCivilianPopulation;
					SectorExternalData[ubSectorId][2].usCivilianPopulation = pData->sectordata.usCivilianPopulation;
					SectorExternalData[ubSectorId][3].usCivilianPopulation = pData->sectordata.usCivilianPopulation;
					
					for(UINT8 i = 0; i <MAX_PRISON_ROOMS; ++i)
					{
						SectorExternalData[ubSectorId][0].usPrisonRoomNumber[i] = pData->sectordata.usPrisonRoomNumber[i];
						pData->sectordata.usPrisonRoomNumber[i] = 0;
					}

					// clean up values afterwards
					pData->sectordata.usWaterType = 0;
					pData->sectordata.usNaturalDirt = 100;
					pData->sectordata.usCurfewValue = 0;
					pData->sectordata.sRadioScanModifier = 0;
					pData->sectordata.usCivilianPopulation = 0;
				}
			}	
		}

		else if(strcmp(name, "SectorGrid") == 0 )
		{
			UINT8	x, y;
			pData->curElement = ELEMENT;

			y = (UINT8)pData->szCharData[0] & 0x1F;
			x = (UINT8)atol(&pData->szCharData[1]);
			if ( x > 0 && x <= 16	&& y > 0 && y <= 16 )
			{
				pData->sCurSectorX	= x;
				pData->sCurSectorY  = y;
			}
		}
		else if(strcmp(name, "szUnexploredName") == 0 )
		{
			pData->curElement = ELEMENT;

			MultiByteToWideChar( CP_UTF8, 0, pData->szCharData, -1, pData->szCurUnexploredName, sizeof(pData->szCurUnexploredName)/sizeof(pData->szCurUnexploredName[0]) );
			pData->szCurUnexploredName[sizeof(pData->szCurUnexploredName)/sizeof(pData->szCurUnexploredName[0]) - 1] = '\0';
		}

		else if(strcmp(name, "szDetailedUnexploredName") == 0 )
		{
			pData->curElement = ELEMENT;

			MultiByteToWideChar( CP_UTF8, 0, pData->szCharData, -1, pData->szCurDetailedUnexploredName, sizeof(pData->szCurDetailedUnexploredName)/sizeof(pData->szCurDetailedUnexploredName[0]) );
			pData->szCurDetailedUnexploredName[sizeof(pData->szCurDetailedUnexploredName)/sizeof(pData->szCurDetailedUnexploredName[0]) - 1] = '\0';
		}

		else if(strcmp(name, "szExploredName") == 0 )
		{
			pData->curElement = ELEMENT;

			MultiByteToWideChar( CP_UTF8, 0, pData->szCharData, -1, pData->szCurExploredName, sizeof(pData->szCurExploredName)/sizeof(pData->szCurExploredName[0]) );
			pData->szCurExploredName[sizeof(pData->szCurExploredName)/sizeof(pData->szCurExploredName[0]) - 1] = '\0';
		}

		else if(strcmp(name, "szDetailedExploredName") == 0 )
		{
			pData->curElement = ELEMENT;

			MultiByteToWideChar( CP_UTF8, 0, pData->szCharData, -1, pData->szCurDetailedExploredName, sizeof(pData->szCurDetailedExploredName)/sizeof(pData->szCurDetailedExploredName[0]) );
			pData->szCurDetailedExploredName[sizeof(pData->szCurDetailedExploredName)/sizeof(pData->szCurDetailedExploredName[0]) - 1] = '\0';
		}

		else if(strcmp(name, "sWaterType") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usWaterType = (UINT8)atol( pData->szCharData );
		}

		else if(strcmp(name, "usNaturalDirt") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usNaturalDirt = (UINT16)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usCurfewValue") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usCurfewValue = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "sRadioScanModifier") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.sRadioScanModifier = (INT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber00") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[0] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber01") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[1] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber02") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[2] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber03") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[3] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber04") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[4] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber05") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[5] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber06") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[6] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber07") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[7] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber08") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[8] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber09") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[9] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber10") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[10] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber11") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[11] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber12") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[12] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber13") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[13] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber14") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[14] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usPrisonRoomNumber15") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usPrisonRoomNumber[15] = (UINT8)atoi( pData->szCharData );
		}
		else if(strcmp(name, "usCivilianPopulation") == 0)
		{
			pData->curElement = ELEMENT;
			pData->sectordata.usCivilianPopulation = (UINT16)atoi( pData->szCharData );
		}

		pData->maxReadDepth--;
	}

	pData->currentDepth--;
}


BOOLEAN ReadInSectorNames(STR fileName, BOOLEAN localizedVersion, INT8 Level )
{
	HWFILE		hFile;
	UINT32		uiBytesRead;
	UINT32		uiFSize;
	CHAR8 *		lpcBuffer;
	XML_Parser	parser = XML_ParserCreate(NULL);

	SectorNameParseData pData;
	
	Sector_Level = Level;

	SectorName_TextOnly = localizedVersion;
	hFile = FileOpen( fileName, FILE_ACCESS_READ, FALSE );
	if ( !hFile )
		return( localizedVersion );

	uiFSize = FileGetSize(hFile);
	lpcBuffer = (CHAR8 *) MemAlloc(uiFSize+1);

	//Read in block
	if ( !FileRead( hFile, lpcBuffer, uiFSize, &uiBytesRead ) )
	{
		MemFree(lpcBuffer);
		return( FALSE );
	}

	lpcBuffer[uiFSize] = 0; //add a null terminator

	FileClose( hFile );


	XML_SetElementHandler(parser, SectorNameStartElementHandle, SectorNameEndElementHandle);
	XML_SetCharacterDataHandler(parser, SectorNameCharacterDataHandle);


	memset(&pData,0,sizeof(pData));
#if defined(JA2_NATIVE) && defined(JA2UB)
	pData.traconaCampaign = Sector_Level == 0 ? InheritedTraconaSectorNames(fileName, localizedVersion) : nullptr;
#endif
	XML_SetUserData(parser, &pData);

	if(!XML_Parse(parser, lpcBuffer, uiFSize, TRUE))
	{
		CHAR8 errorBuf[511];
		sprintf(errorBuf, "XML Parser Error in SectorNames.xml: %s at line %d", XML_ErrorString(XML_GetErrorCode(parser)), XML_GetCurrentLineNumber(parser));
		LiveMessage(errorBuf);

		MemFree(lpcBuffer);
		return FALSE;
	}

	MemFree(lpcBuffer);

	XML_ParserFree(parser);

	return TRUE;
}
