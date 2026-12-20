// Modified 2026-12-15 by the JA2 Native Port contributors: localize the I.M.P. selection buttons.
#include "FieldWebLocale.h"
// Modified 2026-10-30, 2026-11-23 by the JA2 Native Port contributors: include paths in on-disk case; offer Direct Selection vs Classic Questionnaire on personality/skills entrance; see git log.
#ifdef PRECOMPILEDHEADERS
	#include "Laptop All.h"
#else
	#include "CharProfile.h"
	#include "IMP Personality Entrance.h"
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
#endif

// IMP personality entrance buttons
INT32 giIMPPersonalityEntranceButton[2] = { -1, -1 };
INT32 giIMPPersonalityEntranceButtonImage[1] = { -1 };


// function definitions
void CreateIMPPersonalityEntranceButtons( void );
void DestroyIMPPersonalityEntranceButtons( void );
void BtnIMPPersonalityEntranceDoneCallback(GUI_BUTTON *btn,INT32 reason);
void BtnIMPPersonalityEntranceQuizCallback(GUI_BUTTON *btn,INT32 reason);


void EnterIMPPersonalityEntrance( void )
{
	// create buttons needed
	CreateIMPPersonalityEntranceButtons( );


	return;
}

void RenderIMPPersonalityEntrance( void )
{
	// the background
	RenderProfileBackGround( );

	// the IMP symbol
	//RenderIMPSymbol( 112, 30 );

	// indent
	RenderAvgMercIndentFrame(90, 40 );
	return;
}

void ExitIMPPersonalityEntrance( void )
{
	// destroy buttons needed
	DestroyIMPPersonalityEntranceButtons( );



	return;
}


void HandleIMPPersonalityEntrance( void )
{



	return;
}


void CreateIMPPersonalityEntranceButtons( void )
{
	// this function will create the buttons needed for the IMP personality Page

	// ths begin button
	giIMPPersonalityEntranceButtonImage[0]=	LoadButtonImage( "LAPTOP\\button_2.sti" ,-1,0,-1,1,-1 );
		giIMPPersonalityEntranceButton[0] = CreateIconAndTextButton( giIMPPersonalityEntranceButtonImage[0], FW_TEXT("Select Skills", "Fertigkeiten", "Choix des talents", "Wybór cech", "Выбор навыков"), FONT12ARIAL,
														FONT_WHITE, DEFAULT_SHADOW,
														FONT_WHITE, DEFAULT_SHADOW,
														TEXT_CJUSTIFIED,
														LAPTOP_SCREEN_UL_X +	( 136 ), LAPTOP_SCREEN_WEB_UL_Y + ( 262 ), BUTTON_TOGGLE, MSYS_PRIORITY_HIGH,
															BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPPersonalityEntranceDoneCallback);

		giIMPPersonalityEntranceButton[1] = CreateIconAndTextButton( giIMPPersonalityEntranceButtonImage[0], FW_TEXT("Classic Questionnaire", "Klassischer Test", "Test classique", "Klasyczny test", "Классический тест"), FONT12ARIAL,
														FONT_WHITE, DEFAULT_SHADOW,
														FONT_WHITE, DEFAULT_SHADOW,
														TEXT_CJUSTIFIED,
														LAPTOP_SCREEN_UL_X +	( 136 ), LAPTOP_SCREEN_WEB_UL_Y + ( 314 ), BUTTON_TOGGLE, MSYS_PRIORITY_HIGH,
															BtnGenericMouseMoveButtonCallback, (GUI_CALLBACK)BtnIMPPersonalityEntranceQuizCallback);


	SetButtonCursor(giIMPPersonalityEntranceButton[0], CURSOR_WWW);
	SetButtonCursor(giIMPPersonalityEntranceButton[1], CURSOR_WWW);

	return;
}

void DestroyIMPPersonalityEntranceButtons( void )
{
	// this function will destroy the buttons needed for the IMP personality page

	// the begin button
	if ( giIMPPersonalityEntranceButton[0] != -1 )
	{
		RemoveButton(giIMPPersonalityEntranceButton[0] );
		giIMPPersonalityEntranceButton[0] = -1;
	}
	if ( giIMPPersonalityEntranceButton[1] != -1 )
	{
		RemoveButton(giIMPPersonalityEntranceButton[1] );
		giIMPPersonalityEntranceButton[1] = -1;
	}
	if ( giIMPPersonalityEntranceButtonImage[0] != -1 )
	{
		UnloadButtonImage(giIMPPersonalityEntranceButtonImage[0] );
		giIMPPersonalityEntranceButtonImage[0] = -1;
	}

	return;
}


void BtnIMPPersonalityEntranceDoneCallback(GUI_BUTTON *btn,INT32 reason)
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
		gfUseClassicIMPQuiz = FALSE;
		// done with begin screen, next screen
			iCurrentImpPage = IMP_PERSONALITY_QUIZ;
		fButtonPendingFlag = TRUE;
		}
	}
}

void BtnIMPPersonalityEntranceQuizCallback(GUI_BUTTON *btn,INT32 reason)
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
