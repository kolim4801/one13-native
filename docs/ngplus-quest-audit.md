# New Game Plus: quest audit for dead characters

Backlog: NG-2a. Scope: JA2 1.13 r7609 with Arulco Revisited 1.4.

## Question

A New Game Plus import carries the team's dead list into the next run. If a
dead profile is marked `MERC_IS_DEAD` in the new campaign, quest and dialogue
code treats that character as dead too. Many quests read `bMercStatus`
directly. If a story character starts out dead, the quest can be blocked or
start in a broken state.

## Where `bMercStatus == MERC_IS_DEAD` decides quest facts

`src/Strategic/Quests.cpp` (`CheckForNewFact` / fact evaluation):

| Line(s) | Character(s) | Effect when dead |
|---|---|---|
| 336, 353 | any (helpers) | NPC counts as gone in sector / alive checks |
| 689 | Dimitri | fact "Dimitri dead" set |
| 697, 1177 | Pablo | stolen-goods / alive facts |
| 744 | Ira | recruit-in-sector check fails |
| 796, 811 | Brenda | "Brenda dead" (shop / Hans dialogue) |
| 873, 1263 | Joey | Martha / Joey quest facts |
| 909 | Queen | "Queen dead" (endgame) |
| 935, 1425 | Dynamo | Dynamo rescue quest |
| 950, 956, 962 | Mary, John | escort quest (Mary and John Kulba) |
| 986 | Warden | Tixa prison facts |
| 1040 | Druggist | San Mona druggist facts |
| 1181–1207 | Doreen, Waldo, Perko, Tony, Vince, Jenny, Arnie | "alive" facts used by NPC scripts and shops |
| 1447 | Carmen | bounty-hunter quest |

Other readers: `Strategic Event Handler.cpp`, `Interface Dialogue.cpp` and the
Lua NPC init (`LuaInitNPCs.cpp`). They also branch on the dead status of
RPC/EPC/NPC profiles.

## Decision

* Only **hireable mercs** stay dead in the next run. These are profiles listed
  as A.I.M., M.E.R.C. or I.M.P. members (`gProfilesAIM`,
  `gProfilesMERC`, `gProfilesIMP`). This matches the NG+ promise
  that a lost merc stays lost.
* **Story characters** (RPCs, EPCs, NPCs) come back fresh. `new_game()` drops
  their entries from the carried dead list and does not mark them dead. The
  import log counts them as "story characters back". Quests, shops and
  dialogue then start in their normal state.

The rule lives in `src/platform/ngplus_game.cpp` (`hireable()`, `new_game()`).
