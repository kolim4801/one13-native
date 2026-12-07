// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#ifndef __HANDLEUIPLAN_H
#define __HANDLEUIPLAN_H

#include "Types.h"
#include "Soldier Control.h"

#define		UIPLAN_ACTION_MOVETO			1
#define		UIPLAN_ACTION_FIRE				2


BOOLEAN BeginUIPlan( SOLDIERTYPE *pSoldier );
BOOLEAN AddUIPlan( INT32 sGridNo, UINT8 ubPlanID );
void EndUIPlan(	);
BOOLEAN InUIPlanMode( );


#endif