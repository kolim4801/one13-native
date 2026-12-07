// Modified 2026-10-30 by the JA2 Native Port contributors: include paths in on-disk case; see git log.
#include "builddefines.h"

#ifdef JA2EDITOR
#ifndef __EDITOR_MODES_H
#define __EDITOR_MODES_H

void SetEditorItemsTaskbarMode( UINT16 usNewMode );
void SetEditorBuildingTaskbarMode( UINT16 usNewMode );
void SetEditorTerrainTaskbarMode( UINT16 usNewMode );
void SetEditorMapInfoTaskbarMode( UINT16 usNewMode );
void SetEditorSmoothingMode( UINT8 ubNewMode );

void ShowExitGrids();
void HideExitGrids();

#endif
#endif