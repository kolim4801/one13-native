// Modified 2026-10-30 by the JA2 Native Port contributors: extern on unsized array declarations; see git log.
#ifndef _PERSONALITY_ENTRANCE_H
#define _PERSONALITY_ENTRANCE_H


void EnterIMPPersonalityEntrance( void );
void RenderIMPPersonalityEntrance( void );
void ExitIMPPersonalityEntrance( void );
void HandleIMPPersonalityEntrance( void );

extern STR16 pSkillTraitBeginIMPStrings[];

#endif