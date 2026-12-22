// Modified 2026-12-15 by the JA2 Native Port contributors: localize body and rifle stance labels and tooltips.
#include "FieldWebLocale.h"
// Modified 2026-12-02, 2026-10-30, 2026-11-23 by the JA2 Native Port contributors: wide string literals as char16_t (u""), include paths in on-disk case; integrate rifle stance selector with live sprite previews; see git log.
#ifdef PRECOMPILEDHEADERS
	#include "Laptop All.h"
	#include "IMP Color Choosing Skin Hair.h"
	#include "_Ja25EnglishText.h"
#else
	#include "IMP Color Choosing.h"
	#include "Button System.h"
	#include "Utilities.h"
	#include "DEBUG.H"
	#include "Text.h"
	#include "Font Control.h"
	#include "Font.h"
	#include "laptop.h"
	#include "IMP MainPage.h"
	#include "IMPVideoObjects.h"
	#include "WordWrap.h"
	#include "CharProfile.h"
	#include "soldier profile type.h"
	#include "IMP Portraits.h"
	#include "WCheck.h"
	#include "Animation Data.h"
	#include "GameSettings.h"
	#include "Soldier Control.h"
	#include "Cursors.h"
	#include "line.h"
	#include "mousesystem.h"
#endif

#include <cwchar>

#include "IMP Confirm.h"

enum
{ 
	PINKSKIN, 
	TANSKIN, 
	DARKSKIN, 
	BLACKSKIN, 
	NUMSKINS 
};
enum
{ 
	BROWNHEAD, 
	BLACKHEAD,
	WHITEHEAD,
	BLONDHEAD, 
	REDHEAD,
	NUMHEADS
};

enum
{
	WHITEVEST,
	GYELLOWSHIRT,
	YELLOWVEST,
	GREYVEST,
	BROWNVEST,
	PURPLESHIRT,
	BLUEVEST,
	JEANVEST,
	GREENVEST,
	REDVEST,
	BLACKSHIRT,
	NUMSHIRTS
};

enum
{
	BLUEPANTS,
	BLACKPANTS,
	JEANPANTS,
	TANPANTS,
	BEIGEPANTS,
	GREENPANTS,
	NUMPANTS
};

// Skin colors
/*STR16 sSkinTexts[]={
	L"Pink Skin",
	L"Tan Skin",
	L"Dark Skin",
	L"Black Skin",
	L"none",
};
 
// Hair colors
STR16 sHairTexts[]={
	L"Brown Head",
	L"Black Head",
	L"White Head",
	L"Blond Head",
	L"Red Head",
	L"none",
};

// Shirt colors
STR16 sShirtTexts[]={
	L"White Shirt",
	L"Green-Yellow Shirt",
	L"Yellow Shirt",
	L"Grey Shirt",
	L"Brown Shirt",
	L"Purple Shirt",
	L"Blue Shirt",
	L"Jean Shirt",
	L"Green Shirt",
	L"Red Shirt",
	L"Black Shirt",
	L"none",
};

// Pant colors
STR16 sPantsTexts[]={
	L"Blue Pants",
	L"Black Pants",
	L"Jean Pants",
	L"Tan Pants",
	L"Beige Pants",
	L"Green Pants",
	L"none",
};

STR16 sExplanationTexts[]=
{
	L"Hair Color",
	L"Skin Color",
	L"Shirt Color",
	L"Pants Color",
	L"Normal Body",
	L"Big Body",
};*/

//*******************************************************************
//
// Local Defines
//
//*******************************************************************

#define			IMP_COLOR_CHOOSING__TITLE_FONT				FONT14ARIAL

#define			IMP_COLOR_CHOOSING__FONT							FONT12ARIAL
#define			IMP_COLOR_CHOOSING__COLOR						FONT_MCOLOR_WHITE


/*enum
{
	IMP_COLOR_CHOOSING__TITLE_TEXT=NUMSKINS,
};*/


//#define	IMP_COLORS_COLUMN_CENTER_X								( LAPTOP_SCREEN_UL_X + 220 )
//#define	IMP_COLORS_COLUMN_CENTER_Y								( LAPTOP_SCREEN_UL_Y + 130 )

#define	IMP_COLORS_BOX_POS_X								( LAPTOP_SCREEN_UL_X + 194 )
#define	IMP_COLORS_BOX_POS_Y								( LAPTOP_SCREEN_UL_Y + 120 )

#define	IMP_BODY_TYPE_BTN_POS_X									( LAPTOP_SCREEN_UL_X + 24 )
#define	IMP_BODY_TYPE_BTN_POS_Y									( LAPTOP_SCREEN_UL_Y + 266 )
#define	IMP_BODY_TYPE_ROW_STEP									35

#define	IMP_STANCE_CARD_W										110
#define	IMP_STANCE_CARD_H										86
#define	IMP_STANCE_CARD0_X										( LAPTOP_SCREEN_UL_X + 257 )
#define	IMP_STANCE_CARD1_X										( LAPTOP_SCREEN_UL_X + 373 )
#define	IMP_STANCE_CARD_Y										( LAPTOP_SCREEN_UL_Y + 266 )


//*******************************************************************
//
// Global Variables
//
//*******************************************************************

INT32 iCurrentSkin = 0;
INT32 iCurrentHair = 0;
INT32 iCurrentShirt = 0;
INT32 iCurrentPants = 0;

BOOLEAN gfIST_Redraw4=FALSE;

BOOLEAN fReDrawColorScreenFlag;

BOOLEAN bBigBody;
BOOLEAN bBadAss = FALSE;

// these are the buttons for the arrows
INT32 giIMPColorChoiceButton[ 11 ];
INT32 giIMPColorChoiceButtonImage[ 11 ];

// this is the Done	buttons
INT32 giIMPColorChoiceFinsihButton = -1;
INT32 giIMPColorChoiceFinsihButtonImage = -1;

//image handle
UINT32	guiIST_GreyGoldBox4 = 0;
BOOLEAN gfGreyGoldBoxLoaded = FALSE;
BOOLEAN gfBodyControlsCreated = FALSE;
MOUSE_REGION gMR_IMPStancePreview[ 2 ];

//*******************************************************************
//
// Function Prototypes
//
//*******************************************************************

void		BtnIMPColorChoiceFinishCallback(GUI_BUTTON *btn,INT32 reason);
void		AddIMPColorChoiceButtons();
void		IMPColorChoiceDisplayBoxes();
void		RenderStancePreviewCard( INT16 sCardX, INT16 sCardY, STR16 pTitle, STR8 zAnimFile, BOOLEAN fSelected, BOOLEAN fShowStrHint );
void		BtnIMPStancePreviewCallback( MOUSE_REGION *pRegion, INT32 iReason );
void		BtnIMPSkinChoiceNextCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPSkinChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPHairChoiceNextCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPHairChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPShirtChoiceNextCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPShirtChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPPantsChoiceNextCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPPantsChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason);
void		FixRanges( void );
void		HandleIMPBodySelection( BOOLEAN fBig, BOOLEAN fAltRifle );
void		BtnIMPNormalBodyCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPBigBodyCallback(GUI_BUTTON *btn,INT32 reason);
void		BtnIMPToggleBadAssOption(GUI_BUTTON *btn,INT32 reason);
void		CreateBadAssToggleButton();
void		DextroyBadAssToggleButton();
BOOLEAN		RenderFigure();

//*******************************************************************
//
// Functions
//
//*******************************************************************



void EnterIMPColorChoice( void )
{
VOBJECT_DESC VObjectDesc = {};
	iCurrentSkin = iCurrentHair = iCurrentShirt = iCurrentPants = 0;
	bBigBody = bBadAss = FALSE;
	if (iPortraitNumber >= 0 && iPortraitNumber < MAX_NEW_IMP_PORTRAITS)
	{
		if (fCharacterIsMale)
		{
			const auto& portrait = gIMPMaleValues[iPortraitNumber];
			if (portrait.Enabled == 1 && portrait.uiIndex == iPortraitNumber && portrait.bSex == 0)
			{
				iCurrentSkin = portrait.iCurrentSkin;
				iCurrentHair = portrait.iCurrentHair;
				iCurrentShirt = portrait.iCurrentShirt;
				iCurrentPants = portrait.iCurrentPants;
				bBigBody = portrait.bBigBody;
			}
		}
		else
		{
			const auto& portrait = gIMPFemaleValues[iPortraitNumber];
			if (portrait.Enabled == 1 && portrait.uiIndex == iPortraitNumber && portrait.bSex == 1)
			{
				iCurrentSkin = portrait.iCurrentSkin;
				iCurrentHair = portrait.iCurrentHair;
				iCurrentShirt = portrait.iCurrentShirt;
				iCurrentPants = portrait.iCurrentPants;
			}
		}
	}
	FixRanges();

	//add the buttons
	AddIMPColorChoiceButtons();

	// load the stats graphic and add it
	guiIST_GreyGoldBox4 = 0;
	gfGreyGoldBoxLoaded = FALSE;
	VObjectDesc.fCreateFlags=VOBJECT_CREATE_FROMFILE;
	FilenameForBPP("LAPTOP\\SkillTraitSmallGreyIdent.sti", VObjectDesc.ImageFile);
	gfGreyGoldBoxLoaded = AddVideoObject(&VObjectDesc, &guiIST_GreyGoldBox4);



	giIMPColorChoiceFinsihButtonImage =	LoadButtonImage( "LAPTOP\\button_5.sti" ,-1,0,-1,1,-1 );
	if (giIMPColorChoiceFinsihButtonImage == -1)
		return;
	giIMPColorChoiceFinsihButton = CreateIconAndTextButton( giIMPColorChoiceFinsihButtonImage, pImpButtonText[ 24 ], FONT12ARIAL,
																FONT_WHITE, DEFAULT_SHADOW,
																FONT_WHITE, DEFAULT_SHADOW,
																TEXT_CJUSTIFIED,
																LAPTOP_SCREEN_UL_X +	( 350 ), LAPTOP_SCREEN_WEB_UL_Y + ( 340 ), BUTTON_TOGGLE, MSYS_PRIORITY_HIGH,
																BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPColorChoiceFinishCallback );



	if (giIMPColorChoiceFinsihButton != -1)
		SetButtonCursor( giIMPColorChoiceFinsihButton, CURSOR_WWW);

}


void RenderIMPColorChoice( void )
{	
	//render the metal background graphic
	RenderProfileBackGround();

	IMPColorChoiceDisplayBoxes();

	RenderAttrib1IndentFrame( 115, 42);

	// text - different for males and females
	if ( fCharacterIsMale )
	{
		DisplayWrappedString( LAPTOP_SCREEN_UL_X + 127, LAPTOP_SCREEN_WEB_UL_Y + 50,  ( 426 - 200 ), 2, FONT10ARIAL, 142, gzIMPColorChoosingText[2],FONT_BLACK,FALSE,CENTER_JUSTIFIED);

		// title
		DrawTextToScreen( gzIMPColorChoosingText[0], LAPTOP_SCREEN_UL_X - 111, LAPTOP_TITLE_Y, LAPTOP_TEXT_WIDTH, FONT14ARIAL, FONT_MCOLOR_WHITE, FONT_MCOLOR_BLACK, FALSE, CENTER_JUSTIFIED );
	}
	else
	{
		DisplayWrappedString( LAPTOP_SCREEN_UL_X + 127, LAPTOP_SCREEN_WEB_UL_Y + 50,  ( 426 - 200 ), 2, FONT10ARIAL, 142, gzIMPColorChoosingText[3],FONT_BLACK,FALSE,CENTER_JUSTIFIED);

		// title
		DrawTextToScreen( gzIMPColorChoosingText[1], LAPTOP_SCREEN_UL_X - 111, LAPTOP_TITLE_Y, LAPTOP_TEXT_WIDTH, FONT14ARIAL, FONT_MCOLOR_WHITE, FONT_MCOLOR_BLACK, FALSE, CENTER_JUSTIFIED );
	}

	// figure and frame
	RenderFigure();
	// text in the frame
	DrawTextToScreen( sColorChoiceExplanationTexts[ 0 ], IMP_COLORS_BOX_POS_X - 101, IMP_COLORS_BOX_POS_Y + 23, ( 100 ), FONT12ARIAL, FONT_WHITE, FONT_BLACK, FALSE, RIGHT_JUSTIFIED );
	DrawTextToScreen( sColorChoiceExplanationTexts[ 1 ], IMP_COLORS_BOX_POS_X - 101, IMP_COLORS_BOX_POS_Y + 50, ( 100 ), FONT12ARIAL, FONT_WHITE, FONT_BLACK, FALSE, RIGHT_JUSTIFIED );
	DrawTextToScreen( sColorChoiceExplanationTexts[ 2 ], IMP_COLORS_BOX_POS_X - 101, IMP_COLORS_BOX_POS_Y + 77, ( 100 ), FONT12ARIAL, FONT_WHITE, FONT_BLACK, FALSE, RIGHT_JUSTIFIED );
	DrawTextToScreen( sColorChoiceExplanationTexts[ 3 ], IMP_COLORS_BOX_POS_X - 101, IMP_COLORS_BOX_POS_Y + 105, ( 100 ), FONT12ARIAL, FONT_WHITE, FONT_BLACK, FALSE, RIGHT_JUSTIFIED );

}
BOOLEAN RenderFigure()
{
	VOBJECT_DESC	VObjectDesc;
	HVOBJECT hHandle;
	UINT32 uiGraphicHandle;
	UINT16 usPosX, usPosY;

	usPosX = IMP_COLORS_BOX_POS_X + 31;
	usPosY = IMP_COLORS_BOX_POS_Y + 13;

	// load it
	VObjectDesc.fCreateFlags=VOBJECT_CREATE_FROMFILE;

	// Pick images based on body type
	if ( fCharacterIsMale )
	{
		if ( bBigBody == TRUE )
			FilenameForBPP( "Laptop\\IMPBigMercImages.sti" , VObjectDesc.ImageFile);
		else
			FilenameForBPP( "Laptop\\IMPSmallMercImages.sti" , VObjectDesc.ImageFile);
	}
	else
	{
		FilenameForBPP( "Laptop\\IMPFemaleMercImages.sti" , VObjectDesc.ImageFile);
	}

	// safety check if loaded
	CHECKF(AddVideoObject(&VObjectDesc, &uiGraphicHandle));

	// Get it
	if (!GetVideoObject(&hHandle, uiGraphicHandle) || !hHandle || hHandle->usNumberOfObjects < 1 + NUMSKINS + NUMHEADS + NUMSHIRTS + NUMPANTS)
	{
		DeleteVideoObjectFromIndex(uiGraphicHandle);
		return FALSE;
	}

	// show background first
	BltVideoObject(FRAME_BUFFER, hHandle, 0, usPosX, usPosY, VO_BLT_SRCTRANSPARENCY,NULL);

	// show skin (1 - 4)
	BltVideoObject(FRAME_BUFFER, hHandle, (iChosenSkin() + 1), usPosX, usPosY, VO_BLT_SRCTRANSPARENCY,NULL);
	// show head (5 - 9)
	BltVideoObject(FRAME_BUFFER, hHandle, (iChosenHair() + 5 ), usPosX, usPosY, VO_BLT_SRCTRANSPARENCY,NULL);
	// show vest (10 - 20)
	BltVideoObject(FRAME_BUFFER, hHandle, (iChosenShirt() + 10 ), usPosX, usPosY, VO_BLT_SRCTRANSPARENCY,NULL);
	// show pants (21 - 26)
	BltVideoObject(FRAME_BUFFER, hHandle, (iChosenPants() + 21 ), usPosX, usPosY, VO_BLT_SRCTRANSPARENCY,NULL);

	DeleteVideoObjectFromIndex( uiGraphicHandle );

	// Add the frame around
	RenderColorChoiceFrame( (usPosX - 114), (usPosY - 13) );

	return ( TRUE );
}

void ExitIMPColorChoice( void )
{
	INT32 iCnt;

	if ( gfGreyGoldBoxLoaded )
	{
		DeleteVideoObjectFromIndex( guiIST_GreyGoldBox4 );
		gfGreyGoldBoxLoaded = FALSE;
	}

	//remove the buttons
	for(iCnt = 0; iCnt < 11; iCnt++)
	{
		//if there is a button allocated
		if( giIMPColorChoiceButton[iCnt] != -1 )
		{
			RemoveButton(giIMPColorChoiceButton[ iCnt ] );
			giIMPColorChoiceButton[ iCnt ] = -1;
		}
		if( giIMPColorChoiceButtonImage[iCnt] != -1 )
		{
			UnloadButtonImage(giIMPColorChoiceButtonImage[ iCnt ] );
			giIMPColorChoiceButtonImage[ iCnt ] = -1;
		}
	}

	if ( gfBodyControlsCreated )
	{
		MSYS_RemoveRegion( &gMR_IMPStancePreview[ 0 ] );
		MSYS_RemoveRegion( &gMR_IMPStancePreview[ 1 ] );
		gfBodyControlsCreated = FALSE;
	}

	if (giIMPColorChoiceFinsihButton != -1)
		RemoveButton(giIMPColorChoiceFinsihButton);
	if (giIMPColorChoiceFinsihButtonImage != -1)
		UnloadButtonImage(giIMPColorChoiceFinsihButtonImage);
	giIMPColorChoiceFinsihButton = giIMPColorChoiceFinsihButtonImage = -1;
}


void HandleIMPColorChoice( void )
{
	if( fReDrawColorScreenFlag )
	{
		RenderIMPColorChoice( );
		fReDrawColorScreenFlag = FALSE;
	}

	InvalidateRegion(LAPTOP_SCREEN_UL_X,LAPTOP_SCREEN_WEB_UL_Y,LAPTOP_SCREEN_LR_X,LAPTOP_SCREEN_WEB_LR_Y);
}

void AddIMPColorChoiceButtons()
{
	INT32 iCnt = 0;
	UINT16 usNextPosX, usNextPosY, usPrevPosX, usPrevPosY;

	for ( iCnt = 0; iCnt < 11; iCnt++ )
	{
		giIMPColorChoiceButton[ iCnt ] = -1;
		giIMPColorChoiceButtonImage[ iCnt ] = -1;
	}
	gfBodyControlsCreated = FALSE;

	usNextPosX = IMP_COLORS_BOX_POS_X + 137;
	usNextPosY = IMP_COLORS_BOX_POS_Y + 18;
	usPrevPosX = IMP_COLORS_BOX_POS_X + 10;
	usPrevPosY = IMP_COLORS_BOX_POS_Y + 18;

//************************************************************************************************************************
// HAIR BUTTONS
///////////////////////////////////////

	// next button HAIR
	giIMPColorChoiceButtonImage[ 0 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,3,-1,4,-1 );

	if (giIMPColorChoiceButtonImage[0] != -1)
		giIMPColorChoiceButton[ 0 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 0 ], usNextPosX, usNextPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPHairChoiceNextCallback );

	//Set the button data
	if (giIMPColorChoiceButton[0] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[0], 0, 0 );
	if (giIMPColorChoiceButton[0] != -1)
		SetButtonCursor( giIMPColorChoiceButton[0], CURSOR_WWW);

	// previous button HAIR
	giIMPColorChoiceButtonImage[ 1 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,0,-1,1,-1 );

	if (giIMPColorChoiceButtonImage[1] != -1)
		giIMPColorChoiceButton[ 1 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 1 ], usPrevPosX, usPrevPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPHairChoicePreviousCallback );

	//Set the button data
	if (giIMPColorChoiceButton[1] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[1], 0, 1 );
	if (giIMPColorChoiceButton[1] != -1)
		SetButtonCursor( giIMPColorChoiceButton[1], CURSOR_WWW);


	usNextPosY += 27;
	usPrevPosY += 27;

//************************************************************************************************************************
// SKIN BUTTONS
///////////////////////////////////////

	// Next button SKIN
	giIMPColorChoiceButtonImage[ 2 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,3,-1,4,-1 );

	if (giIMPColorChoiceButtonImage[2] != -1)
		giIMPColorChoiceButton[ 2 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 2 ], usNextPosX, usNextPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPSkinChoiceNextCallback );

	//Set the button data
	if (giIMPColorChoiceButton[2] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[2], 0, 2 );
	if (giIMPColorChoiceButton[2] != -1)
		SetButtonCursor( giIMPColorChoiceButton[2], CURSOR_WWW);

	// previous button SKIN
	giIMPColorChoiceButtonImage[ 3 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,0,-1,1,-1 );

	if (giIMPColorChoiceButtonImage[3] != -1)
		giIMPColorChoiceButton[ 3 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 3 ], usPrevPosX, usPrevPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPSkinChoicePreviousCallback );

	//Set the button data
	if (giIMPColorChoiceButton[3] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[3], 0, 3 );
	if (giIMPColorChoiceButton[3] != -1)
		SetButtonCursor( giIMPColorChoiceButton[3], CURSOR_WWW);

	usNextPosY += 27;
	usPrevPosY += 27;


//************************************************************************************************************************
// SHIRT BUTTONS
///////////////////////////////////////

	// next button SHIRT
	giIMPColorChoiceButtonImage[ 4 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,3,-1,4,-1 );

	if (giIMPColorChoiceButtonImage[4] != -1)
		giIMPColorChoiceButton[ 4 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 4 ], usNextPosX, usNextPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPShirtChoiceNextCallback );

	//Set the button data
	if (giIMPColorChoiceButton[4] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[4], 0, 4 );
	if (giIMPColorChoiceButton[4] != -1)
		SetButtonCursor( giIMPColorChoiceButton[4], CURSOR_WWW);


	// previous button SHIRT
	giIMPColorChoiceButtonImage[ 5 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,0,-1,1,-1 );

	if (giIMPColorChoiceButtonImage[5] != -1)
		giIMPColorChoiceButton[ 5 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 5 ], usPrevPosX, usPrevPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPShirtChoicePreviousCallback );

	//Set the button data
	if (giIMPColorChoiceButton[5] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[5], 0, 5 );
	if (giIMPColorChoiceButton[5] != -1)
		SetButtonCursor( giIMPColorChoiceButton[5], CURSOR_WWW);

	usNextPosY += 27;
	usPrevPosY += 27;

//************************************************************************************************************************
// PANTS BUTTONS
///////////////////////////////////////

	// next button PANTS
	giIMPColorChoiceButtonImage[ 6 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,3,-1,4,-1 );

	if (giIMPColorChoiceButtonImage[6] != -1)
		giIMPColorChoiceButton[ 6 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 6 ], usNextPosX, usNextPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPPantsChoiceNextCallback );

	//Set the button data
	if (giIMPColorChoiceButton[6] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[6], 0, 6 );
	if (giIMPColorChoiceButton[6] != -1)
		SetButtonCursor( giIMPColorChoiceButton[6], CURSOR_WWW);

	// previous button PANTS
	giIMPColorChoiceButtonImage[ 7 ]=	LoadButtonImage( "LAPTOP\\IMPARROWSSANDRO.sti" ,-1,0,-1,1,-1 );

	if (giIMPColorChoiceButtonImage[7] != -1)
		giIMPColorChoiceButton[ 7 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 7 ], usPrevPosX, usPrevPosY,
										BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 1,
										BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPPantsChoicePreviousCallback );

	//Set the button data
	if (giIMPColorChoiceButton[7] != -1)
		MSYS_SetBtnUserData( giIMPColorChoiceButton[7], 0, 7 );
	if (giIMPColorChoiceButton[7] != -1)
		SetButtonCursor( giIMPColorChoiceButton[7], CURSOR_WWW);


//************************************************************************************************************************
// BODY TYPE & RIFLE STANCE BUTTONS
///////////////////////////////////////

	// only do this if we are a male character
	if (fCharacterIsMale)
	{
		// Normal body button
		giIMPColorChoiceButtonImage[ 8 ] =	LoadButtonImage( "LAPTOP\\button_6.sti", -1,0,-1,1,-1 );

		if (giIMPColorChoiceButtonImage[8] != -1)
			giIMPColorChoiceButton[ 8 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 8 ], IMP_BODY_TYPE_BTN_POS_X, IMP_BODY_TYPE_BTN_POS_Y,
									BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 3,
									MSYS_NO_CALLBACK, (GUI_CALLBACK)BtnIMPNormalBodyCallback);

		//Set the button data
		if (giIMPColorChoiceButton[8] != -1)
			MSYS_SetBtnUserData( giIMPColorChoiceButton[8], 0, 8 );
		if (giIMPColorChoiceButton[8] != -1)
			SetButtonCursor( giIMPColorChoiceButton[8], CURSOR_WWW);

		// Big body (2-hand rifle) button
		giIMPColorChoiceButtonImage[ 9 ] =	LoadButtonImage( "LAPTOP\\button_6.sti", -1,0,-1,1,-1 );

		if (giIMPColorChoiceButtonImage[9] != -1)
			giIMPColorChoiceButton[ 9 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 9 ], IMP_BODY_TYPE_BTN_POS_X, IMP_BODY_TYPE_BTN_POS_Y + IMP_BODY_TYPE_ROW_STEP,
									BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 3,
									MSYS_NO_CALLBACK, (GUI_CALLBACK)BtnIMPBigBodyCallback);

		//Set the button data
		if (giIMPColorChoiceButton[9] != -1)
			MSYS_SetBtnUserData( giIMPColorChoiceButton[9], 0, 9 );
		if (giIMPColorChoiceButton[9] != -1)
			SetButtonCursor( giIMPColorChoiceButton[9], CURSOR_WWW);

		// Big body (1-hand alternative rifle holding) button — native toggle replacing stray white checkbox
		giIMPColorChoiceButtonImage[ 10 ] =	LoadButtonImage( "LAPTOP\\button_6.sti", -1,0,-1,1,-1 );

		if (giIMPColorChoiceButtonImage[10] != -1)
			giIMPColorChoiceButton[ 10 ] = QuickCreateButton( giIMPColorChoiceButtonImage[ 10 ], IMP_BODY_TYPE_BTN_POS_X, IMP_BODY_TYPE_BTN_POS_Y + 2 * IMP_BODY_TYPE_ROW_STEP,
									BUTTON_TOGGLE, MSYS_PRIORITY_HIGHEST - 3,
									MSYS_NO_CALLBACK, (GUI_CALLBACK)BtnIMPToggleBadAssOption );

		if (giIMPColorChoiceButton[10] != -1)
			MSYS_SetBtnUserData( giIMPColorChoiceButton[10], 0, 10 );
		if (giIMPColorChoiceButton[10] != -1)
			SetButtonCursor( giIMPColorChoiceButton[10], CURSOR_WWW);
		CHAR16 sBadAssHelpText[200];
		if( gGameOptions.fNewTraitSystem )
		{
			swprintf( sBadAssHelpText, u"%s%s", gzIMPColorChoosingText[4], gzIMPColorChoosingText[5]);
		}
		else
		{
			swprintf( sBadAssHelpText, u"%s", gzIMPColorChoosingText[4]);
		}
		if (giIMPColorChoiceButton[10] != -1)
			SetButtonFastHelpText( giIMPColorChoiceButton[ 10 ], sBadAssHelpText );
		if (giIMPColorChoiceButton[9] != -1)
			SetButtonFastHelpText( giIMPColorChoiceButton[ 9 ], FW_TEXT("Large male build with standard two-handed rifle grip.", "Kräftiger Mann mit Zweihandgriff.", "Homme robuste, prise à deux mains.", "Rosły mężczyzna, chwyt oburącz.", "Крупный мужчина, хват двумя руками.") );
		if (giIMPColorChoiceButton[8] != -1)
			SetButtonFastHelpText( giIMPColorChoiceButton[ 8 ], FW_TEXT("Standard male build (eligible for Martial Arts).", "Normaler Mann (Kampfsport möglich).", "Homme standard (arts martiaux possibles).", "Zwykła budowa (możliwe sztuki walki).", "Обычное телосложение (доступны боевые искусства).") );

		// Clickable side-by-side rifle stance preview cards
		MSYS_DefineRegion( &gMR_IMPStancePreview[ 0 ], IMP_STANCE_CARD0_X, IMP_STANCE_CARD_Y,
							IMP_STANCE_CARD0_X + IMP_STANCE_CARD_W, IMP_STANCE_CARD_Y + IMP_STANCE_CARD_H,
							MSYS_PRIORITY_HIGHEST - 3, CURSOR_WWW, MSYS_NO_CALLBACK, (MOUSE_CALLBACK)BtnIMPStancePreviewCallback );
		MSYS_AddRegion( &gMR_IMPStancePreview[ 0 ] );
		MSYS_SetRegionUserData( &gMR_IMPStancePreview[ 0 ], 0, 0 );
		SetRegionFastHelpText( &gMR_IMPStancePreview[ 0 ], FW_TEXT("Big Body - Standard two-handed rifle grip.", "Kräftig - normaler Zweihandgriff.", "Robuste - prise normale à deux mains.", "Rosły - zwykły chwyt oburącz.", "Крупный - обычный хват двумя руками.") );
		SetRegionHelpEndCallback( &gMR_IMPStancePreview[ 0 ], MSYS_NO_CALLBACK );

		MSYS_DefineRegion( &gMR_IMPStancePreview[ 1 ], IMP_STANCE_CARD1_X, IMP_STANCE_CARD_Y,
							IMP_STANCE_CARD1_X + IMP_STANCE_CARD_W, IMP_STANCE_CARD_Y + IMP_STANCE_CARD_H,
							MSYS_PRIORITY_HIGHEST - 3, CURSOR_WWW, MSYS_NO_CALLBACK, (MOUSE_CALLBACK)BtnIMPStancePreviewCallback );
		MSYS_AddRegion( &gMR_IMPStancePreview[ 1 ] );
		MSYS_SetRegionUserData( &gMR_IMPStancePreview[ 1 ], 0, 1 );
		SetRegionFastHelpText( &gMR_IMPStancePreview[ 1 ], sBadAssHelpText );
		SetRegionHelpEndCallback( &gMR_IMPStancePreview[ 1 ], MSYS_NO_CALLBACK );

		gfBodyControlsCreated = TRUE;

		// Make respective button initially pressed
		if ( !bBigBody )
		{
			bBadAss = FALSE;
			if (giIMPColorChoiceButton[8] != -1)
				ButtonList[ giIMPColorChoiceButton[ 8 ] ]->uiFlags |= BUTTON_CLICKED_ON;
		}
		else if ( bBadAss )
		{
			if (giIMPColorChoiceButton[10] != -1)
				ButtonList[ giIMPColorChoiceButton[ 10 ] ]->uiFlags |= BUTTON_CLICKED_ON;
		}
		else
		{
			if (giIMPColorChoiceButton[9] != -1)
				ButtonList[ giIMPColorChoiceButton[ 9 ] ]->uiFlags |= BUTTON_CLICKED_ON;
		}
	}

}

void BtnIMPToggleBadAssOption(GUI_BUTTON *btn,INT32 reason)
{
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		HandleIMPBodySelection( TRUE, TRUE );
	}
}
void BtnIMPSkinChoiceNextCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentSkin++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentSkin++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}

void BtnIMPSkinChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentSkin--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentSkin--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}
void BtnIMPHairChoiceNextCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentHair++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentHair++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}

void BtnIMPHairChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentHair--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentHair--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}
void BtnIMPShirtChoiceNextCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentShirt++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentShirt++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}

void BtnIMPShirtChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentShirt--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentShirt--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}
void BtnIMPPantsChoiceNextCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentPants++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentPants++;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}

void BtnIMPPantsChoicePreviousCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_REPEAT )
	{
		iCurrentPants--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		iCurrentPants--;
		FixRanges();

		fReDrawColorScreenFlag = TRUE;
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
		}
	}
}

void FixRanges()
{
	// fix skin number
	if (iCurrentSkin >= NUMSKINS )
	{
		iCurrentSkin = 0;
	}
	else if (iCurrentSkin < 0 )
	{
		iCurrentSkin = NUMSKINS - 1;
	}

	// fix hair number
	if (iCurrentHair >= NUMHEADS )
	{
		iCurrentHair = 0;
	}
	else if (iCurrentHair < 0 )
	{
		iCurrentHair = NUMHEADS - 1;
	}

	// fix shirt number
	if (iCurrentShirt >= NUMSHIRTS )
	{
		iCurrentShirt = 0;
	}
	else if (iCurrentShirt < 0 )
	{
		iCurrentShirt = NUMSHIRTS - 1;
	}

	// fix pants number
	if (iCurrentPants >= NUMPANTS )
	{
		iCurrentPants = 0;
	}
	else if (iCurrentPants < 0 )
	{
		iCurrentPants = NUMPANTS - 1;
	}
}
void HandleIMPBodySelection( BOOLEAN fBig, BOOLEAN fAltRifle )
{
	BOOLEAN fTargetBig = fBig ? TRUE : FALSE;
	BOOLEAN fTargetAlt = ( fBig && fAltRifle ) ? TRUE : FALSE;

	if ( bBigBody == fTargetBig && bBadAss == fTargetAlt )
	{
		INT32 activeBtn = !fTargetBig ? 8 : ( fTargetAlt ? 10 : 9 );
		if (giIMPColorChoiceButton[activeBtn] != -1)
			PlayButtonSound( giIMPColorChoiceButton[ activeBtn ], BUTTON_SOUND_DISABLED_CLICK );
		return;
	}

	bBigBody = fTargetBig;
	bBadAss = fTargetAlt;

	for ( INT32 idx = 8; idx <= 10; ++idx )
	{
		if ( giIMPColorChoiceButton[ idx ] != -1 )
			ButtonList[ giIMPColorChoiceButton[ idx ] ]->uiFlags &= ~BUTTON_CLICKED_ON;
	}

	INT32 activeBtn = !bBigBody ? 8 : ( bBadAss ? 10 : 9 );
	if ( giIMPColorChoiceButton[ activeBtn ] != -1 )
	{
		ButtonList[ giIMPColorChoiceButton[ activeBtn ] ]->uiFlags |= BUTTON_CLICKED_ON;
		PlayButtonSound( giIMPColorChoiceButton[ activeBtn ], BUTTON_SOUND_CLICKED_OFF );
	}

	fReDrawColorScreenFlag = TRUE;
}

void BtnIMPNormalBodyCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP body selection button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		HandleIMPBodySelection( FALSE, FALSE );
	}
}

void BtnIMPBigBodyCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP body selection button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		HandleIMPBodySelection( TRUE, FALSE );
	}
}

void BtnIMPStancePreviewCallback( MOUSE_REGION *pRegion, INT32 iReason )
{
	if ( iReason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		INT32 idx = MSYS_GetRegionUserData( pRegion, 0 );
		HandleIMPBodySelection( TRUE, idx == 1 ? TRUE : FALSE );
	}
}

void RenderStancePreviewCard( INT16 sCardX, INT16 sCardY, STR16 pTitle, STR8 zAnimFile, BOOLEAN fSelected, BOOLEAN fShowStrHint )
{
	static const CHAR8 *zSkinIds[ NUMSKINS ] = { "PINKSKIN", "TANSKIN", "DARKSKIN", "BLACKSKIN" };
	static const CHAR8 *zHairIds[ NUMHEADS ] = { "BROWNHEAD", "BLACKHEAD", "WHITEHEAD", "BLONDHEAD", "REDHEAD" };
	static const CHAR8 *zShirtIds[ NUMSHIRTS ] = {
		"WHITEVEST", "GYELLOWSHIRT", "YELLOWVEST", "greyVEST", "BROWNVEST",
		"PURPLESHIRT", "BLUEVEST", "JEANVEST", "GREENVEST", "REDVEST", "BLACKSHIRT"
	};
	static const CHAR8 *zPantsIds[ NUMPANTS ] = {
		"BLUEPANTS", "BLACKPANTS", "JEANPANTS", "TANPANTS", "BEIGEPANTS", "GREENPANTS"
	};

	const INT16 sInnerX = sCardX + 3;
	const INT16 sInnerY = sCardY + 15;
	const INT16 sInnerW = IMP_STANCE_CARD_W - 6;
	const INT16 sInnerH = IMP_STANCE_CARD_H - 18;

	// Card chrome background + bevel border
	ColorFillVideoSurfaceArea( FRAME_BUFFER, sCardX, sCardY, sCardX + IMP_STANCE_CARD_W, sCardY + IMP_STANCE_CARD_H, Get16BPPColor( FROMRGB( 26, 26, 28 ) ) );
	ColorFillVideoSurfaceArea( FRAME_BUFFER, sInnerX, sInnerY, sInnerX + sInnerW, sInnerY + sInnerH, Get16BPPColor( FROMRGB( 82, 66, 46 ) ) );

	UINT32 uiDestPitchBYTES = 0;
	UINT8 *pDestBuf = LockVideoSurface( FRAME_BUFFER, &uiDestPitchBYTES );
	if ( pDestBuf != NULL )
	{
		SetClippingRegionAndImageWidth( uiDestPitchBYTES, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT );
		UINT16 usOuter = fSelected ? Get16BPPColor( FROMRGB( 231, 199, 90 ) ) : Get16BPPColor( FROMRGB( 104, 104, 108 ) );
		UINT16 usInner = fSelected ? Get16BPPColor( FROMRGB( 168, 134, 46 ) ) : Get16BPPColor( FROMRGB( 52, 52, 56 ) );
		UINT16 usFieldRim = Get16BPPColor( FROMRGB( 36, 28, 18 ) );
		RectangleDraw( FALSE, sCardX, sCardY, sCardX + IMP_STANCE_CARD_W - 1, sCardY + IMP_STANCE_CARD_H - 1, usOuter, pDestBuf );
		RectangleDraw( FALSE, sCardX + 1, sCardY + 1, sCardX + IMP_STANCE_CARD_W - 2, sCardY + IMP_STANCE_CARD_H - 2, usInner, pDestBuf );
		RectangleDraw( FALSE, sInnerX, sInnerY, sInnerX + sInnerW - 1, sInnerY + sInnerH - 1, usFieldRim, pDestBuf );
		UnLockVideoSurface( FRAME_BUFFER );
	}

	DrawTextToScreen( pTitle, sCardX + 3, sCardY + 3, IMP_STANCE_CARD_W - 6, FONT10ARIAL,
					  fSelected ? FONT_YELLOW : FONT_MCOLOR_WHITE, FONT_MCOLOR_BLACK, FALSE, CENTER_JUSTIFIED );

	if ( gpPalRep == NULL )
	{
		LoadPaletteData( );
	}

	VOBJECT_DESC VObjectDesc;
	VObjectDesc.fCreateFlags = VOBJECT_CREATE_FROMFILE;
	FilenameForBPP( zAnimFile, VObjectDesc.ImageFile );

	UINT32 uiAnimHandle = 0;
	if ( AddVideoObject( &VObjectDesc, &uiAnimHandle ) )
	{
		HVOBJECT hAnim = NULL;
		if ( GetVideoObject( &hAnim, uiAnimHandle ) && hAnim != NULL && hAnim->pPaletteEntry && hAnim->pETRLEObject && hAnim->usNumberOfObjects > 0 )
		{
			// Direction 2 (East), aim frame 4 gives a clear side-profile view comparing 2-hand vs 1-hand rifle grip.
			UINT16 usFrameIdx = ( hAnim->usNumberOfObjects > 46 ) ? 46 : 0;
			ETRLEObject *pTrav = &hAnim->pETRLEObject[ usFrameIdx ];

			SGPPaletteEntry pal[ 256 ];
			std::memcpy( pal, hAnim->pPaletteEntry, sizeof( pal ) );

			if ( gpPalRep != NULL )
			{
				PaletteRepID palId;
				std::strcpy( palId, zHairIds[ iChosenHair() ] );
				SetPaletteReplacement( pal, palId );
				std::strcpy( palId, zShirtIds[ iChosenShirt() ] );
				SetPaletteReplacement( pal, palId );
				std::strcpy( palId, zPantsIds[ iChosenPants() ] );
				SetPaletteReplacement( pal, palId );
				std::strcpy( palId, zSkinIds[ iChosenSkin() ] );
				SetPaletteReplacement( pal, palId );
			}

			// Replace ground shadow palette entry 254 (cyan) with an earthy shadow tone.
			pal[ 254 ].peRed = 44;
			pal[ 254 ].peGreen = 35;
			pal[ 254 ].peBlue = 24;
			pal[ 254 ].peFlags = 0;

			UINT16 *pCustom16 = Create16BPPPalette( pal );
			if ( pCustom16 != NULL )
			{
				UINT16 *pOldShade = hAnim->pShadeCurrent;
				hAnim->pShadeCurrent = pCustom16;

				INT32 iDrawX = sInnerX + ( (INT32)sInnerW - (INT32)pTrav->usWidth ) / 2 - (INT32)pTrav->sOffsetX;
				INT32 iDrawY = sInnerY + ( (INT32)sInnerH - (INT32)pTrav->usHeight ) / 2 - (INT32)pTrav->sOffsetY;
				BltVideoObject( FRAME_BUFFER, hAnim, usFrameIdx, iDrawX, iDrawY, VO_BLT_SRCTRANSPARENCY, NULL );

				hAnim->pShadeCurrent = pOldShade;
				MemFree( pCustom16 );
			}
		}
		DeleteVideoObjectFromIndex( uiAnimHandle );
	}

	if ( fShowStrHint )
	{
		DrawTextToScreen( FW_TEXT("STR 80+", "KRF 80+", "FOR 80+", "SIŁ 80+", "СИЛ 80+"), sInnerX + 3, sInnerY + sInnerH - 11, sInnerW - 6, FONT10ARIAL,
						  fSelected ? FONT_YELLOW : FONT_MCOLOR_LTGRAY, FONT_MCOLOR_BLACK, FALSE, RIGHT_JUSTIFIED );
	}
}

void IMPColorChoiceDisplayBoxes()
{
	HVOBJECT	hImageHandle;

	if (!fCharacterIsMale)
		return;

	// Stats
	const BOOLEAN haveBar = gfGreyGoldBoxLoaded && GetVideoObject(&hImageHandle, guiIST_GreyGoldBox4) && hImageHandle && hImageHandle->usNumberOfObjects >= 2;

	const INT16 sBarX = IMP_BODY_TYPE_BTN_POS_X + 58;
	const INT16 sTextX = sBarX + 7;
	const BOOLEAN fNormalActive = ( !bBigBody );
	const BOOLEAN fBig2HActive = ( bBigBody && !bBadAss );
	const BOOLEAN fBig1HActive = ( bBigBody && bBadAss );

	if (haveBar)
		BltVideoObject(FRAME_BUFFER, hImageHandle, fNormalActive ? 1 : 0, sBarX, IMP_BODY_TYPE_BTN_POS_Y + 5, VO_BLT_SRCTRANSPARENCY, NULL);
	if (haveBar)
		BltVideoObject(FRAME_BUFFER, hImageHandle, fBig2HActive ? 1 : 0, sBarX, IMP_BODY_TYPE_BTN_POS_Y + 5 + IMP_BODY_TYPE_ROW_STEP, VO_BLT_SRCTRANSPARENCY, NULL);
	if (haveBar)
		BltVideoObject(FRAME_BUFFER, hImageHandle, fBig1HActive ? 1 : 0, sBarX, IMP_BODY_TYPE_BTN_POS_Y + 5 + 2 * IMP_BODY_TYPE_ROW_STEP, VO_BLT_SRCTRANSPARENCY, NULL);

	static CHAR16 sBig2HLabel[] = FW_TEXT("Big Body (2-Hand)", "Kräftig (2H)", "Robuste (2 mains)", "Rosły (2 ręce)", "Крупный (2 руки)");
	static CHAR16 sBig1HLabel[] = FW_TEXT("Big Body (1-Hand)", "Kräftig (1H)", "Robuste (1 main)", "Rosły (1 ręka)", "Крупный (1 рука)");

	DrawTextToScreen( sColorChoiceExplanationTexts[4], sTextX, IMP_BODY_TYPE_BTN_POS_Y + 12, 0, IMP_COLOR_CHOOSING__FONT, IMP_COLOR_CHOOSING__COLOR, FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED );
	DrawTextToScreen( sBig2HLabel, sTextX, IMP_BODY_TYPE_BTN_POS_Y + 12 + IMP_BODY_TYPE_ROW_STEP, 0, IMP_COLOR_CHOOSING__FONT, IMP_COLOR_CHOOSING__COLOR, FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED );
	DrawTextToScreen( sBig1HLabel, sTextX, IMP_BODY_TYPE_BTN_POS_Y + 12 + 2 * IMP_BODY_TYPE_ROW_STEP, 0, IMP_COLOR_CHOOSING__FONT, IMP_COLOR_CHOOSING__COLOR, FONT_MCOLOR_BLACK, FALSE, LEFT_JUSTIFIED );

	RenderStancePreviewCard( IMP_STANCE_CARD0_X, IMP_STANCE_CARD_Y, FW_TEXT("2-Hand Rifle", "Gewehr 2H", "Fusil 2 mains", "Karabin 2R", "Винтовка 2Р"), "ANIMS\\M_MERC\\M_SR_AM2.STI", fBig2HActive, FALSE );
	RenderStancePreviewCard( IMP_STANCE_CARD1_X, IMP_STANCE_CARD_Y, FW_TEXT("1-Hand Rifle", "Gewehr 1H", "Fusil 1 main", "Karabin 1R", "Винтовка 1Р"), "ANIMS\\M_MERC\\M_SR_AIM.STI", fBig1HActive, gGameOptions.fNewTraitSystem ? TRUE : FALSE );
}


void BtnIMPColorChoiceFinishCallback(GUI_BUTTON *btn,INT32 reason)
{
	// btn callback for IMP personality quiz answer button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

		// finished here
		iCurrentImpPage = IMP_MAIN_PAGE;
		//fButtonPendingFlag = TRUE;
		if( iCurrentProfileMode != IMP__FINISH )
		{
			iCurrentProfileMode = IMP__VOICE; // CHANGED BY SANDRO ("VOICE" IS NOW CHARACTER)
		}
		else
		{
			iCurrentProfileMode = IMP__FINISH;
		}
	}
}
INT8 iChosenSkin()
{
	if ( iCurrentSkin >= 0 && iCurrentSkin < NUMSKINS )
		return( iCurrentSkin );
	else
		return( 0 );
}

INT8 iChosenHair()
{
	if ( iCurrentHair >= 0 && iCurrentHair < NUMHEADS )
		return( iCurrentHair );
	else
		return( 0 );
}
INT8 iChosenShirt()
{
	if ( iCurrentShirt >= 0 && iCurrentShirt < NUMSHIRTS )
		return( iCurrentShirt );
	else
		return( 0 );
}
INT8 iChosenPants()
{
	if ( iCurrentPants >= 0 && iCurrentPants < NUMPANTS )
		return( iCurrentPants );
	else
		return( 0 );
}

void ResetIMPBodySelection()
{
	bBigBody = bBadAss = FALSE;
}

BOOLEAN bBigBodySelected()
{
	if ( fCharacterIsMale )
		return( bBigBody );
	else
		return( FALSE );
}

BOOLEAN bBadAssSelected()
{
	if ( fCharacterIsMale && bBigBody)
		return( bBadAss );
	else
		return( FALSE );
}

void SetBadAss( BOOLEAN fSetTrue )
{
	if ( fSetTrue )
		bBadAss = TRUE;
	else
		bBadAss = FALSE;
}
