// Modified 2026-10-30 by the JA2 Native Port contributors: extern on unsized array declarations; see git log.
#ifndef __IMP_DISABILITY_TRAIT__H_
#define __IMP_DISABILITY_TRAIT__H_

#include "Types.h"

void EnterIMPDisabilityTrait( void );
void RenderIMPDisabilityTrait( void );
void ExitIMPDisabilityTrait( void );
void HandleIMPDisabilityTrait( void );

//enum
//{
enum
{
	IMP_NO_DISABILITY = 0,
	IMP_DISABILITY_HEAT_INTOLERANT,
	IMP_DISABILITY_NERVOUS,
	IMP_DISABILITY_CLAUSTROPHOBIC,
	IMP_DISABILITY_NONSWIMMER,
	IMP_DISABILITY_FEAR_OF_INSECTS,
	IMP_DISABILITY_FORGETFUL,
	IMP_DISABILITY_PSYCHO,
	IMP_DISABILITY_DEAF,
	IMP_DISABILITY_SHORTSIGHTED,
	IMP_DISABILITIES_NUMBER,
};

INT8 iChosenDisabilityTrait();
INT8 iPlayersAttributePointsBonusForDisabilitySelected();

extern STR16 gzIMPDisabilityText[];

#endif
