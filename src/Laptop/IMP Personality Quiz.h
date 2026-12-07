// Modified 2026-11-23 by the JA2 Native Port contributors: expose classic I.M.P. quiz mode flag; see git log.
#ifndef _IMP_PERSOANLITY_QUIZ_H
#define _IMP_PERSOANLITY_QUIZ_H


void EnterIMPPersonalityQuiz( void );
void RenderIMPPersonalityQuiz( void );
void ExitIMPPersonalityQuiz( void );
void HandleIMPPersonalityQuiz( void );

void BltAnswerIndents( INT32 iNumberOfIndents );

extern INT32 giCurrentPersonalityQuizQuestion;
extern INT32 iCurrentAnswer;
extern BOOLEAN gfUseClassicIMPQuiz;

#endif