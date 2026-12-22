// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#ifdef PRECOMPILEDHEADERS
	#include "Tactical All.h"
#else
	#include "sgp.h"
	#include "Overhead.h"
	#include "Weapons.h"
	#include "Debug Control.h"
	#include "expat.h"
	#include "XML.h"
	#include "Inventory Choosing.h"
#endif
#include <errno.h>
#include <stdlib.h>

struct
{
	PARSE_STAGE	curElement;

	CHAR8		szCharData[MAX_CHAR_DATA_LENGTH+1];
	ARMY_GUN_CHOICE_TYPE		curArmyItemChoices;
	ARMY_GUN_CHOICE_TYPE *	curArray;
	UINT32			maxArraySize;
	BOOLEAN hasInvalidValue;
	BOOLEAN sawRoot;
	BOOLEAN sawUiIndex;
	bool slotSeen[MAX_ARMY_ITEM_CHOICES];

	UINT32			currentDepth;
	UINT32			maxReadDepth;
}
typedef armyitemchoicesParseData;

static bool parse_item_choice_slot(const XML_Char *name, size_t *out_idx)
{
	if (!name || !out_idx || strncmp(name, "bItemNo", 7) != 0)
		return false;
	const XML_Char *p = name + 7;
	if (*p < '1' || *p > '9')
		return false;
	size_t n = 0;
	for (; *p != '\0'; ++p)
	{
		if (*p < '0' || *p > '9')
			return false;
		n = n * 10 + (size_t)(*p - '0');
		if (n > MAX_ARMY_ITEM_CHOICES)
			return false;
	}
	*out_idx = n - 1;
	return true;
}

static void XMLCALL
armyitemchoicesStartElementHandle(void *userData, const XML_Char *name, const XML_Char **atts)
{
	armyitemchoicesParseData * pData = (armyitemchoicesParseData *)userData;
	size_t slotIdx;

	if(pData->currentDepth <= pData->maxReadDepth) //are we reading this element?
	{
		if(strcmp(name, "ENEMYITEMCHOICESLIST") == 0 && pData->curElement == ELEMENT_NONE)
		{
			pData->curElement = ELEMENT_LIST;
			pData->sawRoot = TRUE;

			memset(pData->curArray,0,sizeof(ARMY_GUN_CHOICE_TYPE)*pData->maxArraySize);

			pData->maxReadDepth++; //we are not skipping this element
		}
		else if(strcmp(name, "ENEMYITEMCHOICES") == 0 && pData->curElement == ELEMENT_LIST)
		{
			pData->curElement = ELEMENT;

			memset(&pData->curArmyItemChoices,0,sizeof(ARMY_GUN_CHOICE_TYPE));
			pData->sawUiIndex = FALSE;
			memset(pData->slotSeen, 0, sizeof(pData->slotSeen));

			pData->maxReadDepth++; //we are not skipping this element
		}
		else if(pData->curElement == ELEMENT &&
				(strcmp(name, "uiIndex") == 0 ||
				strcmp(name, "ubChoices") == 0 ||
				parse_item_choice_slot(name, &slotIdx) ))
		{
			pData->curElement = ELEMENT_PROPERTY;

			pData->maxReadDepth++; //we are not skipping this element
		}
		else if (pData->curElement == ELEMENT && strncmp(name, "bItemNo", 7) == 0 && !parse_item_choice_slot(name, &slotIdx)) pData->hasInvalidValue = TRUE;

		pData->szCharData[0] = '\0';
	}

	pData->currentDepth++;

}

static void XMLCALL
armyitemchoicesCharacterDataHandle(void *userData, const XML_Char *str, int len)
{
	armyitemchoicesParseData * pData = (armyitemchoicesParseData *)userData;

	if( (pData->currentDepth <= pData->maxReadDepth) &&
		(strlen(pData->szCharData) < MAX_CHAR_DATA_LENGTH)
	){
		strncat(pData->szCharData,str,__min((unsigned int)len,MAX_CHAR_DATA_LENGTH-strlen(pData->szCharData)));
	}
}


static void XMLCALL
armyitemchoicesEndElementHandle(void *userData, const XML_Char *name)
{
	armyitemchoicesParseData * pData = (armyitemchoicesParseData *)userData;
	size_t slotIdx;

	if(pData->currentDepth <= pData->maxReadDepth) //we're at the end of an element that we've been reading
	{
		if(strcmp(name, "ENEMYITEMCHOICESLIST") == 0)
		{
			pData->curElement = ELEMENT_NONE;
		}
		else if(strcmp(name, "ENEMYITEMCHOICES") == 0)
		{
			pData->curElement = ELEMENT_LIST;

			if (!pData->sawUiIndex)
				pData->hasInvalidValue = TRUE;
			/* All active slots 1..ubChoices must be populated (0 blank active slots in stock/IoV). */
			for (UINT32 k = 0; k < pData->curArmyItemChoices.ubChoices; ++k)
			{
				if (!pData->slotSeen[k] || pData->curArmyItemChoices.bItemNo[k] < 0)
				{
					pData->hasInvalidValue = TRUE;
					break;
				}
			}

			if (pData->sawUiIndex && !pData->hasInvalidValue)
			{
				pData->curArray[pData->curArmyItemChoices.uiIndex] = pData->curArmyItemChoices; //write the armyitemchoices into the table
			}
		}
		else if(strcmp(name, "uiIndex") == 0)
		{
			pData->curElement = ELEMENT;
			const char *start = pData->szCharData + strspn(pData->szCharData, " \t\r\n");
			errno = 0;
			char *end = NULL;
			unsigned long val = strtoul(start, &end, 0);
			if (end != start)
				while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
					++end;
			if (*start == '-' || end == start || *end != '\0' || errno == ERANGE || val >= pData->maxArraySize)
				pData->hasInvalidValue = TRUE;
			else
			{
				pData->curArmyItemChoices.uiIndex = (UINT32)val;
				pData->sawUiIndex = TRUE;
			}
		}
		else if(strcmp(name, "ubChoices") == 0)
		{
			pData->curElement = ELEMENT;
			errno = 0;
			char *end = NULL;
			long choices = strtol(pData->szCharData, &end, 10);
			if (end != pData->szCharData)
				while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
					++end;
			if (end == pData->szCharData || *end != '\0' || errno == ERANGE || choices < 0 || choices > MAX_ARMY_ITEM_CHOICES)
				pData->hasInvalidValue = TRUE;
			else
				pData->curArmyItemChoices.ubChoices = (UINT8)choices;
		}
		else if(parse_item_choice_slot(name, &slotIdx))
		{
			pData->curElement = ELEMENT;
			if (*(pData->szCharData + strspn(pData->szCharData, " \t\r\n")) == '\0')
				pData->curArmyItemChoices.bItemNo[slotIdx] = 0;
			else
			{
				errno = 0;
				char *end = NULL;
				long val = strtol(pData->szCharData, &end, 10);
				if (end != pData->szCharData)
					while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')
						++end;
				if (end == pData->szCharData || *end != '\0' || errno == ERANGE || val < -1 || val >= MAXITEMS)
					pData->hasInvalidValue = TRUE;
				else
				{
					pData->curArmyItemChoices.bItemNo[slotIdx] = (INT16)val;
					pData->slotSeen[slotIdx] = true;
				}
			}
		}

		pData->maxReadDepth--;
	}

	pData->currentDepth--;
}




BOOLEAN ReadInArmyItemChoicesStats(ARMY_GUN_CHOICE_TYPE* pGunChoice, STR fileName)
{
	HWFILE		hFile;
	UINT32		uiBytesRead;
	UINT32		uiFSize;
	CHAR8 *		lpcBuffer;
	XML_Parser	parser = XML_ParserCreate(NULL);

	armyitemchoicesParseData pData;

	DebugMsg(TOPIC_JA2, DBG_LEVEL_3, "Loading EnemyItemChoicess.xml" );

	// Open armyitemchoices file
	hFile = FileOpen( fileName, FILE_ACCESS_READ, FALSE );
	if ( !hFile )
		return( FALSE );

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


	XML_SetElementHandler(parser, armyitemchoicesStartElementHandle, armyitemchoicesEndElementHandle);
	XML_SetCharacterDataHandler(parser, armyitemchoicesCharacterDataHandle);


	ARMY_GUN_CHOICE_TYPE tmpArray[MAX_ITEM_TYPES];
	memset(tmpArray, 0, sizeof(tmpArray));
	memset(&pData,0,sizeof(pData));
	pData.curArray = tmpArray;
	pData.maxArraySize = MAX_ITEM_TYPES;

	XML_SetUserData(parser, &pData);


	if(!XML_Parse(parser, lpcBuffer, uiFSize, TRUE))
	{
		CHAR8 errorBuf[511];

		sprintf(errorBuf, "XML Parser Error in EnemyItemChoicess.xml: %s at line %d", XML_ErrorString(XML_GetErrorCode(parser)), XML_GetCurrentLineNumber(parser));
		LiveMessage(errorBuf);

		MemFree(lpcBuffer);
		XML_ParserFree(parser);
		return FALSE;
	}

	MemFree(lpcBuffer);


	XML_ParserFree(parser);


	if (!pData.sawRoot || pData.hasInvalidValue)
	{
		LiveMessage("XML Parser Error in EnemyItemChoices.xml: invalid or missing root/choice value");
		return FALSE;
	}

	memcpy(pGunChoice, tmpArray, sizeof(tmpArray));
	return TRUE;
}
BOOLEAN WriteArmyItemChoicesStats()
{
	//DebugMsg (TOPIC_JA2,DBG_LEVEL_3,"writearmyitemchoicesstats");
	HWFILE		hFile;

	//Debug code; make sure that what we got from the file is the same as what's there
	// Open a new file
	hFile = FileOpen( "TABLEDATA\\EnemyItemChoices out.xml", FILE_ACCESS_WRITE | FILE_CREATE_ALWAYS, FALSE );
	if ( !hFile )
		return( FALSE );

	{
		UINT32 cnt;

		FilePrintf(hFile,"<ENEMYITEMCHOICESLIST>\r\n");
		for(cnt = 0;cnt < ARMY_GUN_LEVELS;cnt++)
		{

			FilePrintf(hFile,"\t<ENEMYITEMCHOICES>\r\n");

			FilePrintf(hFile,"\t\t<uiIndex>%d</uiIndex>\r\n",								cnt );
			FilePrintf(hFile,"\t\t<ubChoices>%d</ubChoices>\r\n",							gArmyItemChoices[SOLDIER_CLASS_NONE][cnt].ubChoices	);
			for (int i=0;i<MAX_ARMY_ITEM_CHOICES;i++)
				FilePrintf(hFile,"\t\t<bItemNo%d>%d</bItemNo%d>\r\n",i+1,gArmyItemChoices[SOLDIER_CLASS_NONE][cnt].bItemNo[i],i+1	);


			FilePrintf(hFile,"\t</ENEMYITEMCHOICES>\r\n");
		}
		FilePrintf(hFile,"</ENEMYITEMCHOICESLIST>\r\n");
	}
	FileClose( hFile );

	return( TRUE );
}
