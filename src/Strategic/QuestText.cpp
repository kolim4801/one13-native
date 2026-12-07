// Modified 2026-10-30 by the JA2 Native Port contributors: wide string literals as char16_t (u""); see git log.
#ifdef PRECOMPILEDHEADERS
	#include "Strategic All.h"
#else
	#include "Types.h"
	#include "Quests.h"
#endif



STR16		QuestDescText[] = 
{
	u"Deliver Letter",
	u"Food Route",
	u"Terrorists",
	u"Kingpin Chalice",
	u"Kingpin Money",
	u"Runaway Joey",
	u"Rescue Maria",
	u"Chitzena Chalice",
	u"Held in Alma",
	u"Interogation",

	u"Hillbilly Problem",								//10
	u"Find Scientist",
	u"Deliver Video Camera",
	u"Blood Cats",
	u"Find Hermit",
	u"Creatures",
	u"Find Chopper Pilot",
	u"Escort SkyRider",
	u"Free Dynamo",
	u"Escort Tourists",


	u"Doreen",									//20
	u"Leather Shop Dream",
	u"Escort Shank",
	u"No 23 Yet",
	u"No 24 Yet",
	u"Kill Deidranna",
	u"No 26 Yet",
	u"No 27 Yet",
	u"No 28 Yet",
	u"No 29 Yet",

};


STR16		FactDescText[] = 
{
	u"Omerta Liberated",
	u"Drassen Liberated",
	u"Sanmona Liberated",
	u"Cambria Liberated",
	u"Alma Liberated",
	u"Grumm Liberated",
	u"Tixa Liberated",
	u"Chitzena Liberated",
	u"Estoni Liberated",
	u"Balime Liberated",

	u"Orta Liberated",					//10
	u"Meduna Liberated",
	u"Pacos approched",
	u"Fatima Read note",
	u"Fatima Walked away from player",
	u"Dimitri (#60) is dead",
	u"Fatima responded to Dimitri's supprise",
	u"Carlo's exclaimed 'no one moves'",
	u"Fatima described note",
	u"Fatima arrives at final dest",

	u"Dimitri said Fatima has proof",		//20
	u"Miguel overheard conversation",
	u"Miguel asked for letter",
	u"Miguel read note",
	u"Ira comment on Miguel reading note",
	u"Rebels are enemies",
	u"Fatima spoken to before given note",
	u"Start Drassen quest",
	u"Miguel offered Ira",
	u"Pacos hurt/Killed",

	u"Pacos is in A10",		//30
	u"Current Sector is safe",
	u"Bobby R Shpmnt in transit",
	u"Bobby R Shpmnt in Drassen",
	u"33 is TRUE and it arrived within 2 hours",
	u"33 is TRUE 34 is false more then 2 hours",
	u"Player has realized part of shipment is missing",
	u"36 is TRUE and Pablo was injured by player",
	u"Pablo admitted theft",
	u"Pablo returned goods, set 37 false",

	u"Miguel will join team",		//40
	u"Gave some cash to Pablo",
	u"Skyrider is currently under escort",
	u"Skyrider is close to his chopper in Drassen",
	u"Skyrider explained deal",
	u"Player has clicked on Heli in Mapscreen at least once",
	u"NPC is owed money",
	u"Npc is wounded",
	u"Npc was wounded by Player",
	u"Father J.Walker was told of food shortage",

	u"Ira is not in sector",		//50
	u"Ira is doing the talking",
	u"Food quest over",
	u"Pablo stole something from last shpmnt",
	u"Last shipment crashed",
	u"Last shipment went to wrong airport",
	u"24 hours elapsed since notified that shpment went to wrong airport",
	u"Lost package arrived with damaged goods. 56 to False",
	u"Lost package is lost permanently. Turn 56 False",
	u"Next package can (random) be lost",

	u"Next package can(random) be delayed",		//60
	u"Package is medium sized",
	u"Package is largesized",
	u"Doreen has conscience",
	u"Player Spoke to Gordon",
	u"Ira is still npc and in A10-2(hasnt joined)",
	u"Dynamo asked for first aid",
	u"Dynamo can be recruited",
	u"Npc is bleeding",
	u"Shank wnts to join",

	u"NPC is bleeding",		//70
	u"Player Team has head & Carmen in San Mona",
	u"Player Team has head & Carmen in Cambria",
	u"Player Team has head & Carmen in Drassen",
	u"Father is drunk",
	u"Player has wounded mercs within 8 tiles of NPC",
	u"1 & only 1 merc wounded within 8 tiles of NPC",
	u"More then 1 wounded merc within 8 tiles of NPC",
	u"Brenda is in the store ",
	u"Brenda is Dead",

	u"Brenda is at home",		//80
	u"NPC is an enemy",
	u"Speaker Strength >= 84 and < 3 males present",
	u"Speaker Strength >= 84 and at least 3 males present",
	u"Hans lets ou see Tony",
	u"Hans is standing on 13523",
	u"Tony isnt available Today",
	u"Female is speaking to NPC",
	u"Player has enjoyed the Brothel",
	u"Carla is available",

	u"Cindy is available",		//90
	u"Bambi is available",
	u"No girls is available",
	u"Player waited for girls",
	u"Player paid right amount of money",
	u"Mercs walked by goon",
	u"More thean 1 merc present within 3 tiles of NPC",
	u"At least 1 merc present withing 3 tiles of NPC",
	u"Kingping expectingh visit from player",
	u"Darren expecting money from player",

	u"Player within 5 tiles and NPC is visible",			//	100
	u"Carmen is in San Mona",
	u"Player Spoke to Carmen",
	u"KingPin knows about stolen money",
	u"Player gave money back to KingPin",
	u"Frank was given the money ( not to buy booze )",
	u"Player was told about KingPin watching fights",
	u"Past club closing time and Darren warned Player. (reset every day)",
	u"Joey is EPC",
	u"Joey is in C5",
	
	u"Joey is within 5 tiles of Martha(109) in sector G8",		//110
	u"Joey is Dead!",
	u"At least one player merc within 5 tiles of Martha",
	u"Spike is occuping tile 9817",
	u"Angel offered vest",
	u"Angel sold vest",
	u"Maria is EPC",
	u"Maria is EPC and inside leather Shop",
	u"Player wants to buy vest",
	u"Maria rescue was noticed by KingPin goons and Kingpin now enemy",
	
	u"Angel left deed on counter",		//120
	u"Maria quest over",
	u"Player bandaged NPC today",
	u"Doreen revealed allegiance to Queen",
	u"Pablo should not steal from player",
	u"Player shipment arrived but loyalty to low, so it left",
	u"Helicopter is in working condition",
	u"Player is giving amount of money >= $1000",
	u"Player is giving amount less than $1000",
	u"Waldo agreed to fix helicopter( heli is damaged )",
	
	u"Helicopter was destroyed",		//130
	u"Waldo told us about heli pilot",
	u"Father told us about Deidranna killing sick people",
	u"Father told us about Chivaldori family",
	u"Father told us about creatures",
	u"Loyalty is OK",
	u"Loyalty is Low",
	u"Loyalty is High",
	u"Player doing poorly",
	u"Player gave valid head to Carmen",
	
	u"Current sector is G9(Cambria)",		//140
	u"Current sector is C5(SanMona)",
	u"Current sector is C13(Drassen",
	u"Carmen has at least $10,000 on him",
	u"Player has Slay on team for over 48 hours",
	u"Carmen is suspicous about slay",
	u"Slay is in current sector",
	u"Carmen gave us final warning",
	u"Vince has explained that he has to charge",
	u"Vince is expecting cash (reset everyday)",
	
	u"Player stole some medical supplies once",		//150
	u"Player stole some medical supplies again",
	u"Vince can be recruited",
	u"Vince is currently doctoring",
	u"Vince was recruited",
	u"Slay offered deal",
	u"All terrorists killed",
	u"",
	u"Maria left in wrong sector",
	u"Skyrider left in wrong sector",
	
	u"Joey left in wrong sector",		//160
	u"John left in wrong sector",
	u"Mary left in wrong sector",
	u"Walter was bribed",
	u"Shank(67) is part of squad but not speaker",
	u"Maddog spoken to",
	u"Jake told us about shank",
	u"Shank(67) is not in secotr",
	u"Bloodcat quest on for more than 2 days",
	u"Effective threat made to Armand",
	
	u"Queen is DEAD!",												//170
	u"Speaker is with Aim or Aim person on squad within 10 tiles",
	u"Current mine is empty",
	u"Current mine is running out",
	u"Loyalty low in affiliated town (low mine production)",
	u"Creatures invaded current mine",
	u"Player LOST current mine",
	u"Current mine is at FULL production",
	u"Dynamo(66) is Speaker or within 10 tiles of speaker",		
	u"Fred told us about creatures",

	u"Matt told us about creatures",				//180
	u"Oswald told us about creatures",
	u"Calvin told us about creatures",
	u"Carl told us about creatures",
	u"Chalice stolen from museam",
	u"John(118) is EPC",
	u"Mary(119) and John (118) are EPC's",	
	u"Mary(119) is alive",
	u"Mary(119)is EPC",					
	u"Mary(119) is bleeding",		

	u"John(118) is alive",							//190
	u"John(118) is bleeding",					
	u"John or Mary close to airport in Drassen(B13)",
	u"Mary is Dead",
	u"Miners placed",
	u"Krott planning to shoot player",
	u"Madlab explained his situation",
	u"Madlab expecting a firearm",
	u"Madlab expecting a video camera.",			
	u"Item condition is < 70 ",										

	u"Madlab complained about bad firearm.",					//200
	u"Madlab complained about bad video camera.",
	u"Robot is ready to go!",
	u"First robot destroyed.",
	u"Madlab given a good camera.",
	u"Robot is ready to go a second time!",
	u"Second robot destroyed.",
	u"Mines explained to player.",
	u"Dynamo (#66) is in sector J9.",			
	u"Dynamo (#66) is alive.",

	u"One PC hasn't fought, but is able, and less than 3 fights have occured",							//210
	u"Player receiving mine income from Drassen, Cambria, Alma & Chitzena",
	u"Player has been to K4_b1",
	u"Brewster got to talk while Warden was alive",
	u"Warden (#103) is dead.",
	u"Ernest gave us the guns",
	u"This is the first bartender",
	u"This is the second bartender",
	u"This is the third bartender",
	u"This is the fourth bartender",


	u"Manny is a bartender.",									//220
	u"Nothing is repaired yet (some stuff being worked on, nothing to give player right now)",
	u"Player made purchase from Howard (#125)",
	u"Dave sold vehicle",
	u"Dave's vehicle ready",
	u"Dave expecting cash for car",
	u"Dave has gas. (randomized daily)",
	u"Vehicle is present",
	u"First battle won by player",
	u"Robot recruited and moved",			

	u"No club fighting allowed",							//230
	u"Player already fought 3 fights today",
	u"Hans mentioned Joey",
	u"Player is doing better than 50% (Alex's function)",
	u"Player is doing very well (better than 80%)",
	u"Father is drunk and sci-fi option is on",
	u"Micky (#96) is drunk",
	u"Player has attempted to force their way into brothel",
	u"Rat effectively threatened 3 times",
	u"Player paid for two people to enter brothel",		

	u"",						//240
	u"",
	u"Player owns 2 towns including omerta",
	u"Player owns 3 towns including omerta",//							243
	u"Player owns 4 towns including omerta",//							244
	u"",
	u"",
	u"",
	u"Fact male speaking female present",
	u"Fact hicks married player merc",//													249

	u"Fact museum open",//																				250
	u"Fact brothel open",//																			251
	u"Fact club open",//																					252
	u"Fact first battle fought",//																253
	u"Fact first battle being fought",//													254
	u"Fact kingpin introduced self",//														255
	u"Fact kingpin not in office",//															256
	u"Fact dont owe kingpin money",//														257
	u"Fact pc marrying daryl is flo",//													258
	u"",

	u"",					//260
	u"Fact npc cowering",																			//	261,
	u"",
	u"",
	u"Fact top and bottom levels cleared",
	u"Fact top level cleared",//																	265
	u"Fact bottom level cleared",//															266
	u"Fact need to speak nicely",//															267
	u"Fact attached item before",//															268
	u"Fact skyrider ever escorted",//														269

	u"Fact npc not under fire",//																270
	u"Fact willis heard about joey rescue",//										271
	u"Fact willis gives discount",//															272
	u"Fact hillbillies killed",//																273
	u"Fact keith out of business",	//														274												
	u"Fact mike available to army",//														275
	u"Fact kingpin can send assassins",//												276
	u"Fact estoni refuelling possible",//						277
	u"Fact museum alarm went off",//															278
	u"",

	u"Fact maddog is speaker", 																	//280,
	u"",
	u"Fact angel mentioned deed", 															// 282,
	u"Fact iggy available to army",//														283
	u"Fact pc has conrads recruit opinion",//										284
	u"",
	u"",
	u"",
	u"",
	u"Fact npc hostile or pissed off",													//289,

	u"",					//290
	u"Fact tony in building",																		//291,
	u"Fact shank speaking",	//																		292,
	u"Fact doreen alive",//																			293
	u"Fact waldo alive",//																				294
	u"Fact perko alive",//																				295
	u"Fact tony alive",//																				296
	u"",
	u"Fact vince alive",// 																				298,
	u"Fact jenny alive",//																				299

	u"",					//300
	u"",
	u"Fact arnold alive",//																				302,
	u"",
	u"Fact rocket rifle exists",// 																304,
	u"",
	u"",
	u"",
	u"",
	u"",

	u"",					//310
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//320

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//330

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//340

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//350

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//360

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//370

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//380

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//390

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//400

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//410

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//420

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//430

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//440

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//450

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//460

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//470

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//480

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//490

	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",
	u"",					//500

};



 


