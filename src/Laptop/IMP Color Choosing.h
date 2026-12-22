// Modified 2026-12-21 by the JA2 Native Port contributors: reset IMP body selection.
#ifndef __IMP_COLOR_CHOOSING_SKIN_HAIR__H_
#define __IMP_COLOR_CHOOSING_SKIN_HAIR__H_

#include "Types.h"

void EnterIMPColorChoice( void );
void RenderIMPColorChoice( void );
void ExitIMPColorChoice( void );
void HandleIMPColorChoice( void );


INT8 iChosenSkin();
INT8 iChosenHair();
INT8 iChosenShirt();
INT8 iChosenPants();

BOOLEAN bBigBodySelected();
void ResetIMPBodySelection();
BOOLEAN bBadAssSelected();

void SetBadAss( BOOLEAN fSetTrue );

#endif
