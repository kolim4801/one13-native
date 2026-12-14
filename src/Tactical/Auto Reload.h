/* Modified 2026-12-12 by the JA2 Native Port contributors. */
#ifndef JA2_AUTO_RELOAD_H
#define JA2_AUTO_RELOAD_H

#include "Types.h"

class OBJECTTYPE;
class SOLDIERTYPE;

INT8 FindAutoReloadChamberingSlot(SOLDIERTYPE *soldier);
INT16 GetAPsToChamberGun(SOLDIERTYPE *soldier, const OBJECTTYPE *gun);

#endif
