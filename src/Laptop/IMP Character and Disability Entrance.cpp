// Modified 2026-12-15 by the JA2 Native Port contributors: localize the I.M.P. selection buttons.
#include "FieldWebLocale.h"
// Modified 2026-10-30, 2026-11-23 by the JA2 Native Port contributors: include paths in on-disk case; offer Direct Selection vs Classic Questionnaire on character creation entrance; see git log.
#ifdef PRECOMPILEDHEADERS
	#include "Laptop All.h"
#else
	#include "CharProfile.h"
	#include "IMP Character and Disability Entrance.h"
	#include "IMP MainPage.h"
	#include "IMP Personality Quiz.h"
	#include "IMPVideoObjects.h"
	#include "Utilities.h"
	#include "DEBUG.H"
	#include "WordWrap.h"
	#include "Encrypted File.h"
	#include "Cursors.h"
	#include "laptop.h"
	#include "IMP Text System.h"
	#include "Font Control.h"
	#include "Text.h"

#endif

// IMP personality entrance buttons
INT32 giIMPCharacterAndDisabilityEntranceButton[2] = { -1, -1 };
INT32 giIMPCharacterAndDisabilityEntranceButtonImage[1] = { -1 };


// function definitions
void CreateIMPCharacterAndDisabilityEntranceButtons( void );
void BtnIMPCharacterAndDisabilityEntranceDoneCallback(GUI_BUTTON *btn,INT32 reason);
void BtnIMPCharacterAndDisabilityEntranceQuizCallback(GUI_BUTTON *btn,INT32 reason);
void WriteIMPCharacterAndDisabilityEntranceText( void );


void EnterIMPCharacterAndDisabilityEntrance( void )
{
	// create buttons needed
	CreateIMPCharacterAndDisabilityEntranceButtons( );


	return;
}

void RenderIMPCharacterAndDisabilityEntrance( void )
{
	// the background
	RenderProfileBackGround( );

	// the IMP symbol
	//RenderIMPSymbol( 112, 30 );

	// indent
	RenderAvgMercIndentFrame(90, 40 );
	return;
}

void ExitIMPCharacterAndDisabilityEntrance( void )
{
	// destroy buttons needed
	if ( giIMPCharacterAndDisabilityEntranceButton[0] != -1 )
	{
		RemoveButton(giIMPCharacterAndDisabilityEntranceButton[0] );
		giIMPCharacterAndDisabilityEntranceButton[0] = -1;
	}
	if ( giIMPCharacterAndDisabilityEntranceButton[1] != -1 )
	{
		RemoveButton(giIMPCharacterAndDisabilityEntranceButton[1] );
		giIMPCharacterAndDisabilityEntranceButton[1] = -1;
	}
	if ( giIMPCharacterAndDisabilityEntranceButtonImage[0] != -1 )
	{
		UnloadButtonImage(giIMPCharacterAndDisabilityEntranceButtonImage[0] );
		giIMPCharacterAndDisabilityEntranceButtonImage[0] = -1;
	}

	return;
}


void HandleIMPCharacterAndDisabilityEntrance( void )
{
	// Show the text
	WriteIMPCharacterAndDisabilityEntranceText( );

	return;
}

void CreateIMPCharacterAndDisabilityEntranceButtons( void )
{
	// this function will create the buttons needed for the IMP personality Page

	// ths begin button
	giIMPCharacterAndDisabilityEntranceButtonImage[0]=	LoadButtonImage( "LAPTOP\\button_2.sti" ,-1,0,-1,1,-1 );
	giIMPCharacterAndDisabilityEntranceButton[0] = CreateIconAndTextButton( giIMPCharacterAndDisabilityEntranceButtonImage[0], FW_TEXT("Direct Selection", "Direktauswahl", "Choix direct", "Wybór ręczny", "Прямой выбор"), FONT12ARIAL,
														FONT_WHITE, DEFAULT_SHADOW,
														FONT_WHITE, DEFAULT_SHADOW,
														TEXT_CJUSTIFIED,
														LAPTOP_SCREEN_UL_X +	( 136 ), LAPTOP_SCREEN_WEB_UL_Y + ( 262 ), BUTTON_TOGGLE, MSYS_PRIORITY_HIGH,
															BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPCharacterAndDisabilityEntranceDoneCallback);

	giIMPCharacterAndDisabilityEntranceButton[1] = CreateIconAndTextButton( giIMPCharacterAndDisabilityEntranceButtonImage[0], FW_TEXT("Classic Questionnaire", "Klassischer Test", "Test classique", "Klasyczny test", "Классический тест"), FONT12ARIAL,
														FONT_WHITE, DEFAULT_SHADOW,
														FONT_WHITE, DEFAULT_SHADOW,
														TEXT_CJUSTIFIED,
														LAPTOP_SCREEN_UL_X +	( 136 ), LAPTOP_SCREEN_WEB_UL_Y + ( 314 ), BUTTON_TOGGLE, MSYS_PRIORITY_HIGH,
															BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPCharacterAndDisabilityEntranceQuizCallback);


	SetButtonCursor(giIMPCharacterAndDisabilityEntranceButton[0], CURSOR_WWW);
	SetButtonCursor(giIMPCharacterAndDisabilityEntranceButton[1], CURSOR_WWW);

	return;
}

void WriteIMPCharacterAndDisabilityEntranceText( void )
{	
	//Display the title
	DrawTextToScreen( pCharacterTraitBeginIMPStrings[ 0 ], LAPTOP_SCREEN_UL_X - 111, LAPTOP_TITLE_Y, LAPTOP_TEXT_WIDTH, FONT14ARIAL, FONT_MCOLOR_WHITE, FONT_MCOLOR_BLACK, FALSE, CENTER_JUSTIFIED );

	// The personality part
	DisplayWrappedString( LAPTOP_SCREEN_UL_X + 106, LAPTOP_SCREEN_WEB_UL_Y + 60,  ( 400 - 100 ), 2, FONT12ARIAL, FONT_WHITE, pCharacterTraitBeginIMPStrings[ 1 ],FONT_BLACK,FALSE,CENTER_JUSTIFIED);

	// The disability part
	DisplayWrappedString( LAPTOP_SCREEN_UL_X + 106, LAPTOP_SCREEN_WEB_UL_Y + 135,  ( 400 - 100 ), 2, FONT12ARIAL, FONT_WHITE, pCharacterTraitBeginIMPStrings[ 2 ],FONT_BLACK,FALSE,CENTER_JUSTIFIED);

	// Mode choice hint
	DisplayWrappedString( LAPTOP_SCREEN_UL_X + 106, LAPTOP_SCREEN_WEB_UL_Y + 216,  ( 400 - 100 ), 2, FONT10ARIAL, 142, u"Pick traits directly or take the classic 16-question I.M.P. personality quiz.",FONT_BLACK,FALSE,CENTER_JUSTIFIED);

	return;
}

void BtnIMPCharacterAndDisabilityEntranceDoneCallback(GUI_BUTTON *btn,INT32 reason)
{

	// btn callback for IMP Begin Screen done button
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);

	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
		btn->uiFlags&=~(BUTTON_CLICKED_ON);

		// Direct trait selection
		gfUseClassicIMPQuiz = FALSE;
			iCurrentImpPage = IMP_CHARACTER_PAGE;
		fButtonPendingFlag = TRUE;
		}
	}
}

void BtnIMPCharacterAndDisabilityEntranceQuizCallback(GUI_BUTTON *btn,INT32 reason)
{
	if (!(btn->uiFlags & BUTTON_ENABLED))
		return;

	if( reason & MSYS_CALLBACK_REASON_LBUTTON_DWN )
	{
		btn->uiFlags|=(BUTTON_CLICKED_ON);
	}
	else if( reason & MSYS_CALLBACK_REASON_LBUTTON_UP )
	{
		if (btn->uiFlags & BUTTON_CLICKED_ON)
		{
			btn->uiFlags&=~(BUTTON_CLICKED_ON);
			gfUseClassicIMPQuiz = TRUE;
			iCurrentImpPage = IMP_PERSONALITY_QUIZ;
			fButtonPendingFlag = TRUE;
		}
	}
}
