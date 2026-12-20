// Modified 2026-12-16 by the JA2 Native Port contributors: align tooltip counts and correct Chinese percent signs and format arguments.
// Modified 2026-12-15 by the JA2 Native Port contributors: add missing laptop titles and correct format placeholders in five messages. Restore the savegame slot-count placeholder.
// Modified 2026-10-30 by the JA2 Native Port contributors: encyclopedia filter text sizes, wide string literals as char16_t (u""), include paths in on-disk case; see git log.
// WANNE: Yes, this should be disabled, otherwise we get weird behavior when running the game with a VS 2005 build!
//#pragma setlocale("CHINESE")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
#else
	#include "Language Defines.h"
	#if defined( CHINESE )
		#include "Text.h"
		#include "FileMan.h"
		#include "Scheduling.h"
		#include "EditorMercs.h"
		#include "Item Statistics.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_ChineseText_public_symbol(void){;}

#if defined( CHINESE )

/*
 
******************************************************************************************************
**                                  IMPORTANT TRANSLATION NOTES                                     **
******************************************************************************************************

GENERAL INSTRUCTIONS
- Always be aware that foreign strings should be of equal or shorter length than the English equivalent.  
	I know that this is difficult to do on many occasions due to the nature of foreign languages when 
	compared to English.  By doing so, this will greatly reduce the amount of work on both sides.  In 
	most cases (but not all), JA2 interfaces were designed with just enough space to fit the English word.  
	The general rule is if the string is very short (less than 10 characters), then it's short because of 
	interface limitations.  On the other hand, full sentences commonly have little limitations for length.  
	Strings in between are a little dicey.
- Never translate a string to appear on multiple lines.  All strings L"This is a really long string...", 
	must fit on a single line no matter how long the string is.  All strings start with L" and end with ",
- Never remove any extra spaces in strings.  In addition, all strings containing multiple sentences only 
	have one space after a period, which is different than standard typing convention.  Never modify sections 
	of strings contain combinations of % characters.  These are special format characters and are always 
	used in conjunction with other characters.  For example, %s means string, and is commonly used for names,
	locations, items, etc.  %d is used for numbers.  %c%d is a character and a number (such as A9).  
	%% is how a single % character is built.  There are countless types, but strings containing these 
	special characters are usually commented to explain what they mean.  If it isn't commented, then 
	if you can't figure out the context, then feel free to ask SirTech.
- Comments are always started with // Anything following these two characters on the same line are 
	considered to be comments.  Do not translate comments.  Comments are always applied to the following 
	string(s) on the next line(s), unless the comment is on the same line as a string.  
- All new comments made by SirTech will use "//@@@ comment" (without the quotes) notation.  By searching 
	for @@@ everytime you recieve a new version, it will simplify your task and identify special instructions.
  Commonly, these types of comments will be used to ask you to abbreviate a string.  Please leave the 
	comments intact, and SirTech will remove them once the translation for that particular area is resolved.
- If you have a problem or question with translating certain strings, please use "//!!! comment" 
	(without the quotes).  The syntax is important, and should be identical to the comments used with @@@ 
	symbols.  SirTech will search for !!! to look for your problems and questions.  This is a more 
	efficient method than detailing questions in email, so try to do this whenever possible.


	
FAST HELP TEXT -- Explains how the syntax of fast help text works.
**************

1) BOLDED LETTERS
	The popup help text system supports special characters to specify the hot key(s) for a button.  
	Anytime you see a '|' symbol within the help text string, that means the following key is assigned
	to activate the action which is usually a button.  

	EX:  L"|Map Screen" 

	This means the 'M' is the hotkey.  In the game, when somebody hits the 'M' key, it activates that
	button.  When translating the text to another language, it is best to attempt to choose a word that
	uses 'M'.  If you can't always find a match, then the best thing to do is append the 'M' at the end
	of the string in this format:

	EX:  L"Ecran De Carte (|M)"  (this is the French translation)

	Other examples are used multiple times, like the Esc key  or "|E|s|c" or Space -> (|S|p|a|c|e)

2) NEWLINE
  Any place you see a \n within the string, you are looking at another string that is part of the fast help
	text system.  \n notation doesn't need to be precisely placed within that string, but whereever you wish 
	to start a new line. 

	EX:  L"Clears all the mercs' positions,\nand allows you to re-enter them manually." 

	Would appear as:

				Clears all the mercs' positions,
				and allows you to re-enter them manually.

	NOTE:  It is important that you don't pad the characters adjacent to the \n with spaces.  If we did this
	       in the above example, we would see

	WRONG WAY -- spaces before and after the \n
	EX:  L"Clears all the mercs' positions, \n and allows you to re-enter them manually." 

	Would appear as: (the second line is moved in a character)
		
				Clears all the mercs' positions,
 				 and allows you to re-enter them manually.


@@@ NOTATION
************

	Throughout the text files, you'll find an assortment of comments.  Comments are used to describe the
	text to make translation easier, but comments don't need to be translated.  A good thing is to search for
	"@@@" after receiving new version of the text file, and address the special notes in this manner.  

!!! NOTATION
************

	As described above, the "!!!" notation should be used by you to ask questions and address problems as
	SirTech uses the "@@@" notation.

*/

CHAR16	XMLTacticalMessages[1000][MAX_MESSAGE_NAMES_CHARS] = 
{
	u"",
};

//Encyclopedia

STR16 pMenuStrings[] =
{
	//Encyclopedia
	u"地点", //0 //L"Locations",
	u"人物", //L"Characters",
	u"物品", //L"Items",
	u"任务", //L"Quests",
	u"菜单5", //L"Menu 5",
	u"菜单6", //5 //L"Menu 6",
	u"菜单7", //L"Menu 7",
	u"菜单8", //L"Menu 8",
	u"菜单9", //L"Menu 9",
	u"菜单10", //L"Menu 10",
	u"菜单11", //10 //L"Menu 11",
	u"菜单12", //L"Menu 12",
	u"菜单13", //L"Menu 13",
	u"菜单14", //L"Menu 14",
	u"菜单15", //L"Menu 15",
	u"菜单15", // 15 //L"Menu 15",
	
	//Briefing Room
	u"进入",		//L"Enter",
};

STR16	pOtherButtonsText[] =
{
	u"简报", //L"Briefing", 
	u"接受", //L"Accept",
};

STR16	pOtherButtonsHelpText[] =
{
	u"简报", //L"Briefing",
	u"接受任务", //L"Accept missions",
};


STR16	pLocationPageText[] =
{
	u"上一页", //L"Prev page",
	u"照片", //L"Photo",
	u"下一页", //L"Next page",
};

STR16	pSectorPageText[] =
{
	u"<<",
	u"主页面", //L"Main page",
	u">>",
	u"类型: ", //L"Type: ",
	u"空白数据", //L"Empty data",
	u"该任务尚未定义。将任务代码放到这里：TableData\\BriefingRoom\\BriefingRoom.xml。 首个任务必须可见，定义值Hidden = 0为可见。", //L"Missing of defined missions. Add missions to the file TableData\\BriefingRoom\\BriefingRoom.xml. First mission has to be visible. Put value Hidden = 0.",
	u"简报室。请点击 '进入' 按钮", //L"Briefing Room. Please click the 'Enter' button.",
};

STR16	pEncyclopediaTypeText[] = 
{
	u"未知", //0 //L"Unknown",
	u"城市", //1 //L"City",
	u"SAM导弹基地", //2 //L"SAM Site",
	u"其他位置", //3 //L"Other Location",
	u"矿场", //4 //L"Mine",
	u"军事设施", //5 //L"Military Complex",
	u"研究设施", //6 //L"Laboratory Complex",
	u"工厂设施", //7 //L"Factory Complex",
	u"医院", //8 //L"Hospital",
	u"监狱", //9 //L"Prison",
    u"机场", //10 //L"Airport", 
};

STR16	pEncyclopediaHelpCharacterText[] = 
{
	u"全部显示", //L"Show All",
	u"显示AIM成员", //L"Show AIM",
	u"显示MERC成员", //L"Show MERC",
	u"显示RPC", //L"Show RPC",
	u"显示NPC", //L"Show NPC",
	u"显示车辆", //L"Show Vehicle",
	u"显示IMP", //L"Show IMP",
	u"显示EPC", //L"Show EPC",
	u"过滤", //L"Filter",
};

STR16	pEncyclopediaShortCharacterText[] = 
{
	u"全部", //L"All",
	u"AIM", //L"AIM",
	u"MERC", //L"MERC",
	u"RPC", //L"RPC",
	u"NPC", //L"NPC",
	u"车辆", //L"Veh.",
	u"IMP", //L"IMP",
	u"EPC", //L"EPC",
	u"过滤", //L"Filter",
};

STR16	pEncyclopediaHelpText[] = 
{
	u"全部显示", //L"Show All",
	u"显示城市", //L"Show City",
	u"显示SAM导弹基地", //L"Show SAM Site",
	u"显示其他区域", //L"Show Other Location",
	u"显示矿场", //L"Show Mine",
	u"显示军事设施", //L"Show Military Complex",
	u"显示研究设施", //L"Show Laboratory Complex",
	u"显示工厂设施", //L"Show Factory Complex",
	u"显示医院", //L"Show Hospital",
	u"显示监狱", //L"Show Prison",
	u"显示机场", //L"Show Airport",
};

STR16	pEncyclopediaSkrotyText[] = 
{
	u"全部", //L"All",
	u"城市", //L"City",
	u"SAM", //L"SAM",
	u"其他", //L"Other",
	u"矿场", //L"Mine",
	u"军事", //L"Mil.",
	u"研究所", //L"Lab.",
	u"工厂", //L"Fact.",
	u"医院", //L"Hosp.",
	u"监狱", //L"Prison",
	u"机场", //L"Air.",
};

STR16	pEncyclopediaFilterLocationText[] =
{//major location filter button text max 7 chars
//..L"------v"
	u"全部",//All
	u"城市",//City
	u"SAM",//SAM
	u"矿场",//Mine
	u"机场",//Airport
	u"荒野",
	u"地下",
	u"设施",
	u"其他",//Other
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"显示全部",//Show all
	u"显示城市",//Show Cities
	u"显示SAM",//Show SAM
	u"显示矿场",//Show mines
	u"显示机场",//Show airports
	u"显示荒野",
	u"显示地下分区",
	u"显示有设施的分区\n|左|键开启，|右|键关闭",
	u"显示其他分区",
};

STR16 pEncyclopediaSubFilterLocationText[] =
{//item subfilter button text max 7 chars
//..L"------v"
	u"",//reserved. Insert new city filters above!
	u"",//reserved. Insert new SAM filters above!
	u"",//reserved. Insert new mine filters above!
	u"",//reserved. Insert new airport filters above!
	u"",//reserved. Insert new wilderness filters above!
	u"",//reserved. Insert new underground sector filters above!
	u"",//reserved. facility filter texts are dynamicly loaded, leave this marker empty!
	u"",//reserved. Insert new other filters above!
};

STR16	pEncyclopediaFilterCharText[] =
{//major char filter button text
//..L"------v"
	u"全部",//All
	u"A.I.M.",
	u"MERC",
	u"RPC",
	u"NPC",
	u"IMP",
	u"其他",//add new filter buttons before other
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"显示全部",//Show all
	u"显示A.I.M.成员",
	u"显示M.E.R.C成员",
	u"显示反抗军",
	u"显示不可雇佣角色",
	u"显示玩家创建角色",
	u"显示其他角色\n|左|键开启，|右|键关闭",
};

STR16	pEncyclopediaSubFilterCharText[] =
{//item subfilter button text
//..L"------v"
	u"",//reserved. Insert new AIM filters above!
	u"",//reserved. Insert new MERC filters above!
	u"",//reserved. Insert new RPC filters above!
	u"",//reserved. Insert new NPC filters above!
	u"",//reserved. Insert new IMP filters above!
//Other-----v"
	u"车辆",//vehicles
	u"机器",//electronic chars
	u"",//reserved. Insert new Other filters above!
};

STR16	pEncyclopediaFilterItemText[] = 
{//major item filter button text max 7 chars
//..L"------v"
	u"全部",//All
	u"枪械",
	u"弹药",
	u"护具",
	u"携具",
	u"附件",
	u"杂物",//add new filter buttons before misc
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"显示全部",//Show all
	u"显示枪械\n|左|键开启，|右|键关闭",
	u"显示弹药\n|左|键开启，|右|键关闭",
	u"显示护具\n|左|键开启，|右|键关闭",
	u"显示携行具\n|左|键开启，|右|键关闭",
	u"显示附件\n|左|键开启，|右|键关闭",
	u"显示其它物品\n|左|键开启，|右|键关闭",
};

STR16 pEncyclopediaSubFilterItemText[] =
{//item subfilter button text max 7 chars
//..L"------v"
//Guns......v"
	u"手枪",
	u"自动手枪",
	u"冲锋枪",
	u"步枪",
	u"狙击步枪",
	u"突击步枪",
	u"机枪",
	u"霰弹枪",
	u"重武器",
	u"",//reserved. insert new gun filters above!
//Amunition.v"
	u"手枪",
	u"自动手枪",
	u"冲锋枪",
	u"步枪",
	u"狙击步枪",
	u"突击步枪",
	u"机枪",
	u"霰弹枪",
	u"重武器",
	u"",//reserved. insert new ammo filters above!
//Armor.....v"
	u"头盔",
	u"胸甲",
	u"护腿",
	u"插板",
	u"",//reserved. insert new armor filters above!
//LBE.......v"
	u"贴身",
	u"背心",
	u"战斗包",
	u"背包",
	u"口袋",
	u"其它",
	u"",//reserved. insert new LBE filters above!
//Attachments"
	u"瞄准",
	u"侧件",
	u"枪口",
	u"外部",
	u"内部",
	u"其它",
	u"",//reserved. insert new attachment filters above!
//Misc......v"
	u"刀具",
	u"飞刀",
	u"钝器",
	u"手雷",
	u"炸弹",
	u"医疗箱",
	u"工具箱",
	u"面具",
	u"其它",
	u"",//reserved. insert new misc filters above!
//add filters for a new button here
};

STR16 pEncyclopediaFilterQuestText[] =
{//major quest filter button text max 7 chars
//..L"------v"
	u"全部",//All
	u"进行中",
	u"已完成",
//filter button tooltip
//..L"---------------------------------------------------------------------v"
	u"显示全部",//Show all
	u"显示正在进行的任务",
	u"显示已经完成的任务",
};

STR16 pEncyclopediaSubFilterQuestText[] =
{//Quest subfilter button text max 7 chars, not used, but needed if any subfilters are added
//..L"------v"
	u"",//reserved. insert new active quest subfilters above!
	u"",//reserved. insert new completed quest subfilters above!
};
#ifdef JA2_NATIVE
// Modified 2026-10-30 by the JA2 Native Port contributors: element counts for GameInitEncyclopediaData_NEW().
UINT32 guiEncyclopediaSubFilterTextSize[4] = {
	sizeof(pEncyclopediaSubFilterLocationText) / sizeof(STR16), sizeof(pEncyclopediaSubFilterCharText) / sizeof(STR16),
	sizeof(pEncyclopediaSubFilterItemText) / sizeof(STR16), sizeof(pEncyclopediaSubFilterQuestText) / sizeof(STR16) };
#endif


STR16	pEncyclopediaShortInventoryText[] = 
{
	u"全部", //0 //L"All",
	u"枪械", //L"Gun",
	u"弹药", //L"Ammo",
	u"携行具", //L"LBE",
	u"杂货", //L"Misc",
	
	u"显示全部", //5 //L"Show All",
	u"显示枪械", //L"Show Gun",
	u"显示弹药", //L"Show Ammo",
	u"显示携行具", //L"Show LBE Gear",
	u"显示杂货", //L"Show Misc",
};

STR16			BoxFilter[] =
{
	// Guns
	u"重武器", //L"Heavy",
	u"手枪", //L"Pistol",
	u"自动手枪.", //L"M. Pist.",
	u"冲锋枪", //L"SMG",
	u"步枪", //L"Rifle",
	u"狙击枪", //L"S. Rifle",
	u"突击步枪", //L"A. Rifle",
	u"机枪", //L"MG",
	u"霰弹枪", //L"Shotg.",

	// Ammo
	u"手枪", //L"Pistol",
	u"自动手枪", //10 //L"M. Pist.",
	u"冲锋枪", //L"SMG",
	u"步枪", //L"Rifle",
	u"狙击枪", //L"S. Rifle",
	u"突击步枪", //L"A. Rifle",
	u"机枪", //L"MG",
	u"霰弹枪", //L"Shotg.",

	// Used
	u"枪械", //L"Gun",
	u"护甲", //L"Armor",
	u"携行具", //L"LBE Gear",
	u"杂货", //20 //L"Misc",

	// Armour
	u"头盔", //L"Helmet",
	u"防弹衣", //L"Vest",
	u"作战裤", //L"Legging",
	u"防弹板", //L"Plate",

	// Misc
	u"刀具", //L"Blade",
	u"飞刀", //L"Th. Kn.",
	u"格斗", //L"Blunt",
	u"手雷等", //L"Grena.",
	u"炸药", //L"Bomb",
	u"医疗", //30 //L"Med.",
	u"工具", //L"Kit",
	u"面部设备", //L"Face",
	u"携行具", //L"LBE",
	u"其他", //34 //L"Misc",
};
//-----------

// Editor
//Editor Taskbar Creation.cpp
STR16 iEditorItemStatsButtonsText[] =
{
	u"删除", //L"Delete",
	u"删除物品(|D|e|l)", //L"Delete item (|D|e|l)",
};

STR16 FaceDirs[8] = 
{ 
	u"北", //L"north",
	u"东北", //L"northeast",
	u"东", //L"east",
	u"东南", //L"southeast",
	u"南", //L"south",
	u"西南", //L"southwest",
	u"西", //L"west",
	u"西北" //L"northwest"
};

STR16 iEditorMercsToolbarText[] = 
{
 u"切换佣兵显示", //0 //L"Toggle viewing of players",
 u"切换敌兵显示", //L"Toggle viewing of enemies",
 u"切换生物显示", //L"Toggle viewing of creatures",
 u"切换反抗军显示", //L"Toggle viewing of rebels",
 u"切换民兵显示", //L"Toggle viewing of civilians",
 
 u"佣兵", //L"Player",
 u"敌兵", //L"Enemy",
 u"生物", //L"Creature",
 u"反抗军", //L"Rebels",
 u"民兵", //L"Civilian",
 
 u"细节", //10 //L"DETAILED PLACEMENT",
 u"一般信息模式", //L"General information mode",
 u"角色体型模式", //L"Physical appearance mode",
 u"角色属性模式", //L"Attributes mode",
 u"装备模式", //L"Inventory mode",
 u"个性化制定", //L"Profile ID mode",
 u"行动安排", //L"Schedule mode",
 u"行动安排", //L"Schedule mode",
 u"删除", //L"DELETE",
 u"删除当前选中佣兵(|D|e|l)", //L"Delete currently selected merc (|D|e|l)",
 u"下一个", //20 //L"NEXT",
 u"定位下一个佣兵(|S|p|a|c|e)\n定位上一个佣兵(|C|t|r|l+|S|p|a|c|e)", //L"Find next merc (|S|p|a|c|e)\nFind previous merc (|C|t|r|l+|S|p|a|c|e)",
 u"选择优先级", //L"Toggle priority existance",
 u"选择此人是否可以开关门", //L"Toggle whether or not placement\nhas access to all doors",
 
 //Orders
 u"站立", //L"STATIONARY",
 u"守卫", //L"ON GUARD",
 u"呼叫", //L"ON CALL",
 u"寻找敌人", //L"SEEK ENEMY",
 u"近距巡逻", //L"CLOSE PATROL",
 u"长距巡逻", //L"FAR PATROL",
 u"固定巡逻", //30 //L"POINT PATROL",
 u"往返巡逻", //L"RND PT PATROL",
 
 //Attitudes
 u"防守", //L"DEFENSIVE",
 u"大胆独行", //L"BRAVE SOLO",
 u"大胆助攻", //L"BRAVE AID",
 u"积极进攻", //L"AGGRESSIVE",
 u"偷袭独行", //L"CUNNING SOLO",
 u"偷袭助攻", //L"CUNNING AID",
 
 u"佣兵面向%s方", //L"Set merc to face %s",
 
 u"找到", // L"Find",
 u"糟糕", //40 //L"BAD",
 u"不良", //L"POOR",
 u"一般", //L"AVERAGE",
 u"良好", //L"GOOD",
 u"优秀", //L"GREAT",
 
 u"糟糕", //L"BAD",
 u"不良", //L"POOR",
 u"一般", //L"AVERAGE",
 u"良好", //L"GOOD",
 u"优秀", //L"GREAT",
 
 u"上一个颜色设定", //50 //L"Previous color set",
 u"下一个颜色设定", //L"Next color set",
 
 u"上一个体型", //L"Previous body type",
 u"下一个体型", //L"Next body type",
 
 u"改变游戏时间(增减15分钟)", //L"Toggle time variance (+ or - 15 minutes)",
 u"改变游戏时间(增减15分钟)", //L"Toggle time variance (+ or - 15 minutes)",
 u"改变游戏时间(增减15分钟)", //L"Toggle time variance (+ or - 15 minutes)",
 u"改变游戏时间(增减15分钟)", //L"Toggle time variance (+ or - 15 minutes)",
 
 u"无行动", //L"No action",
 u"无行动", //L"No action",
 u"无行动", //60 //L"No action",
 u"无行动", //L"No action",
 
 u"清空任务列表", //L"Clear Schedule",
 
 u"定位选中佣兵", //L"Find selected merc",
};

STR16 iEditorBuildingsToolbarText[] =
{
	u"房顶",  //0 //L"ROOFS",
	u"墙", //L"WALLS",
	u"房间信息", //L"ROOM INFO",

	u"使用所选方式设置墙", //L"Place walls using selection method",
	u"使用所选方式设置门", //L"Place doors using selection method",
	u"使用所选方式设置屋顶", //L"Place roofs using selection method",
	u"使用所选方式设置窗户", //L"Place windows using selection method",
	u"使用所选方式设置破损墙", //L"Place damaged walls using selection method.",
	u"使用所选方式设置家具", //L"Place furniture using selection method",
	u"使用所选方式设置墙纸", //L"Place wall decals using selection method",
	u"使用所选方式设置地板", //10 //L"Place floors using selection method",
	u"使用所选方式设置一般家具", //L"Place generic furniture using selection method",
	u"智能设置墙", //L"Place walls using smart method",
	u"智能设置门", //L"Place doors using smart method",
	u"智能设置窗户", //L"Place windows using smart method",
	u"智能设置破损墙", //L"Place damaged walls using smart method",
	u"给门设置锁或陷阱", //L"Lock or trap existing doors",

	u"添加一个新房间", //L"Add a new room",
	u"编辑坍塌的墙", //L"Edit cave walls.",
	u"将选中区域从建筑中移走", //L"Remove an area from existing building.",
	u"移走一个建筑", //20 //L"Remove a building",
	u"添加平屋顶或替换已有屋顶", //L"Add/replace building's roof with new flat roof.",
	u"复制建筑", //L"Copy a building",
	u"移动建筑", //L"Move a building",
	u"房间编号\n（按住|S|h|i|f|t复制房间编号）", //L"Draw room number\n(Hold |S|h|i|f|t to reuse room number)",
	u"清除房间编号", //L"Erase room numbers",

	u"切换擦除模式(|E)", //L"Toggle |Erase mode",
	u"撤销(|B|a|c|k|s|p|a|c|e)", //L"Undo last change (|B|a|c|k|s|p|a|c|e)",
	u"切换刷子大小(|A/|Z)", //L"Cycle brush size (|A/|Z)",
	u"屋顶(|H)", //L"Roofs (|H)",
	u"墙(|W)", //30 //L"|Walls", //30
	u"屋顶信息(|N)", //L"Room Info (|N)",
};

STR16 iEditorItemsToolbarText[] =
{
	u"武器", //0 //L"Wpns",
	u"弹药", //L"Ammo",
	u"护甲", //L"Armour",
	u"LBE", //L"LBE",
	u"Exp", //L"Exp",
	u"E1", //L"E1",
	u"E2", //L"E2",
	u"E3", //L"E3",
	u"触发器", //L"Triggers",
	u"钥匙", //L"Keys",
	u"Rnd", //10 //L"Rnd",
	u"上一个(|,)", //L"Previous (|,)",
	u"下一个(|.)", //L"Next (|.)",
};

STR16 iEditorMapInfoToolbarText[] =
{
	u"添加环境光源", //0 //L"Add ambient light source", //0
	u"显示非环境光照", //L"Toggle fake ambient lights.",
	u"添加撤退方格(再次单击显示现有方格)", //L"Add exit grids (r-clk to query existing).",
	u"切换刷子大小(|A/|Z)", //L"Cycle brush size (|A/|Z)",
	u"撤销(|B|a|c|k|s|p|a|c|e)", //L"Undo last change (|B|a|c|k|s|p|a|c|e)",
	u"切换擦除模式(|E)", //L"Toggle |Erase mode",
	u"再次确定朝北点", //L"Specify north point for validation purposes.",
	u"再次确定朝西点", //L"Specify west point for validation purposes.",
	u"再次确定朝东点", //L"Specify east point for validation purposes.",
	u"再次确定朝南点", //L"Specify south point for validation purposes.",
	u"再次确定中心点", //10 //L"Specify center point for validation purposes.",
	u"再次确定独立点", //L"Specify isolated point for validation purposes.",
};

STR16 iEditorOptionsToolbarText[]=
{
	u"添加屋顶层",  //0 //L"New outdoor level",
	u"添加地下室层", //L"New basement",
	u"添加洞穴层", //L"New cave level",
	u"保存地图(|C|t|r|l+|S)", //L"Save map (|C|t|r|l+|S)",
	u"读取地图(|C|t|r|l+|L)", //L"Load map (|C|t|r|l+|L)",
	u"选择图片模块", //L"Select tileset",
	u"退出编辑模式", //L"Leave Editor mode",
	u"退出游戏(|A|l|t+|X)", //L"Exit game (|A|l|t+|X)",
	u"编辑雷达图", //L"Create radar map",
	u"是否按照原版JA2的地图格式保存 Items with ID > 350 will be lost. \n该选项只对原版大小的地图有效，地图格数不应超过25600个", //L"When checked, the map will be saved in original JA2 map format.\nThis option is only valid on 'normal' size maps that do not reference grid numbers (e.g: exit grids) > 25600.",	// TODO.Translate
	u"是否自动根据选择的行列数多少来放大地图", //L"When checked and you load a map, the map will be enlarged automatically depending on the selected Rows and Cols.",
};

STR16 iEditorTerrainToolbarText[] =
{
	u"绘制地面构图(|G)", //0 //L"Draw |Ground textures",
	u"选择地面构图", //L"Set map ground textures",
	u"设置海岸或山崖(|C)", //L"Place banks and |Cliffs",
	u"绘制公路(|P)", //L"Draw roads (|P)",
	u"绘制废墟(|D)", //L"Draw |Debris",
	u"放置树木或树丛(|T)", //L"Place |Trees & bushes",
	u"放置石块(|R)", //L"Place |Rocks",
	u"放置路障或垃圾(|O)", //L"Place barrels & |Other junk",
	u"填满区域", //L"Fill area",
	u"撤销(|B|a|c|k|s|p|a|c|e)", //L"Undo last change (|B|a|c|k|s|p|a|c|e)",
	u"切换擦除模式(|E)", //10 //L"Toggle |Erase mode",
	u"切换刷子大小(|A/|Z)", //L"Cycle brush size (|A/|Z)",
	u"增加刷子厚度(|])", //L"Raise brush density (|])",
	u"减少刷子厚度(|[)", //L"Lower brush density (|[)",
};

STR16 iEditorTaskbarInternalText[]=
{
	u"地形", //0 //L"Terrain",
	u"建筑", //L"Buildings",
	u"物品", //L"Items",
	u"佣兵", //L"Mercs",
	u"地图信息", //L"Map Info",
	u"选项", //L"Options",
	u"\n|./|,:切换width:xx选项大小\n \n|P|g|U|p/|P|g|D|n:智能模式选择前/后一个模板", //Terrain fasthelp text //L"|./|,: Cycle 'width: xx' dimensions\n|P|g |U|p/|P|g |D|n: Previous/Next tile for selected object(s)/in smart method",
	u"\n|./|,:切换width:xx选项大小\n \n|P|g|U|p/|P|g|D|n:智能模式选择前/后一个模板", //Buildings fasthelp text //L"|./|,: Cycle 'width: xx' dimensions\n|P|g |U|p/|P|g |D|n: Previous/Next tile for selected object(s)/in smart method",
	u"|S|p|a|c|e: 选择后一个物品\n|C|t|r|l+|S|p|a|c|e: 选择前一个物品\n \n|/:光标下放置同样物品\n|C|t|r|l+|/:光标处放置新物品", //Items fasthelp text //L"|S|p|a|c|e: Select next item\n|C|t|r|l+|S|p|a|c|e: Select previous item\n \n|/: Place same item under mouse cursor\n|C|t|r|l+|/: Place new item under mouse cursor",
	u"|1-|9:设置路标 \n|C|t|r|l+|C/|C|t|r|l+|V:复制/粘贴佣兵", //Mercs fasthelp text //L"|1-|9: Set waypoints\n|C|t|r|l+|C/|C|t|r|l+|V: Copy/Paste merc",
	u"|C|t|r|l+|G:转到某格\n|S|h|i|f|t: Scroll beyond map boundary\n \n|I:查看小地图\n|J:切换房顶绘制\n|K:显示房顶标记\n|S|h|i|f|t+|L:显示地图边界\n|S|h|i|f|t+|T:显示树顶\n|U:切换地图高度\n \n|./|,:切换width:xx选项大小", //Map Info fasthelp text //L"|C|t|r|l+|G: Go to grid no\n|S|h|i|f|t: Scroll beyond map boundary\n \n|I: Toggle overhead map\n|J: Toggle draw high ground\n|K: Toggle high ground markers\n|S|h|i|f|t+|L: Toggle map edge points\n|S|h|i|f|t+|T: Toggle treetops\n|U: Toggle world raise\n \n|./|,: Cycle 'width: xx' dimensions",	// TODO.Translate
	u"|C|t|r|l+|N:创造新地图\n \n|F|5:显示总信息/大地图\n|F|1|0:移除所有光源\n|F|1|1:取消修改\n|F|1|2:清空所有\n \n|S|h|i|f|t+|R:随机放置选定数量的物品\n \nCommand Line options\n|-|D|O|M|A|P|S: Batch radarmap generation\n|-|D|O|M|A|P|S|C|N|V: Batch radarmap generation and covert maps to latest version", //Options fasthelp text //L"|C|t|r|l+|N: Create new map\n \n|F|5: Show Summary Info/Country Map\n|F|1|0: Remove all lights\n|F|1|1: Reverse schedules\n|F|1|2: Clear schedules\n \n|S|h|i|f|t+|R: Toggle random placement based on quantity of selected object(s)\n \nCommand Line options\n|-|D|O|M|A|P|S: Batch radarmap generation\n|-|D|O|M|A|P|S|C|N|V: Batch radarmap generation and covert maps to latest version",
};

//Editor Taskbar Utils.cpp

STR16 iRenderMapEntryPointsAndLightsText[] =
{
	u"北部降落点", //0 //L"North Entry Point",
	u"西部降落点", //L"West Entry Point",
	u"东部降落点", //L"East Entry Point",
	u"南部降落点", //L"South Entry Point",
	u"中心降落点", //L"Center Entry Point",
	u"独立降落点", //L"Isolated Entry Point",
	
	u"最亮", //L"Prime",
	u"晚上", //L"Night",
	u"全天", //L"24Hour",
};

STR16 iBuildTriggerNameText[] =
{
	u"惊慌激活1", //0 //L"Panic Trigger1",
	u"惊慌激活2", //L"Panic Trigger2",
	u"惊慌激活3", //L"Panic Trigger3",
	u"激活%d", //L"Trigger%d",
	 
	u"压力下行为", //L"Pressure Action",
	u"惊慌动作1", //L"Panic Action1",
	u"惊慌动作2", //L"Panic Action2",
	u"惊慌动作3", //L"Panic Action3",
	u"动作%d", //L"Action%d",
};

STR16 iRenderDoorLockInfoText[]=
{
	u"没有锁ID", //0 //L"No Lock ID",
	u"爆炸陷阱", //L"Explosion Trap",
	u"电击陷阱", //L"Electric Trap",
	u"警报器", //L"Siren Trap",
	u"静默警报", //L"Silent Alarm",
	u"超级电击陷阱", //5 //L"Super Electric Trap",
	u"妓院警报器", //L"Brothel Siren Trap",
	u"陷阱等级%d", //L"Trap Level %d",
};

STR16 iRenderEditorInfoText[]=
{
	u"地图保存为原版JA2(v1.12)格式(Version:5.00/25)", //0 //L"Save map in vanilla JA2 (v1.12) map format (Version: 5.00 / 25)",
	u"尚未读取地图", //L"No map currently loaded.",
	u"文件:%S，当前分区:%s", //L"File:  %S, Current Tileset:  %s",
	u"读取时放大地图", //L"Enlarge map on loading",
};
//EditorBuildings.cpp
STR16 iUpdateBuildingsInfoText[] =
{
	u"转换", //0 //L"TOGGLE",
	u"视野", //L"VIEWS",
	u"选择方式", //L"SELECTION METHOD",
	u"智能模式", //L"SMART METHOD",
	u"建造方法", //L"BUILDING METHOD",
	u"房间#", //5 //L"Room#",
};

STR16 iRenderDoorEditingWindowText[] =
{
	u"编辑%d号地图锁的属性", //L"Editing lock attributes at map index %d.",
	u"锁ID", //L"Lock ID",
	u"陷阱类型", //L"Trap Type",
	u"陷阱等级", //L"Trap Level",
	u"锁上的", //L"Locked",
};

//EditorItems.cpp

STR16 pInitEditorItemsInfoText[] = 
{
	u"压力下行为", //0 //L"Pressure Action",
	u"惊慌动作1", //L"Panic Action1",
	u"惊慌动作2", //L"Panic Action2",
	u"惊慌动作3", //L"Panic Action3",
	u"动作%d", //L"Action%d",
	
	u"惊慌激活1", //5 //L"Panic Trigger1",
	u"惊慌激活2", //L"Panic Trigger2",
	u"惊慌激活3", //L"Panic Trigger3",
	u"激活%d", //L"Trigger%d",
};

STR16 pDisplayItemStatisticsTex[] =
{
	u"状态信息第1行", //L"Status Info Line 1",
	u"状态信息第2行", //L"Status Info Line 2",
	u"状态信息第3行", //L"Status Info Line 3",
	u"状态信息第4行", //L"Status Info Line 4",
	u"状态信息第5行", //L"Status Info Line 5",
};

//EditorMapInfo.cpp
STR16 pUpdateMapInfoText[] =
{
	u"R", //0 //L"R",
	u"G", //L"G",
	u"B", //L"B",
	
	u"最亮", //L"Prime",
	u"晚上", //L"Night",
	u"全天", //L"24Hour",

	u"范围", //L"Radius",

	u"地下", //L"Underground",
	u"光照等级", //L"Light Level",

	u"户外", //L"Outdoors",
	u"地下室", //10 //L"Basement",
	u"洞穴", //L"Caves",

	u"限制", //L"Restricted",
	u"滚动ID", //L"Scroll ID",

	u"地点", //L"Destination",
	u"分区", //15 //L"Sector",
	u"地点", //L"Destination",
	u"地下室层", //L"Bsmt. Level",
	u"地点", //L"Dest.",
	u"网格数", //L"GridNo",
};
//EditorMercs.cpp
CHAR16 gszScheduleActions[ 11 ][20] =
{
	u"没有动作", //L"No action",
	u"上锁", //L"Lock door",
	u"解锁", //L"Unlock door",
	u"开锁", //L"Open door",
	u"关门", //L"Close door",
	u"移动到某网格", //L"Move to gridno",
	u"离开分区", //L"Leave sector",
	u"进入分区", //L"Enter sector",
	u"留在分区", //L"Stay in sector",
	u"睡觉", //L"Sleep",
	u"算了" //L"Ignore this!"
};

STR16 zDiffNames[5] =	// NUM_DIFF_LVLS = 5
{ 
	u"软弱", //L"Wimp",
	u"简单", //L"Easy", 
	u"一般", //L"Average",
	u"顽强", //L"Tough",
	u"使用兴奋剂" //L"Steroid Users Only"
};

STR16 EditMercStat[12] = 
{ 
	u"最大生命值", //L"Max Health",
	u"治疗后生命值", //L"Cur Health",
	u"力量", //L"Strength",
	u"敏捷", //L"Agility",
	u"灵巧", //L"Dexterity",
	u"领导", //L"Charisma",
	u"智慧", //L"Wisdom",
	u"枪法", //L"Marksmanship",
	u"爆破", //L"Explosives",
	u"医疗", //L"Medical",
	u"机械", //L"Scientific",
	u"等级", //L"Exp Level",
};


STR16 EditMercOrders[8] = 
{ 
	u"站立", //L"Stationary",
	u"守卫", //L"On Guard",
	u"近距巡逻", //L"Close Patrol",
	u"长距巡逻", //L"Far Patrol",
	u"固定巡逻", //L"Point Patrol",
	u"呼叫", //L"On Call",
	u"寻找敌人", //L"Seek Enemy", 
	u"随机巡逻", //L"Random Point Patrol",
};

STR16 EditMercAttitudes[6] = 
{ 
	u"防守", //L"Defensive",
	u"大胆独行", //L"Brave Loner",
	u"大胆协助", //L"Brave Buddy",
	u"偷袭独行", //L"Cunning Loner",
	u"偷袭协助", //L"Cunning Loner",
	u"积极", 
};

STR16 pDisplayEditMercWindowText[] =
{
	u"佣兵名称:", //0 //L"Merc Name:",
	u"指令:", //L"Orders:",
	u"战斗倾向:", //L"Combat Attitude:",
};

STR16 pCreateEditMercWindowText[] = 
{
	u"佣兵颜色", //0 //L"Merc Colors",
	u"完成", //L"Done",
	
	u"上一个佣兵站立指令", //L"Previous merc standing orders",
	u"下一个佣兵站立指令", //L"Next merc standing orders",
	
	u"上一个佣兵战斗倾向", //L"Previous merc combat attitude",
	u"下一个佣兵战斗倾向",	//5 //L"Next merc combat attitude",
	
	u"降低佣兵士气", //L"Decrease merc stat",
	u"提升佣兵士气", //L"Increase merc stat",
};

STR16 pDisplayBodyTypeInfoText[] =
{
	u"随机", //0 //L"Random",
	u"普通男性", //L"Reg Male",
	u"高大男性", //L"Big Male",
	u"肌肉男", //L"Stocky Male",
	u"普通女性", //L"Reg Female",
	u"NE坦克", //5 //L"NE Tank",
	u"NW坦克", //L"NW Tank",
	u"胖子市民", //L"Fat Civilian",
	u"M市民", //L"M Civilian",
	u"迷你裙", //L"Miniskirt",
	u"F市民", //10 //L"F Civilian",
	u"帽子小孩", //L"Kid w/ Hat",
	u"悍马", //L"Humvee",
	u"凯迪拉克", //L"Eldorado",
	u"冰激凌车", //L"Icecream Truck",
	u"吉普车", //15 //L"Jeep",
	u"平民小孩", //L"Kid Civilian",
	u"奶牛", //L"Domestic Cow",
	u"瘸子", //L"Cripple",
	u"无武器机器人", //L"Unarmed Robot",
	u"幼虫", //20 //L"Larvae",
	u"婴儿", //L"Infant",
	u"幼年母异形", //L"Yng F Monster",
	u"幼年公异形", //L"Yng M Monster",
	u"成年母异形", //L"Adt F Monster",
	u"成年公异形", //25 //L"Adt M Monster",
	u"异形女王", //L"Queen Monster",
	u"血猫", //L"Bloodcat",
};

STR16 pUpdateMercsInfoText[] = 
{
	u" --=指令=-- ", //0 //L" --=ORDERS=-- ",
	u"--=倾向=--", //L"--=ATTITUDE=--",
	
	u"对比", //L"RELATIVE",
	u"属性", //L"ATTRIBUTES",
	
	u"对比", //L"RELATIVE",
	u"装备", //L"EQUIPMENT",
			
	u"对比", //L"RELATIVE",
	u"属性", //L"ATTRIBUTES",
	
	u"军队", //L"Army",
	u"管理", //L"Admin",
	u"精英", //10 //L"Elite",
	
	u"等级", //L"Exp. Level",
	u"生命值", //L"Life",
	u"最大生命值", //L"LifeMax",
	u"枪法", //L"Marksmanship",
	u"力量", //L"Strength",
	u"敏捷", //L"Agility",
	u"灵巧", //L"Dexterity",
	u"智慧", //L"Wisdom",
	u"领导", //L"Leadership",
	u"爆破", //20 //L"Explosives",
	u"医疗", //L"Medical",
	u"机械", //L"Mechanical",
	u"士气", //L"Morale",
	
	u"头发颜色:", //L"Hair color:",
	u"皮肤颜色:", //L"Skin color:",
	u"上衣颜色:", //L"Vest color:",
	u"裤子颜色:", //L"Pant color:",
	
	u"随机", //L"RANDOM",
	u"随机", //L"RANDOM",
	u"随机", //30 //L"RANDOM",
	u"随机", //L"RANDOM",
	
	u"输入档案ID并从中提取资料，", //L"By specifying a profile index, all of the information will be extracted from the profile ",
	u"这样回覆盖手动编辑的资料并禁用编辑模式。", //L"and override any values that you have edited.  It will also disable the editing features ",
	u"你仍然可以查看属性值。按Enter键开始提取", //L"though, you will still be able to view stats, etc.  Pressing ENTER will automatically ",
	u"你所输入的资料，在此之前你所输入的资料", //L"extract the number you have typed.  A blank field will clear the profile.  The current ",
	u"会在提取资料的时候全部调整为0。", //L"number of profiles range from 0 to ",
	
	u"当前档案:n/a", //L"Current Profile:  n/a              ",
	u"当前档案:%s", //L"Current Profile: %s",
	
	u"站立", //L"STATIONARY",
	u"呼叫", //40 //L"ON CALL",
	u"守卫", //L"ON GUARD",
	u"寻找敌人", //L"SEEK ENEMY",
	u"近距巡逻", //L"CLOSE PATROL",
	u"长距巡逻", //L"FAR PATROL",
	u"固定巡逻", //L"POINT PATROL",
	u"往返巡逻", //L"RND PT PATROL",
	
	u"行动", //L"Action",
	u"时间", //L"Time",
	u"V", //L"V",
	u"网格号1", //50 //L"GridNo 1",
	u"网格号2", //L"GridNo 2",
	u"1)", //L"1)",
	u"2)", //L"2)",
	u"3)", //L"3)",
	u"4)", //L"4)",
	
	u"上锁", //L"lock",
	u"解锁", //L"unlock",
	u"开门", //L"open",
	u"关门", //L"close",
	
	u"点击门相邻的网格号可以%s。", //60 //L"Click on the gridno adjacent to the door that you wish to %s.",
	u"点击网格号设定你%s后走到什么地方。", //L"Click on the gridno where you wish to move after you %s the door.",
	u"点击网格号选择你想去的地方。", //L"Click on the gridno where you wish to move to.",
	u"点击网格号选择你想睡觉的地方，角色唤醒后自动恢复原有姿势。", //L"Click on the gridno where you wish to sleep at.	Person will automatically return to original position after waking up.",
	u"点击ESC撤销你所输入的指令", //L" Hit ESC to abort entering this line in the schedule.",
};

CHAR16 pRenderMercStringsText[][100] =
{
	u"%d号位置", //L"Slot #%d",
	u"无固定点的巡逻指令", //L"Patrol orders with no waypoints",
	u"未设定指令的路标", //L"Waypoints with no patrol orders",
};

STR16 pClearCurrentScheduleText[] =
{
	u"无动作", //L"No action",
};

STR16 pCopyMercPlacementText[] =
{
	u"未选择放置品，放置品无法被复制。", //L"Placement not copied because no placement selected.",
	u"放置品已复制。", //L"Placement copied.",
};

STR16 pPasteMercPlacementText[] = 
{
	u"因为缓存中无资料，放置品粘贴失败", //L"Placement not pasted as no placement is saved in buffer.",
	u"放置品成功粘贴", //L"Placement pasted.",
	u"因为该组放置品已满，放置品粘贴失败", //L"Placement not pasted as the maximum number of placements for this team has been reached.",
};

//editscreen.cpp
STR16 pEditModeShutdownText[] = 
{
	u"确定退出编辑器?", //L"Exit editor?",
};

STR16 pHandleKeyboardShortcutsText[] = 
{
	u"确定要移除所有光源吗？", //0 //L"Are you sure you wish to remove all lights?",
	u"确定要撤销所有修改吗?", //L"Are you sure you wish to reverse the schedules?",
	u"确定要清除所有物品吗?", //L"Are you sure you wish to clear all of the schedules?",
	
	u"允许操作放置品", //L"Clicked Placement Enabled",
	u"无法操作放置品", //L"Clicked Placement Disabled",
	
	u"开启房顶操作", //5 //L"Draw High Ground Enabled",
	u"关闭房顶操作", //L"Draw High Ground Disabled",
	
	u"边界点数目: N=%d E=%d S=%d W=%d", //L"Number of edge points: N=%d E=%d S=%d W=%d",
	
	u"开启随机放置物品", //L"Random Placement Enabled",
	u"关闭随机放置物品", //L"Random Placement Disabled",
	
	u"隐藏树顶", //10 //L"Removing Treetops",
	u"显示树顶", //L"Showing Treetops",
	
	u"重设地图水平", //L"World Raise Reset",
	
	u"地图水平还原", //L"World Raise Set Old",
	u"地图水平设定", //L"World Raise Set",
};

STR16 pPerformSelectedActionText[] = 
{
	u"创建%S的雷达图", //0 //L"Creating radar map for %S",
	
	u"删除当前地图并新建一层地下室？", //L"Delete current map and start a new basement level?",
	u"删除当前地图并新建一层洞穴？", //L"Delete current map and start a new cave level?",
	u"删除当前地图并新建一层地面？", //L"Delete current map and start a new outdoor level?",
	
	u"清除地面区块？", //L" Wipe out ground textures? ",
};

STR16 pWaitForHelpScreenResponseText[] = 
{
	u"HOME", //0 //L"HOME",
	u"非环境光照开/关", //L"Toggle fake editor lighting ON/OFF",

	u"INSERT", //L"INSERT",
	u"填充模式开/关", //L"Toggle fill mode ON/OFF",

	u"BKSPC", //L"BKSPC",
	u"撤销", //L"Undo last change",

	u"DEL", //L"DEL",
	u"快速删除光标指示物品", //L"Quick erase object under mouse cursor",

	u"ESC", //L"ESC",
	u"退出编辑器", //L"Exit editor",

	u"PGUP/PGDN", //10 //L"PGUP/PGDN",
	u"切换要复制物品", //L"Change object to be pasted",

	u"F1", //L"F1",
	u"打开这个帮助栏", //L"This help screen",

	u"F10", //L"F10",
	u"保存当前地图", //L"Save current map",

	u"F11", //L"F11",
	u"读取到当前地图", //L"Load map as current",

	u"+/-", //L"+/-",
	u"增减0.01的阴影等级", //L"Change shadow darkness by .01",

	u"SHFT +/-",  //20 //L"SHFT +/-",
	u"增减0.05的阴影等级", //L"Change shadow darkness by .05",

	u"0 - 9", //L"0 - 9",
	u"改变地图/区块文件名", //L"Change map/tileset filename",

	u"b", //L"b",
	u"改变刷子大小", //L"Change brush size",

	u"d", //L"d",
	u"绘制废墟", //L"Draw debris",

	u"o", //L"o",
	u"绘制障碍物", //L"Draw obstacle",

	u"r", //30 //L"r",
	u"绘制石块", //L"Draw rocks",

	u"t", //L"t",
	u"显示树顶开/关", //L"Toggle trees display ON/OFF",

	u"g", //L"g",
	u"绘制地面区块", //L"Draw ground textures",

	u"w", //L"w",
	u"绘制墙面", //L"Draw building walls",

	u"e", //L"e",
	u"擦除模式开/关", //L"Toggle erase mode ON/OFF",

	u"h",  //40 //L"h",
	u"显示屋顶开/关", //L"Toggle roofs ON/OFF",
};

STR16 pAutoLoadMapText[] =
{
	u"地图数据崩溃，不要退出或保存，请保存崩溃前的地图和最后一次操作并反馈此问题。", //L"Map data has just been corrupted.  Don't save, don't quit, get Kris!  If he's not here, save the map using a temp filename and document everything you just did, especially your last action!",
	u"任务数据崩溃，不要退出或保存，请保存崩溃前的地图和最后一次操作并反馈此问题。", //L"Schedule data has just been corrupted.  Don't save, don't quit, get Kris!  If he's not here, save the map using a temp filename and document everything you just did, especially your last action!",
};

STR16 pShowHighGroundText[] =
{
	u"显示高地标记", //L"Showing High Ground Markers",
	u"隐藏高地标记", //L"Hiding High Ground Markers",
};

//Item Statistics.cpp
/*CHAR16 gszActionItemDesc[ 34 ][ 30 ] =
{
	L"Klaxon Mine",
	L"Flare Mine",
	L"Teargas Explosion",
	L"Stun Explosion",
	L"Smoke Explosion",
	L"Mustard Gas",
	L"Land Mine",
	L"Open Door",
	L"Close Door",
	L"3x3 Hidden Pit",
	L"5x5 Hidden Pit",
	L"Small Explosion",
	L"Medium Explosion",
	L"Large Explosion",
	L"Toggle Door",
	L"Toggle Action1s",
	L"Toggle Action2s",
	L"Toggle Action3s",
	L"Toggle Action4s",
	L"Enter Brothel",
	L"Exit Brothel",
	L"Kingpin Alarm",
	L"Sex with Prostitute",
	L"Reveal Room",
	L"Local Alarm",
	L"Global Alarm",
	L"Klaxon Sound",
	L"Unlock door",
	L"Toggle lock",
	L"Untrap door",
	L"Tog pressure items",
	L"Museum alarm",
	L"Bloodcat alarm",
	L"Big teargas",
};
*/
STR16 pUpdateItemStatsPanelText[] =
{
	u"切换旗子开关", //0 //L"Toggle hide flag",
	u"为选择物品", //L"No item selected.",
	u"可用空位", //L"Slot available for",
	u"随机生成", //L"Random generation.",
	u"钥匙不可编辑", //L"Keys not editable.",
	u"此人档案ID", //L"ProfileID of owner",
	u"物品未分类", //L"Item class not implemented.",
	u"空位锁定为空", //L"Slot locked as empty.",
	u"状态", //L"Status",
	u"回合", //L"Rounds",
	u"陷阱等级", //10 //L"Trap Level",
	u"数量", //L"Quantity",
	u"陷阱等级", //L"Trap Level",
	u"状态", //L"Status",
	u"陷阱等级", //L"Trap Level",
	u"状态", //L"Status",
	u"数量", //L"Quantity",
	u"陷阱等级", //L"Trap Level",
	u"美元", //L"Dollars",
	u"状态", //L"Status",
	u"陷阱等级", //20 //L"Trap Level",
	u"陷阱等级", //L"Trap Level",
	u"忍耐", //L"Tolerance",
	u"激活警报", //L"Alarm Trigger",
	u"放弃机会", //L"Exist Chance",
	u"B", //L"B",
	u"R", //L"R",
	u"S", //L"S",
};

STR16 pSetupGameTypeFlagsText[] =
{
	u"物品在现实和科幻模式均有效", //0 //L"Item appears in both Sci-Fi and Realistic modes", 
	u"物品只在现实模式出现", //L"Item appears in Realistic mode only",
	u"物品只在科幻模式出现", //L"Item appears in Sci-Fi mode only",
};

STR16 pSetupGunGUIText[] =
{
	u"消声器", //0 //L"SILENCER",
	u"狙击镜", //L"SNIPERSCOPE",
	u"激光镜", //L"LASERSCOPE",
	u"两脚架", //L"BIPOD",
	u"DUCKBILL", //L"DUCKBILL",
	u"榴弹发射器", //5 //L"G-LAUNCHER",
};

STR16 pSetupArmourGUIText[] =
{
	u"陶瓷板", //0 //L"CERAMIC PLATES",
};

STR16 pSetupExplosivesGUIText[] =
{
	u"引爆器", //L"DETONATOR",
};

STR16 pSetupTriggersGUIText[] =
{
	u"如果敌人已经发现你，他们就不会在惊慌触发的情况下再激活警报器。", //L"If the panic trigger is an alarm trigger,\nenemies won't attempt to use it if they\nare already aware of your presence.",
};

//Sector Summary.cpp

STR16 pCreateSummaryWindowText[]=
{
	u"确定", //0 //L"Okay",
	u"A",
	u"G",
	u"B1",
	u"B2",
	u"B3", //5
	u"读取", 
	u"保存",
	u"更新",
};

STR16 pRenderSectorInformationText[] =
{
	u"区块:%s", //0 //L"Tileset:  %s",
	u"版本信息: 总结: 1.%02d, 地图:%1.2f/%02d", //L"Version Info:  Summary:  1.%02d,  Map:  %1.2f / %02d",
	u"物品总数:%d", //L"Number of items:  %d", 
	u"光照数量:%d", //L"Number of lights:  %d",
	u"降落点数量:%d", //L"Number of entry points:  %d",
	
	u"N",
	u"E",
	u"S",
	u"W",
	u"C",
	u"I", //10
	
	u"房间数量:%d", //L"Number of rooms:  %d",
	u"地图总人口:%d", //L"Total map population:  %d",
	u"敌人数量:%d", //L"Enemies:  %d",
	u"督查:%d", //L"Admins:  %d",
	
	u"(%d自定义，%d来自档案 -- %d有优先存在权)", //L"(%d detailed, %d profile -- %d have priority existance)",
	u"军队:%d", //L"Troops:  %d",
	
	u"(%d自定义，%d来自档案 -- %d有优先存在权)", //L"(%d detailed, %d profile -- %d have priority existance)",
	u"精英:%d",
	
	u"(%d自定义，%d来自档案 -- %d有优先存在权)", //L"(%d detailed, %d profile -- %d have priority existance)",
	u"中立:%d",  //20 //L"Civilians:  %d",
	
	u"(%d自定义，%d来自档案 -- %d有优先存在权)", //L"(%d detailed, %d profile -- %d have priority existance)",
	
	u"人类:%d", //L"Humans:  %d",
	u"奶牛:%d", //L"Cows:  %d",
	u"血猫:%d", //L"Bloodcats:  %d",
	
	u"生物:%d", //L"Creatures:  %d",
	
	u"怪物:%d", //L"Monsters:  %d",
	u"血猫:%d", //L"Bloodcats:  %d",
	
	u"锁和/或陷阱的数量:%d", //L"Number of locked and/or trapped doors:  %d",
	u"锁:%d", //L"Locked:  %d",
	u"陷阱:%d", //30 //L"Trapped:  %d",
	u"锁或陷阱:%d", //L"Locked & Trapped:  %d",
	
	u"有任务的市民:%d", //L"Civilians with schedules:  %d",
	
	u"网格目的地安排超过了4个。", //L"Too many exit grid destinations (more than 4)...",
	u"离开网格：%d（%d是长距离目的地）。", //L"ExitGrids:  %d (%d with a long distance destination)",
	u"离开网格：没有。", //L"ExitGrids:  none",
	u"离开网格：1 从%d离开网格。", //L"ExitGrids:  1 destination using %d exitgrids",
	u"离开网格：2 -- 1) Qty: %d, 2) Qty: %d。", //L"ExitGrids:  2 -- 1) Qty: %d, 2) Qty: %d",
	u"离开网格：3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d。", //L"ExitGrids:  3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d",
	u"离开网格：3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d, 4) Qty: %d。", //L"ExitGrids:  3 -- 1) Qty: %d, 2) Qty: %d, 3) Qty: %d, 4) Qty: %d",
	u"敌军相对属性：%d糟糕，%d不良，%d一般，%d良好，%d优秀（总计%+d）。", //40 //L"Enemy Relative Attributes:  %d bad, %d poor, %d norm, %d good, %d great (%+d Overall)",
	u"敌军相对装备：%d糟糕，%d不良，%d一般，%d良好，%d优秀（总计%+d）。", //L"Enemy Relative Equipment:  %d bad, %d poor, %d norm, %d good, %d great (%+d Overall)",
	u"%d设置了路标，但是没有分配任何巡逻任务。", //L"%d placements have patrol orders without any waypoints defined.",
	u"%d设置了路标，但是没有分配任何巡逻任务。", //L"%d placements have waypoints, but without any patrol orders.",
	u"%d网格的房间数存在疑问，请核定。", //L"%d gridnos have questionable room numbers.  Please validate.",

};

STR16 pRenderItemDetailsText[] =
{
	u"R",  //0
	u"S",
	u"敌兵", //L"Enemy",
	
	u"太多物品无法完全完全显示。", //L"TOO MANY ITEMS TO DISPLAY!",
	
	u"惊慌1", //L"Panic1",
	u"惊慌2", //L"Panic2",
	u"惊慌3", //L"Panic3",
	u"正常1", //L"Norm1",
	u"正常2", //L"Norm2",
	u"正常3", //L"Norm3",
	u"正常4", //10 //L"Norm1",
	u"压力行为", //L"Pressure Actions",
	
	u"太多物品无法完全完全显示。", //L"TOO MANY ITEMS TO DISPLAY!",
	
	u"优先敌兵掉落物品", //L"PRIORITY ENEMY DROPPED ITEMS",
	u"无", //L"None",
	
	u"太多物品无法完全完全显示。", //L"TOO MANY ITEMS TO DISPLAY!",
	u"普通敌兵掉落物品", //L"NORMAL ENEMY DROPPED ITEMS",
	u"太多物品无法完全完全显示。", //L"TOO MANY ITEMS TO DISPLAY!",
	u"无", //L"None",
	u"太多物品无法完全完全显示。", //L"TOO MANY ITEMS TO DISPLAY!",
	u"错误：无法读取物品，未知原因。", //20 //L"ERROR:  Can't load the items for this map.  Reason unknown.",
};

STR16 pRenderSummaryWindowText[] =
{
	u"战役编辑器--%s版本1.%02d", //0 //L"CAMPAIGN EDITOR -- %s Version 1.%02d",
	u"（未读取地图）", //L"(NO MAP LOADED).",
	u"你现在有%d个过期地图", //L"You currently have %d outdated maps.",
	u"需要更新的地图越多，需要的时间也越多。", //L"The more maps that need to be updated, the longer it takes.  It'll take ",
	u"比如一个P200MMX需要大概4分钟时间处理100个地图，", //L"approximately 4 minutes on a P200MMX to analyse 100 maps, so",
	u"所以所需时间根据电脑硬件条件而定。", //L"depending on your computer, it may vary.",
	u"你确定要重新处理全部地图的信息吗（是/否）？", //L"Do you wish to regenerate info for ALL these maps at this time (y/n)?",
	
	u"目前没有选择分区。", //L"There is no sector currently selected.",
	
	u"输入了一个不符合编辑器规范的临时文件。", //L"Entering a temp file name that doesn't follow campaign editor conventions...",
	
	u"在进入编辑器之前，你必须读取已有地图或者", //L"You need to either load an existing map or create a new map before being",
	u"创建新地图，否则无法退出（ESC或Alt+X）。", //10 //L"able to enter the editor, or you can quit (ESC or Alt+x).",

	u"，地面", //L", ground level",		
	u"，地下1层", //L", underground level 1",
	u"，地下2层", //L", underground level 1",
	u"，地下3层", //L", underground level 1",
	u"，额外G层", //L", alternate G level",
	u"，额外B1层", //L", alternate G level",
	u"，额外B2层", //L", alternate B2 level",
	u"，额外B3层", //L", alternate B2 level",
	
	u"物品细节--选区%s", //L"ITEM DETAILS -- sector %s",
	u"%s选区总结信息：", //20 //L"Summary Information for sector %s:",
	
	u"%s选区总结信息", //L"Summary Information for sector %s",
	u"不存在。", //L"does not exist.",
	
	u"%s选区总结信息", //L"Summary Information for sector %s",
	u"不存在。", //L"does not exist.",
	
	u"没有%s选区的可显示信息。", //L"No information exists for sector %s.",
	
	u"没有%s选区的可显示信息。", //L"No information exists for sector %s.",
	
	u"文件:%s", //L"FILE:  %s",
	
	u"文件:%s", //L"FILE:  %s",
	
	u"覆盖只读文件", //L"Override READONLY",
	u"覆盖文件", //30 //L"Overwrite File",
	
	u"你现在没有总结文件，创建一个总结文件，", //L"You currently have no summary data.  By creating one, you will be able to keep track",
	u"你就可以记录你编辑和保存地图的信息。", //L"of information pertaining to all of the sectors you edit and save.  The creation process",
	u"这个过程将分析你在\\MAPS文件夹下的所有文件并建立一个新的。", //L"will analyse all maps in your \\MAPS directory, and generate a new one.  This could",
	u"根据有效地图数量你可能需要几分钟的时间。", //L"take a few minutes depending on how many valid maps you have.  Valid maps are",
	u"以合适的约定模式入a1.dat - p16.dat命名的文件为有效文件。", //L"maps following the proper naming convention from a1.dat - p16.dat.  Underground maps",
	u"地底模式地图以在dat前加_b1 - _b3命名（例如a9_b1.dat）。", //L"are signified by appending _b1 to _b3 before the .dat (ex:  a9_b1.dat). ",
	
	u"你确定（是/否）。", //L"Do you wish to do this now (y/n)?",
	
	u"没有总结信息，拒绝创建。", //L"No summary info.  Creation denied.",
	
	u"网格", //L"Grid",
	u"已编辑", //40 //L"Progress", 
	u"使用别的地图", //L"Use Alternate Maps",
	
	u"总结", //L"Summary",
	u"物品", //L"Items",
};

STR16 pUpdateSectorSummaryText[] =
{
	u"分析地图：%s...", //L"Analyzing map:  %s...",
};

STR16 pSummaryLoadMapCallbackText[] =
{
	u"读取地图：%s", //L"Loading map:  %s",
};

STR16 pReportErrorText[] =
{
	u"跳过更新%s，可能由于区块冲突。", //L"Skipping update for %s.  Probably due to tileset conflicts...",
};

STR16 pRegenerateSummaryInfoForAllOutdatedMapsText[] =
{
	u"生成地图信息", //L"Generating map information",
};

STR16 pSummaryUpdateCallbackText[] =
{
	u"生成地图总结", //L"Generating map summary",
};

STR16 pApologizeOverrideAndForceUpdateEverythingText[] =
{
	u"重大版本更新", //L"MAJOR VERSION UPDATE",
	u"%d个地图需要重大版本更新。", //L"There are %d maps requiring a major version update.",
	u"更新所有过期地图", //L"Updating all outdated maps",
};

//selectwin.cpp
STR16 pDisplaySelectionWindowGraphicalInformationText[] =
{
	u"%S[%d]来自默认区块%s(%d，%S)", //L"%S[%d] from default tileset %s (%d, %S)",
	u"文件：%S，副版本：%d(%d，%S)", //L"File: %S, subindex: %d (%d, %S)",
	u"当前分区： %s", //L"Tileset:  %s",
};
STR16 pDisplaySelectionWindowButtonText[] =
{
	u"确认选择 (|E|n|t|e|r)",
	u"取消选择 (|E|s|c)\n清除选择 (|S|p|a|c|e)",
	u"窗口上卷 (|U|p)",
	u"窗口下卷 (|D|o|w|n)",
};

//Cursor Modes.cpp
STR16 wszSelType[6] = {
 u"小", //L"Small",
 u"中", //L"Medium",
 u"大", //L"Large",
 u"超大", //L"XLarge", 
 u"宽:xx", //L"Width: xx", 
 u"区域" //L"Area"
 };

//---

CHAR16  gszAimPages[ 6 ][ 20 ] =
{
	u"页 1/2", //0
	u"页 2/2",
	
	u"页 1/3",
	u"页 2/3",
	u"页 3/3",
	
	u"页 1/1", //5
};

// by Jazz:
CHAR16 zGrod[][500] =
{
	u"机器人", //0    // Robot
};

STR16 pCreditsJA2113[] =
{
	u"@T,{;JA2 v1.13 制作团队",
	u"@T,C144,R134,{;代码",
	u"@T,C144,R134,{;图像和音效",
	u"@};(其他MOD作者！)",
	u"@T,C144,R134,{;物品",
	u"@T,C144,R134,{;其他参与者",
	u"@};(所有其他参与制作和反馈论坛成员！)",
};

CHAR16 ItemNames[MAXITEMS][80] =
{
	u"",
};


CHAR16 ShortItemNames[MAXITEMS][80] =
{
	u"",
};

// Different weapon calibres
// CAWS is Close Assault Weapon System and should probably be left as it is
// NATO is the North Atlantic Treaty Organization
// WP is Warsaw Pact
// cal is an abbreviation for calibre
CHAR16 AmmoCaliber[MAXITEMS][20];// =
//{
//	L"0",
//	L".38 cal",
//	L"9mm",
//	L".45 cal",
//	L".357 cal",
//	L"12 gauge",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm NATO",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monster",
//	L"Rocket",
//	L"", // dart
//	L"", // flame
//	L".50 cal", // barrett
//	L"9mm Hvy", // Val silent
//};

// This BobbyRayAmmoCaliber is virtually the same as AmmoCaliber however the bobby version doesnt have as much room for the words.
// 
// Different weapon calibres
// CAWS is Close Assault Weapon System and should probably be left as it is
// NATO is the North Atlantic Treaty Organization
// WP is Warsaw Pact
// cal is an abbreviation for calibre
CHAR16 BobbyRayAmmoCaliber[MAXITEMS][20] ;//=
//{
//	L"0",
//	L".38 cal",
//	L"9mm",
//	L".45 cal",
//	L".357 cal",
//	L"12 gauge",
//	L"CAWS",
//	L"5.45mm",
//	L"5.56mm",
//	L"7.62mm N.",
//	L"7.62mm WP",
//	L"4.7mm",
//	L"5.7mm",
//	L"Monster",
//	L"Rocket",
//	L"dart", // dart
//	L"", // flamethrower
//	L".50 cal", // barrett
//	L"9mm Hvy", // Val silent
//};


CHAR16 WeaponType[MAXITEMS][30] =
{
	u"其他",
	u"手枪",
	u"自动手枪",
	u"冲锋枪",
	u"步枪",
	u"狙击步枪",
	u"突击步枪",
	u"轻机枪",
	u"霰弹枪",
};

CHAR16 TeamTurnString[][STRING_LENGTH] =
{
	u"玩家回合",
	u"敌军回合",
	u"异形回合",
	u"民兵回合",
	u"平民回合",
	u"玩家部署",
	u"#1 客户端",
	u"#2 客户端",
	u"#3 客户端",
	u"#4 客户端",

};

CHAR16 Message[][STRING_LENGTH] =
{
	u"",

	// In the following 8 strings, the %s is the merc's name, and the %d (if any) is a number.

	u"%s被射中了头部，并且失去了1点智慧！",
	u"%s被射中了肩部，并且失去了1点灵巧！",
	u"%s被射中了胸膛，并且失去了1点力量！",
	u"%s被射中了腿部，并且失去了1点敏捷！",
	u"%s被射中了头部，并且失去了%d点智慧！",
	u"%s被射中了肩部，并且失去了%d点灵巧！",
	u"%s被射中了胸膛，并且失去了%d点力量！",
	u"%s被射中了腿部，并且失去了%d点敏捷！",
	u"中断！",

	// The first %s is a merc's name, the second is a string from pNoiseVolStr,
	// the third is a string from pNoiseTypeStr, and the last is a string from pDirectionStr

	u"", //OBSOLETE
	u"你的援军到达了！",

	// In the following four lines, all %s's are merc names

	u"%s装填弹药。",
	u"%s没有足够的行动点数。",
	u"%s正在进行包扎。(按任意键取消)",
	u"%s和%s正在进行包扎。(按任意键取消)",
	// the following 17 strings are used to create lists of gun advantages and disadvantages
	// (separated by commas)
	u"耐用",
	u"不耐用",
	u"容易修复",
	u"不易修复",
	u"杀伤力高",
	u"杀伤力低",
	u"射击快",
	u"射击慢",
	u"射程远",
	u"射程近",
	u"轻盈",
	u"笨重",
	u"小巧",
	u"高速连发",
	u"无法连发",
	u"大容量弹夹",
	u"小容量弹夹",

	// In the following two lines, all %s's are merc names

	u"%s的伪装失效了。",
	u"%s的伪装被洗掉了。",

	// The first %s is a merc name and the second %s is an item name

	u"副手武器没有弹药了！",//	L"Second weapon is out of ammo!",
	u"%s偷到了%s。",		//	L"%s has stolen the %s.",

	// The %s is a merc name

	u"%s的武器不能扫射。",	//	L"%s's weapon can't burst fire.",

	u"你已经装上了该附件。",//	L"You've already got one of those attached.",
	u"组合物品？",			//	L"Merge items?",

	// Both %s's are item names

	u"你不能把%s和%s组合在一起。",

	u"无",
	u"退出子弹",
	u"附件",
	
	//You cannot use "item(s)" and your "other item" at the same time.
	//Ex:  You cannot use sun goggles and you gas mask at the same time.
	u"你不能同时使用%s和%s。",

	u"请把光标选中的物品放到另一物品的任意附件格中，这样就可能合成新物品。",
	u"请把光标选中的物品放到另一物品的任意附件格中，这样就可能合成新物品。(但是这一次，该物品不相容。)",
	u"该分区的敌军尚未被肃清",
	u"你还得给%s%s",
	u"%s被射中了头部。",
	u"放弃战斗？",
	u"这个组合是永久性的。你确认要这样做吗?",
	u"%s感觉精力充沛!",
	u"%s踩到了大理石珠子，滑倒了!",
	u"%s没能从敌人手里抢到%s!",
	u"%s修复了%s。",
	u"中断: ",
	u"投降？",
	u"此人拒绝你的包扎。",
	u"这不可能！",
	u"要搭乘Skyrider的直升飞机, 你得先把佣兵分配到交通工具/直升飞机。",
	u"%s的时间只够给一支枪装填弹药",
	u"血猫的回合",
	u"全自动",
	u"无全自动",
	u"精确",
	u"不精确",
	u"无半自动",
	u"敌人已经没有装备可偷了！",
	u"敌人手中没有装备！",

	u"%s 的沙漠迷彩油已经耗竭失效了。",
	u"%s 的沙漠迷彩油已经冲刷失效了。",
	
	u"%s 的丛林迷彩油已经耗竭失效了。",
	u"%s 的丛林迷彩油已经冲刷失效了。",
	
	u"%s 的城市迷彩油已经耗竭失效了。",
	u"%s 的城市迷彩油已经冲刷失效了。",
	
	u"%s 的雪地迷彩油已经耗竭失效了。",
	u"%s 的雪地迷彩油已经冲刷失效了。",

	u"你不能把%s添加到这个附件槽。",
	u"%s不能被添加到任何附件槽。",
	u"这个口袋装不下了", //L"There's not enough space for this pocket.",

	u"%s竭尽可能地修理了%s。",
	u"%s竭尽可能地修理了%s的%s。",
};

// the country and its noun in the game
CHAR16 pCountryNames[][MAX_TOWN_NAME_LENGHT] =
{
#ifdef JA2UB
	u"Tracona",
	u"Traconian",
#else
	u"Arulco",
	u"Arulcan",
#endif
};

// the names of the towns in the game
CHAR16 pTownNames[MAX_TOWNS][MAX_TOWN_NAME_LENGHT] =
{
	u"",
	u"Omerta",
	u"Drassen",
	u"Alma",
	u"Grumm",
	u"Tixa",
	u"Cambria",
	u"San Mona",
	u"Estoni",
	u"Orta",
	u"Balime",
	u"Meduna",
	u"Chitzena",
};

// the types of time compression. For example: is the timer paused? at normal speed, 5 minutes per second, etc.
// min is an abbreviation for minutes

STR16 sTimeStrings[] =
{
	u"暂停",
	u"普通",
	u"5分钟",
	u"30分钟",
	u"60分钟",
	u"6小时",
};


// Assignment Strings: what assignment does the merc  have right now? For example, are they on a squad, training, 
// administering medical aid (doctor) or training a town. All are abbreviated. 8 letters is the longest it can be.

STR16 pAssignmentStrings[] =
{
	u"第1小队",
	u"第2小队",
	u"第3小队",
	u"第4小队",
	u"第5小队",
	u"第6小队",
	u"第7小队",
	u"第8小队",
	u"第9小队",
	u"第10小队",
	u"第11小队",
	u"第12小队",
	u"第13小队",
	u"第14小队",
	u"第15小队",
	u"第16小队",
	u"第17小队",
	u"第18小队",
	u"第19小队",
	u"第20小队",
	u"编队",// on active duty
	u"医生",// administering medical aid
	u"病人", // getting medical aid
	u"交通工具", // in a vehicle
	u"在途中",// in transit - abbreviated form
	u"修理", // repairing
	u"无线电扫描",	// scanning for nearby patrols
	u"锻炼", // training themselves
	u"民兵", // training a town to revolt
	u"游击队", //L"M.Militia", //training moving militia units //ham3.6
	u"教练", // training a teammate
	u"学员", // being trained by someone else
	u"Get Item",	// get items	// TODO.Translate
	u"兼职", // L"Staff", // operating a strategic facility //ham3.6
	u"用餐",		// eating at a facility (cantina etc.)
	u"休息", //L"Rest",// Resting at a facility //ham3.6
	u"审讯", // L"Prison",
	u"死亡", // dead
	u"虚脱", // abbreviation for incapacitated
	u"战俘", // Prisoner of war - captured
	u"伤员", // patient in a hospital
	u"空车",	// Vehicle is empty
	u"告发",	// facility: undercover prisoner (snitch)
	u"造谣",	// facility: spread propaganda
	u"造谣",	// facility: spread propaganda (globally)
	u"谣言",	// facility: gather information
	u"造谣",	// spread propaganda
	u"谣言",	// gather information
	u"Command",	// militia movement orders
	u"Diagnose", // disease diagnosis	//TODO.Translate
	u"Treat D.", // treat disease among the population
};


STR16 pMilitiaString[] =
{
	u"民兵", // the title of the militia box
	u"未分配的民兵", //the number of unassigned militia troops
	u"本地区有敌军存在，你无法重新分配民兵！",
	u"一些民兵未分派到防区，要不要将它们遣散？", // L"Some militia were not assigned to a sector. Would you like to disband them?", // HEADROCK HAM 3.6
};


STR16 pMilitiaButtonString[] =
{
	u"自动", // auto place the militia troops for the player
	u"完成", // done placing militia troops
	u"遣散", // HEADROCK HAM 3.6: Disband militia
	u"全部重新分配", // move all milita troops to unassigned pool
};

STR16 pConditionStrings[] =
{
	u"极好", //the state of a soldier .. excellent health
	u"良好", // good health
	u"普通", // fair health
	u"受伤", // wounded health
	u"疲劳", // tired
	u"失血", // bleeding to death
	u"昏迷", // knocked out
	u"垂死", // near death
	u"死亡", // dead
};

STR16 pEpcMenuStrings[] =
{
	u"编队", // set merc on active duty
	u"病人",// set as a patient to receive medical aid
	u"交通工具", // tell merc to enter vehicle
	u"无护送", // let the escorted character go off on their own
	u"取消", // close this menu
};


// look at pAssignmentString above for comments

STR16 pPersonnelAssignmentStrings[] =
{
	u"第1小队",
	u"第2小队",
	u"第3小队",
	u"第4小队",
	u"第5小队",
	u"第6小队",
	u"第7小队",
	u"第8小队",
	u"第9小队",
	u"第10小队",
	u"第11小队",
	u"第12小队",
	u"第13小队",
	u"第14小队",
	u"第15小队",
	u"第16小队",
	u"第17小队",
	u"第18小队",
	u"第19小队",
	u"第20小队",
	u"编队",
	u"医生",
	u"病人",
	u"交通工具",
	u"在途中",
	u"修理",
	u"无线电扫描",	// radio scan
	u"锻炼",
	u"训练民兵",
	u"训练游击队",
	u"教练",
	u"学员",
	u"Get Item",	// get items	// TODO.Translate
	u"兼职",
	u"用餐",		// eating at a facility (cantina etc.)
	u"休养",
	u"审讯", // L"Interrogate prisoners",
	u"休息",
	u"虚脱",
	u"战俘",
	u"医院",
	u"空车",	// Vehicle is empty
	u"秘密告发",	// facility: undercover prisoner (snitch)
	u"派发传单",	// facility: spread propaganda
	u"派发传单",	// facility: spread propaganda (globally)
	u"搜集谣言",			// facility: gather rumours	
	u"派发传单",	// spread propaganda
	u"搜集谣言",			// gather information
	u"Commanding Militia",	// militia movement orders	// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// refer to above for comments

STR16 pLongAssignmentStrings[] =
{
	u"第1小队",
	u"第2小队",
	u"第3小队",
	u"第4小队",
	u"第5小队",
	u"第6小队",
	u"第7小队",
	u"第8小队",
	u"第9小队",
	u"第10小队",
	u"第11小队",
	u"第12小队",
	u"第13小队",
	u"第14小队",
	u"第15小队",
	u"第16小队",
	u"第17小队",
	u"第18小队",
	u"第19小队",
	u"第20小队",
	u"编队",
	u"医生",
	u"病人",
	u"交通工具",
	u"在途中",
	u"修理",
	u"无线电扫描",	// radio scan
	u"练习",
	u"训练民兵",
	u"训练游击队", //L"Train Mobiles",
	u"训练队友",
	u"学员",
	u"Get Item",	// get items	// TODO.Translate
	u"兼职",  //L"Staff Facility",
	u"休养",  //L"Rest at Facility",
	u"审讯俘虏", // L"Interrogate prisoners",
	u"死亡",
	u"虚脱",
	u"战俘",
	u"医院",// patient in a hospital
	u"空车", // Vehicle is empty
	u"秘密告发",	// facility: undercover prisoner (snitch)
	u"派发传单",	// facility: spread propaganda
	u"派发传单",	// facility: spread propaganda (globally)
	u"搜集谣言",			// facility: gather rumours	
	u"派发传单",	// spread propaganda
	u"搜集谣言",			// gather information
	u"Commanding Militia",	// militia movement orders	// TODO.Translate
	u"Diagnose", // disease diagnosis
	u"Treat Population disease", // treat disease among the population
};


// the contract options

STR16 pContractStrings[] =
{
	u"合同选项: ",
	u"", // a blank line, required
	u"雇佣一日",// offer merc a one day contract extension
	u"雇佣一周", // 1 week
	u"雇佣两周", // 2 week
	u"解雇",// end merc's contract
	u"取消", // stop showing this menu
};

STR16 pPOWStrings[] =
{
	u"囚禁",  //an acronym for Prisoner of War
	u" ?? ",
};

STR16 pLongAttributeStrings[] =
{
	u"力量",
	u"灵巧",
	u"敏捷",
	u"智慧",
	u"枪法",
	u"医疗",
	u"机械",
	u"领导",
	u"爆破",
	u"级别",
};

STR16 pInvPanelTitleStrings[] =
{
	u"护甲", // the armor rating of the merc
	u"负重", // the weight the merc is carrying
	u"伪装", // the merc's camouflage rating
	u"伪装",
	u"防护",
};

STR16 pShortAttributeStrings[] =
{
	u"敏捷", // the abbreviated version of : agility
	u"灵巧", // dexterity
	u"力量", // strength
	u"领导", // leadership
	u"智慧", // wisdom
	u"级别", // experience level
	u"枪法", // marksmanship skill
	u"机械", // mechanical skill
	u"爆破", // explosive skill
	u"医疗", // medical skill
};


STR16 pUpperLeftMapScreenStrings[] =
{
	u"任务", // the mercs current assignment
	u"合同",// the contract info about the merc
	u"生命", // the health level of the current merc
	u"士气", // the morale of the current merc
	u"状态",	// the condition of the current vehicle
	u"油量",	// the fuel level of the current vehicle
};

STR16 pTrainingStrings[] =
{
	u"锻炼", // tell merc to train self
  u"民兵",// tell merc to train town
	u"教练", // tell merc to act as trainer
	u"学员", // tell merc to be train by other
};

STR16 pGuardMenuStrings[] =
{
	u"防备模式: ", // the allowable rate of fire for a merc who is guarding
	u" 主动射击", // the merc can be aggressive in their choice of fire rates
	u" 节约弹药", // conserve ammo
	u" 自卫射击", // fire only when the merc needs to
	u"其他选择: ", // other options available to merc
	u" 允许撤退", // merc can retreat
	u" 自动隐蔽",  // merc is allowed to seek cover
	u" 自动掩护", // merc can assist teammates
	u"完成", // done with this menu
	u"取消", // cancel this menu
};

// This string has the same comments as above, however the * denotes the option has been selected by the player

STR16 pOtherGuardMenuStrings[] =
{
	u"防备模式：",
	u" *主动射击*",
	u" *节约弹药*",
	u" *自卫射击*",
	u"其他选择: ",
	u" *允许撤退*",
	u" *自动隐蔽*",
	u" *自动掩护*",
	u"完成",
	u"取消",
};

STR16 pAssignMenuStrings[] =
{
	u"编队",
	u"医生",
	u"Disease", // merc is a doctor doing diagnosis TODO.Translate
	u"病人",
	u"交通工具",	
	u"修理",
	u"无线电扫描", // Flugente: the merc is scanning for patrols in neighbouring sectors
	u"告发", // anv: snitch actions
	u"训练",
	u"Get Item",	// get items	// TODO.Translate
	u"设施", // L"Facility", // the merc is using/staffing a facility //ham3.6
	u"取消",
};

//lal
STR16 pMilitiaControlMenuStrings[] =
{
	u"自动进攻", // set militia to aggresive
	u"原地坚守", // set militia to stationary
	u"撤退", // retreat militia
	u"向我靠拢", 
	u"卧倒", 
	u"蹲下",	// L"Crouch",
	u"隐蔽",
	u"全体: 自动进攻",
	u"全体: 原地坚守",
	u"全体: 撤退",
	u"全体: 向我靠拢",
	u"全体: 分散",
	u"全体: 卧倒",
	u"全体: 蹲下",	// L"All: Crouch",
	u"全体: 隐蔽",
	//L"All: Find items",
	u"取消", // cancel this menu
};

//Flugente
STR16 pTraitSkillsMenuStrings[] =
{
	// radio operator
	u"火炮攻击", //L"Artillery Strike",
	u"通讯干扰", //L"Jam communications",
	u"扫描频率", //L"Scan frequencies",
	u"监听", //L"Eavesdrop",
	u"呼叫支援", //L"Call reinforcements",
	u"关闭接收器", //L"Switch off radio set",

	// various
	u"侦查员",
};

//Flugente: short description of the above skills for the skill selection menu
STR16 pTraitSkillsMenuDescStrings[] =
{
	// radio operator
	u"命令某分区发动火炮攻击。", //L"Order an artillery strike from sector...",
	u"所有通讯频率加入空白噪音，阻断正常通讯。", //L"Fill all radio frequencies with white noise, making communications impossible.",
	u"查找干扰信号源。", //L"Scan for jamming signals.",
	u"使用无线电设备持续监听敌军动向。", //L"Use your radio equipment to continously listen for enemy movement",
	u"从邻区呼叫支援。", //L"Call in reinforcements from neighbouring sectors.",
	u"关闭无线电设备以节约电池。", //L"Turn off radio set to save batteries.",

	// various
	u"侦查一个区域，友军狙击手在瞄准你所观察到的目标时会增加命中率值。",
};

STR16 pTraitSkillsDenialStrings[] =
{
	u"需要:\n", //L"Requires:\n",
	u" - %d AP\n",
	u" - %s\n",
	u" - %s或更高\n", //L" - %s or higher\n",
	u" - %s或更高，或\n", //L" - %s or higher or\n",
	u" - %d分钟后就绪\n", //L" - %d minutes to be ready\n",
	u" - 临区的迫击炮位置\n", //L" - mortar positions in neighbouring sectors\n",
	u" - %s|或%s|和%s或%s或更高\n" //L" - %s |o|r %s |a|n|d %s or %s or higher\n"
	u" - 恶魔的财产", //L" - posession by a demon"
};

STR16 pSkillMenuStrings[] =	// TODO.Translate
{
	u"Militia",
	u"Other Squads",
	u"Cancel",
	u"%d Militia",

	u"All Militia",
};

STR16 pSnitchMenuStrings[] =
{
	// snitch
	u"团队情报员",
	u"城镇任务",	
	u"取消",
};

STR16 pSnitchMenuDescStrings[] =
{
	// snitch
	u"和队友讨论告发行为。",
	u"从该分区获取任务。",
	u"取消",
};

STR16 pSnitchToggleMenuStrings[] =
{
	// toggle snitching
	u"报告队伍怨言",
	u"不报告",
	u"阻止失常行为",
	u"忽略失常行为",
	u"取消",
};

STR16 pSnitchToggleMenuDescStrings[] =
{
	u"向指挥员报道从其他队员口中听到的怨言。",
	u"什么都不报道。",
	u"试图阻止队员浪费时间或小偷小摸。",
	u"不关心别的佣兵在做什么。",
	u"取消",
};

STR16 pSnitchSectorMenuStrings[] =
{
	// sector assignments
	u"派发传单",
	u"搜集谣言",
	u"取消",
};

STR16 pSnitchSectorMenuDescStrings[] =
{
	u"赞赏佣兵的行动，增加城镇忠诚度并避免糟糕的新闻。 ",
	u"留心关于敌军动向的谣言。",
	u"",
};

STR16 pPrisonerMenuStrings[] =	// TODO.Translate
{
	u"Interrogate admins",
	u"Interrogate troops",
	u"Interrogate elites",
	u"Interrogate officers",
	u"Interrogate generals",
	u"Cancel",
};

STR16 pPrisonerMenuDescStrings[] =
{
	u"Administrators are easy to process, but give only poor results",
	u"Regular troops are common an don't give you high rewards.",
	u"If elite troops defect to you, they can become veteran militia.",
	u"Interrogating enemy officers can lead you to find enemy generals.",
	u"Generals cannot join your militia, but lead to high ransoms.",
	u"Cancel",
};

STR16 pSnitchPrisonExposedStrings[] =
{
	u"%s告发者的身份暴露，但是及时注意到并成功逃脱。",
	u"%s告发者的身份暴露，但是稳定了场面并成功逃脱。",
	u"%s告发者的身份暴露，但是逃过了刺杀。",
	u"%s告发者的身份暴露，但是狱警阻止了暴力事件的发生。",

	u"%s告发者的身份暴露，几乎被其他犯人淹死，最后被狱警救下。",
	u"%s告发者的身份暴露，几乎被其他犯人打死，最后被狱警救下。",
	u"%s告发者的身份暴露，几乎被刺死，最后被狱警救下。",
	u"%s告发者的身份暴露，几乎被勒死，最后被狱警救下。",

	u"%s告发者的身份暴露，被其他犯人按在马桶内淹死。",
	u"%s告发者的身份暴露，被其他犯人打死。",
	u"%s告发者的身份暴露，被其他犯人用刀刺死。",
	u"%s告发者的身份暴露，被其他犯人勒死。",
};

STR16 pSnitchGatheringRumoursResultStrings[] =
{
	u"%s听到了在%d分区有敌军活动的谣言。",

};


STR16 pRemoveMercStrings[] =
{
	u"移除佣兵", // remove dead merc from current team
	u"取消"
};

STR16 pAttributeMenuStrings[] =
{
	u"生命",	//"Health",
	u"敏捷",	//"Agility",
	u"灵巧",	//"Dexterity",
	u"力量",	//"Strength",
	u"领导",	//"Leadership",
	u"枪法",	//"Marksmanship",
	u"机械",	//"Mechanical",
	u"爆破",	//"Explosives",
	u"医疗",	//"Medical",
	u"取消",	//"Cancel",
};

STR16 pTrainingMenuStrings[] =
{
	u"锻炼", // train yourself
	u"民兵", // train the town
	u"游击队", // L"Mobile Militia", //ham3.6
	u"教练", // train your teammates
	u"学员", // be trained by an instructor
	u"取消", // cancel this menu
};


STR16 pSquadMenuStrings[] =
{
	u"第1小队",
	u"第2小队",
	u"第3小队",
	u"第4小队",
	u"第5小队",
	u"第6小队",
	u"第7小队",
	u"第8小队",
	u"第9小队",
	u"第10小队",
	u"第11小队",
	u"第12小队",
	u"第13小队",
	u"第14小队",
	u"第15小队",
	u"第16小队",
	u"第17小队",
	u"第18小队",
	u"第19小队",
	u"第20小队",
	u"取消",
};

STR16 pPersonnelTitle[] =
{
	u"佣兵", // the title for the personnel screen/program application
};

STR16 pPersonnelScreenStrings[] =
{
	u"生命: ", // health of merc
	u"敏捷: ",
	u"灵巧: ",
	u"力量: ",
	u"领导: ",
	u"智慧: ",
	u"级别: ", // experience level
	u"枪法: ",
	u"机械: ",
	u"爆破: ",
	u"医疗: ",
	u"医疗保证金: ", // amount of medical deposit put down on the merc
	u"合同剩余时间: ", // cost of current contract
	u"杀敌数: ", // number of kills by merc
	u"助攻数: ",// number of assists on kills by merc
	u"日薪: ", // daily cost of merc
	u"总花费: ",// total cost of merc
	u"当前薪金: ",
	u"总日数: ",// total service rendered by merc
	u"欠付佣金: ",// amount left on MERC merc to be paid
	u"命中率: ",// percentage of shots that hit target
	u"战斗次数: ", // number of battles fought
	u"受伤次数: ", // number of times merc has been wounded
	u"技能: ",
	u"没有技能",
	u"成就:", // added by SANDRO
};

// SANDRO - helptexts for merc records
STR16 pPersonnelRecordsHelpTexts[] =
{
	u"精兵: %d\n",
	u"杂兵: %d\n",
	u"头目: %d\n",
	u"刁民: %d\n",
	u"动物: %d\n",
	u"坦克: %d\n",
	u"其他: %d\n",

	u"帮助佣兵: %d\n",
	u"帮助民兵: %d\n",
	u"帮助其他: %d\n",

	u"枪弹射击: %d\n",
	u"火箭发射: %d\n",
	u"榴弹投掷: %d\n",
	u"飞刀投掷: %d\n",
	u"白刃砍杀: %d\n",
	u"徒手攻击: %d\n",
	u"有效攻击总数: %d\n",

	u"工具撬锁: %d\n",
	u"暴力开锁: %d\n",
	u"排除陷阱: %d\n",
	u"拆除炸弹: %d\n",
	u"修理物品: %d\n",
	u"合成物品: %d\n",
	u"偷窃物品: %d\n",
	u"训练民兵: %d\n",
	u"战地急救: %d\n",
	u"外科手术: %d\n",
	u"遇见人物: %d\n",
	u"探索区域: %d\n",
	u"避免伏击: %d\n",
	u"游戏任务: %d\n",

	u"参加战斗: %d\n",
	u"自动战斗: %d\n",
	u"撤退战斗: %d\n",
	u"偷袭次数: %d\n",
	u"参加过最多有: %d 名敌军的战斗\n",

	u"中枪: %d\n",
	u"被砍: %d\n",
	u"被揍: %d\n",
	u"被炸: %d\n",
	u"设施伤害: %d\n",
	u"经历手术: %d\n",
	u"设施事故: %d\n",

	u"性格:",
	u"弱点:",

	u"态度:",	// WANNE: For old traits display instead of "Character:"!

	u"僵尸: %d\n", // Zombies: %d\n

	u"背景：",
	u"性格：",
};


//These string correspond to enums used in by the SkillTrait enums in SoldierProfileType.h
STR16 gzMercSkillText[] = 
{
	// SANDRO - tweaked this
	u"没有技能",
	u"开锁",
	u"格斗",		//JA25: modified
	u"电子",
	u"夜战",			//JA25: modified
	u"投掷",
	u"教学",
	u"重武器",
	u"自动武器",
	u"潜行",
	u"双持",
	u"偷窃",
	u"武术",
	u"刀技",
	u"狙击手",
	u"伪装",					//JA25: modified
	u"专家",
};
//////////////////////////////////////////////////////////
// SANDRO - added this
STR16 gzMercSkillTextNew[] = 
{
	// Major traits
	u"没有技能",		// 0
	u"自动武器",
	u"重武器",
	u"神枪手",
	u"猎兵",
	u"快枪手",		// 5
	u"格斗家",
	u"班副",
	u"技师",
	u"救护兵",	
	// Minor traits
	u"双持",
	u"近战",
	u"投掷",
	u"夜战",
	u"潜行",		// 14
	u"运动员",
	u"健身",
	u"爆破",
	u"教学",
	u"侦察",		// 19
	// covert ops is a major trait that was added later
	u"特工",		// L"Covert Ops",

	// new minor traits
	u"无线电操作员",	// 21
	u"告发",	// 22

	// second names for major skills
	u"机枪手",
	u"掷弹兵",
	u"狙击手",
	u"游骑兵",		// 26
	u"枪斗术",
	u"武术家",
	u"班长",
	u"工兵",
	u"军医",
	// placeholders for minor traits
	u"Placeholder",		// 32
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",		// 37
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",
	u"Placeholder",		// 41
	u"间谍",				// 42
	u"Placeholder",		// for radio operator (minor trait)
	u"Placeholder",		// for snitch (minor trait)
	u"更多...",
	u"多种技能",			// for VARIOUSSKILLS
};
//////////////////////////////////////////////////////////

// This is pop up help text for the options that are available to the merc

STR16 pTacticalPopupButtonStrings[] =
{
	u"站立/行走 (|S)",
	u"蹲伏/蹲伏前进(|C)",
	u"站立/奔跑 (|R)",
	u"匍匐/匍匐前进(|P)",
	u"观察(|L)",
	u"行动",
	u"交谈",
	u"检查 (|C|t|r|l)",

	// Pop up door menu
	u"用手开门",
	u"检查陷阱",
	u"开锁",
	u"踹门",
	u"解除陷阱",
	u"锁门",
	u"开门",
	u"使用破门炸药",
	u"使用撬棍",
	u"取消 (|E|s|c)",
	u"关闭",
};

// Door Traps. When we examine a door, it could have a particular trap on it. These are the traps.

STR16 pDoorTrapStrings[] =
{
	u"没有陷阱",
	u"一个爆炸陷阱",
	u"一个带电陷阱",
	u"一个警报陷阱",
	u"一个无声警报陷阱",
};

// Contract Extension. These are used for the contract extension with AIM mercenaries.

STR16 pContractExtendStrings[] =
{
	u"日",
	u"周",
	u"两周",
};

// On the map screen, there are four columns. This text is popup help text that identifies the individual columns.

STR16 pMapScreenMouseRegionHelpText[] =
{
	u"选择人物",
	u"分配任务",
	u"安排行军路线",
	u"签约 (|C)",
	u"移除佣兵",
	u"睡觉",
};

// volumes of noises 

STR16 pNoiseVolStr[] =
{
	u"微弱的",
	u"清晰的",
	u"大声的",
	u"非常大声的",
};

// types of noises 

STR16 pNoiseTypeStr[] = // OBSOLETE
{
	u"未知",
	u"脚步声",
	u"辗扎声",
	u"溅泼声",
	u"撞击声",
	u"枪声",
	u"爆炸声",
	u"尖叫声",
	u"撞击声",
	u"撞击声",
	u"粉碎声",
	u"破碎声",
};

// Directions that are used to report noises

STR16 pDirectionStr[] = 
{
	u"东北方",
	u"东方",
	u"东南方",
	u"南方",
	u"西南方",
	u"西方",
	u"西北方",
	u"北方"
};

// These are the different terrain types. 

STR16 pLandTypeStrings[] =
{
	u"城市",
	u"公路",
	u"平原",
	u"沙漠",
	u"灌木",
	u"森林",
	u"沼泽",
	u"湖泊",
	u"山地",
	u"不可通行",
	u"河流",	//river from north to south
	u"河流",	//river from east to west
	u"外国",
	//NONE of the following are used for directional travel, just for the sector description.
	u"热带",
	u"农田",
	u"平原，公路",
	u"灌木，公路",
	u"农庄，公路",
	u"热带，公路",
	u"森林，公路",
	u"海滨",
	u"山地，公路",
	u"海滨，公路",
	u"沙漠，公路",
	u"沼泽，公路",
	u"灌木，SAM导弹基地",
	u"沙漠，SAM导弹基地",
	u"热带，SAM导弹基地",
	u"Meduna, SAM导弹基地",

	//These are descriptions for special sectors
	u"Cambria医院",
	u"Drassen机场",
	u"Meduna机场",
	u"SAM导弹基地",
	u"加油站",
	u"抵抗军隐蔽处",//The rebel base underground in sector A10
	u"Tixa地牢",//The basement of the Tixa Prison (J9)
	u"异形巢穴",//Any mine sector with creatures in it
	u"Orta地下室",	//The basement of Orta (K4)
	u"地道",		//The tunnel access from the maze garden in Meduna
										//leading to the secret shelter underneath the palace
	u"地下掩体",				//The shelter underneath the queen's palace
	u"",							//Unused
};

STR16 gpStrategicString[] =
{
	u"",	//Unused
	u"%s在%c%d分区被发现了，另一小队即将到达。",	//STR_DETECTED_SINGULAR
	u"%s在%c%d分区被发现了，其他几个小队即将到达。",	//STR_DETECTED_PLURAL
	u"你想调整为同时到达吗？",												//STR_COORDINATE

	//Dialog strings for enemies.

	u"敌军给你一个投降的机会。",
	u"敌军俘虏了昏迷中的佣兵。",

	//The text that goes on the autoresolve buttons							

	u"撤退",		//The retreat button
	u"完成",		//The done button				//STR_AR_DONE_BUTTON

	//The headers are for the autoresolve type (MUST BE UPPERCASE)

	u"防守",							//STR_AR_DEFEND_HEADER
	u"攻击",						//STR_AR_ATTACK_HEADER
	u"遭遇战",						//STR_AR_ENCOUNTER_HEADER
	u"分区",	//The Sector A9 part of the header		//STR_AR_SECTOR_HEADER

	//The battle ending conditions

	u"胜利！",								//STR_AR_OVER_VICTORY
	u"失败！",								//STR_AR_OVER_DEFEAT
	u"投降！",							//STR_AR_OVER_SURRENDERED
	u"被俘！",								//STR_AR_OVER_CAPTURED
	u"撤退！",								//STR_AR_OVER_RETREATED

	//These are the labels for the different types of enemies we fight in autoresolve.

	u"民兵",							//STR_AR_MILITIA_NAME,
	u"精兵",							//STR_AR_ELITE_NAME,
	u"部队",							//STR_AR_TROOP_NAME,
	u"行政人员",								//STR_AR_ADMINISTRATOR_NAME,
	u"异形",								//STR_AR_CREATURE_NAME,

	//Label for the length of time the battle took

	u"战斗用时",						//STR_AR_TIME_ELAPSED,

	//Labels for status of merc if retreating.  (UPPERCASE)			

	u"已撤退",						//STR_AR_MERC_RETREATED,
	u"正在撤退",						//STR_AR_MERC_RETREATING,
	u"撤退",						//STR_AR_MERC_RETREAT,

	//PRE BATTLE INTERFACE STRINGS 
	//Goes on the three buttons in the prebattle interface.  The Auto resolve button represents
	//a system that automatically resolves the combat for the player without having to do anything.
	//These strings must be short (two lines -- 6-8 chars per line)

	u"自动战斗",							//STR_PB_AUTORESOLVE_BTN,
	u"进入战区",							//STR_PB_GOTOSECTOR_BTN,
	u"撤退佣兵",							//STR_PB_RETREATMERCS_BTN,

	//The different headers(titles) for the prebattle interface.
	u"遭遇敌军",						//STR_PB_ENEMYENCOUNTER_HEADER,
	u"敌军入侵",						//STR_PB_ENEMYINVASION_HEADER, // 30
	u"敌军伏击",
	u"进入敌占区",			//STR_PB_ENTERINGENEMYSECTOR_HEADER
	u"异形攻击",					//STR_PB_CREATUREATTACK_HEADER
	u"血猫伏击",					//STR_PB_BLOODCATAMBUSH_HEADER
	u"进入血猫巢穴",

	//Various single words for direct translation.  The Civilians represent the civilian
	//militia occupying the sector being attacked.  Limited to 9-10 chars

	u"地区",
	u"敌军",
	u"佣兵",
	u"民兵",
	u"异形",
	u"血猫",
	u"分区",
	u"无人",	//If there are no uninvolved mercs in this fight.
	u"N/A",			//Acronym of Not Applicable
	u"日",			//One letter abbreviation of day
	u"小时",			//One letter abbreviation of hour

	//TACTICAL PLACEMENT USER INTERFACE STRINGS
	//The four buttons 

	u"清除",
	u"分散",
	u"集中",
	u"完成",

	//The help text for the four buttons.  Use \n to denote new line (just like enter).

	u"清除所有佣兵的布阵，然后你可以\n重新手动对他们进行安排。(|c)",
	u"每次按本按钮，就会重新 \n随机分散地布阵佣兵。(|s)",
	u"你可以选择你想集中地布阵佣兵的地方。(|g)",
	u"当你完成对佣兵布阵后，\n请按本按钮。 (|E|n|t|e|r)",
	u"开始战斗前，你必须\n对所有佣兵完成布阵。",

	//Various strings (translate word for word)

	u"分区",
	u"选择进入的位置",

	//Strings used for various popup message boxes.  Can be as long as desired.

	u"看起来不太好。无法进入这里。换个不同的位置吧。",
	u"请把佣兵放在地图的高亮分区里。",

	//This message is for mercs arriving in sectors.  Ex:  Red has arrived in sector A9.
	//Don't uppercase first character, or add spaces on either end.

	u"已到达该地区",

	//These entries are for button popup help text for the prebattle interface.  All popup help
	//text supports the use of \n to denote new line.  Do not use spaces before or after the \n.
	u"自动解决战斗，不需要\n载入该分区地图。",
	u"当玩家在攻击时，无法使用\n自动战斗功能。",
	u"进入该分区和敌军作战(|E)",
	u"将小队撤退到先前的分区。(|R)",				//singular version
	u"将所有小队撤退到先前的分区。(|R)", //multiple groups with same previous sector

	//various popup messages for battle conditions.  

	//%c%d is the sector -- ex:  A9
	u"敌军向你在%c%d分区的民兵发起了攻击。",
	//%c%d is the sector -- ex:  A9
	u"异形向你在%c%d分区的民兵发起了攻击。",
	//1st %d refers to the number of civilians eaten by monsters,  %c%d is the sector -- ex:  A9
	//Note:  the minimum number of civilians eaten will be two.
	u"异形攻击了分区%s，吃掉了%d名平民。",
	//%s is the sector location -- ex:  A9: Omerta
	u"敌军向你在分区%s的佣兵发起了攻击。你的佣兵中没人能进行战斗。",
	//%s is the sector location -- ex:  A9: Omerta
	u"异形向你在分区%s的佣兵发起了攻击。你的佣兵中没人能进行战斗。",

	// Flugente: militia movement forbidden due to limited roaming	// TODO.Translate
	u"Militia cannot move here (RESTRICT_ROAMING = TRUE).",
	u"War room isn't staffed - militia move aborted!",
};

STR16 gpGameClockString[] = 
{
	//This is the day represented in the game clock.  Must be very short, 4 characters max.
	u"日",
};

//When the merc finds a key, they can get a description of it which 
//tells them where and when they found it.
STR16 sKeyDescriptionStrings[2] =
{
	u"找到钥匙的分区: ",
	u"找到钥匙的日期: ",
};

//The headers used to describe various weapon statistics.

CHAR16		gWeaponStatsDesc[][ 19 ] =
{
	// HEADROCK: Changed this for Extended Description project
	u"状态: ",
	u"重量: ",
	u"AP 消耗",
	u"射程: ",		// Range
	u"杀伤力: ",		// Damage
	u"弹药", 	// Number of bullets left in a magazine
	u"AP: ",			// abbreviation for Action Points
	u"=",
	u"=",
					//Lal: additional strings for tooltips
	u"准确性: ", //9
	u"射程: ", //10
	u"杀伤力: ", //11
	u"重量: ", //12
	u"晕眩杀伤力: ",//13
	// HEADROCK: Added new strings for extended description ** REDUNDANT **
	// HEADROCK HAM 3: Replaced #14 with string for Possible Attachments (BR's Tooltips Only)
	// Obviously, THIS SHOULD BE DONE IN ALL LANGUAGES...
	u"附件:",	//14 //ham3.6
	u"连发/5AP: ",		//15
	u"剩余弹药:",		//16
	u"默认:",	//17 //WarmSteel - So we can also display default attachments
	u"污垢:",	// 18	//added by Flugente
	u"空位:", // 19 //space left on Molle items L"Space:",

};

// HEADROCK: Several arrays of tooltip text for new Extended Description Box
STR16		gzWeaponStatsFasthelpTactical[ 33 ] =
{
	u"|射|程\n \n武器的有效射程\n超出这个距离精瞄效果将受到严重影响\n \n越高越好", //	L"|R|a|n|g|e\n \nThe effective range of this weapon. Attacking from\nbeyond this range will lead to massive penalties.\n \nHigher is better.",
	u"|伤|害\n \n武器的原始伤害\n理想情况下对无护甲目标造成的大致伤害值\n \n越高越好", //	L"|D|a|m|a|g|e\n \nThis is the damage potential of the weapon.\nIt will usually deliver this much damage\n(or close to it) to any unprotected target.\n \nHigher is better.",
	u"|精|度\n \n武器的固有准确度\n由武器自身的结构设计所决定\n \n越高越好", // L"|A|c|c|u|r|a|c|y\n \nThis is an innate Chance-to-Hit Bonus (or\npenalty!) given by this gun due to its\nparticular good (or bad) design.\n \nHigher is better.",
	u"|精|瞄|等|级\n \n武器最大瞄准次数\n \n瞄准次数越多射击越准确\n不同武器有不同次数限制\n次数越多AP消耗越大\n \n越高越好", // L"|A|i|m|i|n|g |L|e|v|e|l|s\n \nThis is the maximum number of aiming clicks allowed\nwhen using this gun.\n \nEach aiming-click will make an attack more\naccurate.\n \nHigher is better.",
	u"|精|瞄|修|正\n \n精瞄统一修正\n每一次瞄准都会获得这个修正值\n次数越高效果越大\n \n越高越好", // L"|A|i|m|i|n|g |M|o|d|i|f|i|e|r\n \nA flat modifier, which alters the effectiveness\nof each aiming click you make while using this\nweapon.\n \nHigher is better.",
	u"|精|瞄|修|正|最|小|距|离\n \n|精|瞄|修|正生效所需最小射距\n 小于这个距离|精|瞄|修|正不会生效\n \n越低越好", // L"|M|i|n|. |R|a|n|g|e |f|o|r |A|i|m|i|n|g |B|o|n|u|s\n \nThe minimum range-to-target required before this\nweapon can make use of its Aiming Modifier.\n \nIf the target is closer than this many tiles,\naiming clicks will stay at their default\neffectiveness.\n \nLower is better.",
	u"|命|中|率|修|正\n \n命中率统一修正\n 该武器所有射击模式都会获得则个修正值\n \n越高越好", // L"|T|o|-|H|i|t |M|o|d|i|f|i|e|r\n \nA flat modifier to Chance-to-Hit with any\nattack made using this weapon.\n \nHigher is better.",
	u"|最|佳|激|光|距|离\n \n激光瞄准有效距离\n 这有在这个格数以内激光瞄准才生效\n 超过这个距离效果减弱或消失 \n \n越高越好", // L"|B|e|s|t |L|a|s|e|r |R|a|n|g|e\n \nThe range (in tiles) at which the laser installed\non this weapon will be at its full effectiveness.\n \nWhen attacking a target beyond this range, the\nlaser will provide a smaller bonus or none at all.\n \nHigher is better.",
	u"|枪|口|焰|抑|制\n \n枪口是否消焰\n 枪口消焰后射手更不容易被发现", // L"|F|l|a|s|h |S|u|p|p|r|e|s|s|i|o|n\n \nWhen this icon appears, it means that the gun\ndoes not make a flash when it fires. This helps the\nshooter remain concealed.",
	u"|音|量\n \n射击发出的噪声\n在这个格数内敌人会听到射手所处位置\n \n越低越好\n 除非你想被敌人发现", // L"|L|o|u|d|n|e|s|s\n \nAttacks made with this weapon can be heard up to\nthe listed distance (in tiles).\n \nLower is better.\n(unless deliberately trying to draw in enemies...)",
	u"|可|靠|度\n \n武器或道具的结实程度\n会在战斗使用时磨损消耗\n你不想拿着中国制造到处炫耀 \n \n越高越好", // L"|R|e|l|i|a|b|i|l|i|t|y\n \nThis value indicates (in general) how quickly\nthis weapon will degrade when used in combat.\n \nHigher is better.",
	u"|维|修|难|度\n \n决定了修理难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n黄色 = 只有工兵和特殊NPC可以修复损坏值\n \n红色 = 这个物品不能被修理\n \n越高越好", // Determines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only Technicians and special\nNPCs can repair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
	u"",	//12
	u"举枪AP",
	u"单发AP",
	u"点射AP",
	u"连发AP",
	u"上弹AP",
	u"手动上弹AP",
	u"点射惩罚（越低越好）",	//19
	u"脚架修正",
	u"连发数量/5AP",
	u"连发惩罚（越低越好）",
	u"点射/连发惩罚（越低越好）",	//23
	u"投掷AP",	//20
	u"发射AP",
	u"捅人AP",
	u"无法单发！",
	u"无点射模式！",
	u"无连发模式！",
	u"械斗AP",
    u"",
	u"|维|修|难|度\n \n决定了修理难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n黄色 = 只有特殊NPC可以修复损坏值\n \n红色 = 这个物品不能被修理\n \n 越高越好", //L"|R|e|p|a|i|r |E|a|s|e\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only special NPCs can\nrepair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16		gzMiscItemStatsFasthelp[ 35 ] =
{
	u"物品大小修正（越低越好）", // 0
	u"可靠性修正",
	u"噪音修正（越低越好）",
	u"枪口消焰",
	u"脚架修正",
	u"射程修正", // 5
	u"命中率修正",
	u"最佳激光瞄准距离",
	u"精瞄加成修正",
	u"点射长度修正",
	u"点射惩罚修正（越高越好）", // 10
	u"连发惩罚修正（越高越好）",
	u"AP修正",
	u"点射AP修正（越低越好）",
	u"连发AP修正（越低越好）",
	u"举枪AP修正（越低越好）", // 15
	u"上弹AP修正（越低越好）",
	u"弹容量修正",
	u"攻击AP修正（越低越好）",
	u"杀伤修正",
	u"近战杀伤修正", // 20
	u"丛林迷彩",
	u"城市迷彩",
	u"沙漠迷彩",
	u"雪地迷彩",
	u"潜行修正", // 25
	u"听觉距离修正",
	u"视距修正",
	u"白天视距修正",
	u"夜晚视距修正",
	u"亮光下视距修正", //30
	u"洞穴视距修正",
	u"隧道视野百分比（越低越好）",
	u"精瞄加成所需最小距离",
	u"Hold |C|t|r|l to compare items", // item compare help text // TODO.Translate
};

// HEADROCK: End new tooltip text

// HEADROCK HAM 4: New condition-based text similar to JA1.
STR16 gConditionDesc[] =
{
	u"处于 ",
	u"完美",
	u"优秀",
	u"好的",
	u"尚可",
	u"不良",
	u"差的",
	u"糟糕的",
	u" 状态."
};

//The headers used for the merc's money.

CHAR16 gMoneyStatsDesc[][ 14 ] =
{
	u"剩余",
	u"金额: ",//this is the overall balance
	u"分割",
	u"金额: ", // the amount he wants to separate from the overall balance to get two piles of money

	u"当前",
	u"余额:",
	u"提取",
	u"金额:",
};

//The health of various creatures, enemies, characters in the game. The numbers following each are for comment
//only, but represent the precentage of points remaining. 

CHAR16 zHealthStr[][13] =
{
	u"垂死",	//"DYING",		//	>= 0
	u"濒危",	//"CRITICAL", 		//	>= 15
	u"虚弱",	//"POOR",		//	>= 30
	u"受伤",	//"WOUNDED",    	//	>= 45
	u"健康",	//"HEALTHY",    	//	>= 60
	u"强壮",	//"STRONG",     	// 	>= 75
	u"极好",	//"EXCELLENT",		// 	>= 90
	u"被俘", // L"CAPTURED",
};

STR16 gzHiddenHitCountStr[1] =
{
	u"?",	
};

STR16	gzMoneyAmounts[6] = 
{ 
	u"$1000",
	u"$100",
	u"$10",
	u"完成",
	u"分割",
	u"提取",
};

// short words meaning "Advantages" for "Pros" and "Disadvantages" for "Cons." 
CHAR16		gzProsLabel[10] = 
{
	u"优点: ",
};

CHAR16		gzConsLabel[10] = 
{
	u"缺点: ",
};

//Conversation options a player has when encountering an NPC
CHAR16 zTalkMenuStrings[6][ SMALL_STRING_LENGTH ] =
{
	u"再说一次？",	//meaning "Repeat yourself"
	u"友好",		//approach in a friendly
	u"直率",		//approach directly - let's get down to business
	u"恐吓",		//approach threateningly - talk now, or I'll blow your face off
	u"给予",
	u"招募",
};

//Some NPCs buy, sell or repair items. These different options are available for those NPCs as well.
CHAR16 zDealerStrings[4][ SMALL_STRING_LENGTH ]=
{
	u"买/卖",
	u"买",
	u"卖",
	u"修理",
};

CHAR16 zDialogActions[1][ SMALL_STRING_LENGTH ] = 
{
	u"完成",
};


//These are vehicles in the game.

STR16 pVehicleStrings[] =
{
 u"凯迪拉克",
 u"悍马",	// a hummer jeep/truck -- military vehicle
 u"冰激凌车",
 u"吉普",
 u"坦克",
 u"直升飞机",
};

STR16 pShortVehicleStrings[] =
{
	u"凯迪拉克",
	u"悍马",				// the HMVV
	u"冰激凌车",
	u"吉普",
	u"坦克",
	u"直升飞机", 				// the helicopter
};

STR16	zVehicleName[] =
{
	u"凯迪拉克",
	u"悍马",			//a military jeep. This is a brand name.
	u"冰激凌车",			// Ice cream truck
	u"吉普",
	u"坦克",
	u"直升飞机", 		//an abbreviation for Helicopter
};

STR16 pVehicleSeatsStrings[] =
{
	 u"You cannot shoot from this seat.",	// TODO.Translate
	 u"You cannot swap those two seats in combat without exiting vehicle first.",	// TODO.Translate
};

//These are messages Used in the Tactical Screen

CHAR16 TacticalStr[][ MED_STRING_LENGTH ] =
{
	u"空袭",
	u"自动包扎?",

	// CAMFIELD NUKE THIS and add quote #66.

	u"%s发现运来的货品短缺了几件。",

	// The %s is a string from pDoorTrapStrings
	
	u"锁上有%s。",
	u"没有上锁。",
	u"成功！",
	u"失败。",
	u"成功！",
	u"失败",
	u"锁上没有被设置陷阱。",
	u"成功！",
	// The %s is a merc name
	u"%s没有对应的钥匙。",
	u"锁上的陷阱被解除了。",
	u"锁上没有被设置陷阱。",
	u"锁住了。",
	u"门",
	u"有陷阱的",
	u"锁住的",
	u"没锁的",
	u"被打烂的",
	u"这里有一个开关。启动它吗？",
	u"解除陷阱？",
	u"上一个...",
	u"下一个...",
	u"更多的...",

	// In the next 2 strings, %s is an item name

	u"%s被放在地上了。",
	u"%s被交给%s了。",

	// In the next 2 strings, %s is a name

	u"%s已经被完全支付。",
	u"%s还拖欠%d。",
	u"选择引爆的频率", //in this case, frequency refers to a radio signal
	u"设定几个回合后爆炸: ", //how much time, in turns, until the bomb blows
	u"设定遥控雷管的频率: ",//in this case, frequency refers to a radio signal
	u"解除诡雷?",
	u"移掉蓝旗？",
	u"在这里插上蓝旗吗？",
	u"结束回合",

	// In the next string, %s is a name. Stance refers to way they are standing.

	u"你确定要攻击%s吗？",
	u"车辆无法变动姿势。",
	u"机器人无法变动姿势。",

	// In the next 3 strings, %s is a name

	u"%s无法在这里变为该姿势。",
	u"%s无法在这里被包扎。",
	u"%s不需要包扎。",
	u"不能移动到那儿。",
	u"你的队伍已经满员了。没有空位雇佣新队员。",	//there's no room for a recruit on the player's team

	// In the next string, %s is a name

	u"%s已经被招募。",

	// Here %s is a name and %d is a number

	u"尚拖欠%s$%d.",

	// In the next string, %s is a name

	u"护送%s吗?",

	// In the next string, the first %s is a name and the second %s is an amount of money (including $ sign)

	u"要雇佣%s吗(每日得支付%s)?",

	// This line is used repeatedly to ask player if they wish to participate in a boxing match. 

	u"你要进行拳击比赛吗?",

	// In the next string, the first %s is an item name and the 
	// second %s is an amount of money (including $ sign)

	u"要买%s吗(得支付%s)?",

	// In the next string, %s is a name

	u"%s接受第%d小队的护送。",

	// These messages are displayed during play to alert the player to a particular situation

	u"卡壳",					//weapon is jammed.
	u"机器人需要%s口径的子弹。",	//Robot is out of ammo
	u"扔到那儿？那不可能。",		//Merc can't throw to the destination he selected

	// These are different buttons that the player can turn on and off.

	u"潜行模式 (|Z)",
	u"地图屏幕 (|M)",
	u"结束回合 (|D)",
	u"谈话",
	u"禁音",
	u"起身 (|P|g|U|p)",
	u"光标层次 (|T|a|b)",
	u"攀爬/跳跃",
	u"伏下 (|P|g|D|n)",
	u"检查",
	u"上一个佣兵",
	u"下一个佣兵 (|S|p|a|c|e)",
	u"选项 (|O)",
	u"扫射模式 (|B)",
	u"查看/转向(|L)",
	u"生命: %d/%d\n精力: %d/%d\n士气: %s",
	u"厄?",		//this means "what?"
	u"继续",		//an abbrieviation for "Continued"
	u"对%s关闭禁音模式。",
	u"对%s打开禁音模式。",
	u"耐久度: %d/%d\n油量: %d/%d",
	u"下车",
	u"切换小队 ( |S|h|i|f|t |S|p|a|c|e )",
	u"驾驶",
	u"N/A",		//this is an acronym for "Not Applicable."
	u"使用 (拳头)",
	u"使用 (武器)",
	u"使用 (刀具)",
	u"使用 (爆炸品)",
	u"使用 (医疗用品)",
	u"(抓住)",
	u"(装填弹药)",
	u"(给予)",
	u"%s被触发了。",
	u"%s已到达。",
	u"%s用完了行动点数(AP)。",
	u"%s无法行动。",
	u"%s包扎好了。",
	u"%s用完了绷带。",
	u"这个分区中有敌军。",
	u"视野中没有敌军。",
	u"没有足够的行动点数(AP)。",
	u"没人使用遥控器。",
	u"扫射光了子弹!",
	u"敌兵",
	u"异形",
	u"民兵",
	u"平民",
	u"僵尸",
	u"战俘",
	u"离开分区",
	u"确定",
	u"取消",
	u"选择佣兵",
	u"小队的所有佣兵",
	u"前往分区",
	u"前往地图",
	u"你不能从这边离开这个分区。",
	u"你不能在回合制模式离开。",
	u"%s太远了。",
	u"不显示树冠",
	u"显示树冠",
	u"乌鸦"	,				//Crow, as in the large black bird
	u"颈部",
	u"头部",
	u"躯体",
	u"腿部",
	u"要告诉女王她想知道的情报吗？",
	u"获得指纹ID",
	u"指纹ID无效。无法使用该武器。",
	u"达成目标",
	u"路被堵住了",
	u"存钱/取钱",	//Help text over the $ button on the Single Merc Panel
	u"没人需要包扎。",
	u"卡壳",											// Short form of JAMMED, for small inv slots
	u"无法到达那里。", // used ( now ) for when we click on a cliff
	u"路被堵住了。你要和这个人交换位置吗?",
	u"那人拒绝移动。",
	// In the following message, '%s' would be replaced with a quantity of money (e.g. $200)
	u"你同意支付%s吗？",
	u"你要接受免费治疗吗?",
	u"你同意让佣兵和%s结婚吗?", //Daryl
	u"钥匙面板",
	u"你不能这样用EPC。",
	u"不杀%s?", //Krott
	u"超出武器的有效射程。",
	u"矿工",
	u"车辆只能在分区间旅行",
	u"现在不能自动包扎",
	u"%s被堵住了",
	u"被%s的军队俘虏的佣兵，被关押在这里！", //Deidranna
	u"锁被击中了",
	u"锁被破坏了",
	u"其他人在使用这扇门。",
	u"耐久度: %d/%d\n油量: %d/%d",
	u"%s看不见%s。", // Cannot see person trying to talk to
	u"附件被移除",
	u"你已经有了两辆车，无法拥有更多的车辆。",

	// added by Flugente for defusing/setting up trap networks
	u"选择引爆频率 (1 - 4) 或拆除频率 (A - D):", //L"Choose detonation frequency (1 - 4) or defuse frequency (A - D):",
	u"设置拆除频率:", //L"Set defusing frequency:",
	u"设置引爆频率 (1 - 4) 和拆除频率 (A - D):", //L"Set detonation frequency (1 - 4) and defusing frequency (A - D):",
	u"设置引爆时间回合数 (1 - 4) 和拆除频率 (A - D):", //L"Set detonation time in turns (1 - 4) and defusing frequency (A - D):",
	u"选择绊线的分层 (1 - 4) 和网格 (A - D):", //L"Select tripwire hierarchy (1 - 4) and network (A - D):",

	// added by Flugente to display health and poisoning
	u"生命: %d/%d\n毒性: %d/%d\n精力: %d/%d\n士气: %s",

	// added by Flugente to display food status
	u"生命: %d/%d\n精力: %d/%d\n士气: %s\n口渴: %d%s\n饥饿: %d%s",
	u"生命: %d/%d\n毒性: %d/%d\n精力: %d/%d\n士气: %s\n口渴: %d%s\n饥饿: %d%s",

	// added by Flugente: selection of a function to call in tactical
	u"你想要做的是什么？",
	u"装满水壶",
	u"清理枪支污垢（佣兵）",
	u"清理所有枪支污垢（小队）",
	u"脱掉衣服",
	u"去掉伪装", //L"Lose disguise",
	u"民兵检查", //L"Militia inspection",
	u"补充民兵", //L"Militia restock",
	u"测试伪装", //L"Test disguise",
	u"未使用", //L"unused",

	// added by Flugente: decide what to do with the corpses
	u"你想要对尸体做什么？",
	u"砍掉头颅",
	u"取出内脏",
	u"脱掉衣服",
	u"拿起尸体",

	// Flugente: weapon cleaning
	u"%s 清理了 %s",

	// added by Flugente: decide what to do with prisoners
	u"你现在没有可用的监狱关押这些俘虏，你不得不放他们走。", //L"You have no prison for these prisoners, you have to let them go",
	u"将俘虏送入监狱", //L"Let them go",
	u"放俘虏离开这里",
	u"你想要做什么？",
	u"劝说敌人投降",
	u"劝降", //L"Offer surrender",
	u"交谈",


    // added by sevenfm: disarm messagebox options, messages when arming wrong bomb
    u"拆除陷阱",
    u"查看陷阱",
    u"移除蓝旗",
    u"引爆！",
    u"激活绊线",
    u"关闭绊线",
    u"移除绊线",
    u"没有发现引爆器或远程引爆器！",
    u"炸弹已经起爆了！",
    u"安全",
    u"基本安全",
    u"可能危险",
    u"危险",
    u"非常危险！",

    u"面具",
    u"夜视仪",
    u"物品",
        
    u"这一功能只能通过新物品携带系统实现",
    u"主手上没有物品",
    u"主手上的物品无处可放",
    u"便捷槽位无可放置物品",
    u"没有空手来拿新物品",
    u"未发现物品",
    u"无法把物品转移到主手上",
};

//Varying helptext explains (for the "Go to Sector/Map" checkbox) what will happen given different circumstances in the "exiting sector" interface.
STR16 pExitingSectorHelpText[] =
{
	//Helptext for the "Go to Sector" checkbox button, that explains what will happen when the box is checked.
	u"如果勾中，将立即进入邻近的分区。",
	u"如果勾中，你将被立即自动放置在地图屏幕，\n因为你的佣兵要花些时间来行军。",

	//If you attempt to leave a sector when you have multiple squads in a hostile sector.
	u"该分区被敌军占据。你不能将佣兵留在这里。\n在进入其他分区前，你必须把这里的问题解决。",

	//Because you only have one squad in the sector, and the "move all" option is checked, the "go to sector" option is locked to on. 
	//The helptext explains why it is locked.
	u"让留下的佣兵离开本分区，\n将立即进入邻近的分区。",
	u"让留下的佣兵离开本分区，\n你将被立即自动放置在地图屏幕，\n因为你的佣兵要花些时间来行军。",

	//If an EPC is the selected merc, it won't allow the merc to leave alone as the merc is being escorted.  The "single" button is disabled.
	u"%s需要被你的佣兵护送，他（她）无法独自离开本分区。",

	//If only one conscious merc is left and is selected, and there are EPCs in the squad, the merc will be prohibited from leaving alone.
	//There are several strings depending on the gender of the merc and how many EPCs are in the squad.
	//DO NOT USE THE NEWLINE HERE AS IT IS USED FOR BOTH HELPTEXT AND SCREEN MESSAGES!
	u"%s无法独自离开本分区，因为他得护送%s。", //male singular
	u"%s无法独自离开本分区，因为她得护送%s。", //female singular
	u"%s无法独自离开本分区，因为他得护送多人。", //male plural
	u"%s无法独自离开本分区，因为她得护送多人。", //female plural

	//If one or more of your mercs in the selected squad aren't in range of the traversal area, then the  "move all" option is disabled,
	//and this helptext explains why.
	u"如果要让小队在分区间移动的话，\n你的全部队员都必须在附近。",

	u"", //UNUSED

	//Standard helptext for single movement.  Explains what will happen (splitting the squad)
	u"如果勾中， %s将独自行军，\n而且被自动重新分配到一个单独的小队中。",

	//Standard helptext for all movement.  Explains what will happen (moving the squad)
	u"如果勾中，你当前选中的小队\n将会离开本分区，开始行军。",

	//This strings is used BEFORE the "exiting sector" interface is created.  If you have an EPC selected and you attempt to tactically
	//traverse the EPC while the escorting mercs aren't near enough (or dead, dying, or unconscious), this message will appear and the
	//"exiting sector" interface will not appear.  This is just like the situation where
	//This string is special, as it is not used as helptext.  Do not use the special newline character (\n) for this string.
	u"%s正在被你的佣兵护送，他（她）无法独自离开本分区。你的佣兵必须在附近以护送他（她）离开。",
};



STR16 pRepairStrings[] = 
{
	u"物品",	// tell merc to repair items in inventor
	u"SAM导弹基地",		// tell merc to repair SAM site - SAM is an acronym for Surface to Air Missile
	u"取消",		// cancel this menu
	u"机器人",		// repair the robot
};


// NOTE: combine prestatbuildstring with statgain to get a line like the example below.
// "John has gained 3 points of marksmanship skill." 

STR16 sPreStatBuildString[] =
{
	u"丧失",// the merc has lost a statistic
	u"获得",// the merc has gained a statistic
	u"点",// singular
	u"点",// plural
	u"级",//singular
	u"级",//plural
};

STR16 sStatGainStrings[] =
{
	u"生命。",
	u"敏捷。",
	u"灵巧。",
	u"智慧。",
	u"医疗技能。",
	u"爆破技能。",
	u"机械技能。",
	u"枪法技能。",
	u"级别",
	u"力量",
	u"领导",
};


STR16 pHelicopterEtaStrings[] =
{
	u"总距离: ", 			// total distance for helicopter to travel
	u"安全: ", 			// distance to travel to destination
	u"不安全: ",		// distance to return from destination to airport
	u"总价: ", 		// total cost of trip by helicopter
	u"耗时: ", 			// ETA is an acronym for "estimated time of arrival"
	u"直升机油量不够，必须在敌占区着陆。", 	// warning that the sector the helicopter is going to use for refueling is under enemy control ->
	u"乘客: ",
	u"选择Skyrider还是“着陆点”？",
	u"Skyrider",
	u"着陆点",
	u"直升机严重受损，必须降落在敌军领地！",	// warning that the sector the helicopter is going to use for refueling is under enemy control -> 
	u"直升机将直接返回基地，你希望在此之前丢下乘客吗？",
  	u"剩余燃料：",
	u"到加油站距离：",
};

STR16 pHelicopterRepairRefuelStrings[]=
{
	// anv: Waldo The Mechanic - prompt and notifications
	u"你希望让%s来修理吗？这将话费$%d，而且直升机在%d小时左右将无法起飞。",
	u"直升机已经拆卸。请等到修理完成。",
	u"修理完成。直升机已可使用。",
	u"直升机已加满油。",
};

STR16 sMapLevelString[] =
{
	u"地层: ", 			// what level below the ground is the player viewing in mapscreen
};

STR16 gsLoyalString[] =
{
	u"忠诚度: ",	// the loyalty rating of a town ie : Loyal 53%
};


// error message for when player is trying to give a merc a travel order while he's underground.

STR16 gsUndergroundString[] =
{
	u"不能在地底下达行军命令。",
};

STR16 gsTimeStrings[] =
{
	u"小时",				// hours abbreviation
	u"分钟",				// minutes abbreviation
	u"秒",				// seconds abbreviation
	u"日",				// days abbreviation
};

// text for the various facilities in the sector

STR16 sFacilitiesStrings[] =
{
	u"无",
	u"医院",
	u"工厂",
	u"监狱",
	u"军事基地",
	u"机场",
	u"靶场",	// a field for soldiers to practise their shooting skills
};

// text for inventory pop up button

STR16 pMapPopUpInventoryText[] =
{
	u"存货",
	u"离开",
};

// town strings

STR16 pwTownInfoStrings[] =
{
	u"大小",				// 0 // size of the town in sectors
	u"", 					// blank line, required
	u"占领度",				// how much of town is controlled
	u"无",				// none of this town
	u"矿区",			// mine associated with this town
	u"忠诚度",				// 5 // the loyalty level of this town
	u"民兵",				// the forces in the town trained by the player
	u"",
	u"主要设施",			// main facilities in this town
	u"等级",			// the training level of civilians in this town
	u"民兵训练度",		// 10 // state of civilian training in town
	u"民兵",			// the state of the trained civilians in the town
	u"巡逻民兵",	// L"Mobile Training",			// HEADROCK HAM 3.6: The stat of Mobile militia training in town
	u"囚犯",				// Flugente: display number of prisoners
};

// Mine strings

STR16 pwMineStrings[] =
{
	u"矿井",			// 0
	u"银块",
	u"金块",
	u"当前日产量",
	u"最高产量",
	u"废弃",				// 5
	u"关闭",
	u"矿脉耗尽",
	u"生产",
	u"状态",
	u"生产率",
	u"矿石类型",			// 10
	u"占领度",
	u"忠诚度",
};

// blank sector strings

STR16 pwMiscSectorStrings[] =
{
	u"敌军",
	u"分区",
	u"物品数量",
	u"未知",
	u"已占领",
	u"是",
	u"否",
};

// error strings for inventory

STR16 pMapInventoryErrorString[] =
{
	u"%s不够近。",	//Merc is in sector with item but not close enough
	u"无法选择该佣兵。",  //MARK CARTER
	u"%s不在这个分区，不能拿到这个物品。",
	u"在战斗时，你只能动手捡起物品。",
	u"在战斗时，你只能动手放下物品。",
	u"%s不在该分区，不能放下那个物品。",
	u"在战斗时你没有时间开启成箱的弹药。",
};

STR16 pMapInventoryStrings[] =
{
	u"位置",		// sector these items are in
	u"物品总数",	// total number of items in sector
};


// help text for the user

STR16 pMapScreenFastHelpTextList[] =
{
	u"如果要改变佣兵的分配任务，比如分到另一个小队、当医生、进行修理等，请按 '任务' 栏。",
	u"要让佣兵以另一个分区为行军目标，请按'Dest'栏。",
	u"一旦对佣兵下达了行军命令 ，请按时间压缩按钮以让他们开始行进。",
	u"鼠标左击以选择该分区。再次鼠标左击以对佣兵下达行军命令, 或者鼠标右击以获取分区信息小结。",
	u"任何时候在该屏幕下都可以按'h'键，以弹出帮助窗口。",
	u"测试文本",
	u"测试文本",
	u"测试文本",
	u"测试文本",
	u"您尚未开始Arulco之旅，现在在这个屏幕上您无事可做。当您把队员都雇佣好后，请左击右下方的“时间压缩”按钮。这样在您的队伍到达Arulco前，时间就前进了。",
};

// movement menu text

STR16 pMovementMenuStrings[] =
{
	u"调动佣兵", 	// title for movement box
	u"安排行军路线",	// done with movement menu, start plotting movement
	u"取消",		// cancel this menu
	u"其他",		// title for group of mercs not on squads nor in vehicles
};


STR16 pUpdateMercStrings[] =
{
	u"糟了: ", 			// an error has occured
	u"佣兵合同到期了: ", 	// this pop up came up due to a merc contract ending
	u"佣兵完成了分配的任务: ", // this pop up....due to more than one merc finishing assignments
	u"佣兵醒来了，继续干活: ", // this pop up ....due to more than one merc waking up and returing to work
	u"佣兵困倦了: ", // this pop up ....due to more than one merc being tired and going to sleep
	u"合同快到期了: ", 	// this pop up came up due to a merc contract ending
};

// map screen map border buttons help text

STR16 pMapScreenBorderButtonHelpText[] =
{
	u"显示城镇 (|W)",
	u"显示矿井 (|M)",
	u"显示队伍和敌人 (|T)",
	u"显示领空 (|A)",
	u"显示物品 (|I)",
	u"显示民兵和敌人 (|Z)",
	u"显示民兵移动 (|R)", // HEADROCK HAM 4: Mobile Restrictions Button
	u"Show Disease Data", // TODO.Translate
};

STR16 pMapScreenInvenButtonHelpText[] =
{
	u"下一页 (|.)",		// next page
	u"上一页 (|,)",		// previous page
	u"离开 (|E|s|c)",	// exit sector inventory
	u"放大", // HEAROCK HAM 5: Inventory Zoom Button
	u"合并堆叠同类的物品", // HEADROCK HAM 5: Stack and Merge
	u"|L|e|f|t |C|l|i|c|k: 将子弹分类装入弹箱\n|R|i|g|h|t |C|l|i|c|k: 将子弹分类装入纸盒", // HEADROCK HAM 5: Sort ammo
	// 6 - 10
	u"移除所有物品的附件", // HEADROCK HAM 5: Separate Attachments
	u"退出所有武器的子弹", //HEADROCK HAM 5: Eject Ammo
	u"|L|e|f|t |C|l|i|c|k: 显示全部物品\n|R|i|g|h|t |C|l|i|c|k: 隐藏全部物品", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示武器\n|R|i|g|h|t |C|l|i|c|k|: 只显示武器", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示弹药\n|R|i|g|h|t |C|l|i|c|k: 只显示弹药", // HEADROCK HAM 5: Filter Button
	// 11 - 15
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示爆炸物\n|R|i|g|h|t |C|l|i|c|k: 只显示爆炸物", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示近战武器\n|R|i|g|h|t |C|l|i|c|k: 只显示近战武器", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示护甲\n|R|i|g|h|t |C|l|i|c|k: 只显示护甲", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示携行具\n|R|i|g|h|t |C|l|i|c|k: 只显示携行具", // HEADROCK HAM 5: Filter Button
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示套装包\n|R|i|g|h|t |C|l|i|c|k: 只显示套装包", // HEADROCK HAM 5: Filter Button
	// 16 - 20
	u"|L|e|f|t |C|l|i|c|k: 切换是否显示杂项物品\n|R|i|g|h|t |C|l|i|c|k: 只显示杂项物品", // HEADROCK HAM 5: Filter Button
	u"切换搬运中的物品", // Flugente: move item display
};

STR16 pMapScreenBottomFastHelp[] =
{
	u"笔记本电脑 (|L)",
	u"战术屏幕 (|E|s|c)",
	u"选项 (|O)",
	u"时间压缩 (|+)", 	// time compress more
	u"时间压缩 (|-)", 	// time compress less
	u"上一信息 (|U|p)\n上一页 (|P|g|U|p)", // previous message in scrollable list
	u"下一信息 (|D|o|w|n)\n下一页 (|P|g|D|n)", 	// next message in the scrollable list
	u"开始/停止时间压缩 (|S|p|a|c|e)",	//"Start/Stop Time (|S|p|a|c|e)",	// start/stop time compression
};

STR16 pMapScreenBottomText[] =
{
	u"帐户余额", 	// current balance in player bank account
};

STR16 pMercDeadString[] =
{
	u"%s死了。",
};


STR16 pDayStrings[] =
{
	u"日",
};

// the list of email sender names

CHAR16 pSenderNameList[500][128] =
{
	u"",
};
/*
{
	L"Enrico",
	L"Psych Pro Inc",
	L"Help Desk",
	L"Psych Pro Inc",
	L"Speck",
	L"R.I.S.",		//5
	L"Barry",
	L"Blood",
	L"Lynx",
	L"Grizzly",
	L"Vicki",			//10
	L"Trevor",
	L"Grunty",
	L"Ivan",
	L"Steroid",
	L"Igor",			//15
	L"Shadow",
	L"Red",
	L"Reaper",
	L"Fidel",
	L"Fox",				//20
	L"Sidney",
	L"Gus",
	L"Buns",
	L"Ice",
	L"Spider",		//25
	L"Cliff",
	L"Bull",
	L"Hitman",
	L"Buzz",
	L"Raider",		//30
	L"Raven",
	L"Static",
	L"Len",
	L"Danny",
	L"Magic",
	L"Stephen",
	L"Scully",
	L"Malice",
	L"Dr.Q",
	L"Nails",
	L"Thor",
	L"Scope",
	L"Wolf",
	L"MD",
	L"Meltdown",
	//----------
	L"M.I.S. Insurance",	
	L"Bobby Rays",
	L"Kingpin",
	L"John Kulba",
	L"A.I.M.",
};
*/

// next/prev strings

STR16 pTraverseStrings[] =
{
  u"上一个",
  u"下一个",
};

// new mail notify string 

STR16 pNewMailStrings[] =
{
 u"你有新的邮件...",
};


// confirm player's intent to delete messages

STR16 pDeleteMailStrings[] =
{
  u"删除邮件？",
  u"删除未读的邮件？",
};


// the sort header strings

STR16 pEmailHeaders[] =
{
	u"来自: ",
	u"标题: ",
	u"日期: ",
};

// email titlebar text

STR16 pEmailTitleText[] =
{
	u"邮箱",
};


// the financial screen strings
STR16 pFinanceTitle[] =
{
	u"帐簿",	//the name we made up for the financial program in the game
};

STR16 pFinanceSummary[] =
{
	u"收入: ", 				// credit (subtract from) to player's account
	u"支出: ",				// debit (add to) to player's account
	u"昨日实际收入: ",
	u"昨日其他存款: ",
	u"昨日支出: ",
	u"昨日日终余额: ",
	u"今日实际收入: ",
	u"今日其他存款: ",
	u"今日支出: ",
	u"今日当前余额: ",
	u"预期收入: ",
	u"明日预计余额: ",		// projected balance for player for tommorow
};


// headers to each list in financial screen

STR16 pFinanceHeaders[] =
{
  u"天数",			// the day column
	u"收入", 			// the credits column (to ADD money to your account)
	u"支出",				// the debits column (to SUBTRACT money from your account)
	u"交易记录", // transaction type - see TransactionText below
	u"余额",		// balance at this point in time
	u"页数",				// page number
	u"日", 		// the day(s) of transactions this page displays
};


STR16 pTransactionText[] =
{
	u"自然增值利息",		// interest the player has accumulated so far
	u"匿名存款",
	u"交易费用",
	u"已雇佣",			// Merc was hired
	u"在Bobby Ray购买货品", // Bobby Ray is the name of an arms dealer
	u"在M.E.R.C开户。",
	u"%s的医疗保证金",  	// medical deposit for merc
	u"IMP心理剖析分析", 		// IMP is the acronym for International Mercenary Profiling
	u"为%s购买保险",
	u"缩短%s的保险期限",
	u"延长%s的保险期限",			// johnny contract extended
	u"取消%s的保险",
	u"%s的保险索赔",	// insurance claim for merc
	u"1日", 				// merc's contract extended for a day
	u"1周",				// merc's contract extended for a week
	u"2周",				// ... for 2 weeks
	u"采矿收入",
	u"", //String nuked
	u"买花",
	u"%s的医疗保证金的全额退款",
	u"%s的医疗保证金的部分退款",
	u"%s的医疗保证金没有退款",
	u"付给%s金钱",// %s is the name of the npc being paid
	u"支付给%s的佣金", 	// transfer funds to a merc
	u"%s退回的佣金",	 // transfer funds from a merc
	u"在%s训练民兵",	 // initial cost to equip a town's militia
	u"向%s购买了物品。", //is used for the Shop keeper interface.  The dealers name will be appended to the end of the string.
	u"%s存款",
	u"将装备卖给了当地人",
	u"工厂使用", // L"Facility Use", // HEADROCK HAM 3.6
	u"民兵保养", // L"Militia upkeep", // HEADROCK HAM 3.6
	u"释放俘虏所需的赎金", //L"Ransom for released prisoners",
	u"WHO data subscription",	// Flugente: disease TODO.Translate
	u"Payment to Kerberus",	// Flugente: PMC
};

STR16 pTransactionAlternateText[] =
{
	u"的保险",  		// insurance for a merc
	u"延长%s的合同一日。",	// entend mercs contract by a day
	u"延长%s的合同一周。",
	u"延长%s的合同两周。",
};

// helicopter pilot payment 

STR16 pSkyriderText[] =
{
	u"付给 Skyrider $%d",	// skyrider was paid an amount of money
	u"还欠 Skyrider $%d",	// skyrider is still owed an amount of money
	u"Skyrider 完成补给汽油",// skyrider has finished refueling
	u"",//unused
	u"",//unused
	u"Skyrider 已作好再次飞行的准备。", // Skyrider was grounded but has been freed
	u"Skyrider 没有乘客。如果你试图运送这个分区的佣兵，首先要分配他们进入“交通工具”－>“直升飞机”。",
};


// strings for different levels of merc morale

STR16 pMoralStrings[] =
{
	u"高涨",
	u"良好",
	u"稳定",
	u"低下",
	u"恐慌",
	u"糟糕",
};

// Mercs equipment has now arrived and is now available in Omerta or Drassen.

STR16 pLeftEquipmentString[] =
{ 
	u"%s的装备现在可以在Omerta (A9)获得。",
	u"%s的装备现在可以在Drassen (B13)获得。",
};

// Status that appears on the Map Screen

STR16 pMapScreenStatusStrings[] =
{
	u"生命",
	u"精力",
	u"士气",
	u"状态",	// the condition of the current vehicle (its "health")
	u"油量",	// the fuel level of the current vehicle (its "energy")
	u"毒性",	// Posion
	u"口渴",		// drink level
	u"饥饿",		// food level
};


STR16 pMapScreenPrevNextCharButtonHelpText[] =
{
	u"上一佣兵 (|L|e|f|t)",	//"Previous Merc (|L|e|f|t)", 			// previous merc in the list
	u"下一佣兵 (|R|i|g|h|t)",	//"Next Merc (|R|i|g|h|t)", 				// next merc in the list
};


STR16 pEtaString[] =
{
	u"耗时: ",				// eta is an acronym for Estimated Time of Arrival
};

STR16 pTrashItemText[] =
{
	u"你将不会再见到它了。你确定吗？",	 	// do you want to continue and lose the item forever
	u"这个物品看起来非常非常重要。你真的要扔掉它吗？",	// does the user REALLY want to trash this item
};


STR16 pMapErrorString[] = 
{
	u"小队不能行军，因为有人在睡觉。",

//1-5
	u"首先要回到地面，才能移动小队。",
	u"行军？那里是敌占区!",
	u"必须给佣兵分配小队或者交通工具才能开始行军。",
	u"你现在没有任何队员。", 	// you have no members, can't do anything
	u"佣兵无法遵从命令。",		// merc can't comply with your order
//6-10
	u"需要有人护送才能行军。请把他分进一个小队里。", // merc can't move unescorted .. for a male
	u"需要有人护送才能行军。请把她分进一个小队里。", // for a female
	u"佣兵尚未到达%s!",
	u"看来得先谈妥合同。",
	u"无法发出行军命令。目前有空袭。",
//11-15
	u"行军? 这里正在战斗中!",
	u"你在分区%s被血猫伏击了!",
	u"你刚刚进入了 %s 分区，这里是血猫的巢穴!", // HEADROCK HAM 3.6: Added argument.
	u"",
	u"在%s的SAM导弹基地被敌军占领了。",
//16-20
	u"在%s的矿井被敌军占领了。你的日收入下降为每日%s。",
	u"敌军未遭到抵抗，就占领了%s",
	u"至少有一名你的佣兵不能被分配这个任务。",
	u"%s无法加入%s，因为它已经满员了",
	u"%s无法加入%s，因为它太远了。",
//21-25
	u"在%s的矿井被敌军占领了!",
	u"敌军入侵了%s处的SAM导弹基地",
	u"敌军入侵了%s",
	u"敌军在%s出没。",
	u"敌军占领了%s.",
//26-30
	u"你的佣兵中至少有一人不能睡眠。",
	u"你的佣兵中至少有一人不能醒来。",
	u"训练完毕，才会出现民兵。",
	u"现在无法对%s下达行军命令。",
	u"不在城镇边界的民兵无法行军到另一个分区。",
//31-35
	u"你不能在%s拥有民兵。",
	u"车是空的，无法移动。!",
	u"%s受伤太严重了，无法行军!",
	u"你必须首先离开博物馆！",
	u"%s死了！",
//36-40
	u"%s无法转到%s因为它在移动中",
	u"%s无法那样进入交通工具",
	u"%s无法加入%s",
	u"在你雇佣新的佣兵前，你不能压缩时间。",
	u"车辆只能在公路上开！",
//41-45
	u"在佣兵移动时，你不能重新分配任务",
	u"车辆没油了！",
	u"%s太累了，以致不能行军。",
	u"车上没有人能够驾驶。",
	u"这个小队的佣兵现在不能移动。",
//46-50
	u"其他佣兵现在不能移动。",
	u"车辆被损坏得太严重了！",
	u"每个分区只能由两名佣兵来训练民兵。",
	u"没有遥控员，机器人无法移动。请把他们分配在同一个小队。",
};


// help text used during strategic route plotting
STR16 pMapPlotStrings[] =
{
	u"再点击一下目的地以确认你的最后路线，或者点击下一个分区以设置更多的路点。",
	u"行军路线已确认。",
	u"目的地未改变。",
	u"行军路线已取消。",
	u"行军路线已缩短。",
};


// help text used when moving the merc arrival sector
STR16 pBullseyeStrings[] =
{
	u"点击你想让佣兵着陆的分区。",
	u"好的。佣兵将在%s着陆",
	u"佣兵不能飞往那里，领空不安全!",
	u"取消。着陆分区未改变",
	u"%s上的领空现在不安全了!着陆分区被改为%s。",
};


// help text for mouse regions

STR16 pMiscMapScreenMouseRegionHelpText[] =
{
	u"进入存货屏幕 (|E|n|t|e|r)",
	u"扔掉物品",	//"Throw Item Away",
	u"离开存货屏幕 (|E|n|t|e|r)",
};



// male version of where equipment is left
STR16 pMercHeLeaveString[] =
{
	u"让%s把装备留在他现在所在的地方(%s)，或者在(%s)登机飞离，把装备留在那里?",
	u"%s要离开了，他的装备将被留在%s。",
};


// female version
STR16 pMercSheLeaveString[] =
{
	u"让%s把装备留在她现在所在的地方(%s)，或者在(%s)登机飞离，把装备留在那里?",
	u"%s要离开了，她的装备将被留在%s。",
};


STR16 pMercContractOverStrings[] =
{
	u"的合同到期了，所以他回家了。",
	u"的合同到期了，所以她回家了。",
	u"的合同中止了，所以他离开了。",
	u"的合同中止了，所以她离开了。",
	u"你欠了M.E.R.C.太多钱，所以%s离开了。",
};

// Text used on IMP Web Pages

// WDS: Allow flexible numbers of IMPs of each sex
//    note: I only updated the English text to remove "three" below
STR16 pImpPopUpStrings[] =
{
	u"无效的授权号",
	u"你试图重新开始整个测试。你确定吗？",
	u"请输入正确的全名和性别。",
	u"对你的财政状况的预先分析显示了你无法负担心理剖析的费用。",
	u"现在不是个有效的选择。",
	u"要进行心理剖析，你的队伍中必须至少留一个空位。",
	u"测试完毕。",
	u"无法从磁盘上读入I.M.P.人物数据。",
	u"你已经达到I.M.P.人物上限。",
	u"你已经达到I.M.P.该性别人物上限。",
	u"你无法支付此I.M.P.人物的费用。",	// 10
	u"新的I.M.P.人物加入了你的队伍。",
	u"你已经设置了最大数量的佣兵特性。",
};


// button labels used on the IMP site

STR16 pImpButtonText[] =
{
	u"关于我们",			// about the IMP site
	u"开始",		// begin profiling
	u"特长",		// personality section
	u"属性", 		// personal stats/attributes section
	u"外表", 			// changed from portrait - SANDRO
	u"嗓音%d",		// the voice selection
	u"完成",		// done profiling
	u"重新开始",	// start over profiling
	u"是的，我选择了高亮突出的回答。",
	u"是",
	u"否",
	u"结束",			// finished answering questions
	u"上一个",			// previous question..abbreviated form
	u"下一个", 			// next question
	u"是的，我确定。",	// yes, I am certain
	u"不，我想重新开始。",
	u"是",
	u"否",
	u"后退",		// back one page
	u"取消",		// cancel selection
	u"是的，我确定。",
	u"不，让我再看看。",
	u"注册",			// the IMP site registry..when name and gender is selected
	u"分析...", 		// analyzing your profile results
	u"完成",
	u"性格", // Change from "Voice" - SANDRO
	u"无",	//"None",
};

STR16 pExtraIMPStrings[] =
{
	// These texts have been also slightly changed - SANDRO
	u"选择完角色性格特征之后，接着选择您所掌握的技能。",
	u"最后调整好你的各项属性值完成整个自创角色过程。",
	u"开始实际分析，请先选择头像、声音和颜色。",
	u"初步阶段完成，现在开始角色性格特征分析部分。",
};

STR16 pFilesTitle[] =
{
  u"文件查看器",
};

STR16 pFilesSenderList[] =
{
  u"侦察报告",
	u"1号通缉令",
	u"2号通缉令",
	u"3号通缉令",
	u"4号通缉令",
	u"5号通缉令",
	u"6号通缉令",
};

// Text having to do with the History Log

STR16 pHistoryTitle[] =
{
	u"日志",
};

STR16 pHistoryHeaders[] =
{
	u"日",		// the day the history event occurred
	u"页数",	// the current page in the history report we are in
	u"日数",	// the days the history report occurs over
	u"位置",	// location (in sector) the event occurred
	u"事件",	// the event label
};

// Externalized to "TableData\History.xml"
/*
// various history events
// THESE STRINGS ARE "HISTORY LOG" STRINGS AND THEIR LENGTH IS VERY LIMITED.
// PLEASE BE MINDFUL OF THE LENGTH OF THESE STRINGS. ONE WAY TO "TEST" THIS
// IS TO TURN "CHEAT MODE" ON AND USE CONTROL-R IN THE TACTICAL SCREEN, THEN
// GO INTO THE LAPTOP/HISTORY LOG AND CHECK OUT THE STRINGS. CONTROL-R INSERTS
// MANY (NOT ALL) OF THE STRINGS IN THE FOLLOWING LIST INTO THE GAME.
STR16 pHistoryStrings[] =
{
	L"",																						// leave this line blank
	//1-5
	L"从A.I.M雇佣了%s。",
	L"从M.E.R.C雇佣了%s。",
	L"%s死了。",	//"%s died.", 															// merc was killed
	L"在M.E.R.C开户。",
	L"接受Enrico Chivaldori的委托",	//"Accepted Assignment From Enrico Chivaldori",
	//6-10
	L"IMP已生成",
	L"为%s购买保险。",
	L"取消%s的保险合同。",
	L"收到%s的保险索赔。",
	L"延长一日%s的合同。",
	//11-15
	L"延长一周%s的合同。",
	L"延长两周%s的合同。",
	L"%s被解雇了。",
	L"%s退出了。",
	L"开始任务。",
	//16-20
	L"完成任务。",
	L"和%s的矿主交谈",
	L"解放了%s",
	L"启用作弊",
	L"食物会在明天送达Omerta",
	//21-25
	L"%s离队并成为了Daryl Hick的妻子",
	L"%s的合同到期了。",
	L"招募了%s。",
	L"Enrico抱怨进展缓慢",
	L"战斗胜利",
	//26-30
	L"%s的矿井开始缺乏矿石",
	L"%s的矿井采完了矿石",
	L"%s的矿井关闭了",	//"%s mine was shut down",
	L"%s的矿井复工了",
	L"发现一个叫Tixa的监狱。",
	//31-35
	L"打听到一个叫Orta的秘密武器工厂。",
	L"在Orta的科学家捐赠了大量的火箭枪。",
	L"Deidranna女王在利用死尸做某些事情。",
	L"Frank谈到了在San Mona的拳击比赛。",
	L"一个病人说他在矿井里看到了一些东西。",
	//36-40
	L"遇到一个叫Devin的人，他出售爆炸物。",
	L"偶遇Mike，前AIM名人！",
	L"遇到Tony，他做武器买卖。",
	L"从Krott中士那里得到一把火箭枪。",
	L"把Angel皮衣店的契约给了Kyle。",
	//41-45
	L"Madlab提议做一个机器人。",
	L"Gabby能制作对付虫子的隐形药。",
	L"Keith歇业了。",
	L"Howard给Deidranna女王提供氰化物。",
	L"遇到Keith -Cambria的杂货商。",
	//46-50
	L"遇到Howrd，一个在Balime的医药商。",
	L"遇到Perko，他开了一家小修理档口。。",
	L"遇到在Balime的Sam，他有一家五金店。",
	L"Franz做电子产品和其他货物的生意。",
	L"Arnold在Grumm开了一家修理店。",
	//51-55
	L"Fredo在Grumm修理电子产品。",
	L"收到在Balime的有钱人的捐款。",
	L"遇到一个叫Jake的废品商人。",
	L"一个流浪者给了我们一张电子钥匙卡。",
	L"贿赂了Walter，让他打开地下室的门。",
	//56-60
	L"如果Dave有汽油，他会免费进行加油。",
	L"贿赂Pablo。",
	L"Kingping拿回了San Mona矿井中的钱。",
	L"%s赢了拳击赛",
	L"%s输了拳击赛",
	//61-65
	L"%s丧失了拳击赛的参赛资格",
	L"在废弃的矿井里找到一大笔钱。",
	L"遭遇Kingpin派出的杀手。",
	L"该分区失守",	//ENEMY_INVASION_CODE
	L"成功防御该分区",
	//66-70
	L"作战失败",			//ENEMY_ENCOUNTER_CODE
	L"致命的伏击",		//ENEMY_AMBUSH_CODE
	L"杀光了敌军的伏兵",
	L"攻击失败",		//ENTERING_ENEMY_SECTOR_CODE
	L"攻击成功！",
	//71-75
	L"异形攻击",		//CREATURE_ATTACK_CODE
	L"被血猫吃掉了",	//BLOODCAT_AMBUSH_CODE
	L"宰掉了血猫",
	L"%s被干掉了",
	L"把一个恐怖分子的头颅给了Carmen。",
	//76-80
	L"Slay走了",
	L"干掉了%s",
	L"碰到了 Waldo - 飞机机械师。",//L"Met Waldo - aircraft mechanic.",
	L"直升机维修开始. 预计时间: %d 小时(s)。",//L"Helicopter repairs started. Estimated time: %d hour(s).",
};
*/

STR16 pHistoryLocations[] =
{
	u"N/A",						// N/A is an acronym for Not Applicable
};

// icon text strings that appear on the laptop

STR16 pLaptopIcons[] =
{
	u"邮箱",
	u"网页",
	u"财务",
	u"人事",
	u"日志",
	u"文件",
	u"关闭",
	u"sir-FER 4.0 简体中文版",		// our play on the company name (Sirtech) and web surFER
};

// bookmarks for different websites
// IMPORTANT make sure you move down the Cancel string as bookmarks are being added

STR16 pBookMarkStrings[] =
{
	u"A.I.M.",
	u"Bobby Ray's",
	u"I.M.P",
	u"M.E.R.C.",
	u"公墓",
	u"花店",
	u"M.I.S 保险公司",
	u"取消",
	u"百科全书",
	u"简报室",
	u"战役历史",
	u"MeLoDY",
	u"WHO",
	u"Kerberus",
};

STR16 pBookmarkTitle[] =
{
	u"收藏夹",
	u"右击以放进收藏夹，便于以后访问本页面。",
};

// When loading or download a web page

STR16 pDownloadString[] =
{
	u"下载...",
	u"重载...",
};

//This is the text used on the bank machines, here called ATMs for Automatic Teller Machine

STR16 gsAtmSideButtonText[] =
{
	u"好的",
	u"拿取",		// take money from merc
	u"给予",		//give money to merc
	u"取消",		// cancel transaction
	u"清除",		//clear amount being displayed on the screen
};

STR16 gsAtmStartButtonText[] =
{
	u"转帐 $",  	// transfer money to merc -- short form
	u"状态",			// view stats of the merc
	u"物品清单", 			// view the inventory of the merc
	u"雇佣合同",
};

STR16 sATMText[ ]=
{
	u"转帐？",		// transfer funds to merc?
	u"确定？",		// are we certain?
	u"输入金额",		// enter the amount you want to transfer to merc
	u"选择类型",	// select the type of transfer to merc
	u"资金不足",  //not enough money to transfer to merc
	u"必须是$10的倍数", // transfer amount must be a multiple of $10
};

// Web error messages. Please use foreign language equivilant for these messages. 
// DNS is the acronym for Domain Name Server
// URL is the acronym for Uniform Resource Locator

STR16 pErrorStrings[] =
{
	u"错误",
	u"服务器没有DNS入口。",
	u"请检查URL地址，再次尝试连接。",
	u"好的",
	u"主机连接时断时续。预计需要较长的传输时间。",
};


STR16 pPersonnelString[] =
{
	u"佣兵: ", 			// mercs we have
};


STR16 pWebTitle[ ]=
{
	u"sir-FER 4.0 简体中文版",		// our name for the version of the browser, play on company name
};


// The titles for the web program title bar, for each page loaded

STR16 pWebPagesTitles[] =
{
	u"A.I.M.",
	u"A.I.M. 成员",
	u"A.I.M. 肖像",		// a mug shot is another name for a portrait
	u"A.I.M. 排序",
	u"A.I.M.",
	u"A.I.M. 前成员",
	u"A.I.M. 规则",
	u"A.I.M. 历史",
	u"A.I.M. 链接",
	u"M.E.R.C.",
	u"M.E.R.C. 账号",
	u"M.E.R.C. 注册",
	u"M.E.R.C. 索引",
	u"Bobby Ray 商店",
	u"Bobby Ray - 枪械",
	u"Bobby Ray - 弹药",
	u"Bobby Ray - 护甲",
	u"Bobby Ray - 杂货",	//"Bobby Ray's - Misc",							//misc is an abbreviation for miscellaneous
	u"Bobby Ray - 二手货",
	u"Bobby Ray - 邮购",
	u"I.M.P.",
	u"I.M.P.",
	u"联合花卉服务公司",
	u"联合花卉服务公司 - 花卉",
	u"联合花卉服务公司 - 订单",
	u"联合花卉服务公司 - 贺卡",
	u"Malleus, Incus & Stapes 保险公司",
	u"信息",
	u"合同",
	u"评论",
	u"McGillicutty 公墓",
	u"",
	u"无法找到URL",
	u"%s新闻发布会 - 战役总结",
	u"%s新闻发布会 - 战役报告",
	u"%s新闻发布会 - 最新消息",
	u"%s新闻发布会 - 关于我们",
	u"Mercs Love or Dislike You - Home",				// TODO.Translate
	u"Mercs Love or Dislike You - Analyze a team",
	u"Mercs Love or Dislike You - Pairwise comparison",
	u"Mercs Love or Dislike You - About us",
	u"WHO - About WHO",
	u"WHO - Disease in Arulco",
	u"WHO - Helpful Tips",
	u"Kerberus - About Us",
	u"Kerberus - Hire a Team",
	u"Kerberus - Individual Contracts",
	u"Bobby Ray - 最近的运货",
	u"百科全书",
	u"百科全书 - 数据",
	u"简报室",
	u"简报室 - 数据",
	u"简报室",
	u"A.I.M. 前成员",
};

STR16 pShowBookmarkString[] =
{
	u"Sir 帮助",//L"Sir-Help",
	u"再次点击页面以放进收藏夹。",
};

STR16 pLaptopTitles[] =
{
	u"邮箱",
	u"文件查看器",
	u"人事",
	u"帐簿",
	u"日志",
};

STR16 pPersonnelDepartedStateStrings[] =
{
	//reasons why a merc has left.
	u"阵亡",
	u"解雇",
	u"其他: ",
	u"结婚",
	u"合同到期",
	u"退出",
};
// personnel strings appearing in the Personnel Manager on the laptop

STR16 pPersonelTeamStrings[] =
{
	u"当前成员: ",
	u"离队成员: ",
	u"每日花费: ",
	u"最高日薪: ",
	u"最低日薪: ",
	u"行动中牺牲: ",
	u"解雇: ",
	u"其他: ",
};


STR16 pPersonnelCurrentTeamStatsStrings[] =
{
	u"最低",
	u"平均",
	u"最高",
};


STR16 pPersonnelTeamStatsStrings[] =
{
	u"生命",
	u"敏捷",
	u"灵巧",
	u"力量",
	u"领导",
	u"智慧",
	u"级别",
	u"枪法",
	u"机械",
	u"爆破",
	u"医疗",
};


// horizontal and vertical indices on the map screen

STR16 pMapVertIndex[] =
{
	u"X",
	u"A",
	u"B",
	u"C",
	u"D",
	u"E",
	u"F",
	u"G",
	u"H",
	u"I",
	u"J",
	u"K",
	u"L",
	u"M",
	u"N",
	u"O",
	u"P",
};

STR16 pMapHortIndex[] =
{
	u"X",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"7",
	u"8",
	u"9",
	u"10",
	u"11",
	u"12",
	u"13",
	u"14",
	u"15",
	u"16",
};

STR16 pMapDepthIndex[] =
{
	u"",
	u"-1",
	u"-2",
	u"-3",
};

// text that appears on the contract button

STR16 pContractButtonString[] =
{
	u"合同",
};

// text that appears on the update panel buttons

STR16 pUpdatePanelButtons[] =
{
	u"继续",
	u"停止",
};

// Text which appears when everyone on your team is incapacitated and incapable of battle

CHAR16 LargeTacticalStr[][ LARGE_STRING_LENGTH ] =
{
	u"你在这个地区战败了！",
	u"敌人冷酷无情地处死了你的队员！",
	u"你的昏迷的队员被俘虏了！",
	u"你的队员成了敌军的俘虏。",
};


//Insurance Contract.c
//The text on the buttons at the bottom of the screen.

STR16			InsContractText[] =
{
	u"上一页",
	u"下一页",
	u"接受",
	u"清除",
};



//Insurance Info
// Text on the buttons on the bottom of the screen

STR16		InsInfoText[] = 
{ 
	u"上一页",
	u"下一页",
};



//For use at the M.E.R.C. web site. Text relating to the player's account with MERC

STR16			MercAccountText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"支付",
	u"主页",
	u"账号: ",
	u"佣兵",
	u"日数",
	u"日薪",	//5
	u"索价",
	u"合计: ",
	u"你确定要支付%s吗？",
};

// Merc Account Page buttons
STR16			MercAccountPageText[] = 
{
	// Text on the buttons on the bottom of the screen
	u"上一页",
  u"下一页",
};


//For use at the M.E.R.C. web site. Text relating a MERC mercenary


STR16			MercInfo[] =
{
	u"生命",
	u"敏捷",
	u"灵巧",
	u"力量",
	u"领导",
	u"智慧",
	u"级别",
	u"枪法",
	u"机械",
	u"爆破",
	u"医疗",

	u"上一位",	//"Previous",
	u"雇佣",	//"Hire",
	u"下一位",	//"Next",
	u"附加信息",	//"Additional Info",
	u"主页",	//"Home",
	u"已雇佣",	//"Hired",
	u"日薪: ",	//"Salary:",
	u"每日",	//"per Day",
	u"装备: ",	//"Gear:",
	u"合计: ",	//"Total:",
	u"阵亡",	//"Deceased",

	u"你的队伍已经满员了。",	//L"You have a full team of mercs already.",
	u"购买装备？",	//"Buy Equipment?",	
	u"不可雇佣",	//"Unavailable",
	u"未结账单", //L"Unsettled Bills",
	u"生平", //L"Bio",
	u"物品", //L"Inv",
};



// For use at the M.E.R.C. web site. Text relating to opening an account with MERC

STR16			MercNoAccountText[] =
{
	//Text on the buttons at the bottom of the screen
	u"开户",	//"Open Account",
	u"取消",	//"Cancel",
	u"你没有帐户。你希望开一个吗？",	//"You have no account.  Would you like to open one?",
};



// For use at the M.E.R.C. web site. MERC Homepage

STR16			MercHomePageText[] =
{
	//Description of various parts on the MERC page
	u"Speck T. Kline, 创办者和所有权拥有者",
	u"开户点击这里",	//"To open an account press here",
	u"查看帐户点击这里",	//"To view account press here",
	u"查看文件点击这里",	//"To view files press here",
	// The version number on the video conferencing system that pops up when Speck is talking
	u"Speck Com v3.2",
	u"转账失败，暂无可用资金。",
};

// For use at MiGillicutty's Web Page.

STR16			sFuneralString[] =
{
	u"McGillicutty公墓: 1983开业，办理家庭悼念业务。",
	u"葬礼部经理兼A.I.M.前佣兵 Murray \"Pops\" McGillicutty是一名经验丰富、业务熟练的殡仪业者。",
	u"Pops跟死亡和葬礼打了一辈子交道，他非常熟悉该业务。",
	u"McGillicutty公墓提供各种各样的悼念服务: 从可以依靠着哭泣的肩膀到对严重变形的遗体做美容美体服务。",
	u"McGillicutty公墓是你所爱的人的安息地。",

	// Text for the various links available at the bottom of the page
	u"献花",
	u"骨灰盒",
	u"火葬服务",
	u"安排葬礼",
	u"葬礼规则",

	// The text that comes up when you click on any of the links ( except for send flowers ).
	u"很抱歉，由于家里有人去世，本网站的剩余部分尚未完成。一旦解决了宣读遗嘱和财产分配问题，本网站会尽快建设好。",
	u"很抱歉，但是，现在还是测试期间，请以后再来访问。",
};

// Text for the florist Home page

STR16			sFloristText[] = 
{
	//Text on the button on the bottom of the page

	u"花卉",

	//Address of United Florist

	u"\"我们空投至任何地区\"",//L"\"We air-drop anywhere\"",
	u"1-555-SCENT-ME",
	u"333 NoseGay Dr, Seedy City, CA USA 90210",
	u"http://www.scent-me.com",

	// detail of the florist page

	u"我们快速高效!",
	u"保证把鲜花在第二天送到世界上大部分地区，但有少量限制。",
	u"保证价格是世界上最低廉的!",
	u"向我们反应比我们价格更低的送花服务广告，我们会送你一打绝对免费的玫瑰。",
	u"自从1981年来，我们送植物、送动物、送鲜花。",
	u"我们雇请了被颁发过勋章的前轰炸机飞行员，他们能把你的鲜花空投在指定位置的十英里半径内。总是这样 - 每次这样!",
	u"让我们满足你对鲜花的品位。",
	u"让Bruce，我们的世界闻名的花卉设计师，从我们的花房里为你亲手摘取最新鲜、最优质的花束。",
	u"还有请记住，如果我们没有你要的花，我们能种出来 - 很快!",
};



//Florist OrderForm

STR16			sOrderFormText[] = 
{
	//Text on the buttons

	u"后退",	//"Back",
	u"发送",	//"Send",
	u"清除",	//"Clear",
	u"花卉",	//"Gallery",

	u"花卉名称: ",			//"Name of Bouquet:",
	u"价格: ",			//"Price:",//5
	u"订单号: ",			//"Order Number:",
	u"送货日期",			//"Delivery Date",
	u"第二天",			//"next day",
	u"慢慢送去",			//"gets there when it gets there",
	u"送货目的地",			//"Delivery Location",//10
	u"额外服务",			//"Additional Services",
	u"变形的花卉($10)",		//"Crushed Bouquet($10)",
	u"黑玫瑰($20)",			//"Black Roses($20)",
	u"枯萎的花卉($10)",		//"Wilted Bouquet($10)",
	u"水果蛋糕(如果有的话)($10)",	//"Fruit Cake (if available)($10)",	//15
	u"私人密语: ",			//"Personal Sentiments:",
	u"你写的话不能多于75字。",
	u"...或者选择我们提供的",	//L"...or select from one of our",

	u"标准贺卡",			//"STANDARDIZED CARDS",
	u"传单信息",			//"Billing Information",	//20

	//The text that goes beside the area where the user can enter their name

	u"姓名: ",				//"Name:",
};




//Florist Gallery.c

STR16		sFloristGalleryText[] =
{
	//text on the buttons

	u"上一页",	//abbreviation for previous
	u"下一页",	//abbreviation for next

	u"点击你想要订购的花卉。",
	u"请注意: 为了防止运输中的枯萎和变形，每束花另收$10包装费。",

	//text on the button

	u"主页",	//"Home",
};

//Florist Cards

STR16			sFloristCards[] =
{
	u"请点击你想要订购的贺卡",	//"Click on your selection",
	u"后退",			//"Back",
};



// Text for Bobby Ray's Mail Order Site

STR16			BobbyROrderFormText[] = 
{
	u"订单",		//"Order Form",		//Title of the page
	u"数量",			//"Qty",			// The number of items ordered
	u"重量 （%s）",		//"Weight (%s)",	// The weight of the item
	u"物品名称",		//"Item Name",		// The name of the item
	u"物品单价",		//"Unit Price",			// the item's weight
	u"总价",		//"Total",		//5	// The total price of all of items of the same type
	u"全部物品总价",		//"Sub-Total",		// The sub total of all the item totals added
	u"运费 (视目的地而定)",	//	"S&H (See Delivery Loc.)",	// S&H is an acronym for Shipping and Handling
	u"全部费用",		//"Grand Total",		// The grand total of all item totals + the shipping and handling
	u"送货目的地",	//"Delivery Location",
	u"运输速度",	//"Shipping Speed",		//10	// See below
	u"运费(每%s)",	//"Cost (per %s.)",		// The cost to ship the items
	u"连夜速递",	//"Overnight Express",		// Gets deliverd the next day
	u"2工作日",	//"2 Business Days",		// Gets delivered in 2 days
	u"标准服务",	//"Standard Service",		// Gets delivered in 3 days
	u"清除订单",		//"Clear Order",	//15// Clears the order page
	u"确认订单",	//"Accept Order",		// Accept the order
	u"后退",		//"Back",	// text on the button that returns to the previous page
	u"主页",		//"Home",	// Text on the button that returns to the home page
	u"*代表二手货",	//"* Denotes Used Items",	// Disclaimer stating that the item is used
	u"你无法支付所需费用。",	//"You can't afford to pay for this.",		//20	// A popup message that to warn of not enough money
	u"<无>",		//"<NONE>",		// Gets displayed when there is no valid city selected
	u"你确定要把该订单里订购的物品送往%s吗?",	//"Are you sure you want to send this order to %s?",	// A popup that asks if the city selected is the correct one
	u"包裹重量**",	//"Package Weight**",		// Displays the weight of the package
	u"** 最小重量: ",		//"** Min. Wt.",			// Disclaimer states that there is a minimum weight for the package
	u"运货",		//"Shipments",
};

STR16			BobbyRFilter[] =
{
	// Guns
	u"手枪", //"Pistol",
	u"自动手枪", //"M. Pistol",
	u"冲锋枪", //"SMG",
	u"歩枪", //"Rifle",
	u"狙击歩枪", //"SN Rifle",
	u"突击歩枪", //"AS Rifle",
	u"机枪", //"MG",
	u"霰弹枪", //"Shotgun",
	u"重武器", //"Heavy W.",

	// Ammo
	u"手枪", //"Pistol",
	u"自动手枪", //"M. Pistol",
	u"冲锋枪", //"SMG",
	u"歩枪", //"Rifle",
	u"狙击歩枪", //"SN Rifle",
	u"突击歩枪", //"AS Rifle",
	u"机枪", //"MG",
	u"霰弹枪", //"Shotgun",

	// Used
	u"枪械", //"Guns",
	u"护甲", //"Armor",
	u"携行具", //"LBE Gear",
	u"杂货", //"Misc",

	// Armour
	u"头盔", //"Helmets",
	u"防弹衣", //"Vests",
	u"作战裤", //"Leggings",
	u"防弹板", //"Plates",

	// Misc
	u"刀具", //"Blades",
	u"飞刀", //"Th. Knives",
	u"格斗武器", //"Blunt W.",
	u"手雷/榴弹", //"Grenades",
	u"炸药", //"Bombs",
	u"医疗用品", //"Med. Kits",
	u"工具套装", //"Kits",
	u"头部装备", //"Face Items",
	u"携行具", //"LBE Gear",
	u"瞄镜", // Madd: new BR filters
	u"握把/LAM",
	u"消音等",
	u"枪托",
	u"弹夹/握把",
	u"其他附件",
	u"其他", //"Misc.",
};


// This text is used when on the various Bobby Ray Web site pages that sell items

STR16			BobbyRText[] = 
{
	u"订购",				//"To Order",	// Title
	// instructions on how to order
	u"请点击该物品。如果要订购多件，请连续点击。右击以减少要订购的数量。一旦选好了你要订购的，请前往订单页面。",

	//Text on the buttons to go the various links

	u"上一页",	//"Previous Items",		//
	u"枪械",	//"Guns", 			//3
	u"弹药",	//"Ammo",			//4
	u"护甲",	//"Armor",			//5
	u"杂货",	//"Misc.",			//6	//misc is an abbreviation for miscellaneous
	u"二手货",	//"Used",			//7
	u"下一页",	//"More Items",
	u"订货单",	//"ORDER FORM",
	u"主页",	//"Home",			//10

	//The following 2 lines are used on the Ammunition page.  
	//They are used for help text to display how many items the player's merc has
	//that can use this type of ammo

	u"你的队伍有",		//"Your team has",//11
	u"件可使用该类型弹药的武器", 	//"weapon(s) that use this type of ammo", //12

	//The following lines provide information on the items

	u"重量: ",	//"Weight:",		// Weight of all the items of the same type
	u"口径: ",	//"Cal:",			// the caliber of the gun
	u"载弹量: ",	//"Mag:",			// number of rounds of ammo the Magazine can hold
	u"射程: ",	//"Rng:",			// The range of the gun
	u"杀伤力: ",	//"Dam:",			// Damage of the weapon
	u"射速: ",	//"ROF:",			// Weapon's Rate Of Fire, acronym ROF
	u"AP: ",	//L"AP:",				// Weapon's Action Points, acronym AP
	u"晕眩: ",	//L"Stun:",			// Weapon's Stun Damage
	u"防护: ",	//L"Protect:",		// Armour's Protection
	u"伪装: ",	//L"Camo:",			// Armour's Camouflage
	u"单价: ",	//"Cost:",			// Cost of the item
	u"库存: ",	//"In stock:",			// The number of items still in the store's inventory
	u"购买量: ",	//"Qty on Order:",		// The number of items on order
	u"已损坏",	//"Damaged",			// If the item is damaged
	u"重量: ",	//"Weight:",			// the Weight of the item
	u"小计: ",	//"SubTotal:",			// The total cost of all items on order
	u"* ％ 可用",	//"* %% Functional",		// if the item is damaged, displays the percent function of the item

	//Popup that tells the player that they can only order 10 items at a time

	u"靠!  我们这里的在线订单一次只接受" ,//First part
	u"件物品的订购。如果你想要订购更多东西（我们希望如此），请接受我们的歉意，再开一份订单。",

	// A popup that tells the user that they are trying to order more items then the store has in stock

	u"抱歉，这种商品我们现在正在进货。请稍后再来订购。",

	//A popup that tells the user that the store is temporarily sold out

	u"抱歉，这种商品我们现在缺货。",

};


// Text for Bobby Ray's Home Page

STR16			BobbyRaysFrontText[] =
{
	//Details on the web site

	u"这里有最新最火爆的军火供应",	//"This is the place to be for the newest and hottest in weaponry and military supplies",
	u"我们提供硬件满足您所有破坏欲望！",	//"We can find the perfect solution for all your explosives needs",
	u"二手货",	//"Used and refitted items",

	//Text for the various links to the sub pages

	u"杂货",	//"Miscellaneous",
	u"枪械",	//"GUNS",
	u"弹药",	//"AMMUNITION",		//5
	u"护甲",	//"ARMOR",

	//Details on the web site

	u"独此一家，别无分店。",	//"If we don't sell it, you can't get it!",
	u"网站建设中",	//"Under Construction",
};



// Text for the AIM page.
// This is the text used when the user selects the way to sort the aim mercanaries on the AIM mug shot page

STR16			AimSortText[] =
{
	u"A.I.M成员",	//"A.I.M. Members",				// Title
	// Title for the way to sort
	u"排序: ",	//"Sort By:",

	// sort by...

	u"薪金",	//"Price",
	u"级别",	//"Experience",
	u"枪法",	//"Marksmanship",
	u"机械",	//"Mechanical",
	u"爆破",	//"Explosives",
	u"医疗",	//"Medical",
	u"生命",	//"Health",
	u"敏捷",	//"Agility",
	u"灵巧",	//"Dexterity",
	u"力量",	//"Strength",
	u"领导",	//"Leadership",
	u"智慧",	//"Wisdom",
	u"姓名",	//"Name",

	//Text of the links to other AIM pages

	u"查看佣兵的肖像索引",	//"View the mercenary mug shot index",
	u"查看单独的佣兵档案",	//"Review the individual mercenary's file",
	u"浏览A.I.M前成员",	//"Browse the A.I.M. Alumni Gallery",

	// text to display how the entries will be sorted

	u"升序",	//"Ascending",
	u"降序",	//"Descending",
};


//Aim Policies.c
//The page in which the AIM policies and regulations are displayed

STR16		AimPolicyText[] =
{
	// The text on the buttons at the bottom of the page

	u"上一页",	//"Previous Page",
	u"AIM主页",	//"AIM HomePage",
	u"规则索引",	//"Policy Index",
	u"下一页",	//"Next Page",
	u"不同意",	//Disagree",
	u"同意",	//"Agree",
};



//Aim Member.c
//The page in which the players hires AIM mercenaries

// Instructions to the user to either start video conferencing with the merc, or to go the mug shot index

STR16			AimMemberText[] =
{
	u"鼠标左击",	//"Left Click",
	u"联系佣兵。",	//"to Contact Merc.",
	u"鼠标右击",	//"Right Click",
	u"回到肖像索引。",	//"for Mug Shot Index.",
};

//Aim Member.c
//The page in which the players hires AIM mercenaries

STR16			CharacterInfo[] =
{
	// The various attributes of the merc

	u"生命",
	u"敏捷",
	u"灵巧",
	u"力量",
	u"领导",
	u"智慧",
	u"级别",
	u"枪法",
	u"机械",
	u"爆破",
	u"医疗",

	// the contract expenses' area

	u"费用",	//"Fee",
	u"合同",	//"Contract",
	u"一日",	//"one day",
	u"一周",	//"one week",
	u"两周",	//"two weeks",

	// text for the buttons that either go to the previous merc, 
	// start talking to the merc, or go to the next merc

	u"上一位",	//"Previous",
	u"联系",	//"Contact",
	u"下一位",	//"Next",

	u"附加信息",	//"Additional Info",				// Title for the additional info for the merc's bio
	u"现役成员",	//"Active Members",		//20		// Title of the page
	u"可选装备: ",	//"Optional Gear:",				// Displays the optional gear cost
	u"装备",	//tais: Displays the optional gear cost in nsgi, this moved and can have only a small room, so just make it "gear" without extra's
	u"所需医疗保证金",	//"MEDICAL deposit required",			// If the merc required a medical deposit, this is displayed
	u"装备1",				// Text on Starting Gear Selection Button 1
	u"装备2",				// Text on Starting Gear Selection Button 2
	u"装备3",				// Text on Starting Gear Selection Button 3
	u"装备4",				// Text on Starting Gear Selection Button 4
	u"装备5",				// Text on Starting Gear Selection Button 5
};


//Aim Member.c
//The page in which the player's hires AIM mercenaries

//The following text is used with the video conference popup

STR16			VideoConfercingText[] =
{
	u"合同总价: ",	//"Contract Charge:",				//Title beside the cost of hiring the merc

	//Text on the buttons to select the length of time the merc can be hired

	u"一日",	//"One Day",
	u"一周",	//"One Week",
	u"两周",	//"Two Weeks",

	//Text on the buttons to determine if you want the merc to come with the equipment 

	u"不买装备",	//"No Equipment",
	u"购买装备",	//"Buy Equipment",

	// Text on the Buttons

	u"转帐",	//"TRANSFER FUNDS",			// to actually hire the merc
	u"取消",	//"CANCEL",				// go back to the previous menu
	u"雇佣",	//"HIRE",				// go to menu in which you can hire the merc
	u"挂断",	//"HANG UP",				// stops talking with the merc
	u"完成",	//"OK",
	u"留言",	//"LEAVE MESSAGE",			// if the merc is not there, you can leave a message

	//Text on the top of the video conference popup

	u"视频通讯: ",	//"Video Conferencing with",
	u"建立连接……",	//"Connecting. . .",

	u"包括医保",	//"with medical"			// Displays if you are hiring the merc with the medical deposit
};



//Aim Member.c
//The page in which the player hires AIM mercenaries

// The text that pops up when you select the TRANSFER FUNDS button

STR16			AimPopUpText[] =
{
	u"电子转帐成功",	//"ELECTRONIC FUNDS TRANSFER SUCCESSFUL",	// You hired the merc
	u"无法处理转帐",	//"UNABLE TO PROCESS TRANSFER",		// Player doesn't have enough money, message 1
	u"资金不足",	//"INSUFFICIENT FUNDS",				// Player doesn't have enough money, message 2

	// if the merc is not available, one of the following is displayed over the merc's face

	u"执行任务中",	//"On Assignment"
	u"请留言",	//"Please Leave Message",
	u"阵亡",	//"Deceased",

	//If you try to hire more mercs than game can support

	u"你的队伍已经满员了。",	//L"You have a full team of mercs already.",

	u"预录消息",	//"Pre-recorded message",
	u"留言已记录",	//"Message recorded",
};


//AIM Link.c

STR16			AimLinkText[] =
{
	u"A.I.M 链接",//	L"A.I.M. Links",	//The title of the AIM links page
};



//Aim History

// This page displays the history of AIM

STR16			AimHistoryText[] =
{
	u"A.I.M 历史",	//"A.I.M. History",					//Title

	// Text on the buttons at the bottom of the page

	u"上一页",	//"Previous Page",
	u"主页",	//"Home",
	u"A.I.M 前成员",	//"A.I.M. Alumni",
	u"下一页",	//"Next Page",
};


//Aim Mug Shot Index

//The page in which all the AIM members' portraits are displayed in the order selected by the AIM sort page.

STR16			AimFiText[] =
{
	// displays the way in which the mercs were sorted

	u"薪金",	//"Price",
	u"级别",	//"Experience",
	u"枪法",	//"Marksmanship",
	u"机械",	//"Mechanical",
	u"爆破",	//"Explosives",
	u"医疗",	//"Medical",
	u"生命",	//"Health",
	u"敏捷",	//"Agility",
	u"灵巧",	//"Dexterity",
	u"力量",	//"Strength",
	u"领导",	//"Leadership",
	u"智慧",	//"Wisdom",
	u"姓名",	//"Name",

	// The title of the page, the above text gets added at the end of this text

	u"根据%s升序排列的A.I.M成员",	//"A.I.M. Members Sorted Ascending By %s",
	u"根据%s降序排列的A.I.M成员",	//"A.I.M. Members Sorted Descending By %s",

	// Instructions to the players on what to do

	u"鼠标左击",	//"Left Click",
	u"选择佣兵。",	//"To Select Merc",			//10
	u"鼠标右击",	//"Right Click",
	u"回到排序选项。",	//"For Sorting Options",

	// Gets displayed on top of the merc's portrait if they are...

	u"离开",	//"Away",
	u"阵亡",	//"Deceased",						//14
	u"任务中",	//"On Assign",
};



//AimArchives.
// The page that displays information about the older AIM alumni merc... mercs who are no longer with AIM

STR16			AimAlumniText[] =
{
	// Text of the buttons

	u"第一页",
	u"第二页",
	u"第三页",

	u"A.I.M 前成员",

	u"完成",
	u"下一页",
};






//AIM Home Page

STR16			AimScreenText[] =
{
	// AIM disclaimers

	u"A.I.M. 和 A.I.M. 图标在世界大多数国家已经注册。",
	u"版权所有，仿冒必究。",
	u"Copyright 1998-1999 A.I.M., Ltd.  All rights reserved.",

	//Text for an advertisement that gets displayed on the AIM page

	u"联合花卉服务公司",
	u"\"我们将花空运到任何地方\"",				//10
	u"把活干好",
	u"... 第一次",
	u"枪械和杂货，只此一家，别无分店。",
};


//Aim Home Page

STR16			AimBottomMenuText[] =
{
	//Text for the links at the bottom of all AIM pages
	u"主页",	//"Home",
	u"成员",	//"Members",
	u"前成员",	//"Alumni",
	u"规则",	//"Policies",
	u"历史",	//"History",
	u"链接",	//"Links",
};



//ShopKeeper Interface
// The shopkeeper interface is displayed when the merc wants to interact with 
// the various store clerks scattered through out the game.

STR16 SKI_Text[ ] = 
{
	u"库存商品",	//"MERCHANDISE IN STOCK",	//Header for the merchandise available
	u"页面",			//"PAGE",	//The current store inventory page being displayed
	u"总价格",			//"TOTAL COST",		//The total cost of the the items in the Dealer inventory area
	u"总价值",			//"TOTAL VALUE",	//The total value of items player wishes to sell
	u"估价",			//"EVALUATE",		//Button text for dealer to evaluate items the player wants to sell
	u"确认交易",			//"TRANSACTION",	//Button text which completes the deal. Makes the transaction.
	u"完成",			//"DONE",	//Text for the button which will leave the shopkeeper interface.
	u"修理费",			//"REPAIR COST",	//The amount the dealer will charge to repair the merc's goods
	u"1小时",			//"1 HOUR",// SINGULAR! The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"%d小时",		//"%d HOURS",// PLURAL!   The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"已经修好",		//"REPAIRED",// Text appearing over an item that has just been repaired by a NPC repairman dealer
	u"你没有空余的位置来放东西了。",	//"There is not enough room in your offer area.",//Message box that tells the user there is no more room to put there stuff
	u"%d分钟",		//"%d MINUTES",	// The text underneath the inventory slot when an item is given to the dealer to be repaired
	u"把物品放在地上。",	//"Drop Item To Ground.",
};

//ShopKeeper Interface
//for the bank machine panels. Referenced here is the acronym ATM, which means Automatic Teller Machine

STR16	SkiAtmText[] =
{
	//Text on buttons on the banking machine, displayed at the bottom of the page
	u"0",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"7",
	u"8",
	u"9",
	u"确认",	//"OK",				// Transfer the money
	u"拿",		//"Take",				// Take money from the player
	u"给",		//"Give",				// Give money to the player
	u"取消",	//"Cancel",				// Cancel the transfer
	u"清除",	//"Clear",				// Clear the money display
};


//Shopkeeper Interface
STR16	gzSkiAtmText[] = 
{	

	// Text on the bank machine panel that....
	u"选择类型",			//"Select Type",	// tells the user to select either to give or take from the merc
	u"输入数额",		//"Enter Amount",	// Enter the amount to transfer
	u"把钱给佣兵",	//"Transfer Funds To Merc",// Giving money to the merc
	u"从佣兵那拿钱",	//"Transfer Funds From Merc",	// Taking money from the merc
	u"资金不足",		//"Insufficient Funds",	// Not enough money to transfer
	u"余额",			//"Balance",	// Display the amount of money the player currently has
};


STR16	SkiMessageBoxText[] =
{
	u"你要从主帐户中提取%s来支付吗?",
	u"资金不足。你缺少%s。",
	u"你要从主帐户中提取%s来支付吗?",
	u"请求商人开始交易",
	u"请求商人修理选定物品",
	u"结束对话",
	u"当前余额",
};


//OptionScreen.c

STR16	zOptionsText[] = 
{
	//button Text
	u"保存游戏",	//"Save Game",
	u"载入游戏",	//"Load Game",
	u"退出",	//"Quit",
	u"下一页",	//L"Next",
	u"上一页",	//L"Prev",
	u"完成",	//"Done",

	//Text above the slider bars
	u"特效",	//"Effects",
	u"语音",	//"Speech",
	u"音乐",	//"Music",

	//Confirmation pop when the user selects..
	u"退出并回到游戏主菜单？",

	u"你必须选择“语音”和“对话显示”中的至少一项。",
};


//SaveLoadScreen 
STR16			zSaveLoadText[] = 
{
	u"保存游戏",
	u"载入游戏",
	u"取消",
	u"选择要存档的位置",
	u"选择要读档的位置",

	u"保存游戏成功",
	u"保存游戏错误！",
	u"载入游戏成功",
	u"载入游戏错误！",

	u"存档的游戏版本不同于当前的游戏版本。读取它的话很可能游戏可以正常进行。要读取该存档吗？",

	u"存档可能已经无效。你要删除它们吗？",

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"存档版本已改变。如果出现问题请报告。继续？",
#else
	u"试图载入老版本的存档。自动修正并载入存档？",
#endif

	//Translators, the next two strings are for the same thing.  The first one is for beta version releases and the second one
	//is used for the final version.  Please don't modify the "#ifdef JA2BETAVERSION" or the "#else" or the "#endif" as they are
	//used by the compiler and will cause program errors if modified/removed.  It's okay to translate the strings though.
#ifdef JA2BETAVERSION
	u"存档版本和游戏版本已改变。如果出现问题请报告。继续？",
#else
	u"试图载入老版本的存档。你要自动更新并载入存档吗？",
#endif

	u"你确认你要将#%d位置的存档覆盖吗?",
	u"你要从#号位置载入存档吗",


	//The first %d is a number that contains the amount of free space on the users hard drive,
	//the second is the recommended amount of free space.
	u"你的硬盘空间不够。你现在只有 %dM 可用空间，JA2需要至少 %dM 可用空间。",

	u"保存",	//"Saving",			//When saving a game, a message box with this string appears on the screen

	u"普通武器",		//"Normal Guns",
	u"包括前华约武器",	//"Tons of Guns",
	u"现实风格",		//"Realistic style",
	u"科幻风格",		//"Sci Fi style",

	u"难度",		//"Difficulty",
	u"白金模式", //L"Platinum Mode",

	u"Bobby Ray 货品等级",
	u"普通|一般",
	u"一级|较多",
	u"高级|很多",
	u"极品|囧多",

	u"新携行系统不兼容640x480的屏幕分辨率，请重新设置分辨率。",
	u"新携行系统无法使用默认的 Data 文件夹，请仔细读说明。",

	u"当前分辨率不支持存档文件的小队人数，请增加分辨率再试。",	//L"The squad size from the savegame is not supported by the current screen resolution. Please increase the screen resolution and try again.",
	u"Bobby Ray 供货量",
};



//MapScreen
STR16		zMarksMapScreenText[] =
{
	u"地图层次",	//"Map Level",
	u"你没有民兵。要拥有民兵，你得先训练镇民。",	//"You have no militia.  You need to train town residents in order to have a town militia.",
	u"每日收入",	//"Daily Income",
	u"佣兵有人寿保险",	//"Merc has life insurance",
	u"%s不疲劳。",	//"%s isn't tired.",
	u"%s行军中，不能睡觉",	//"%s is on the move and can't sleep",
	u"%s太累了，等会儿再试。",	//"%s is too tired, try a little later.",
	u"%s正在开车。",	//"%s is driving.",
	u"有人在睡觉时，整个队伍不能行动。",	//"Squad can't move with a sleeping merc on it.",

	// stuff for contracts
	u"你能支付合同所需费用，但是你的钱不够给该佣兵购买人寿保险。",
	u"要给%s花费保险金%s 以延长保险合同%d天。你要付费吗？",
	u"分区存货",	//"Sector Inventory",
	u"佣兵有医疗保证金。",	//"Merc has a medical deposit.",
	
	// other items
	u"医生", 	//"Medics", // people acting a field medics and bandaging wounded mercs
	u"病人", 	//"Patients", // people who are being bandaged by a medic
	u"完成", 	//"Done", // Continue on with the game after autobandage is complete
	u"停止", 	//"Stop", // Stop autobandaging of patients by medics now
	u"抱歉。游戏取消了该选项的功能。",
	u"%s没有工具箱。",	//"%s doesn't have a repair kit.",
	u"%s没有医药箱。",	//"%s doesn't have a medical kit.",
	u"现在没有足够的人愿意加入民兵。",
	u"%s的民兵已经训练满了。",	//"%s is full of militia.",
	u"佣兵有一份限时的合同。",	//"Merc has a finite contract.",
	u"佣兵的合同没投保", //"Merc's contract is not insured",
	u"地图概况",//"Map Overview",		// 24
	// HEADROCK HAM 4: Prompt messages when turning on Mobile Militia Restrictions view.
	u"你目前没有民兵。当你招募了一些后再返回这个显示模式。",
	u"这个视图显示你的移动民兵能去和不能去哪里。 灰色 = 移动民兵拒绝来这里. 红色 = 移动民兵能来这里, 但是你告诉他们不要这样. 黄色 = 移动民兵能进入这个区域, 但是不能离开. 绿色 = 移动民兵可以自由的进入这里. 右击一个绿色/黄色区域循环它的行为.",

	// Flugente: disease texts describing what a map view does TODO.Translate
	u"This view shows in which sectors disease has broken out. The number indicates the mean magnitude of infection per person, the colour indicates how widespread it is. GREY= No disease known of. GREEN to RED = escalating levels of infection.",
};


STR16 pLandMarkInSectorString[] =
{
	u"第%d小队在%s地区发现有人",
	u"%s小队在%s地区发现有人的行踪",// L"Squad %s has noticed someone in sector %s",
};

// confirm the player wants to pay X dollars to build a militia force in town
STR16 pMilitiaConfirmStrings[] =
{
	u"训练一队民兵要花费$",
	u"同意支付吗？",
	u"你无法支付。",
	u"继续在%s (%s %d)训练民兵吗？",
	u"花费$",
	u"( Y/N )",   // abbreviated yes/no
	u"",	// unused
	u"在%d地区训练民兵将花费$%d。%s",
	u"你无法支付$%d以供在这里训练民兵。",
	u"%s的忠诚度必须达到%d以上方可训练民兵。",
	u"你不能在%s训练民兵了。",
	u"你无法支付$%d以供在这里训练巡逻民兵。", // L"You cannot afford the $%d to train mobile militia here.", // HEADROCK HAM 3.6: Mobile Militia
	u"继续在%s (%s %d)训练巡逻民兵吗？", // L"Continue training mobile militia in %s (%s %d)?", // HEADROCK HAM 3.6: Mobile Militia
	u"在%d地区训练巡逻民兵将花费$%d。%s", // L"Training mobile militia in %d sectors will cost $ %d. %s", // HEADROCK HAM 3.6: Mobile Militia
	u"训练一队民兵要花费$", // L"Training a squad of mobile militia will cost $", // HEADROCK HAM 3.6: Mobile Militia
	u"你无法训练更多的游击队因为已经达到上限(%d/%d)。你必须先%s才能训练更多。", //L"You cannot train more mobile militia because the maximum is reached (%d/%d). You have to %s first in order to train more.",
	u"解放更多城镇分区", //L"liberate more town sectors",
	u"解放新的城镇分区", //L"liberate new town sectors",
	u"解放更多城镇", //L"liberate more towns",
	u"恢复失去的进度", //L"regain your lost progress",
	u"继续进度", //L"progress further",
	u"雇佣更多反抗军", //L"recruit more rebels",
	u"民兵队长通报你，有%d名民兵在%s分区遭遇敌军时逃跑了。", //L"The militia team leader has to inform you that %d fellow have deserted facing enemy in sector %s.",
};

//Strings used in the popup box when withdrawing, or depositing money from the $ sign at the bottom of the single merc panel
STR16	gzMoneyWithdrawMessageText[] = 
{
	u"你每次最多能提取$20,000。",
	u"你确认要把%s存入你的帐户吗？",
};

STR16	gzCopyrightText[] = 
{
	u"Copyright (C) 1999 Sir-tech Canada Ltd.  All rights reserved.",
};

//option Text
STR16		zOptionsToggleText[] = 
{
	u"语音",		//"Speech",
	u"确认静默",		//"Mute Confirmations",
	u"显示对话文字",	//"Subtitles",
	u"显示对话文字时暂停",		//"Pause Text Dialogue",
	u"烟火效果",		//"Animate Smoke",
	u"血腥效果",		//"Blood n Gore",
	u"不移动鼠标",		//"Never Move My Mouse!",
	u"旧的选择方式",	//"Old Selection Method",
	u"显示移动路径",	//"Show Movement Path",
	u"显示未击中",		//"Show Misses",
	u"实时确认",		//"Real Time Confirmation",
	u"显示睡觉/醒来时的提示",	//"Display sleep/wake notifications",
	u"使用公制系统",		//"Use Metric System",
	u"佣兵移动时高亮显示",	//"Merc Lights during Movement",
	u"锁定佣兵",	//"Snap Cursor to Mercs",
	u"锁定门",		//"Snap Cursor to Doors",
	u"物品闪亮",	//"Make Items Glow",
	u"显示树冠",	//"Show Tree Tops",
	u"显示轮廓",		//"Show Wireframes",
	u"显示3D光标",	//"Show 3D Cursor",
	u"显示命中机率",	//"Show Chance to Hit on cursor",
	u"榴弹发射器用连发准星",	//"GL Burst uses Burst cursor",
	u"允许敌人嘲讽", // Changed from "Enemies Drop all Items" - SANDRO
	u"允许高仰角榴弹发射",	//"High angle Grenade launching",
	u"允许实时潜行", // Changed from "Restrict extra Aim Levels" - SANDRO
	u"按空格键选择下一支小队",	//"Space selects next Squad",
	u"显示物品阴影",	//"Show Item Shadow",
	u"用格数显示武器射程",	//"Show Weapon Ranges in Tiles",
	u"单发曳光弹显示曳光",	//"Tracer effect for single shot",
	u"雨声",	//"Rain noises",
	u"允许乌鸦",	//"Allow crows",
	u"允许显示敌军装备",	// Show Soldier Tooltips
	u"自动存盘",	//"Auto save",
	u"沉默的Skyrider",	//"Silent Skyrider",
	u"增强属性框(EDB)", //L"Enhanced Description Box",
	u"强制回合制模式",						// add forced turn mode
	u"属性进度条",	//L"Stat Progress Bars", // Show progress towards stat increase //ham3.6
	u"替代战略地图颜色", // Change color scheme of Strategic Map
	u"替代子弹图像", // Show alternate bullet graphics (tracers)
	u"显示佣兵军衔",	// shows mercs ranks
	u"显示脸部装备图",				
	u"显示脸部装备图标",
	u"禁止光标切换",		// Disable Cursor Swap
	u"佣兵训练时保持沉默",	// Madd: mercs don't say quotes while training
	u"佣兵修理时保持沉默",	// Madd: mercs don't say quotes while repairing
	u"佣兵医疗时保持沉默",	// Madd: mercs don't say quotes while doctoring
	u"自动加速敌军回合",			// Automatic fast forward through AI turns
#ifdef ENABLE_ZOMBIES
	u"僵尸模式",
#endif
	u"区域物品栏弹窗匹配拾取",			// the_bob : enable popups for picking items from sector inv
	u"标记剩余敌人",
	u"显示LBE(携行具)物品",
	u"反转鼠标滚轮", 					//L"Invert mouse wheel",
	u"保持佣兵间距",				// when multiple mercs are selected, they will try to keep their relative distances
	u"--作弊模式选项--",				// TOPTION_CHEAT_MODE_OPTIONS_HEADER,
	u"强制 Bobby Ray 送货",				// force all pending Bobby Ray shipments
	u"-----------------",				// TOPTION_CHEAT_MODE_OPTIONS_END
	u"--DEBUG 选项--",					// an example options screen options header (pure text)
	u"报告错误的偏移量",				// L"Report Miss Offsets",Screen messages showing amount and direction of shot deviation.
	u"重置所有选项",					// failsafe show/hide option to reset all options
	u"确定要重置？",					// a do once and reset self option (button like effect)
	u"其他版本调试选项",	// L"Debug Options in other builds"allow debugging in release or mapeditor
	u"渲染选项组调试",		// L"DEBUG Render Option group"an example option that will show/hide other options
	u"鼠标显示区域",			// L"Render Mouse Regions"an example of a DEBUG build option
	u"-----------------",				// an example options screen options divider (pure text)

	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"THE_LAST_OPTION",
};

//This is the help text associated with the above toggles.
STR16	zOptionsScreenHelpText[] =
{
	// HEADROCK HAM 4: Added more tooltip text to some toggles, in order to explain them better.

	//speech
	u"如果你想听到人物对话，打开这个选项。",

	//Mute Confirmation
	u"打开或关闭人物的口头确认。",

	//Subtitles
	u"是否显示对话的文字。",

	//Key to advance speech
	u"如果“显示对话文字”已打开，这个选项会让你有足够的时间来阅读NPC的对话。",

	//Toggle smoke animation
	u"如果烟火效果使得游戏变慢，关闭这个选项。",

	//Blood n Gore
	u"如果鲜血使你觉得恶心，关闭这个选项。",

	//Never move my mouse
	u"关闭这个选项会使你的光标自动移到弹出的确认对话框上。",

	//Old selection method
	u"打开时，使用铁血联盟1代的佣兵选择方式。",

	//Show movement path
	u"打开时，会实时显示移动路径(可用 |S|h|i|f|t 键来打开或者关闭)。",

	//show misses
	u"打开时，会显示未击中目标的子弹落点。",
	
	//Real Time Confirmation
	u"打开时，进入实时模式会有一个确认对话框。",

	//Sleep/Wake notification
	u"打开时，被分配任务的佣兵睡觉和醒来时会提示你。",

	//Use the metric system
	u"打开时，使用公制系统，否则使用英制系统。",

	//Merc Lighted movement
	u"打开时，佣兵移动时会照亮地表（关闭这个选项会使游戏的显示速度变快）。(|C|t|r|l+|A|l|t+|G)",

	//Smart cursor
	u"打开时，光标移动到佣兵身上时会高亮显示佣兵。",

	//snap cursor to the door
	u"打开时，光标靠近门时会自动定位到门上。",

	//glow items
	u"打开时，物品会不断的闪烁。(|C|t|r|l+|A|l|t+|I)",

	//toggle tree tops
	u"打开时，显示树冠。(|T)",

	//toggle wireframe
	u"打开时，显示未探明的墙的轮廓。(|C|t|r|l+|A|l|t+|W)",

	u"打开时，移动时的光标为3D式样。(|H|o|m|e)",

	// Options for 1.13
	u"打开时，在光标上显示命中机率。",
	u"打开时，榴弹发射器点射使用点射的准星。",
	u"打开时，敌人行动中有时会带有对白。", // Changed from Enemies Drop All Items - SANDRO
	u"打开时，榴弹发射器允许采用较高仰角发射榴弹(|Q)。",
	u"打开时, 潜行状态未被敌人发现时不会进入回合制模式，除非按下 |C|t|r|l+|X 。 (|C|t|r|l+|S|h|i|f|t+|X)", // Changed from Restrict Extra Aim Levels - SANDRO
	u"打开时，按空格键自动切换到下一小队(|S|p|a|c|e)。",
	u"打开时，显示物品阴影。",
	u"打开时，用格数显示武器射程。",
	u"打开时，单发曳光弹也显示曳光。",
	u"打开时，下雨时能听到雨水音效。",	//"When ON, you will hear rain noises when it is raining.",
	u"打开时，允许乌鸦出现。",
	u"打开时，把光标定位在敌人身上并且按下 |A|l|t 键会显示敌兵装备信息窗口。",
	u"打开时，游戏将在玩家回合后自动存盘",
	u"打开时，Skyrider保持沉默。",
	u"打开时，使用物品及武器的“增强描述框”（EDB）。",
	u"打开时，在战术画面内存在敌军时，将一直处于回合制模式直至该地区所有敌军被消灭（可以通过快捷键 (|C|t|r|l+|T) 来控制打开或关闭强制回合制模式）",
	u"打开时，显示各属性的增长进度。", // L"When ON, shows character progress towards gaining levels.", //ham3.6
	u"打开时, 战略地图将会根据探索状态显示不同的着色。",
	u"打开时, 当你射击时会显示间隔子弹图像。",
	u"打开时，在战略界面的佣兵名旁显示军衔。",
	u"打开时, 显示佣兵脸部装备图。",
	u"打开时, 佣兵肖像右下角显示脸部装备图标",
	u"打开时，在交换位置和其他动作时光标不切换。键入 |x 可以快速切换。",
	u"打开时，佣兵训练时不会随时汇报进程。",
	u"打开时，佣兵修理时不会随时汇报进程。",
	u"打开时，佣兵医疗时不会随时汇报进程。",
	u"打开时，敌军回合将被大幅加速。",

#ifdef ENABLE_ZOMBIES
	u"打开时，被击毙的敌人将有可能变成僵尸！杀出个黎明！",
#endif
	u"打开时，在区域物品栏界面，点击佣兵身上空白的携行具位置会弹窗匹配拾取物品。",
	u"打开时，会直接显示该区域最后一个敌人的大致位置。",
	u"打开时，在区域物品栏界面，右键点击装有物品的携行具时可直接显示包含的物品。",
	u"打开时，反转鼠标滚轮方向。",
	u"当选择了多个佣兵，他们在前进时会保持彼此的间距。(|G)",	// L"When multiple mercs are selected, they will try to keep their relative distances while moving. (|C|t|r|l+|S|h|i|f|t+|G)",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_HEADER",
	u"强制 Bobby Ray 出货",
	u"(text not rendered)TOPTION_CHEAT_MODE_OPTIONS_END",
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_HEADER", // an example options screen options header (pure text)
	u"|H|A|M |4 |D|e|b|u|g: 当打开时, 将报告每个子弹偏离目标中心点的距离，考虑各种NCTH因素。",
	u"修复损坏的游戏设置", // failsafe show/hide option to reset all options
	u"修复损坏的游戏设置", // a do once and reset self option (button like effect)
	u"在建立release或mapeditor时，允许调试操作", // allow debugging in release or mapeditor
	u"切换以显示调试渲染选项", // an example option that will show/hide other options
	u"尝试在鼠标周围地区显示斜线矩形", // an example of a DEBUG build option
	u"(text not rendered)TOPTION_DEBUG_MODE_OPTIONS_END", // an example options screen options divider (pure text)

	// this is THE LAST option that exists (debug the options screen, doesnt do anything, except exist)
	u"TOPTION_LAST_OPTION",
};


STR16	gzGIOScreenText[] =
{
	u"游戏初始设置",
#ifdef JA2UB
	u"随机 Manuel 文本",//L"Random Manuel texts ",
	u"关",//L"Off",
	u"开",//L"On",
#else
	u"游戏风格",
	u"现实",
	u"科幻",
#endif	
	u"金版",
	u"武器数量", // changed by SANDRO
	u"大量武器",
	u"少量武器", // changed by SANDRO
	u"游戏难度",
	u"新手",
	u"老手",
	u"专家",
	u"疯子",
	u"确定",
	u"取消",
	u"额外难度",
	u"随时存盘",
	u"铁人模式",
	u"在Demo中禁用",
	u"Bobby Ray 货品等级",
	u"普通|一般",
	u"一级|较多",
	u"高级|很多",
	u"极品|囧多",
	u"携行系统 / 附件系统",
	u"NOT USED",
	u"NOT USED",
	u"读取联机游戏",
	u"游戏初始设置（仅在服务器设置时有效）",
	// Added by SANDRO
	u"特殊技能",
	u"旧",
	u"新",
	u"IMP 数量",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	u"敌军物品全掉",
	u"关",
	u"开",
#ifdef JA2UB
	u"Tex 和 John",//L"Tex and John",
	u"随机",//L"Random",
	u"全部",//"All",
#else
	u"通缉犯出现方式",
	u"随机",
	u"全部",
#endif	
	u"敌军秘密基地出现方式",
	u"随机",
	u"全部",
	u"敌军装备进展速度",
	u"很慢",
	u"慢",
	u"一般",
	u"快",
	u"很快",

	u"旧 / 旧",
	u"新 / 旧",
	u"新 / 新",
	
	// Squad Size
	u"小队人数",//"Max. Squad Size",
	u"6",
	u"8",
	u"10",
	//L"Bobby Ray 快速出货", //L"Faster Bobby Ray Shipments",
	u"战斗时取放物品消耗AP", //L"Inventory Manipulation Costs AP",
	
	u"新命中率系统（NCTH）", //L"New Chance to Hit System",
	u"改进的中断系统（IIS）", //L"Improved Interrupt System",
	u"佣兵故事背景", //L"Merc Story Backgrounds",
	u"生存模式与食物系统",
	u"Bobby Ray 供货量",

	// anv: extra iron man modes
	u"Soft Iron Man",	// TODO.Translate
	u"Extreme Iron Man",	// TODO.Translate
};

STR16	gzMPJScreenText[] =
{
	u"多人游戏",//L"MULTIPLAYER",
	u"加入",//L"Join",
	u"主机",//L"Host",
	u"取消",//L"Cancel",
	u"刷新",//L"Refresh",
	u"玩家名称",//L"Player Name",
	u"服务器 IP",//L"Server IP",
	u"端口",//L"Port",
	u"服务器名",//L"Server Name",
	u"# Plrs",
	u"版本",//L"Version",
	u"游戏类型",//L"Game Type",
	u"Ping",
	u"你必须输入你的玩家名称。",//L"You must enter a player name.",
	u"你必须输入有效的服务器IP地址。 (例如 84.114.195.239).",//L"You must enter a valid server IP address.\n (eg 84.114.195.239).",
	u"您必须输入正确的服务器端口，范围1~65535。",//L"You must enter a valid Server Port between 1 and 65535.",
};

STR16 gzMPJHelpText[] =
{
	u"访问 http://webchat.quakenet.org/?channels=ja2-multiplayer 寻找其他玩家.",  //Visit http://webchat.quakenet.org/?channels=ja2-multiplayer to find other players
	u"您可以按“Y”，打開遊戲中的聊天窗口，之後你一直連接到服務器.",	// TODO.Translate

	u"HOST",
	u"输入IP地址，端口号必须大于60000",  //Enter '127.0.0.1' for the IP and the Port number should be greater than 60000.
	u"确保(UDP, TCP)端口由你的路由器转发，更多信息请看http://portforward.com",   //Be sure that the Port (UDP, TCP) is forwarded on your Router. For more information see: http://portforward.com
	u"你必须将你的外网IP通过QQ或者什么，告诉其他玩家",   //You have to send (via IRC, ICQ, etc) your external IP (http://www.whatismyip.com) and the Port number to the other players.
	u"点击“Host”创建一个新的局域网游戏",   //Click on 'Host' to host a new Multiplayer Game.
	
	u"加入",  //JOIN
	u"主机需要发送外网IP和端口",               //The host has to send (via IRC, ICQ, etc) you the external IP and the Port number
	u"输入主机的外网IP和端口号",  //L"Enter the external IP and the Port number from the host.",
	u"点击“加入”来加入已经创建好的游戏。",  //Click on 'Join' to join an already hosted Multiplayer Game
};

STR16	gzMPHScreenText[] =
{
	u"建立主机",//L"HOST GAME",
	u"开始",//L"Start",
	u"取消",//L"Cancel",
	u"服务器名",//L"Server Name",
	u"游戏类型",//L"Game Type",
	u"死亡模式",//L"Deathmatch",
	u"团队死亡模式",//L"Team Deathmatch",
	u"合作模式",//L"Co-operative",
	u"最大玩家数",//L"Max Players",
	u"小队规模",//L"Squad Size",
	u"选择佣兵",//L"Merc Selection",
	u"随机佣兵",//L"Random Mercs",
	u"已被雇佣",//L"Hired by Player",
	u"起始平衡",//L"Starting Cash",
	u"可以雇佣相同佣兵",//L"Can Hire Same Merc",
	u"佣兵报告",  //Report Hired Mercs
	u"开启Bobby Rays网上商店",
	u"开始边缘区域",  //Sector Starting Edge
	u"必须输入服务器名",
	u"",
	u"",
	u"开始时间",
	u"",
	u"",
	u"武器伤害",
	u"",
	u"计时器",
	u"",
	u"合作模式中允许平民",
	u"",
	u"CO-OP敌军最大值",  //Maximum Enemies in CO-OP
	u"同步游戏目录",
	u"同步多人模式目录",
	u"你必须进入一个文件传输目录.",
	u"（使用 '/' 代替 '\\' 作为目录分隔符）",
	u"指定的同步目录不存在。",
	u"1",
	u"2",
	u"3",
	u"4",
	u"5",
	u"6",
	// Max. Enemies / Report Hired Merc / Enable Civs in CO-OP
	u"Yes",
	u"No",
	// Starting Time
	u"早晨",  //Morning
	u"下午",  //Afternoon
	u"晚上",  //Night
	// Starting Cash
	u"低",
	u"中",
	u"高",
	u"无限",  //Unlimited
	// Time Turns
	u"从不",//Never
	u"缓慢",//Slow
	u"中速",//Medium
	u"快速",//Fast
	// Weapon Damage
	u"很慢",
	u"慢",
	u"正常",
	// Merc Hire
	u"随机",
	u"正常",
	// Sector Edge
	u"随机",
	u"可选",
	// Bobby Ray / Hire same merc
	u"禁止",
	u"允许",
};

STR16 pDeliveryLocationStrings[] =
{
	u"奥斯汀",	//"Austin",			//Austin, Texas, USA
	u"巴格达",	//"Baghdad",			//Baghdad, Iraq (Suddam Hussein's home)
	u"Drassen",			//The main place in JA2 that you can receive items.  The other towns are dummy names...
	u"香港",	//"Hong Kong",		//Hong Kong, Hong Kong
	u"贝鲁特",	//"Beirut",			//Beirut, Lebanon	(Middle East)
	u"伦敦",	//"London",			//London, England
	u"洛杉矶",	//"Los Angeles",	//Los Angeles, California, USA (SW corner of USA)
	u"Meduna",			//Meduna -- the other airport in JA2 that you can receive items.
	u"Metavira",		//The island of Metavira was the fictional location used by JA1
	u"迈阿密",	//"Miami",				//Miami, Florida, USA (SE corner of USA)
	u"莫斯科",	//"Moscow",			//Moscow, USSR
	u"纽约",	//"New York",		//New York, New York, USA
	u"渥太华",	//"Ottawa",			//Ottawa, Ontario, Canada -- where JA2 was made!
	u"巴黎",	//"Paris",				//Paris, France
	u"的黎波里",	//"Tripoli",			//Tripoli, Libya (eastern Mediterranean)
	u"东京",	//"Tokyo",				//Tokyo, Japan
	u"温哥华",	//"Vancouver",		//Vancouver, British Columbia, Canada (west coast near US border)
};

STR16 pSkillAtZeroWarning[] =
{ //This string is used in the IMP character generation.  It is possible to select 0 ability
	//in a skill meaning you can't use it.  This text is confirmation to the player.
	u"你确定吗？零意味着你不能拥有这项技能。",
};

STR16 pIMPBeginScreenStrings[] =
{
	u"(最多8个字符)",	//"( 8 Characters Max )",
};

STR16 pIMPFinishButtonText[ 1 ]=
{
	u"分析...",
};

STR16 pIMPFinishStrings[ ]=
{
	u"谢谢你，%s",
};

// the strings for imp voices screen
STR16 pIMPVoicesStrings[] =
{
	u"嗓音",
};

STR16 pDepartedMercPortraitStrings[ ]=
{
	u"阵亡",	//"Killed in Action",
	u"解雇",		//"Dismissed",
	u"其他",		//"Other",
};

// title for program
STR16 pPersTitleText[] =
{
	u"人事管理",
};

// paused game strings
STR16 pPausedGameText[] =
{
	u"游戏暂停",	//"Game Paused",
	u"继续游戏 (|P|a|u|s|e)",	//"Resume Game (|P|a|u|s|e)",
	u"暂停游戏 (|P|a|u|s|e)",	//"Pause Game (|P|a|u|s|e)",
};


STR16 pMessageStrings[] =
{
	u"退出游戏",	//"Exit Game?",
	u"确定",	//"OK",
	u"是",	//"YES",
	u"否",	//"NO",
	u"取消",	//"CANCEL",
	u"再次雇佣",	//"REHIRE",
	u"撒谎",	//"LIE",		//
	u"没有描述",	//"No description", //Save slots that don't have a description.
	u"游戏已保存。",	//"Game Saved.",
	u"游戏已保存。",	//"Game Saved.",
	u"QuickSave", 	//"QuickSave", //The name of the quicksave file (filename, text reference)
	u"SaveGame",	//"SaveGame",//The name of the normal savegame file, such as SaveGame01, SaveGame02, etc.
	u"sav",				//The 3 character dos extension (represents sav)
	u"..\\SavedGames", //The name of the directory where games are saved.
	u"日",	//"Day",
	u"个佣兵",	//"Mercs",
	u"空",	//"Empty Slot", //An empty save game slot
	u"Demo",				//Demo of JA2
	u"Debug",				//State of development of a project (JA2) that is a debug build
	u"Release",			//Release build for JA2
	u"rpm",					//Abbreviation for Rounds per minute -- the potential # of bullets fired in a minute.
	u"分钟",	//"min",					//Abbreviation for minute.
	u"米",	//"m",						//One character abbreviation for meter (metric distance measurement unit).
	u"发",  //L"rnds",				//Abbreviation for rounds (# of bullets)
	u"公斤",	//"kg",					//Abbreviation for kilogram (metric weight measurement unit)
	u"磅",	//"lb",					//Abbreviation for pounds (Imperial weight measurement unit)
	u"主页",	//"Home",				//Home as in homepage on the internet.
	u"USD", //L"USD",					//Abbreviation to US dollars
	u"n/a",					//Lowercase acronym for not applicable.
	u"与此同时",	//"Meanwhile",	//Meanwhile
	u"%s已到达%s%s分区",	//"%s has arrived in sector %s%s", //Name/Squad has arrived in sector A9.  Order must not change without notifying																		//SirTech

	u"版本", //L"Version",
	u"没有快速存档",	//"Empty Quick Save Slot",
	u"该位置用来放Quick Save（快速存档）。请在战术屏幕或者地图屏幕按ALT+S进行快速存档。",
	u"打开的",	//"Opened",
	u"关闭的",	//"Closed",
	u"磁盘空间不足。只有%sMB可用空间，《铁血联盟2》需要%sMB。",
	u"从AIM雇佣了%s", 		//"Hired %s from AIM",
	u"%s抓住了%s.",	//"%s has caught %s.",	//'Merc name' has caught 'item' -- let SirTech know if name comes after item.
	u"%s打了针剂。", 	//"%s has taken the drug.", //'Merc name' has taken the drug
	u"%s没有医疗技能",	//"%s has no medical skill",//'Merc name' has no medical skill.

	//CDRom errors (such as ejecting CD while attempting to read the CD)
	u"游戏不完整。",//The integrity of the game has been compromised
	u"错误: 弹出 CD-ROM",//ERROR: Ejected CD-ROM

	//When firing heavier weapons in close quarters, you may not have enough room to do so.
	u"没有空间施展你的武器。",	//"There is no room to fire from here.",
	
	//Can't change stance due to objects in the way...
	u"现在无法改变姿势。",	//"Cannot change stance at this time.",

	//Simple text indications that appear in the game, when the merc can do one of these things.
	u"放下",	//"Drop",
	u"投掷",	//"Throw",
	u"交给",	//"Pass",

	u"把%s交给了%s。", //"%s passed to %s.", //"Item" passed to "merc".  Please try to keep the item %s before the merc %s, otherwise,
											 //must notify SirTech.
	u"没有足够空位以把%s交给%s",	//"No room to pass %s to %s.", //pass "item" to "merc".  Same instructions as above.

	//A list of attachments appear after the items.  Ex:  Kevlar vest ( Ceramic Plate 'Attached )'
	u"附加 )",	//" Attached )",

	//Cheat modes
	u"开启作弊等级一",	//"Cheat level ONE reached",
	u"开启作弊等级二",	//"Cheat level TWO reached",

	//Toggling various stealth modes
	u"小队进入潜行模式。",	//"Squad on stealth mode.",
	u"小队退出潜行模式。",	//"Squad off stealth mode.",
	u"%s进入潜行模式。",	//"%s on stealth mode.",
	u"%s退出潜行模式。",	//"%s off stealth mode.",

	//Wireframes are shown through buildings to reveal doors and windows that can't otherwise be seen in 
	//an isometric engine.  You can toggle this mode freely in the game.
	u"打开显示轮廓",	//"Extra Wireframes On",
	u"关闭显示轮廓",	//"Extra Wireframes Off",

	//These are used in the cheat modes for changing levels in the game.  Going from a basement level to
	//an upper level, etc.
	u"无法从这层上去...",	//"Can't go up from this level...",
	u"没有更低的层了...",	//"There are no lower levels...",
	u"进入地下室%d层...",	//"Entering basement level %d...",
	u"离开地下室...",			//"Leaving basement...",

	u"的",	//"'s",		// used in the shop keeper inteface to mark the ownership of the item eg Red's gun
	u"关闭跟随模式。",	//"Follow mode OFF.",
	u"打开跟随模式。",	//"Follow mode ON.",
	u"不显示3D光标。",	//"3D Cursor OFF.",
	u"显示3D光标。",	//"3D Cursor ON.",
	u"第%d小队激活。",	//"Squad %d active.",
	u"你无法支付%s的%s日薪",	//"You cannot afford to pay for %s's daily salary of %s",	//first %s is the mercs name, the seconds is a string containing the salary
	u"跳过",			//"Skip",
	u"%s不能独自离开",	//"%s cannot leave alone.",
	u"一个文件名为SaveGame99.sav的存档被创建了。如果需要的话，将其更名为SaveGame01 - SaveGame10，然后你就能载入这个存档了。",	//"A save has been created called, SaveGame99.sav.  If needed, rename it to SaveGame01 - SaveGame10 and then you will have access to it in the Load screen.",
	u"%s喝了点%s",	//"%s drank some %s",
	u"Drassen收到了包裹。",	//"A package has arrived in Drassen.",
 	u"%s将到达指定的着陆点(分区%s)， 于%d日%s。",	//"%s should arrive at the designated drop-off point (sector %s) on day %d, at approximately %s.",		//first %s is mercs name, next is the sector location and name where they will be arriving in, lastely is the day an the time of arrival
	u"日志已经更新。",	//"History log updated.",
	u"榴弹发射器点射时使用准星光标（可以扫射）",
	u"榴弹发射器连发时使用弹道光标(不可以扫射",	//"Grenade Bursts use Trajectory Cursor (Spread fire disabled)",
	u"开启敌兵装备提示", // Changed from Drop All On - SANDRO
	u"关闭敌兵装备提示", 	// 80	// Changed from Drop All Off - SANDRO
	u"榴弹发射器以正常仰角发射榴弹",	//"Grenade Launchers fire at standard angles",
	u"榴弹发射器以较高仰角发射榴弹",	//L"Grenade Launchers fire at higher angles",
	// forced turn mode strings
    u"强制回合制模式",
	u"正常回合制模式",
	u"离开战斗",
	u"强制回合制模式启动，进入战斗",
	u"自动储存成功。",
	u"..\\SavedGames\\MP_SavedGames", //The name of the directory where games are saved
	u"客户端", //"Client",
	u"旧携行系统不能与新附件系统同时使用.",
	
	u"自动存盘 #", //91		// Text des Auto Saves im Load Screen mit ID
	u"自动存盘专用，可在 ja2_options.ini 里设置 AUTO_SAVE_EVERY_N_HOURS 来开启/关闭",	//L"This Slot is reserved for Auto Saves, which can be enabled/disabled (AUTO_SAVE_EVERY_N_HOURS) in the ja2_options.ini.", //92	// The text, when the user clicks on the save screen on an auto save
	u"... 自动存盘位置 #",	//L"Empty Auto Save Slot #", //93	// The text, when the auto save slot (1 - 5) is empty (not saved yet)
	u"AutoSaveGame",		// 94	// The filename of the auto save, such as AutoSaveGame01 - AutoSaveGame05
	u"End-Turn 存盘 #",	// 95	// The text for the tactical end turn auto save
	u"自动存盘中 #",	// 96	// The message box, when doing auto save
	u"存盘中",	// 97	// The message box, when doing end turn auto save
	u"... End-Turn 存盘位置 #",	// 98	// The message box, when doing auto save
	u"战术回合完毕存盘专用，可以在游戏设置开启/关闭。", //99	// The text, when the user clicks on the save screen on an auto save
	// Mouse tooltips
	u"QuickSave.sav",	// 100
	u"AutoSaveGame%02d.sav",	// 101
	u"Auto%02d.sav",	// 102
	u"SaveGame%02d.sav", //103
	// Lock / release mouse in windowed mode (window boundary)
	u"鼠标已锁定，鼠标移动范围强制限制在游戏窗口内部区域。",			// 104
	u"鼠标已释放，鼠标移动范围不再受限于游戏窗口内部区域。",			// 105
	u"保持佣兵间距开启",
	u"保持佣兵间距关闭",
	u"虚拟佣兵光照开启",
	u"虚拟佣兵光照关闭",
};


CHAR16 ItemPickupHelpPopup[][40] =
{
	u"确认",		//"OK",
	u"向上滚动",		//"Scroll Up",
	u"选择全部",		//"Select All",
	u"向下滚动",		//"Scroll Down",
	u"取消",		//"Cancel",
};

STR16 pDoctorWarningString[] =
{
	u"%s不够近，不能被治疗。",
	u"你的医生不能包扎完每个人。",
};

STR16 pMilitiaButtonsHelpText[] =
{
	u"撤走 (|R|i|g|h|t |C|l|i|c|k)\n分配 (|L|e|f|t |C|l|i|c|k)\n新兵", // button help text informing player they can pick up or drop militia with this button
	u"撤走 (|R|i|g|h|t |C|l|i|c|k)\n分配 (|L|e|f|t |C|l|i|c|k)\n常规兵",
	u"撤走 (|R|i|g|h|t |C|l|i|c|k)\n分配 (|L|e|f|t |C|l|i|c|k)\n老兵",
	u"所有民兵将在城市所属分区平均分配",
};

STR16 pMapScreenJustStartedHelpText[] =
{
	u"去AIM雇几个佣兵( *提示* 在笔记本电脑里)",
#ifdef JA2UB
	u"当你准备出发前往Tracona，点击屏幕右下方的时间压缩按钮。",
#else
	u"当你准备出发前往Arulco，点击屏幕右下方的时间压缩按钮。",
#endif
};

STR16 pAntiHackerString[] = 
{
	u"错误。丢失或损坏文件。游戏将退出。",
};


STR16 gzLaptopHelpText[] =
{
	//Buttons:
	u"查看邮件",
	u"浏览网页",
	u"查看文件和邮件的附件",
	u"阅读事件日志",
	u"查看队伍信息",
	u"查看财务简报和记录",
	u"关闭笔记本电脑",

	//Bottom task bar icons (if they exist):
	u"你有新的邮件",
	u"你有新的文件",

	//Bookmarks:
	u"国际佣兵联盟",
	u"Bobby Ray网上武器店",
	u"佣兵心理剖析研究所",
	u"廉价新兵中心",
	u"McGillicutty公墓",
	u"联合花卉服务公司",
	u"A.I.M指定保险代理人",
	//New Bookmarks
	u"",
	u"百科全书",
	u"简报室",
	u"战役历史",
	u"Mercenaries Love or Dislike You",	// TODO.Translate
	u"World Health Organization",
	u"Kerberus - Excellence In Security",
};


STR16 gzHelpScreenText[] =
{
	u"退出帮助屏幕",
};

STR16 gzNonPersistantPBIText[] =
{
	u"战斗正在进行中，你只能在战术屏幕进行撤退。",
	u"进入该分区，继续战斗。(|E)",
	u"自动解决这次战斗。(|A)",
	u"当你进攻时，不能自动解决战斗。",
	u"当你遭遇伏兵时，不能自动解决战斗。",
	u"当在矿井里和异形作战时，不能自动解决战斗。",
	u"还有敌对的平民时，不能自动解决战斗。",
	u"有血猫时，不能自动解决战斗。",
	u"战斗进行中",
	u"你不能在这时撤退。",
};

STR16 gzMiscString[] =
{
	u"在没有你的佣兵的支援下，民兵继续战斗...",
	u"现在车辆不需要加油。",	//"The vehicle does not need anymore fuel right now.",
	u"油箱装了%d％的油。",	//"The fuel tank is %d%% full.",
	u"Deidranna女王的军队重新完全占领了%s。",
	u"你丢失了加油点。",	//"You have lost a refueling site.",
};

STR16	gzIntroScreen[] = 
{
	u"找不到视频文件",
};

// These strings are combined with a merc name, a volume string (from pNoiseVolStr),
// and a direction (either "above", "below", or a string from pDirectionStr) to 
// report a noise.
// e.g. "Sidney hears a loud sound of MOVEMENT coming from the SOUTH."
STR16 pNewNoiseStr[] =
{
	u"%s听到%s声音来自%s。",
	u"%s听到%s移动声来自%s。",
	u"%s听到%s吱吱声来自%s。",
	u"%s听到%s溅水声来自%s。",
	u"%s听到%s撞击声来自%s。",
	u"%s听到%s开火声来自%s.", // anv: without this, all further noise notifications were off by 1!
	u"%s听到%s爆炸声发向%s。",
	u"%s听到%s尖叫声发向%s。",
	u"%s听到%s撞击声发向%s。",
	u"%s听到%s撞击声发向%s。",
	u"%s听到%s粉碎声来自%s。",
	u"%s听到%s破碎声来自%s。",
	u"",											 // anv: placeholder for silent alarm
	u"%s听到%s某人的说话声来自%s.", // anv: report enemy taunt to player
};


STR16 pTauntUnknownVoice[] =
{
	u"不明说话声",
};

STR16 wMapScreenSortButtonHelpText[] =
{
	u"按姓名排序 (|F|1)",
	u"按任务排序 (|F|2)",
	u"按睡眠状态排序 (|F|3)",
	u"按地点排序 (|F|4)",
	u"按目的地排序 (|F|5)",
	u"按预计离队时间排序 (|F|6)",
};



STR16		BrokenLinkText[] = 
{
	u"错误404",	//"Error 404",
	u"网站未找到",	//"Site not found.",
};


STR16 gzBobbyRShipmentText[] = 
{
	u"近期运货",	//"Recent Shipments",
	u"订单 #",		//"Order #",
	u"物品数量",	//"Number Of Items",
	u"订购日期",		//"Ordered On",
};


STR16	gzCreditNames[]=
{
	u"Chris Camfield",
	u"Shaun Lyng",
	u"Kris Maarnes",
	u"Ian Currie",
	u"Linda Currie",
	u"Eric \"WTF\" Cheng",
	u"Lynn Holowka",
	u"Norman \"NRG\" Olsen",
	u"George Brooks",
	u"Andrew Stacey",
	u"Scot Loving",
	u"Andrew \"Big Cheese\" Emmons",
	u"Dave \"The Feral\" French",
	u"Alex Meduna",
	u"Joey \"Joeker\" Whelan",
};


STR16	gzCreditNameTitle[]=
{
	u"游戏开发者", 			// Chris Camfield
	u"策划/编剧",							// Shaun Lyng
	u"战略系统和编辑器开发者",					//Kris \"The Cow Rape Man\" Marnes
	u"制片人/总策划",						// Ian Currie
	u"地图设计师",				// Linda Currie
	u"美术设计",				// Eric \"WTF\" Cheng
	u"测试",				// Lynn Holowka
	u"高级美术设计",				// Norman \"NRG\" Olsen
	u"音效师",					// George Brooks
	u"界面设计",					// Andrew Stacey
	u"动画师",						// Scot Loving
	u"程序开发",						// Andrew \"Big Cheese Doddle\" Emmons
	u"程序设计",						// Dave French
	u"战略系统与游戏平衡开发",				// Alex Meduna
	u"人物设计师",						// Joey \"Joeker\" Whelan",
};

STR16	gzCreditNameFunny[]=
{
	u"", 																			// Chris Camfield
	u"(还在学习标点符号)",					// Shaun Lyng
	u"(\"已经完成，我们只是做一些修正\")",                 	//Kris \"The Cow Rape Man\" Marnes
	u"(干这活我的年纪太大了)",				// Ian Currie
	u"(进行巫术8项目的工作)",						// Linda Currie
	u"(被枪指着去做QA)",			// Eric \"WTF\" Cheng
	u"(Left us for the CFSA - go figure...)",	// Lynn Holowka
	u"",						// Norman \"NRG\" Olsen
	u"",	              				// George Brooks
	u"(蹭车以及爵士乐爱好者)",						// Andrew Stacey
	u"(他真正的名字是罗伯特)",							// Scot Loving
	u"(唯一负责任的人)",					// Andrew \"Big Cheese Doddle\" Emmons
	u"(现在就想回到motocrossing)",	// Dave French
	u"(从巫术8项目中偷来的)",							// Alex Meduna
	u"(也参与制作物品及读档画面)",	// Joey \"Joeker\" Whelan",
};

// HEADROCK: Adjusted strings for better feedback, and added new string for LBE repair.
STR16 sRepairsDoneString[] =
{
	u"%s 修复了自己的物品。",
	u"%s 修复了所有人的枪和护甲。",
	u"%s 修复了所有人的装备。",
	u"%s 修复所有人携带的大型物品",//L"%s finished repairing everyone's large carried items",
	u"%s 修复所有人携带的中型物品",//L"%s finished repairing everyone's medium carried items",
	u"%s 修复所有人携带的小型物品",//L"%s finished repairing everyone's small carried items",
	u"%s 修复所有人的携行具",//L"%s finished repairing everyone's LBE gear",
};

STR16 zGioDifConfirmText[]=
{
	u"你选择了“新手”模式。这个设置是为那些刚玩铁血联盟的玩家准备的，他们刚接触策略游戏，或者他们希望快点结束战斗。你的选择会在整个游戏中生效，所以请作出明智的选择。你真的要玩“新手”模式吗？",
	u"你选择了“老手”模式。这个设置是为那些已经熟悉铁血联盟或类似游戏的玩家准备的。你的选择会在整个游戏中生效，所以请作出明智的选择。你真的要玩“老手”模式吗？",
	u"你选择了“专家”模式。我们警告你，如果你被装在尸袋里运回来，不要来向我们抱怨。你的选择会在整个游戏中生效，所以请作出明智的选择。你真的要玩“专家”模式吗？",
	u"你选择了“疯狂”模式。警告: 如果你被装在塑料袋里一块块运回来，不要来向我们抱怨。女王会狠狠地凌虐你。你的选择会在整个游戏中生效，所以请作出明智的选择。你真的要玩“疯狂”模式吗？",
};

STR16 gzLateLocalizedString[] =
{
	u"没有找到loadscreen数据文件%S...",	//"%S loadscreen data file not found...",

	//1-5
	u"由于没有人在用遥控器，机器人无法离开本分区。",

	//This message comes up if you have pending bombs waiting to explode in tactical.
	u"你现在无法压缩时间。请等待炸弹爆炸！",

	//'Name' refuses to move.
	u"%s拒绝移动。",

	//%s a merc name
	u"%s精力不足，无法改变姿势。",	//"%s does not have enough energy to change stance.",

	//A message that pops up when a vehicle runs out of gas.
	u"%s汽油耗尽，现在在%c%d抛锚了。",	//"The %s has run out of gas and is now stranded in %c%d.",

	//6-10

	// the following two strings are combined with the pNewNoise[] strings above to report noises
	// heard above or below the merc
	u"上方",
	u"下方",

	//The following strings are used in autoresolve for autobandaging related feedback.
	u"佣兵中没人有医疗技能。",
	u"没有足够的医疗物品进行包扎。",
	u"没有足够的医疗物品给所有人进行包扎。",
	u"佣兵中没人需要包扎。",	//"None of your mercs need bandaging.",
	u"自动包扎佣兵。",	//"Bandages mercs automatically.",
	u"全部佣兵已被包扎完毕。",	//"All your mercs are bandaged.",

	//14
#ifdef JA2UB
	u"Tracona",
#else
	u"Arulco",
#endif

	u"（屋顶）",

	u"生命: %d/%d",

	//In autoresolve if there were 5 mercs fighting 8 enemies the text would be "5 vs. 8"
	//"vs." is the abbreviation of versus.
	u"%d vs. %d",
	
	u"%s满了。",

  u"%s现在不用包扎，他（她）需要认真的治疗和休息。",

	//20
	//Happens when you get shot in the legs, and you fall down.
	u"%s被击中腿部，并且倒下了！",
	//Name can't speak right now.
	u"%s现在不能说话。",

	//22-24 plural versions
	u"%d个新兵被提升为精兵。",
	u"%d个新兵被提升为老兵。",
	u"%d个老兵被提升为精兵。",

	//25
	u"开关",

	//26
	//Name has gone psycho -- when the game forces the player into burstmode (certain unstable characters)
	u"%s疯狂了！",

	//27-28
	//Messages why a player can't time compress.
	u"现在压缩时间不安全，因为你有佣兵在分区%s。",
	u"现在压缩时间不安全，因为你有佣兵在被异形感染的矿井。",

	//29-31 singular versions
	u"1个新兵被晋升为精兵。",
	u"1个新兵被晋升为老兵。",
	u"1个老兵被晋升为精兵。",

	//32-34
	u"%s无语。",	//"%s doesn't say anything.",
	u"回到地面？",
	u"(第%d小队)",	//"(Squad %d)",

	//35
	//Ex: "Red has repaired Scope's MP5K".  Careful to maintain the proper order (Red before Scope, Scope before MP5K)
	u"%s修复了%s的%s。",

	//36
	u"血猫",

	//37-38 "Name trips and falls"
	u"%s踩到陷阱，跌倒了。",
	u"这个物品不能从这里捡起。",

	//39
	u"你现有的佣兵中没人能进行战斗。民兵们将独自和异形作战。",

	//40-43
	//%s is the name of merc.
	u"%s用完了医药箱里的药品！",	//"%s ran out of medical kits!",
	u"%s没有所需技能来医疗他人！",	//"%s lacks the necessary skill to doctor anyone!",
	u"%s用完工具箱里的工具！",	//"%s ran out of tool kits!",
	u"%s没有所需技能来修理物品！",	//"%s lacks the necessary skill to repair anything!",

	//44-45
	u"Repair Time",
	u"%s看不到这个人。",

	//46-48
	u"%s的增程枪管掉下来了！",	//"%s's gun barrel extender falls off!",
	// HEADROCK HAM 3.5: Changed to reflect facility effect.
	u"只允许不多于%d名佣兵在这个分区训练民兵。",	//"No more than %d militia trainers are permitted per sector.", //L"No more than %d militia trainers are permitted in this sector.",//ham3.6
  	u"你确定吗？",			//"Are you sure?",

	//49-50
	u"时间压缩",
	u"车辆的油箱已经加满油了。",

	//51-52 Fast help text in mapscreen.
	u"继续时间压缩 (|S|p|a|c|e)",
	u"停止时间压缩 (|E|s|c)",

	//53-54 "Magic has unjammed the Glock 18" or "Magic has unjammed Raven's H&K G11"
	u"%s修理好了卡壳的%s",	//L"%s has unjammed the %s",
	u"%s修理好了卡壳的%s的%s",	//L"%s has unjammed %s's %s",

	//55
	u"查看分区存货时候无法压缩时间",	//L"Can't compress time while viewing sector inventory.",

	u"没有找到铁血联盟2光盘，程序即将退出。", //The Jagged Alliance 2 v1.13 PLAY DISK was not found. Program will now exit.

	u"物品组合成功。",
 
	//58
	//Displayed with the version information when cheats are enabled.
	u"当前/最大进展:  %d％/%d％",		//"Current/Max Progress: %d%%/%d%%",//zww

	u"护送John和Mary？",
	
	// 60
	u"开关被激活",		//"Switch Activated.",

	u"%s的陶瓷片已经粉碎了!",	//"%s's ceramic plates have been smashed!",
	u"%s多打了%d发子弹！",	//"%s fires %d more rounds than intended!",
	u"%s多打了1发子弹！",	//"%s fires %d more round than intended!",

	u"你得先关闭物品信息界面！",

	u"无法快进 - 该分区有敌对的市民和/或血猫。", // 65	//L"Cannot compress time - hostile civilians and/or bloodcats are in this sector.",
};

// HEADROCK HAM 3.5: Added sector name
STR16 gzCWStrings[] = 
{
	u"是否呼叫邻近区域的援兵到%s？", //L"Call reinforcements to %s from adjacent sectors?",
};

// WANNE: Tooltips
STR16 gzTooltipStrings[] =
{
	// Debug info
	u"%s|位|置: %d\n",
	u"%s|亮|度: %d / %d\n",
	u"%s|目|标|距|离: %d\n",
	u"%s|I|D: %d\n",
	u"%s|订|单: %d\n",
	u"%s|属|性: %d\n",
	u"%s|当|前 |A|Ps: %d\n",
	u"%s|当|前 |生|命: %d\n",
	u"%s|当|前|精|力: %d\n",	
	u"%s|当|前|士|气: %d\n",
	u"%s|当|前|惊|慌|度: %d\n", //L"%s|Current |S|hock: %d\n",
	u"%s|当|前|压|制点数: %d\n",//L"%s|Current |S|uppression Points: %d\n",
	// Full info
	u"%s|头|盔: %s\n",
	u"%s|防|弹|衣: %s\n",
	u"%s|作|战|裤: %s\n",
	// Limited, Basic
	u"|护|甲: ",
	u"头盔 ",
	u"防弹衣 ",
	u"作战裤",
	u"装备了",
	u"无护甲",
	u"%s|夜|视|仪: %s\n",
	u"无夜视仪",
	u"%s|防|毒|面|具: %s\n",
	u"无防毒面具",
	u"%s|头|部|1: %s\n",
	u"%s|头|部|2: %s\n",
	u"\n(背包内) ",
	u"%s|武|器: %s ",
	u"空手",
	u"手枪",
	u"冲锋枪",
	u"步枪",
	u"机枪",
	u"霰弹枪",
	u"刀",
	u"重武器",
	u"无头盔",
	u"无防弹衣",
	u"无作战裤",
	u"|护|甲: %s\n",
	 // Added - SANDRO
	u"%s|技能 1: %s\n",
	u"%s|技能 2: %s\n", 
	u"%s|技能 3: %s\n",
    // Additional suppression effects - sevenfm
    u"%s|火|力|压|制导致的|A|P损失：%d\n",
    u"%s|火|力|压|制|耐|性: %d\n",
    u"%s|有|效|惊|吓|等|级：%d\n",
    u"%s|A|I|士|气：%d\n",
};

STR16 New113Message[] =
{
	u"风暴开始了。",
	u"风暴结束了。",
	u"下雨了。",
	u"雨停了。",
	u"小心狙击手……",
	u"火力压制！",
	u"点射",
	u"自动",
	u"榴弹",
	u"榴弹点射",
	u"榴弹自动",
	u"UB",			// INFO: UB = Under Barrel
	u"UBRST",
	u"UAUTO",
	u"BAYONET",
	u"狙击手！",
	u"已经点选物品，此时无法分钱。",
	u"新兵的会合地被挪至 %s, 因降落地点 %s 目前由敌人占据。",
	u"物品销毁",
	u"此类物品全部销毁",
	u"物品卖出",
	u"此类物品全部卖出",
	u"你得检查一下你的眼部装备",
	// Real Time Mode messages
	u"进入战斗模式",
	u"视野中没有敌人",
	u"即时潜行模式 关闭",
	u"即时潜行模式 开启",
	//L"Enemy spotted! (Ctrl + x to enter turn based)",
	u"发现敌人！", // this should be enough - SANDRO
	//////////////////////////////////////////////////////////////////////////////////////
	// These added by SANDRO
	u"%s偷窃成功！",// L"%s was successful on stealing!",
	u"%s没有足够的行动点来偷取所有所选物品。",// L"%s had not enough action points to steal all selected items.",
	u"是否在包扎前对 %s 实施手术？（可回复 %i 生命。）",// L"Do you want to make surgery on %s before bandaging? (You can heal about %i Health.)",
	u"是否对 %s 实施手术？（可回复 %i 生命。）",// L"Do you want to make surgery on %s? (You can heal about %i Health.)",
	u"是否进行必要的手术？（%i 个伤者）",// L"Do you wish to make necessary surgeries first? (%i patient(s))",
	u"是否在该伤者身上进行手术？",// L"Do you wish to make the surgery on this patient first?",
	u"在包扎前是否进行手术？",// L"Apply first aid automatically with necessary surgeries or without them?",
	u"%s手术完毕。",// L"Surgery on %s finished.",
	u"%s胸部中弹，失去1点生命上限！",// L"%s is hit in the chest and loses a point of maximum health!",
	u"%s胸部中弹，失去 %d 点生命上限！",// L"%s is hit in the chest and loses %d points of maximum health!",
	u"爆炸让%s失明了！",
	u"%s重获1点失去的 %s",// L"%s has regained one point of lost %s",
	u"%s重获%d点失去的 %s",// L"%s has regained %d points of lost %s",
	u"你的侦察能力避免了敌人的偷袭！",// L"Your scouting skills prevented you to be ambushed by the enemy!",
	u"多亏了你的侦查技能，你成功的避开了大群血猫！",// L"Thanks to your scouting skills you have successfuly avoided a pack of bloodcats!",
	u"%s命根子中弹，痛苦的倒下了！",// L"%s is hit to groin and falls down in pain!",	
	//////////////////////////////////////////////////////////////////////////////////////
	u"注意: 敌人尸体被发现!!!",
	u"%s [%d rnds]\n%s %1.1f %s",		
	u"AP不够！需要%d，你只有%d。",	//L"Insufficient AP Points! Cost %d, you have %d.",
	u"提示: %s",
	u"玩家力量: %d - 敌人力量: %6.0f",		//Surrender values to be printed, if DISPLAY_SURRENDER_VALUES = TRUE

	u"无法使用技能！",
	u"敌人在该分区时无法建造！",
	u"看不到那个地方！",
	u"无法发射炮弹，不是合理的区域定位！",
	u"无线电波段遭到干扰。无法通讯！",
	u"无线电操作失败！",
	u"迫击炮弹不足，无法在分区发动密集轰炸！",
	u"Items.xml里没有定义信号弹物品！",
	u"未发现迫击炮，无法执行密集轰炸！",
	u"干扰信号成功，不需要重复操作！",
	u"正在监听周围声音，无需重复操作！",
	u"正在观察，无需重复操作！",
	u"正在扫描干扰信号，无需重复操作！",
	u"%s没办法把%s用在%s上。",
	u"%s指示%s前来支援。",
	u"%s无线电设备没电了。",
	u"正在工作的无线电设备。",
	u"望远镜",
	u"病人",
};

STR16 New113HAMMessage[] = 
{
	// 0 - 5
	u"%s 害怕得退缩了！",//	L"%s cowers in fear!",
	u"%s 被压制住了！",// L"%s is pinned down!", //ham3.6
	u"%s 多打了几发子弹！",// L"%s fires more rounds than intended!",
	u"你不能在这个地区训练民兵。",// L"You cannot train militia in this sector.",
	u"民兵拾起 %s。",// L"Militia picks up %s.",
	u"有敌人出没时无法训练民兵！", // L"Cannot train militia with enemies present!", 
	// 6 - 10
	u"%s 缺乏训练民兵所需要的领导能力。",// L"%s lacks sufficient Leadership score to train militia.",
	u"此地训练民兵的教官不能超过 %d 名。",// L"No more than %d Mobile Militia trainers are permitted in this sector.",
	u"%s 和周边地区的游击队已经满员了！",// L"No room in %s or around it for new Mobile Militia!",
	u"你需要有至少 %d 个民兵在 %s 每个被解放的地区才能训练游击队。",// L"You need to have %d Town Militia in each of %s's liberated sectors before you can train Mobile Militia here.",
	u"有敌人出没时不能在任何设施内工作！",// L"Can't staff a facility while enemies are present!",
	// 11 - 15
	u"%s 缺乏就任于该设施所需智慧。",// L"%s lacks sufficient Wisdom to staff this facility.",
	u"%s 已经满员了。",// L"The %s is already fully-staffed.",
	u"使用该设施每小时消耗 $%d，你确定吗？",// L"It will cost $%d per hour to staff this facility. Do you wish to continue?",
	u"你没有足够的资金来支付今天的设施费用。付出$%d，还欠 $%d，当地人很不满。",// L"You have insufficient funds to pay for all Facility work today. $%d have been paid, but you still owe $%d. The locals are not pleased.",
	u"没有足够的资金来支付今天的设施费用。欠款 $%d，当地人很不满.。",// L"You have insufficient funds to pay for all Facility work today. You owe $%d. The locals are not pleased.",
	// 16 - 20
	u"你仍有 $%d 的欠款，同时你已经身无分文了！",// L"You have an outstanding debt of $%d for Facility Operation, and no money to pay it off!",
	u"你仍有 $%d 的欠款，在有钱还清这笔债务之前你不能分配雇佣兵去这个设施。",// L"You have an outstanding debt of $%d for Facility Operation. You can't assign this merc to facility duty until you have enough money to pay off the entire debt.",
	u"你有 $%d 的欠款，是否支付？",// L"You have an outstanding debt of $%d for Facility Operation. Would you like to pay it all back?",
	u"这个区域没有",// L"N/A in this sector",
	u"日常支出",// L"Daily Expenses",
	// 21 - 25
	u"维持民兵的资金不足！%d 名民兵回老家结婚去了。",// L"Insufficient funds to pay all enlisted militia! %d militia have disbanded and returned home.",
	u"要在战斗中查看某样物品，你必须先把它捡起来。", // L"To examine an item's stats during combat, you must pick it up manually first.",
	u"要在战斗中组合两样物品，你必须先把它们捡起来。", // L"To attach an item to another item during combat, you must pick them both up first.",
	u"要在战斗中合并两样物品，你必须先把它们捡起来。", // L"To merge two items during combat, you must pick them both up first.",
};

// HEADROCK HAM 5: Text dealing exclusively with Item Transformations.
STR16 gzTransformationMessage[] = 
{
	u"没有可用的转换方案", //L"No available adjustments",
	u"%s被拆开了", //L"%s was split into several parts.",
	u"%s被拆开了，部件放在了%s的背包里", //L"%s was split into several parts. Check %s's inventory for the resulting items.",
	u"由于背包没有足够空间，转换后%s的一些物品被丢在了地上", //L"Due to lack of inventory space after transformation, some of %s's items have been dropped to the ground.",
	u"%s被拆开了。由于背包没有足够空间，转换后%s的一些物品被丢在了地上", //L"%s was split into several parts. Due to a lack of inventory space, %s has had to drop a few items to the ground.",
	u"你希望转换该列所有%d吗？如果只想转换1个，请将它从该列中先取出来", //L"Do you wish to adjust all %d items in this stack? (To transform only one item, remove it from the stack first)",
	// 6 - 10
	u"拆分弹药箱，弹夹放入背包", //L"Split Crate into Inventory",
	u"拆分成%d发的弹夹", //L"Split into %d-rd Mags",
	u"%s被拆分成%d个弹夹每个有%d发子弹", //L"%s was split into %d Magazines containing %d rounds each.",
	u"%s拆分完成并放入%s的背包", //L"%s was split into %s's inventory.",
	u"%s的背包空间不足，放不下这个口径的弹夹了", //L"There is insufficient room in %s's inventory to fit any magazines of this caliber!",
};

// WANNE: This hardcoded text should not be used anymore in the game, because we now have those texts externalized in the "TableData\Email\EmailMercLevelUp.xml" file!
// WANNE: This are the email texts, when one of the 4 new 1.13 MERC mercs have levelled up, that Speck sends
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16	New113MERCMercMailTexts[] =
{
	// Gaston: Text from Line 39 in Email.edt
	u"鉴于Gaston最近发挥异常突出，他的服务费也跟着上涨。以我个人的观点，这一点也不让我惊讶。 ± ± Speck T. Kline ± ",
	// Stogie: Text from Line 43 in Email.edt
	u"请注意，Stogie近期能力有所提升，他的价格也要随之增长。 ± ± Speck T. Kline ± ",
	// Tex: Text from Line 45 in Email.edt
	u"请注意，因为Tex新获得的经验， 更高的身价才匹配他的能力。 ± ± Speck T. Kline ± ",
	// Biggens: Text from Line 49 in Email.edt
	u"鉴于Biggins发挥有所提高， 他的价格也同时上涨。 ± ± Speck T. Kline ± ",
};

// WANNE: This hardcoded text should not be used anymore in the game, because we now have those texts externalized in the "TableData\Email\EmailMercAvailable.xml" file!
// WANNE: This is email text (each 2 line), when we left a message on AIM and now the merc is back
STR16	New113AIMMercMailTexts[] =
{
	// Monk
	u"转发自AIM服务器：Victor Kolesnikov的信件",
	u"你好，这是Monk，留言已收到。我已经回来了，你可以联系我了。 ± ± 等你的电话。 ± ",

	// Brain: Text from Line 60
	u"转发自AIM服务器：Janno Allik的信件",
	u"我已经准备好接受任务了。我有空干任何事情 ± ± Janno Allik ± ",

	// Scream: Text from Line 62
	u"转发自AIM服务器：Lennart Vilde的信件",
	u"Lennart Vilde已经准备好了！ ± ",

	// Henning: Text from Line 64
	u"转发自AIM服务器：Henning von Branitz的信件",
	u"你的留言我已收到，谢谢。请到AIM主页联系我，然后讨论招募事宜。 ± ± 那时见！ ± ± Henning von Branitz ± ",

	// Luc: Text from Line 66
	u"转发自AIM服务器：Luc Fabre的信件",
	u"收到留言，Merci（谢谢）！ 你能考虑我我非常高兴。你知道在哪里能找到我。 ± ± 希望能收到你的电话。 ± ",

	// Laura: Text from Line 68
	u"转发自AIM服务器：Dr. Laura Colin的信件",
	u"你好！非常高兴你能给我留言，我很感兴趣。 ± ± 请再上AIM，我愿意听听详细事宜 ± ± 此致敬礼！ ± ± Dr. Laura Colin ± ",

	// Grace: Text from Line 70
	u"转发自AIM服务器：Graziella Girelli的信件",
	u"你上次想联系我但是没有成功。± ± 你懂得？家庭聚会啦。我现在已经厌倦了我的家庭，你能再上AIM联系我的话我会非常高兴 ± ± Ciao（再见）！ ± ",

	// Rudolf: Text from Line 72
	u"转发自AIM服务器：Rudolf Steiger的信件",
	u"你知道我每天有多少个电话要接吗？每个蠢货都认为他可以Call我。 ± ± 反正我回来了，前提是你真的有有趣的工作给我的话。 ± ",

	// WANNE: Generic mail, for additional merc made by modders, index >= 178
	u"转发自AIM服务器：Message about merc availability",
	u"我收到你的留言，等你联系。 ± ",
};

// WANNE: These are the missing skills from the impass.edt file
// INFO: Do not replace the ± characters. They indicate the <B2> (-> Newline) from the edt files
STR16 MissingIMPSkillsDescriptions[] =
{
	// Sniper
	u"狙击手: 拥有鹰的眼睛和百步穿杨的枪法！± ",
	// Camouflage
	u"伪装: 跟你的伪装迷彩比起来，树丛看起来倒象是假的！± ",
	// SANDRO - new strings for new traits added
	// MINTY - Altered the texts for more natural English, and added a little flavour too
	// Ranger
	u"猎兵：你跟那些从德克萨斯来的土包子可大不一样！ ± ",
	// Gunslinger
	u"快枪手：拿着一两把手枪，你可以和Billy the Kid一样致命！ ± ",
	// Squadleader
	u"领队：天生的领袖，你的队员需要你的灵感！ ± ",
	// Technician
	u"技师：你比MacGyver牛逼多了！无论机械、电子产品还是爆破物，你都能修！ ± ",
	// Doctor
	u"军医：从轻微擦伤到开肠破肚，甚至截肢，你都能治！ ± ",
	// Athletics
	u"运动员：你的速度和活力能和奥运会运动员相提并论！± ",
	// Bodybuilding
	u"健身：施瓦辛格？窝囊废一个。你只用一只手就能办掉他。 ± ",
	// Demolitions
	u"爆破：播种手雷，深埋炸弹，看羊羔飞。这就是你的生活！ ± ",
	// Scouting
	u"侦查：没有什么东西你觉察不到！ ± ",
	// Covert ops
	u"特工: 你让詹姆斯邦德甘拜下风！ ± ",		// L"Covert Operations: You make 007 look like an amateur! ± ",
	// Radio Operator
	u"无线电操作员：你通过使用通讯设备让队伍的战略和战术水平得到了提升。 ± ",	//L"Radio Operator: Your usage of communication devices broaden your team's tactical and strategic skills. ± ",
};

STR16 NewInvMessage[] = 
{
    u"此时无法拾起背包",
	u"背包中无处可放",
	u"没发现背包",
	u"拉锁只在战斗中有效",
	u"背包拉锁打开时无法移动",
	u"你确定要变卖该地区所有物品吗？",
	u"你确定要销毁该地区所有物品吗？",
	u"装备大背包后无法爬上房顶",
	u"所有人的背包已放下",
	u"所有人已背起所属的背包",
};

// WANNE - MP: Multiplayer messages
STR16 MPServerMessage[] =
{
	// 0
	u"启动RakNet服务器...",
	u"服务器启动,等待连接...",
	u"你现在必须按'2'来连接你的客户端和服务器。",
	u"服务器已经在运行。",
	u"服务器启动失败。终止中。",
	// 5
	u"%d/%d 客户端已经准备好进入即时模式。",
	u"服务器断开并关闭。",
	u"服务器没有运行。",
	u"客户端仍在载入, 请稍等...",
	u"服务器启动之后你无法更改着陆点。",
	// 10
	u"已发送文件 '%S' - 100/100",//L"Sent file '%S' - 100/100",
	u"文件已发送到 '%S' ",//	L"Finished sending files to '%S'.",
	u"开始发送文件到 '%S'.",//	L"Started sending files to '%S'.",
	u"使用空域视图选择你想进入的地图。你只能在点击“开始游戏”按钮前更换地图。",	// L"Use the Airspace view to select a map you wish to play. If you want to change the map you have to do this before clicking the 'Start Game' button.",
};

STR16 MPClientMessage[] =
{
	// 0
	u"启动RakNet客户端...",
	u"正在连接IP: %S ...",
	u"接受游戏设置: ",
	u"你已经连接上了。",
	u"你已经开始连接...",
	// 5
	u"客户端 #%d - '%S' 已被雇佣 '%s'。",
	u"客户端 #%d - '%S' 已雇佣另一名佣兵。",
	u"你已准备 - 准备就绪 = %d/%d.",
	u"你不再准备 - 准备就绪 = %d/%d.",
	u"开始战斗...",
	// 10
	u"客户端 #%d - '%S' 已准备 - 准备就绪 = %d/%d.",
	u"客户端 #%d - '%S' 不再准备 - 准备就绪 = %d/%d",
	u"你已准备。 等候其他客户端... 按'OK'如果你已准备就绪。",
	u"让我们开始战斗！",
	u"要开始游戏必须运行一台客户端。",
	// 15
	u"游戏无法开始。没有佣兵被雇佣...",
	u"等待服务器解锁便携电脑出现'OK'...",
	u"中断",
	u"中断结束",
	u"鼠标方格坐标: ",
	// 20
	u"X: %d, Y: %d",
	u"坐标值: %d",
	u"服务器独占模式",
	u"手动选择服务器优先级:  ('1' - 授权 便携电脑/雇佣)  ('2' - 启动/载入 级别)  ('3' - 解锁 UI)  ('4' - 完成设置)",	
	u"分区=%s, 最大客户端数=%d, 最大佣兵数=%d, 游戏模式=%d, 同一佣兵=%d, 伤害倍数=%f, 时间前进=%d, 秒/Tic=%d, 取消 BobbyRay=%d, 取消 Aim/Merc 装备=%d, 取消士气=%d, 测试=%d",
	// 25
	u"",
	u"新建连接: 客户端 #%d - '%S'.",
	u"队: %d.",//not used any more
	u"'%s' (客户端 %d - '%S') 已被 '%s' (客户端 %d - '%S' 杀死)",
	u"踢出客户端 #%d - '%S'",
	// 30
	u"开始排序客户端号. #1: %S, #2: %S, #3: %S, #4: %S",
	u"开始客户端 #%d",
	u"请求即时模式...",
	u"转回即时模式。",
	u"错误: 转回过程中出现错误。",
	// 35
	u"要解锁笔记本电脑开始雇佣吗? (连接所有客户端?)",
	u"服务器已经解锁笔记本电脑。开始雇佣！",
	u"中断。",
	u"你无法更改着陆点，如果你只是客户端而不是服务器。",
	u"你拒绝投降, 因为你在一个多人游戏中。",
	// 40
	u"你所有的佣兵全部死亡！",
	u"激活观看模式。",
	u"你已被击败！",
	u"对不起, 在多人游戏中无法攀登。",
	u"你雇佣了 '%s'",
	// 45
	u"当开始购买后你不能更换地图",//	L"You cant change the map once purchasing has commenced",
	u"地图改为 '%s'",//	L"Map changed to '%s'",
	u"玩家 '%s' 断开连接, 踢出游戏",//	L"Client '%s' disconnected, removing from game",
	u"您已经断开连接，返回主菜单",//	L"You were disconnected from the game, returning to the Main Menu",
	u"连接失败, 5秒内重试, 还有 %i 次重试机会……",//	L"Connection failed, Retrying in 5 seconds, %i retries left...",
	//50
	u"连接失败，放弃……",//	L"Connection failed, giving up...",
	u"在另一个玩家进入前您无法开始游戏",//	L"You cannot start the game until another player has connected",
	u"%s : %s",
	u"发送给所有人",//	L"Send to All",
	u"发送给盟友",//	L"Allies only",
	// 55
	u"此游戏已经开始，无法加入。",//	L"Cannot join game. This game has already started.",
	u"%s (team): %s",
	u"#%i - '%s'",//	L"Client #%i - '%s'",
	u"%S - 100/100",
	u"%S - %i/100",
	// 60
	u"已收到服务器的所有文件。",//	L"Received all files from server.",
	u"'%S' 完成下载。",//	L"'%S' finished downloading from server.",
	u"'%S' 开始从服务器下载。",//	L"'%S' started downloading from server".,
	u"在全部客户端的文件未接收完以前不能开始游戏",//	L"Cannot start the game until all clients have finished receiving files",
	u"你需要下载修改后的文件才能继续游戏, 你想继续吗？",//	L"This server requires that you download modified files to play, do you wish to continue?",
	// 65
	u"点击 '准备' 进入战术画面。",//	L"Press 'Ready' to enter tactical screen.",
	u"不能连接到服务器，因为你的版本 %S 和服务器端的版本 %S 不同。",
	u"你击毙了一个敌人。",
	u"无法启动游戏，因为所有小队都一样。",	//L"Cannot start the game, because all teams are the same.",
	u"服务器使用了新装备系统（NIV），但是你的屏幕分辨率不支持NIV。", //
	// 70
	u"无法保存接收文件'%S'",
	u"%s的炸弹被%s拆除了",
	u"你输了，真丢人",	// All over red rover
	u"禁用观众模式",
	u"选择所要踢出游戏的用户：#1: <取消>, #2: %S, #3: %S, #4: %S",
	// 75
	u"队伍%s被消灭了",
	u"客户端初始化失败。结束游戏。",
	u"客户端连接中断，强行关闭。",
	u"客户端无响应。",
	u"提示：如果游戏卡死（对手进度条不动），告知服务端然后按ALT+E获取控制权！",	
	// 80
	u"AI回合 - %d剩余",	
};

STR16 gszMPEdgesText[] =
{
	u"北", //L"N",
	u"东", //L"E",
	u"南", //L"S",
	u"西", //L"W",
	u"中", //L"C",	// "C"enter
};

STR16 gszMPTeamNames[] =
{
	u"F小队",
	u"B小队",
	u"D小队",
	u"C小队",
	u"N/A",		// Acronym of Not Applicable
};

STR16 gszMPMapscreenText[] =
{
	u"游戏类型: ",//	L"Game Type: ",
	u"玩家: ",//	L"Players: ",
	u"所拥有的佣兵: ",//	L"Mercs each: ",
	u"手提电脑打开时你无法开始移动。",//	L"You cannot change starting edge once Laptop is unlocked.",
	u"手提电脑开启后你无法更换队伍。",//	L"You cannot change teams once the Laptop is unlocked.",
	u"随机佣兵: ",//	L"Random Mercs: ",
	u"Y",
	u"难度:",//	L"Difficulty:",
	u"服务器版本:",   //Server Version
};

STR16 gzMPSScreenText[] =
{
	u"记分板",//	L"Scoreboard",
	u"继续",//	L"Continue",
	u"取消",//	L"Cancel",
	u"玩家",//	L"Player",
	u"杀人数",//	L"Kills",
	u"死亡数",//	L"Deaths",
	u"女王的部队",//	L"Queen's Army",
	u"命中数",//	L"Hits",
	u"脱靶数",//	L"Misses",
	u"准确度",//	L"Accuracy",
	u"损害量",//	L"Damage Dealt",
	u"受损量",//	L"Damage Taken",
	u"请等待服务器指令按‘继续’。"	//L"Please wait for the server to press 'Continue'."
};

STR16 gzMPCScreenText[] =
{
	u"取消",//	L"Cancel",
	u"连接到服务器",//	L"Connecting to Server",
	u"获得服务器设置",//	L"Getting Server Settings",
	u"下载定制文件",//	L"Downloading custom files",
	u"按 'ESC' 取消， 'Y' 开始聊天",//	L"Press 'ESC' to cancel or 'Y' to chat",
	u"按 'ESC' 取消",//	L"Press 'ESC' to cancel",
	u"准备"//	L"Ready"
};

STR16 gzMPChatToggleText[] =
{
	u"发送给所有人",//	L"Send to All",
	u"发送给盟友",//	L"Send to Allies only",
};

STR16 gzMPChatboxText[] =
{
	u"多人聊天",//	L"Multiplayer Chat",
	u"聊天: 按 'Enter' 发送， 'Esc' 取消。",//	L"Chat: Press 'ENTER' to send of 'ESC' to cancel.",
};


STR16 pSkillTraitBeginIMPStrings[] =
{
	// For old traits 用于旧特长
	u"下一页你必须依照你作为雇佣兵的专业选择特长。注意你只能选择两种一般特长或者一种专家级特长。",
	u"你可以只选择一个专家特长或者干脆什么也不选，作为回报你会得到额外的能力点数。注意电子、左右开弓和伪装是没有专家级的。",
	// For new major/minor traits 用于新的主/副特长
	u"下一步你将会为你的佣兵选择专业技能。在第一页你可以选择%d项潜在主技能，代表佣兵在你的小队里的角色，第二页你可以选择副技能，代表个人特征。", // L"Next stage is about choosing your skill traits according to your professional specialization as a mercenary. On first page you can select up to %d potential major traits, which mostly represent your main role in a team. While on second page is list of possible minor traits, which represent personal feats.",
	u"最多只能选择%d项。这意味着如果你没有选择主技能，你可以选择%d项副技能。如果你选择了两个主技能（或者一个加强技能），你只能再选择%d项副技能。", // L"No more then %d choices altogether are possible. This means that if you choose no major traits, you can choose %d minor traits. If you choose two major traits (or one enhanced), you can then choose only %d minor trait(s)...",
};

STR16 sgAttributeSelectionText[] = 
{
	u"请 按 照 你 对 自 己 的 感 觉 ， 调 整 你 的 各 项 能 力 值 。 各 项 能 力 值 的 最 大 值 为",
	u"IMP能力值和技能概览。",
	u"奖励点数 :",
	u"开始等级",
	// New strings for new traits
	u"下一页你将设定你的属性（生命, 敏捷, 灵敏，力量和智力）和基本技能。属性不能低于 %d。",
	u"其余的是“技能”，它可以设定为零，表示你对此一窍不通。",
	u"所有初始数值都设置在最低，其中有一些数值因为你选择的特技而被设在一个最低标准，不能低于该标准。",
};

STR16 pCharacterTraitBeginIMPStrings[] =
{
	u"I.M.P. 性格分析",
	u"现在开始你个人档案的建立，在第一页会有一些性格特质给你的角色选择，可能你会发觉列出的选择未能完全反映你的性格，但是请至少选择一样你认为最接近你的。",
	u"下面来设定你性格上的缺陷，相信自己做一个诚实的孩子吧！每个人至少都有一种缺陷的。真实反映有助于让你的未来雇主更能了解你的潜力，避免给你安排不利的工作环境。",
};

STR16 gzIMPAttitudesText[]=
{
	u"平常",
	u"友善",
	u"独行侠",
	u"乐观主义者",
	u"悲观主义者",
	u"有侵略性",
	u"傲慢自大",
	u"大人物",
	u"神憎鬼厌",
	u"胆小鬼",
	u"I.M.P. 性格特征",
};

STR16 gzIMPCharacterTraitText[]=
{
	u"普通",
	u"喜欢社交",
	u"独行侠",
	u"乐观",
	u"坚定自信",
	u"知识份子",
	u"野性",
	u"侵略性",
	u"镇定",
	u"无所畏惧",
	u"和平主义者",
	u"恶毒",
	u"爱炫耀",
	u"I.M.P. 性格特征",
};

STR16 gzIMPColorChoosingText[] = 
{
	u"I.M.P. 颜色及身型",
	u"I.M.P. 颜色",
	u"请选择你喜欢的IMP发色、肤色、服装颜色以及体型。",
	u"请选择你喜欢的IMP发色、肤色、服装颜色。",
	u"点选这里佣兵将单手持大枪",
	u"\n(提示: 你必须有强壮体格.)",
};

STR16 sColorChoiceExplanationTexts[]=
{
	u"头色",
	u"肤色",
	u"上衣颜色",
	u"裤子颜色",
	u"一般体型",
	u"魔鬼身材",
};

STR16 gzIMPDisabilityTraitText[]=
{
	u"身心健全",
	u"怕热",
	u"神经质",
	u"幽闭恐慌症",
	u"旱鸭子",
	u"怕虫",
	u"健忘",
	u"神经错乱",
	u"聋子", //L"Deaf",
	u"近视眼", //L"Shortsighted",
	u"I.M.P. 性格缺陷",
};

STR16 gzIMPDisabilityTraitEmailTextDeaf[] =
{
	u"我们觉得你肯定会因为这不是语音信息很高兴。", //L"We bet you're glad this isn't voicemail.",
	u"你不是小时候去迪厅去多了，就是离大规模火炮轰击太近，或者就是太老了。总之，你的队友最好开始学习手语了。", // L"You've either visited to many discos in your teens, or were to close a massive artillery bombardment. Or just old. Either way, your team better learn sign language.",
};

STR16 gzIMPDisabilityTraitEmailTextShortSighted[] =
{
	u"如果丢了眼镜你就死定了。", // L"You'll be screwed if you ever lose your glasses.",
	u"因为你在发光的长方体前面花了太久时间。你应该多吃点胡萝卜，你见过戴眼镜的兔子么？没有吧。", // L"That happens when you spend your days in front of glowing rectangles. You should have eaten more carrots. Ever seen a rabbit with glasses? Figures.",
};

// HEADROCK HAM 3.6: Error strings for assigning a merc to a facility
STR16 gzFacilityErrorMessage[]=
{
	u"%s 缺乏所需的力量。",
	u"%s 缺乏所需的敏捷。",
	u"%s 缺乏所需的灵活。",
	u"%s 缺乏所需的生命值。",
	u"%s 缺乏所需的智慧。",
	u"%s 缺乏所需的枪法。",
	// 6 - 10
	u"%s 缺乏所需的医疗技术。",
	u"%s 缺乏所需的机械技术。",
	u"%s 缺乏所需的领导能力。",
	u"%s 缺乏所需的爆破技术来完成这项任务。",
	u"%s 缺乏所需的经验来完成这项任务。",
	// 11 - 15
	u"%s 的士气不足以完成这项任务。",
	u"%s 过度疲劳, 无法完成任务。",
	u"%s 的忠诚度不足. 当地人拒绝让你执行这项任务。",
	u"已经有太多人被分配到%s了。",
	u"已经有太多人在%s执行这项任务了。",
	// 16 - 20
	u"%s找不到更多需要修理的物品。",
	u"%s损失了一些%s, 在%s的工作中！",
	u"%s损失了一些%s, 在%s, %s的工作中！",
	u"%s 在%s工作时负伤，急需医护！",
	u"%s 在%s，%s工作时负伤，急需医护！",
	// 21 - 25
	u"%s 在%s工作时负伤，只不过是皮外伤。",
	u"%s 在%s，%s工作时负伤，只不过是皮外伤。",
	u"%s地区的居民似乎对%s的出现不满。",
	u"%s地区的居民似乎对%s在%s的行为不满。",
	u"%s在%s的所作所为造成地区忠诚度下降！",
	// 26 - 30
	u"%s在%s, %s的所作所为造成 地区忠诚度下降!",
	u"%s喝高了", // <--- This is a log message string.
	u"%s在%s得了重病, 被暂时解职了。",
	u"%s得了重病, 无法继续在%s, %s的活动。",
	u"%s在%s负伤了。", // <--- This is a log message string.
	// 31 - 35
	u"%s在%s负了重伤。", //<--- This is a log message string.
	u"现在这里有俘虏能认得出%s。", 
	u"%s现在是人尽皆知的佣兵告发者。至少需要再等%d小时。",


};

STR16 gzFacilityRiskResultStrings[]=
{
	u"力量",
	u"灵活",
	u"敏捷",
	u"智慧",
	u"生命",
	u"枪法",
	// 5-10
	u"领导",
	u"机械",
	u"医疗",
	u"爆破",
};

STR16 gzFacilityAssignmentStrings[]=
{
	u"环境",
	u"工作人员",
	u"饮食",
	u"休息",
	u"修理物品",
	u"修理%s", // Vehicle name inserted here
	u"修理机器人",
	// 6-10
	u"医生",
	u"病人",
	u"锻炼力量",
	u"锻炼敏捷",
	u"锻炼灵活",
	u"锻炼生命",
	// 11-15
	u"锻炼枪法",
	u"锻炼医疗",
	u"锻炼机械",
	u"锻炼领导",
	u"锻炼爆破",
	// 16-20
	u"学习力量",
	u"学习敏捷",
	u"学习灵活",
	u"学习生命",
	u"学习枪法",
	// 21-25
	u"学习医疗",
	u"学习机械",
	u"学习领导",
	u"学习爆破",
	u"训练力量",
	// 26-30
	u"训练敏捷",
	u"训练灵活",
	u"训练生命",
	u"训练枪法",
	u"训练医疗",
	// 30-35
	u"训练医疗",
	u"训练领导",
	u"训练爆破",
	u"审讯俘虏", //L"Interrogate Prisoners",
	u"便衣揭发",
	// 36-40
	u"传播谣言",
	u"传播谣言",	// spread propaganda (globally)
	u"搜集谣言",
    u"Command Militia",	// militia movement orders
};
STR16 Additional113Text[]=
{
	u"Jagged Alliance 2 v1.13 窗口模式需要一个16bpp或更少的颜色深度。",
	u"Jagged Alliance 2 v1.13 全屏模式选择的分辨率不能高于系统桌面分辨率 (%d x %d)。",	// 
	u"存盘文件内部读取错误：存盘文件的“%s”数量（%d）跟 Ja2_Options.ini 设置的（%d）不一致。",	//L"Internal error in reading %s slots from Savegame: Number of slots in Savegame (%d) differs from defined slots in ja2_options.ini settings (%d)",	
	// WANNE: Savegame slots validation against INI file
	u"佣兵 (MAX_NUMBER_PLAYER_MERCS) / 交通工具 (MAX_NUMBER_PLAYER_VEHICLES)", 
	u"敌人 (MAX_NUMBER_ENEMIES_IN_TACTICAL)", 
	u"动物 (MAX_NUMBER_CREATURES_IN_TACTICAL)", 
	u"民兵 (MAX_NUMBER_MILITIA_IN_TACTICAL)", 
	u"平民 (MAX_NUMBER_CIVS_IN_TACTICAL)",

};

// SANDRO - Taunts (here for now, xml for future, I hope)
// MINTY - Changed some of the following taunts to sound more natural
STR16 sEnemyTauntsFireGun[]=
{
	u"吃我一发吧！",
	u"兔崽子，来见你外公！", // MINTY - "Touch this" just doesn't sound right, so I changed it to a Scarface quote.
	u"放马过来吧!",
	u"你是我的了!",
	u"去死吧!",
	u"害怕了吗?操你妈妈的!",
	u"这会很痛的哦!",
	u"来吧你这个混蛋!",
	u"战吧！很快就会分出胜负的！",
	u"过来爸爸的怀抱里吧!",
	u"你的葬礼马上就会举行的了!",
	u"小样！你很快就会被打包寄回去的！",
	u"嘿！想玩玩是吧？",
	u"臭婊子，你早应该呆在家里！",
	u"靠！",
};

STR16 sEnemyTauntsFireLauncher[]=
{

	u"把你们做成烤肉!",// L"We have a barbecue here.",
	u"送给你的礼物!",// L"I got a present for ya.",
	u"灰飞烟灭吧!",// L"Bam!",
	u"说“茄子”!",// L"Smile!",
};

STR16 sEnemyTauntsThrow[]=
{
	u"给我接住!",
	u"这是给你的!",
	u"老鼠给我出来吧！",
	u"这个是专门给你尝尝的.",
	u"灭哈哈哈哈哈!",
	u"接住吧！猪头！",
	u"我就喜欢这样！",
};

STR16 sEnemyTauntsChargeKnife[]=
{
	u"我要把你的头皮活活剥下来!死人头！",
	u"来跟我玩玩吧！",
	u"我要让你开肠破肚!",
	u"我会把你碎尸万段!",
	u"他妈的!",
};

STR16 sEnemyTauntsRunAway[]=
{
	u"靠！看来我们遇到纯爷们了...",
	u"我参加军队是为了抢娘们而不是来送死的!",
	u"我受够啦!",
	u"上帝啊!救救我吧！",
	u"我可不想白白送死...",
	u"妈妈咪啊",
	u"老子还会回来的！后会有期！",

};

STR16 sEnemyTauntsSeekNoise[]=
{
	u"我似乎听见啥了!",
	u"谁在那里?",
	u"搞什么搞?",
	u"嘿！是谁？...",

};

STR16 sEnemyTauntsAlert[]=
{
	u"他们就在那里!",
	u"现在我们来玩玩吧!",
	u"我没想到会变成这样...",

};

STR16 sEnemyTauntsGotHit[]=
{
	u"啊啊啊!",
	u"呜呜!",
	u"痛死我啦!",
	u"操你妈妈的!",
	u"你会后悔的!",
	u"什么..!",
	u"你现在可是真把爷我惹火了！",

};

STR16 sEnemyTauntsNoticedMerc[]=
{
	u"草…我草！", //L"Da'ffff...!",
	u"我的天哪！", //L"Oh my God!",
	u"真他妈的！", //L"Holy crap!",
	u"有敌人！", //L"Enemy!!!",
	u"警报！警报！", //L"Alert! Alert!",
	u"这儿有一个！", //L"There is one!",
	u"进攻！", //L"Attack!",

};

//////////////////////////////////////////////////////
// HEADROCK HAM 4: Begin new UDB texts and tooltips
//////////////////////////////////////////////////////
STR16 gzItemDescTabButtonText[] =
{
	u"说明",
	u"常规",
	u"进阶",
};

STR16 gzItemDescTabButtonShortText[] =
{
	u"说明",
	u"常规",
	u"进阶",
};

STR16 gzItemDescGenHeaders[] =
{
	u"基本性能",
	u"附加性能",
	u"AP 消耗",
	u"点射 / 连发",
};

STR16 gzItemDescGenIndexes[] =
{
	u"参数.",
	u"0",
	u"+/-",
	u"=",
};

STR16 gzUDBButtonTooltipText[]=
{
	u"|说|明|页|面:\n \n显示该物品基本的文字描述。",
	u"|常|规|性|能|页|面:\n \n显示该物品的详细性能数据。\n \n武器：再次点击进入第二页。",
	u"|进|阶|性|能|页|面:\n \n显示使用该物品的额外效果。",
};

STR16 gzUDBHeaderTooltipText[]=
{
	u"|基|本|性|能:\n \n由物品类别（武器/护甲/杂物）决定的基本性能与数据。",
	u"|附|加|性|能:\n \n该物品的附加特性，以及（或）附加能力。",
	u"|A|P |消|耗:\n \n使用这件武器需要耗费的AP。",
	u"|点|射 |/ |连|发|性|能:\n \n武器在点射/连发模式下的相关数据。",
};

STR16 gzUDBGenIndexTooltipText[]=
{
	u"|参|数|图|标:\n \n鼠标悬停显示参数名称",
	u"|基|本|数|值:\n \n该物品使用的基本数值，不包括由附件或弹药导致的\n奖励或惩罚。",
	u"|附|件|加|成:\n \n弹药，附件或较差的物品状态导致的\n奖励或惩罚。",
	u"|最|终|数|值:\n \n该物品使用的最终数值，包括所有由附件或弹药导致的\n奖励或惩罚。",
};

STR16 gzUDBAdvIndexTooltipText[]=
{
	u"参数图标（鼠标悬停显示名称）",
	u"|站|立 姿态的奖励/惩罚",
	u"|蹲|伏 姿态的奖励/惩罚",
	u"|匍|匐 姿态的奖励/惩罚",
	u"奖励/惩罚",
};

STR16 szUDBGenWeaponsStatsTooltipText[]=
{
	u"|精|度",
	u"|杀|伤|力",
	u"|射|程",
	u"|操|控|难|度",
	u"|精|瞄|等|级",
	u"|瞄|准|镜|倍|率",
	u"|红|点|效|果",
	u"|消|焰",
	u"|噪|音",
	u"|可|靠|性",
	u"|修|理|难|度",
	u"|精|瞄|最|低|有|效|距|离",
	u"|命|中|率|修|正",	
	u"|举|枪|A|P",
	u"|单|发|A|P",
	u"|点|射|A|P",
	u"|连|发|A|P",
	u"|上|弹|A|P",
	u"|换|弹|夹|A|P",
	u"",
	u"|后|坐|力",
	u"|连|发|子|弹|数/5|A|P",
	u"",
};

STR16 szUDBGenWeaponsStatsExplanationsTooltipText[]=
{
	u"\n \n决定该武器发射的子弹偏离瞄准点的远近。\n \n数值范围：0~100。越高越好。",
	u"\n \n决定该武器发射的子弹的平均伤害，不包括\n护甲或穿甲修正。\n \n该数值越高越好。",
	u"\n \n从该枪射出的子弹在落地前的\n最大飞行距离（格数）。\n \n该数值越高越好。",
	u"\n \n决定握持该武器进行射击时的操控难度。\n \n操控难度越高，命中率越低。\n \n该数值越低越好。",
	u"\n \n这个数值显示了该武器的精瞄等级。\n \n精瞄等级越低，每次瞄准获得的命中率加成越\n高。因此，精瞄等级要求较低的武器可以在不损\n失精度的情况下更快地瞄准。\n \n该数值越低越好。",
	u"\n \n该值大于1.0时，远距离瞄准中的误差会按比例减小。\n \n \n请注意，高倍率瞄准镜不利于射击距离过近的目标。\n \n \n该值为1.0则说明该武器未安装瞄准镜。\n",
	u"\n \n在一定距离上按比例减少瞄准误差。\n \n红点效果只在一定距离内有效，因为超过该距离\n光点就会开始暗淡，最终在足够远处消失。\n \n该数值越高越好。",
	u"\n \n该属性起作用时，武器发射不会产生枪焰。\n \n \n敌人不能通过枪焰判断你的位置，但是他们仍然可\n能听到你。",
	u"\n \n该参数显示了武器开火时枪声传播的\n范围（格数）。\n \n此范围内的敌人均有可能听到枪声。\n \n该数值越低越好。",
	u"\n \n决定了该武器使用时损耗的快慢。\n \n该数值越高越好。",
	u"\n \n决定了修理难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n黄色 = 只有工兵和特殊NPC可以修复损坏值\n \n红色 = 这个物品不能被修理\n \n 该数值越高越好",  //L"\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only Technicians and special\nNPCs can repair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
	u"\n \n瞄准镜提供瞄准命中率加成的最短距离。\n（再近就无效了）",
	u"\n \n激光瞄准器提供的命中率修正。",	
	u"\n \n端枪准备开火所需的AP。\n \n举起该武器后，连续发射不会再消耗\n举枪AP。\n \n但是，除转向和开火之外的其他动作均会放\n下武器。\n \n该数值越低越好。",
	u"\n \n该武器射出单发弹药所需的AP，\n对于枪械而言，\n该数值显示了在不精瞄的情况下发射\n一发子弹的AP消耗。\n \n如果该图标为灰色，则该武器不可单发射击。\n \n该数值越低越好。",
	u"\n \n一次点射所需的AP。\n \n每次点射的子弹数由枪支本身决定，\n并显示在该图标上。\n \n如果该图标发灰，则该武器不可点射。\n \n该数值越低越好。",
	u"\n \n连发模式下，该武器一次\n齐射三发子弹所需的AP。\n \n超过3发子弹，\n则需要额外的AP。\n \n如果该图标发灰，则该武器不可连发。\n \n该数值越低越好。",
	u"\n \n重新装填子弹所需的AP。\n \n该数值越低越好。",
	u"\n \n在射击间歇为该武器手动更换弹匣的AP消耗。\n \n该数值越低越好。",
	u"",	// No longer used!
	u"\n \n该参数是武器枪口在单发或自动模式下每发子弹所造成的最大偏移量。\n \n该数值越低越好。",
	u"\n \n该参数显示了该武器每多花费5AP在连发模式时\n可多发射的子弹数。\n \n该数值越高越好。",
	u"\n \n决定了修理该武器的难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n黄色 = 只有特殊NPC可以修复损坏值\n \n红色 = 这个物品不能被修理\n \n 该数值越高越好", //L"\n \nDetermines how difficult it is to repair\nthis weapon and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only special NPCs can\nrepair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenArmorStatsTooltipText[]=
{
	u"|防|护|值",
	u"|覆|盖|率",
	u"|损|坏|率",
	u"|修|理|难|度",
};

STR16 szUDBGenArmorStatsExplanationsTooltipText[]=
{
	u"\n \n这是护具最重要的属性，决定了其可以吸收多\n少伤害。然而，穿甲攻击以及其他的随机因素\n都可能对最终的伤害值产生影响。\n \n该数值越高越好。",
	u"\n \n决定该护具对身体的防护面积。\n \n如果该值低于100%，则攻击有可能\n对未被护具保护的部分身体造成最大伤害。\n该值越高越好。",
	u"\n \n显示护具被击中时的磨损速率，\n与其吸收的伤害成比例。\n该值越低越好。",
	u"\n \n决定了护甲修理难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n黄色 = 只有工兵和特殊NPC可以修复损坏值\n \n红色 = 这个物品不能被修理\n \n 该值越高越好", //L"\n \nDetermines how difficult it is to repair\nthis armor and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only Technicians and special\nNPCs can repair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
	u"\n \n决定了护甲修理难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n黄色 = 只有特殊NPC可以修复损坏值\n \n红色 = 这个物品不能被修理\n \n 该值越高越好", //L"\n \nDetermines how difficult it is to repair\nthis armor and who can fully repair it.\n \ngreen = Anybody can repair it.\n \nyellow = Only special NPCs can\nrepair it beyond repair threshold.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenAmmoStatsTooltipText[]=
{
	u"|侵|彻|力|（|穿|甲|弹|）",
	u"|翻|搅|力|（|开|花|弹|）",
	u"|爆|炸|力|（|炸|子|儿|）",
	u"|过|热|修|正",
	u"|毒|性|百|分|比",
	u"|污|垢|修|正",
};

STR16 szUDBGenAmmoStatsExplanationsTooltipText[]=
{
	u"\n \n即子弹穿透目标护甲的能力。\n \n该值小于1时，被子弹命中的护甲的防护值会成比例减少。\n \n反之，当该值大于1时，\n则增加了目标护甲的防护值。\n \n该数值越低越好。",
	u"\n \n该值决定子弹打穿护甲击中身体时的伤害力\n加成。\n \n该值大于1时，子弹在穿过护甲后会增加伤害。\n \n当该值小于1时，子弹穿过护甲后会减少伤害。\n \n该数值越高越好。",
	u"\n \n该值是子弹在击中目标前已经造成的潜在伤害的倍率。\n \n大于1的数值可以增加伤害，\n反之则减少伤害。\n \n该数值越高越好。",
	u"\n \n子弹温度系数。\n \n该数值越低越好。",
	u"\n \n该值决定子弹伤害中具有毒性的百分比。",
	u"\n \n弹药造成的额外污垢。\n \n该数值越低越好。",
};

STR16 szUDBGenExplosiveStatsTooltipText[]=
{
	u"|杀|伤|力",
	u"|眩|晕|杀|伤|力",
	u"|爆|炸|杀|伤|力",
	u"|爆|炸|范|围",
	u"|眩|晕|爆|炸|范|围",
	u"|噪|音|扩|散|范|围",
	u"|催|泪|毒|气|初|始|范|围",
	u"|芥|子|毒|气|初|始|范|围",
	u"|照|明|初|始|范|围",
	u"|烟|雾|初|始|范|围",
	u"|燃|烧|初|始|范|围",
	u"|催|泪|毒|气|最|终|范|围",
	u"|芥|子|毒|气|最|终|范|围",
	u"|照|明|最|终|范|围",
	u"|烟|雾|最|终|范|围",
	u"|燃|烧|最|终|范|围",
	u"|效|果|持|续|时|间",
	// HEADROCK HAM 5: Fragmentation
	u"|碎|片|数|量",
	u"|碎|片|单|片|杀|伤",
	u"|碎|片|半|径",
	// HEADROCK HAM 5: End Fragmentations
	u"|噪|音",
	u"|挥|发|性",
	u"|修|理|难|度",
};

STR16 szUDBGenExplosiveStatsExplanationsTooltipText[]=
{
	u"\n \n本次爆炸造成的伤害值。\n \n爆炸型爆破品只在被引爆时造成一次性伤害，\n而具有持续效果的爆破品每回合都可以造成伤\n害，直到效果消失。\n \n该数值越高越好。",
	u"\n \n爆破造成的非致命性眩晕伤害值。\n \n爆炸型爆破品只在被引爆时造成一次性伤害，\n而具有持续效果的爆破品每回合都可以造成伤\n害，直到效果消失。\n \n该数值越高越好。",
	u"\n \n该爆破品不会弹来弹去。\n \n它一碰到任何实物就会立刻爆炸！",
	u"\n \n这是该爆破品的有效杀伤半径。\n \n目标距爆炸中心越远，受到的伤害越少。\n \n该数值越高越好。",
	u"\n \n这是该爆破品的眩晕伤害半径。\n \n目标距爆炸中心越远，受到的伤害越少。\n \n该数值越高越好。",
	u"\n \n这是该陷阱所发出噪音的传播距离。\n \n在该距离之内的士兵可能听到这个噪音\n并有所警觉。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放出的催泪毒气的初始半径。\n \n除非佩戴了防毒面具，否则在该半径之内的敌\n人每回合都会受到所列出的物理伤害与眩晕伤害\n \n下方则显示了该效果的作用半径与持续时间。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放出的芥子毒气的初始半径。\n \n除非佩戴了防毒面具，否则在该半径之内的敌\n人每回合都会受到所列出的物理伤害与眩晕伤害\n \n下方则显示了该效果的作用半径与持续时间。\n \n该数值越高越好。",
	u"\n \n这是该爆破品发光的初始半径。\n \n距爆炸中心较近的格子会变得非常明亮，而接近\n边缘的格子只会比平常亮一点点。\n \n下方则显示了该效果的作用半径与持续时间。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放烟雾的初始半径。\n \n除非佩戴了防毒面具，否则在该半径之内的敌\n人每回合都会受到所列出的物理伤害与眩晕伤害\n（如果有的话）。更重要的是，烟雾中的人\n极难被发现，同时他们也会失\n去很大一部分视距。\n \n请查看最大半径和有效时间（显示在下面）。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放出的火焰的初始半径。\n \n在该半径之内的敌人每回合都会受到所列出的\n物理伤害与眩晕伤害。\n \n下方则显示了该效果的作用半径与持续时间。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放出的催泪毒气消散前的最大\n半径。\n \n除非佩戴了防毒面具，否则在该半径之内的敌\n人每回合都会受到所列出的物理伤害与眩晕伤害\n \n请同时查看初始半径和有效时间。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放出的芥子毒气消散前的最大\n半径。\n \n除非佩戴了防毒面具，否则在该半径之内的敌\n人每回合都会受到所列出的物理伤害与眩晕伤害\n \n请同时查看初始半径和有效时间。\n \n该数值越高越好。",
	u"\n \n这是该爆破品发出的亮光消失前的半径。\n \n离爆炸中心较近的格子会变得非常亮，而接近\n边缘的格子只会比平常稍亮。\n \n留意初始半径和有效时间。\n \n也请记住，与其他爆破品不同的是照明效果会随\n着时间流逝越来越小直到消失。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放的烟雾消散前的最大半径。\n \n除非佩戴了防毒面具，否则在该半径之内的敌\n人每回合都会受到所列出的物理伤害与眩晕伤害\n（如果有的话）。更重要的是，烟雾中的人\n极难被发现，同时他们也会失\n去很大一部分视距。\n \n请同时查看初始半径和有效时间。\n \n该数值越高越好。",
	u"\n \n这是该爆破品释放的火焰熄灭前的最大半径。\n \n在该半径之内的敌人每回合都会受到所列出的\n物理伤害与眩晕伤害\n \n请同时查看初始半径和有效时间。\n \n该数值越高越好。",
	u"\n \n这是爆炸效果的持续时间。\n \n爆炸效果的范围每回合都会向所有的方向增加一\n格，直到其半径达到所列出的最大值。\n \n一旦持续时间过去，爆炸效果就会完全消失。\n \n注意照明类的爆炸与众不同，会随着时间\n流逝越来越小。\n \n该数值越高越好。",
	// HEADROCK HAM 5: Fragmentation
	u"\n \n这是爆炸中溅射出碎片的数量。\n \n碎片和子弹类似，会击中任何距离太近的人。\n \n该数值越高越好。",
	u"\n \n这是爆炸中溅射出碎片的潜在伤害。\n \n该数值越高越好。",
	u"\n \n这是爆炸中溅射出碎片的平均散布范围。\n \n或近或远，这里是取平均值。\n \n该数值越高越好。",
	// HEADROCK HAM 5: End Fragmentations
	u"\n \n这是爆破品爆炸时发出的声音能够被佣兵和敌\n军听到的距离（格数）。\n \n听到爆炸声的敌人会察觉到你。\n \n该数值越低越好。",
	u"\n \n这个数值代表该爆破品受到伤害时（如其他爆破品在\n近处爆炸）自身爆炸的几率（100以内）。\n \n因此携带高挥发性爆破品进入战斗极其危险，\n应当极力避免。\n \n数值范围：0~100，越低越好。",
	u"\n \n决定了炸药的修理难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n红色 = 这个物品不能被修理\n \n 该数值越高越好", //L"\n \nDetermines how difficult it is to repair these explosives.\n \ngreen = Anybody can repair them.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenCommonStatsTooltipText[]=
{
	u"|修|理|难|度",
};

STR16 szUDBGenCommonStatsExplanationsTooltipText[]=
{
	u"\n \n决定了修理难度以及谁可以完全修复其损坏值\n \n绿色 = 任何人都可以修理\n \n红色 = 这个物品不能被修理\n \n 越高越好", //L"\n \nDetermines how difficult it is to repair this item.\n \ngreen = Anybody can repair it.\n \nred = This item can't be repaired.\n \nHigher is better.",
};

STR16 szUDBGenSecondaryStatsTooltipText[]=
{
	u"|曳|光|弹",
	u"|反|坦|克|弹",
	u"|破|甲",
	u"|酸|腐|弹",
	u"|破|锁|弹",
	u"|防|爆",
	u"|防|水",
	u"|电|子|产|品",
	u"|防|毒|面|具",
	u"|需|要|电|池",
	u"|能|够|开|锁",
	u"|能|够|剪|线",
	u"|能|够|撬|锁",
	u"|金|属|探|测|器",
	u"|远|程|引|爆|装|置",
	u"|远|程|爆|破|引|信",
	u"|定|时|爆|破|引|信",
	u"|装|有|汽|油",
	u"|工|具|箱",
	u"|热|成|像|仪",
	u"|X|光|射|线|仪",
	u"|装|饮|用|水",
	u"|装|酒|精|饮|品",
	u"|急|救|包",
	u"|医|药|箱",
	u"|破|锁|炸|弹",
	u"|饮|料",
	u"|食|物",
	u"|输|弹|带", //L"|A|m|m|o |B|e|l|t",
	u"|机|枪|手|背|包", //L"|A|m|m|o |V|e|s|t",
	u"|拆|弹|工|具", //L"|D|e|f|u|s|a|l |K|i|t",
	u"|间|谍|器|材", //L"|C|o|v|e|r|t |I|t|e|m",
	u"|不|会|损|坏", //L"|C|a|n|n|o|t |b|e |d|a|m|a|g|e|d",
	u"|金|属|制|品", //L"|M|a|d|e |o|f |M|e|t|a|l",
	u"|水|中|下|沉", //L"|S|i|n|k|s",
	u"|双|手|操|作", //|T|w|o|-|H|a|n|d|e|d",
	u"|挡|住|准|心", //L"|B|l|o|c|k|s |I|r|o|n |S|i|g|h|t|s",
	u"|A|n|t|i|-|M|a|t|e|r|i|a|l |A|m|m|o",	// TODO.Translate
	u"|F|a|c|e |P|r|o|t|e|c|t|i|o|n",
	u"|I|n|f|e|c|t|i|o|n |P|r|o|t|e|c|t|i|o|n",	// 39
};

STR16 szUDBGenSecondaryStatsExplanationsTooltipText[]=
{
	u"\n \n在点射或者连射时，曳光弹会产生曳光效果。\n \n由于曳光能够帮助持枪者校准，所以即使考虑\n后座力，该子弹的杀伤仍是致命的；曳光弹\n也能在黑暗中照亮目标。\n \n然而，曳光弹也会暴露射手的位置！\n \n曳光弹会抵消枪口消焰器的效果。",
	u"\n \n这种子弹能够对坦克装甲造成伤害。\n \n没有穿甲属性的子弹不能\n对坦克造成任何伤害。\n \n即使拥有穿甲属性，大部分枪械对于坦克的伤害仍然\n十分有限，所以不要抱有太大的期望。",
	u"\n \n这种子弹完全无视防弹护甲。\n \n无论目标是否穿着防弹衣，被该子弹击中时，\n都将受到全额伤害！",
	u"\n \n当这种子弹击中目标身上的护甲时会使\n护甲快速损坏。\n \n也可能完全破坏目标的护甲。",
	u"\n \n这种子弹对于破锁十分有效。\n \n当门锁或者其他容器的锁被击中时，会被严重损坏。",
	u"\n \n这种防弹装甲对爆炸的防御力是其防护值的四倍。\n \n受到爆炸物伤害时，该护甲的防御数值按照\n装甲属性中列出数值的四倍计算。",
	u"\n \n该物品防水。\n \n它不会因为浸没在水中而受损。没有该属性的\n物品会在持有者游泳时逐渐损坏。",
	u"\n \n该物品是电子产品，含有复杂电路。\n \n电子产品在维修者没有电子技能时很难被修复\n。",
	u"\n \n将该物品佩戴于面部时，使用者不受任何\n有毒气体的伤害。\n \n然而有些腐蚀性气体可以通过腐蚀\n作用穿过这个面罩。",
	u"\n \n该物品需要电池。没有安装电池时使用者不\n能使用这个物品的主要功能。\n \n只要把所需电池安装于该物品的附件栏即可\n（步骤与将瞄准镜安装在步枪上一样）。",
	u"\n \n该物品能够用于开锁。\n \n（用技巧）开锁不会发出声音，但是开稍微复\n杂一些的锁需要足够的机械能力。 该物品提升了开锁几率 ",
	u"\n \n该物品能够绞断铁丝网。\n \n使用此物品，佣兵可以快速穿越用铁丝网封锁的地区，以便\n包围敌人！",
	u"\n \n该物品能够用于破坏锁具。\n \n破坏锁具需要很大的力量，既会发出很大的\n噪音，也很耗费佣兵的体力。但是在没有出色\n的技巧和复杂的工具时，用力量破坏锁具也是明智\n之举。 该物品提升了撬锁几率 ",
	u"\n \n该物品能够探测地下的金属物品。\n \n显然其主要用于在没有肉眼识别地雷的能力时探测地\n雷。但是你也可以用它发现埋在地下的宝藏。",
	u"\n \n该物品能够用来引爆已经安装远程爆破引信的炸弹\n。\n \n先放置炸弹，时机一到再用它引爆。",
	u"\n \n安装该引信的爆破物设置完成后\n，可以被远程控制器引爆。\n \n远程引信是设置陷阱的不二选择，因为它只会在你需要\n它爆炸的时候被引爆，而且留给你足够的时间跑\n开！",
	u"\n \n安装该引信的爆破物设置完成后\n，该引信会开始倒数计时，并在设置的时间后\n被引爆。\n \n计时引信便宜并且易于安装，但是你必须给它\n设定合适的时间以便你能够跑开！",
	u"\n \n该物品承有汽油。\n \n在你需要加油时十分有用。",
	u"\n \n工具箱内装有各种能用来修复其他物品的工具。\n \n安排佣兵进行修复工作时该佣兵必须持有工具\n箱。 该物品提升了维修效能 ",
	u"\n \n将该物品佩戴于面部时，\n可以利用热成像原理，\n发现墙壁后方的敌人。",
	u"\n \n这种功能强大的仪器利用X光搜索敌军。\n \n它可以在短时间内暴露一定范围中的敌人位置。\n请远离生殖器使用！",
	u"\n \n该物品装有饮用水。\n \n口渴时饮用。",
	u"\n \n该物品内含美酒、酒精饮料、洋酒，\n嘿嘿，你叫它什么都行。\n \n适量饮用，不要酒后驾驶，小心肝硬化！",
	u"\n \n这一战场的基础急救包提供了基本的医疗用品。\n \n可以被用来包扎受伤的角色以止血。\n \n如需要回复生命，使用名副其实的医药箱，并辅以大量的休息。",
	u"\n \n这是名副其实的医药箱，可以用于外科手术或其他复杂的治疗。\n \n安排佣兵进行医疗工作时，该佣兵必须持有医\n药箱。",
	u"\n \n该物品能够用于爆破锁具。\n \n使用它需要爆破技能以避免过早引爆。\n \n使用炸药是一个相对简单的破锁手段，但是会\n发出很大噪音，并且对于大部分佣兵来说过于\n危险。",
	u"\n \n饮用该物品能让你止渴。", //L"\n \nThis item will still your thirst\nif you drink it.",
	u"\n \n食用该物品能让你充饥。", //L"\n \nThis item will still your hunger\nif you eat it.",
	u"\n \n使用该供弹带，你可以为他人的机关枪供弹。", //L"\n \nWith this ammo belt you can\nfeed someone else's MG.", 
	u"\n \n使用该机枪手背包中的供弹带，你可以为他人的机关枪供弹。", //L"\n \nYou can feed an MG with ammo\nbelts stored in this vest.", 
	u"\n \n该物品提升你的陷阱解除几率 ", //L"\n \nThis item improves your trap disarm chance by ",
	u"\n \n该物品及附着其上的所有物品均让怀疑者无从觉察。", //L"\n \nThis item and everything attached/inside\nit is hidden from curious eyes.",
	u"\n \n这个物品不会被损坏", //L"\n \nThis item cannot be damaged.",
	u"\n \n这个物品时金属制成的\n 比其他物品更耐磨损", //L"\n \nThis item is made of metal.\nIt takes less damage than other items.", 
	u"\n \n这个物品掉在水中会下沉消失", //L"\n \nThis item sinks when put in water.",
	u"\n \n这个物品需要两只手一起操作使用", //L"\n \nThis item requires both hands to be used.",
	u"\n \n这个物品会挡住准心\n 你无法再使用准心瞄准", //L"\n \nThis item will block your iron sights\nso you cannot use them.",
	u"\n \nThis ammo can destroy light walls\nand various other objects.",	// TODO.Translate
	u"\n \nIf worn on your face, this will lower\nthe chance to be infected by other people.",
	u"\n \nIf kept in your inventory, this will\nlower\nthe chance to be infected by other people.",
};

STR16 szUDBAdvStatsTooltipText[]=
{
	u"|精|度|修|正",
	u"|速|射|精|度|修|正|值",
	u"|速|射|精|度|修|正|百|分|比",
	u"|精|瞄|修|正|值",
	u"|精|瞄|修|正|百|分|比",
	u"|精|瞄|等|级|修|正",
	u"|精|瞄|上|限|修|正",
	u"|枪|械|使|用|修|正",
	u"|弹|道|下|坠|修|正",
	u"|瞄|准|误|差|修|正",
	u"|杀|伤|力|修|正",
	u"|近|战|杀|伤|力|修|正",
	u"|射|程|修|正",
	u"|瞄|准|镜|倍|率",
	u"|红|点|效|果",
	u"|水|平|后|坐|力|修|正",
	u"|垂|直|后|坐|力|修|正",
	u"|最|大|制|退|力|修|正",
	u"|制|退|力|精|度|修|正",
	u"|制|退|力|频|次|修|正",
	u"|A|P|总|量|修|正",
	u"|举|枪|A|P|修|正",
	u"|单|发|A|P|修|正",
	u"|点|射|A|P|修|正",
	u"|连|发|A|P|修|正",
	u"|上|弹|A|P|修|正",
	u"|弹|夹|容|量|修|正",
	u"|点|射|弹|数|修|正",
	u"|消|焰",
	u"|噪|音|修|正",
	u"|物|品|尺|寸|修|正",
	u"|可|靠|性|修|正",
	u"|丛|林|迷|彩",
	u"|城|市|迷|彩",
	u"|沙|漠|迷|彩",
	u"|雪|地|迷|彩",
	u"|潜|行|修|正",
	u"|听|觉|距|离|修|正",
	u"|一|般|视|距|修|正",
	u"|夜|晚|视|距|修|正",
	u"|白|天|视|距|修|正",
	u"|高|光|视|距|修|正",
	u"|洞|穴|视|距|修|正",
	u"|隧|道|视|野|效|应",
	u"|最|大|制|退|力",
	u"|制|退|力|频|次",
	u"|命|中|率|修|正",
	u"|精|瞄|修|正",
	u"|单|发|射|击|温|度",
	u"|冷|却|参|数",
	u"|卡|壳|阈|值",
	u"|损|坏|阈|值",
	u"|单|发|射|击|温|度",
	u"|冷|却|参|数",
	u"|卡|壳|阈|值",
	u"|损|坏|阈|值",
	u"|毒|性|百|分|比",
	u"|污|垢|修|正",
	u"|毒|性|修|正",//L"|P|o|i|s|o|n |M|o|d|i|f|i|e|r",
	u"|食|物|点|数",//L"|F|o|o|d| |P|o|i|n|t|s"
	u"|饮|用|点|数",//L"|D|r|i|n|k |P|o|i|n|t|s",
	u"|剩|余|大|小",//L"|P|o|r|t|i|o|n |S|i|z|e",
	u"|士|气|修|正",//L"|M|o|r|a|l|e |M|o|d|i|f|i|e|r",
	u"|延|迟|修|正",//L"|D|e|c|a|y |M|o|d|i|f|i|e|r",
	u"|最|佳|激|光|距|离",//L"|B|e|s|t |L|a|s|e|r |R|a|n|g|e",
	u"|后|坐|修|正|比|例",//L"|P|e|r|c|e|n|t |R|e|c|o|i|l |M|o|d|i|f|i|e|r",	// 65
};

// Alternate tooltip text for weapon Advanced Stats. Just different wording, nothing spectacular.
STR16 szUDBAdvStatsExplanationsTooltipText[]=
{
	u"\n \n当安装于远程武器上时，该物品将修正武器的精\n度值。\n \n精度的提高能够使武器在精瞄时更容易命中远\n距离的目标。\n \n数值范围：-100~+100，越高越好。",
	u"\n \n该物品按照所列数值修正射手使用远程武器打出去\n的每颗子弹的精度。\n \n数值范围：-100~+100，越高越好。",
	u"\n \n在原本射击精度的基础上，该物品按照所列百分比修正射手使用远程武器射出\n的每颗子弹。\n \n数值范围：-100~+100，越高越好。",
	u"\n \n该物品按照所列数值修正射手使用远程武器瞄准时，\n每次精瞄所增加的精度。\n \n数值范围：-100~+100，越高越好。",
	u"\n \n该物品按照所列百分比修正射手使用远程武器瞄准\n时，每次精瞄所增加的精度。\n \n数值范围：-100~+100，越高越好。",
	u"\n \n该物品修正该武器的精瞄等级。\n \n减少精瞄等级意味着每一次精瞄会增加更多的\n精度。因此，精瞄等级的减少，有助于这件武\n器在不损精度的情况下快速瞄准。\n \n该数值越低越好。",
	u"\n \n在原本射击精度的基础上，该物品按照百分比修正射手使用远程武器时能\n达到的最大精度。\n \n该数值越高越好。",
	u"\n \n当将该物品安装于远程武器上时，会修正武器的操\n控难度。\n \n易于操控的武器不论是否进行精瞄都更加\n准确。\n \n该修正基于武器的原始操控难度，步枪\n和重武器高而手枪和轻武器低。\n \n该数值越低越好。",
	u"\n \n该物品修正超射距命中的难度。\n \n较高的修正值可以增加武器的最大射程至少几\n格。\n \n该数值越高越好。",
	u"\n \n该物品修正命中移动目标的难度。\n \n较高的修正值能够增加在较远距离上命中移动目\n标的几率。\n \n该数值越高越好。",
	u"\n \n该物品修正您武器的杀伤力。\n \n该数值越高越好。",
	u"\n \n该物品按照所列数值修正您近战武器的伤害值。\n \n该物品只作用于近战武器，无论是利器还是\n钝器。\n \n该数值越高越好。",
	u"\n \n当安装于远程武器上时，该物品可修正其\n最大有效射程。\n \n最大射程是指子弹明显坠落前可以飞行的距离。\n \n该数值越高越好。",
	u"\n \n当安装于远程武器上时，该物品提供额外的瞄\n准倍率，使远距离射击相对来说更容易命中。\n \n请注意当目标距离小于最佳瞄准距离时，高倍率对于\n瞄准不利。\n \n该数值越高越好。",
	u"\n \n当安装于远程武器上时，该物品在目标身上投\n影出一个红点，让其更容易被命中。\n \n红点效果只能在指定距离内使用，超过该距离\n光点就会暗淡直到最终消失。\n \n该数值越高越好。",
	u"\n \n当安装于可点射或连发的远程武器上时，该\n物品按照百分比修正该武器的水平后座力。\n \n在连续射击时，降低后坐力可以帮助射手\n保持枪口指向目标。\n \n该数值越低越好。",
	u"\n \n当安装于可点射或连发的远程武器上时，该\n物品按照百分比修正该武器的垂直后座力。\n \n在连续射击时，降低后坐力可以帮助射手\n保持枪口指向目标。\n \n该数值越低越好。",
	u"\n \n该物品修正射手在点射或者连发时，应对制退后坐\n力的能力。\n \n高修正值能帮助射手控制后坐力较高的武器，\n即使射手自身力量较低。\n \n该数值越高越好。",
	u"\n \n该物品修正射手在点射或者连发时，运用反作\n用力制退后坐力的精确度。\n \n高修正值能帮助射手维持枪口始终朝向目标，\n哪怕目标较远，也能提升精度。\n \n该数值越高越好。",
	u"\n \n在射手进行点射或者连发时，该物品修正其频繁评估\n制退力大小以应对后坐力的能力。\n \n低修正值使连发的总体精度更高，此外，由于射手能\n正确制退后坐力，其长点射也更\n加准确。\n \n该数值越高越好。",
	u"\n \n该物品直接修正佣兵每回合的初始AP量。\n \n该数值越高越好。",
	u"\n \n当安装于远程武器上时，该物品修正举枪AP。\n \n该数值越低越好。",
	u"\n \n当安装于远程武器上时，该物品修正单发AP。\n \n注意对于可以点射或连发的武器来说，该物品\n也会影响点射和连发的AP。\n \n该数值越低越好。",
	u"\n \n当安装于可以进行点射的远程武器上时，该物品修正点射AP。\n \n该数值越低越好。",
	u"\n \n当安装于可以进行连发的远程武器上时，该物品修正连发AP。\n \n注意，这不改变连发增加子弹时的AP消耗，只\n影响连发时AP的初始消耗。\n \n该数值越低越好。",
	u"\n \n当安装于远程武器上时，该物品修正上弹AP。\n \n该数值越低越好。",
	u"\n \n当安装于远程武器上时，该物品修正该武器的\n弹匣容量。\n \n该武器便能够使用相同口径的不同容量的弹匣。\n \n该数值越高越好。",
	u"\n \n当安装于远程武器上时，该物品修正该武器在\n点射时发射的子弹数。\n \n如果该武器不能点射而此修正值为正，该物品\n会使武器能够点射。\n \n相反，如果该武器原本能够点射，而此修正值\n为负，该物品可能使武器失去点射能力。\n \n该数值一般越高越好。当然连发时也需要注意\n节省弹药。",
	u"\n \n当安装于远程武器上时，该物品能够隐藏该武\n器的枪焰。.\n \n当射手在隐蔽的地方开枪，将不会被敌人发现\n，这在夜战中十分重要。",
	u"\n \n当安装于武器上时，该物品修正使用该武器时\n发出的噪音能被敌人和佣兵发觉的距离。\n \n如果该修正值将武器的噪音数值削减至0，那\n么该武器就被完全消音了。\n \n该数值越低越好。",
	u"\n \n该物品修正把它作为附件的物品的尺寸大小。\n \n物品大小在新携行系统中很重要，因为口袋只\n能装下特定大小和形状的物品。\n \n增加尺寸会使物品太大而不能放入某些口袋。\n \n反之，减少尺寸意味着该物品可以适合于更多\n的口袋，并且一个口袋可以装得更多。\n \n一般来说，该数值越低越好。",
	u"\n \n当安装于武器上时，该物品修正该武器的可靠\n性数值。\n \n如果该修正值为正，该武器在使用过程中的磨\n损会更慢，反之磨损会更快。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，会增加穿戴者在\n丛林环境中的伪装值。\n \n该伪装需靠近树木或较高的草丛才能发挥最大功效。\n \n该伪装数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，会增加穿戴者在\n城市环境中的伪装值。\n \n该伪装需靠近沥青或混凝土材质才能发挥最大功效。\n \n该伪装数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，会增加穿戴者在\n沙漠环境中的伪装值。\n \n该伪装需靠近沙地、沙砾地或沙漠植被才能发挥最大功\n效。\n \n该伪装数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，会增加穿戴者在\n雪地环境中的伪装值。\n \n该伪装需靠近雪地才能发挥最大功效。\n \n该伪装数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，修正使用者的潜\n行能力，使其在潜行时更难被听到。\n \n注意该物品并不修正潜行者的可视特征，\n而只是改变潜行中动静的大小。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，将按照所列\n百分比修正使用者的听觉感知范围。\n \n该值为正时可以从更远的距离听到噪音。\n \n与此同时，该值为负时会削减使用者的听力。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，将按照所列\n百分比修正使用者的视觉感知范围。\n \n这一修正值适用于所有情况。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，将按照所列\n百分比修正使用者的视觉感知范围。\n \n这一夜视修正只在光线明显不足时有效。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，将按照所列\n百分比修正使用者的视觉感知范围。\n \n这一白天视觉修正只在光照度为平均值或更高时有效。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，将按照所列\n百分比修正使用者的视觉感知范围。\n \n这一高光视觉修正只在光照度过高时有效，\n例如直视闪光弹照亮的格子或\n在正午时分。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，将按照所列\n百分比修正使用者的视觉感知范围。\n \n这一洞穴视觉修正只在昏暗且位于地下时有效。\n \n该数值越高越好。",
	u"\n \n当该物品戴在身上或附在穿戴品上时，会改变视\n野范围，视野范围减少会导致可视角度变窄。\n \n该数值越低越好。",
	u"\n \n这是射手在点射或者连发时，制退后坐力的能力。\n \n该数值越高越好。",
	u"\n \n这是射手在点射或者连发时，频繁评估\n制退力大小以应对后坐力的能力。\n \n较高的频率使连发的总体精度更高，此外，由于射手能\n正确制退后坐力，其长点射也更\n加准确。\n \n该数值越低越好。",
	u"\n \n当安装于远程武器上时，该物品修正武器的命\n中率。\n \n命中率的提高使该武器在精瞄时更容易命中\n目标。\n \n该数值越高越好。",
	u"\n \n当安装于远程武器上时，该物品修正武器的精\n瞄加成。\n \n精瞄加成的提高使该武器在精瞄时更容易命\n中远距离的目标。\n \n该数值越高越好。",
	u"\n \n单发射击所造成的温度。\n所使用的子弹类型对本值有影响。",
	u"\n \n每回合自动冷却所降低的温度值。",
	u"\n \n当武器温度超过卡壳阈值时，\n卡壳将更容易发生。",
	u"\n \n当武器温度超过损坏阈值时，\n武器将更容易损坏。",
	u"\n \n武器的单发射击温度增加了(百分比)。\n \n该数值越低越好。",
	u"\n \n武器的冷却系数数增加了(百分比)。\n \n该数值越高越好。",
	u"\n \n武器的卡壳阈值增加了(百分比)。\n \n该数值越高越好。",
	u"\n \n武器的损坏阈值增加了(百分比)。\n \n该数值越高越好。",
	u"\n \n总伤害中毒性伤害所占的百分比。\n\n部分取决于敌人的装备是否有毒性抵抗或毒性吸收属性",
	u"\n \n单发射击所造成的污垢。\n所使用的子弹类型和附件种类对本值有影响。\n \n该数值越低越好",
	u"\n \n吃掉该物品会累加这些中毒值\n \n该数值越低越好",	// L"\n \nWhen this item is eaten\nit causes that much poison.\n \nLower is better.",
	u"\n \n食物热量值\n 单位千卡路里.\n \n该数值越高越好",	// L"\n \nAmount of energy in kcal.\n \nHigher is better.",
	u"\n \n还剩多少升水\n \n该数值越高越好.",	// L"\n \nAmount of water in liter.\n \nHigher is better.",
	u"\n \n每次会吃掉多少\n 百分比单位\n \n该数值越低越好",	// L"\n \nThe percentage of the item\nthat will be eaten at once.\n \nLower is better.",
	u"\n \n可以改变相应量士气 \n \n该数值越高越好",	// L"\n \nMorale is adjusted by this amount.\n \nHigher is better.",
	u"\n \n这个物品随时间而便腐败\n 超过50%腐败会产生毒性 \n这是食物的霉变率\n \n该数值越低越好",	// L"\n \nThis item becomes stale over time.\nIf more then 50% is molded it becomes poisoneous.\nThis is the rate at which mold is generated.\nLower is better.",
	u"\n \n当该附件装配到可以点射及自动射击的远程武\n器上时，会按照所述比例修正武器的后座力。\n后座力越小，枪口在瞄准目标扫射时越稳定。\n该值越低越好。",//L"\n \nWhen attached to a ranged weapon capable\nof Burst or Autofire modes, this item modifies\nthe weapon's Recoil by the listed percentage.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
};

STR16 szUDBAdvStatsExplanationsTooltipTextForWeapons[]=
{
	u"\n \n由于所装的附件，弹药或其内置特性，这件武\n器的精度得到了修正。\n \n提高精度能够使该武器在精瞄时更容易命中远\n距离的目标。\n \n数值范围：-100~+100，该数值越高越好。",
	u"\n \n这件武器按照所列数值修正了射手\n的精度。\n \n数值范围：-100~+100，该数值越高越好。",
	u"\n \n这件武器按照所列百分比修正了射手打出去的每颗\n子弹的精度。\n \n该数值越高越好。",
	u"\n \n这件武器按照所列数值修正了每次精瞄所增加的精\n度。\n \n数值范围：-100~+100，该数值越高越好。",
	u"\n \n根据射手本身的射击精度，这件武器\n按照所列百分比修正每次精瞄所增加的\n精度。\n \n该数值越高越好。",
	u"\n \n由于其所装的附件，弹药或由于其内置特性，\n这件武器的精瞄等级得到了修正。\n \n如果精瞄等级减少了，则这件武器可以在不损\n失精度的情况下快速瞄准。\n \n反之，若精瞄等级增加，则这件武器瞄准的\n更慢，却不会额外增加精度。\n \n该数值越低越好。",
	u"\n \n这件武器按照一定百分比\n修正射手能够达到的最大精度。\n(依据射手本来的精度）\n \n该数值越高越好。",
	u"\n \n由于所装的附件或其固有特性，武器操\n控难度得到了修正。\n \n易于操控的武器不论是否进行精瞄都更加\n准确。\n \n该修正基于武器的原始操控难度，步枪\n和重武器高而手枪和轻武器低。\n \n该数值越低越好。",
	u"\n \n由于所装的附件或其固有特性，这件武\n器超射距命中的能力得到了修正。\n \n较高的修正值可以增加该武器的最大射程至少\n几个格。\n \n该数值越高越好。",
	u"\n \n由于所装的附件或其固有特性，这件武\n器命中远距移动目标的能力得到了修正。\n \n高修正值有助于在较远的距离上增加命中快速移动目\n标的几率。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的伤害值得到了修正。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的近战伤害值得到了修正。\n \n该修正值仅限于近战武器，无论是利器还是钝\n器。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的最大射程得到了修正。\n \n最大射程是指子弹明显坠落前所飞行的距离。\n \n该数值越高越好。",
	u"\n \n这件武器装备了光学瞄准镜，因而其远距离射击更\n容易命中。\n \n注意在目标比最佳瞄准距离近时，高倍率对于\n瞄准是不利的。\n \n该数值越高越好。",
	u"\n \n这件武器装备了瞄准指示设备（可能是激光），它\n可以在目标身上投影出一个点，使其更容易\n被命中。\n \n指示效果只能在指定距离内使用，超过该距离\n光点就会暗淡直到最终消失。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的水平后坐力得到了修正。\n \n如果武器缺少点射和连发功能，则此修正无效。\n \n在点射或连发时，降低后坐力可以帮助射手\n保持枪口持续对准目标。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的垂直后坐力得到了修正。\n \n如果武器缺少点射和连发功能，则此修正无效。\n \n在点射或连发时，降低后坐力可以帮助射手\n保持枪口持续对准目标。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器修正了射手在点射或者连发时，制退后坐力\n的能力。\n \n高修正数值能帮助射手控制后坐力较强的武器\n，即使射手自身力量较低。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器修正了射手运用反作用力制退后坐力的精确\n度。\n \n如果武器缺少点射和连发功能，则此修正无效。\n \n高修正值能帮助射手维持枪口始终朝向目标，\n哪怕目标较远，也能提升精度。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器修正了射手频繁估量制退力大小的能力。\n \n如果点射和连发功能都没有，则此修正无效。\n \n高修正值能够提高子弹的总体精度，在射手能\n正确制退后坐力的前提下，远距离的连发也更\n能加准确。\n \n该数值越高越好。",
	u"\n \n持有这件武器将修正佣兵每回合的初\n始AP量。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的举枪AP得到了修正。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的单发AP得到了修正。\n \n请注意对于可以点射或连发的武器来说，点射和\n连发AP也会被修正。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的点射AP得到了修正。\n \n如果武器没有点射功能，此修正自然无效。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的连发AP得到了修正。\n \n如果武器没有连发功能，此修正自然无效。\n \n注意，增加连发子弹时的AP消耗并不会改变，\n只影响连发时AP的初始消耗。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的上弹AP得到了修正。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，此武器\n的弹匣容量得到了修正。\n \n现在这件武器可以接受相同口径的更大（或更小）容量的\n弹匣。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器在点射时发射的子弹数得到了修正。\n \n如果此武器本不能点射而此修正值为正，将赋予武器\n点射能力。\n \n反之，如果此武器原本能够点射，而此修正值\n为负，则将使其失去点射能力。\n \n该数值一般越高越好。当然连发时也需要注意\n节省弹药。",
	u"\n \n由于所装的附件，弹药或其固有特性，此武器\n发射时没有枪焰。\n \n当射手在隐蔽的地方开枪，将不会被敌人发现，这在夜战中十分重要。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器发出的噪音得到了修正。因而敌人和佣兵能\n发觉枪响的距离也就修正了。\n \n如果该修正值将武器的噪音数值削减至0，那\n么该武器就被完全消音了。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的尺寸大小得到了修正。\n \n物品大小在新携行系统中很重要，因为口袋只\n能装下特定大小和形状的物品。\n \n增加尺寸会使物品太大而不能放入某些口袋。\n \n反之，减少尺寸意味着该物品可以被放入更多\n的口袋中，并且一个口袋可以装更多。\n \n该数值一般越低越好。",
	u"\n \n由于所装的附件，弹药或其固有特性，这件武\n器的可靠性得到了修正。\n \n如果该修正值为正，该武器在使用过程中的磨\n损会更慢，反之磨损会更快。\n \n该数值越高越好。",
	u"\n \n当手持这件武器时，使用者\n在丛林环境中的伪装值改变了。\n \n该伪装需靠近树木或草丛才能发挥最大功效。\n \n该伪装数值越高越好。",
	u"\n \n当手持这件武器时，使用者\n在城市环境中的伪装值改变了。\n \n该伪装需靠近沥青或水泥才能发挥最大功效。\n \n该伪装数值越高越好。",
	u"\n \n当手持这件武器时，使用者\n在沙漠环境中的伪装值改变了。\n \n该伪装需靠近沙砾或沙漠植被才能发挥最大功\n效。\n \n该伪装数值越高越好。",
	u"\n \n当手持这件武器时，使用者\n在雪地环境中的伪装值改变了。\n \n该伪装需靠近雪地才能发挥最大功效。\n \n该伪装数值越高越好。",
	u"\n \n当手持这件武器时，将修正士兵的潜行能力，使潜行\n者更难或更容易被听到。\n \n注意该物品并不修正潜行者的可视特征，\n而只是改变潜行中动静的大小。\n \n该数值越高越好。",
	u"\n \n当手持这件武器时，将按照所列\n百分比修正使用者的听觉感知范围。\n \n该值为正时可以从更远的距离听到噪音。\n \n若该值为负，则会削减使用者的听力。\n \n该数值越高越好。",
	u"\n \n当完成该武器的举枪动作时，\n由于附件或武器的本身特点，使用者的\n视觉范围将依照所列比例得到修正\n \n这一一般修正适用于所有情形。\n \n该数值越高越好。",
	u"\n \n当完成该武器的举枪动作时，\n由于附件或武器的本身特点，使用者的\n视觉范围将依照所列比例得到修正\n \n这一夜视修正只在光线明显不足时有效。\n \n该数值越高越好。",
	u"\n \n当完成该武器的举枪动作时，\n由于附件或武器的本身特点，使用者的\n视觉范围将依照所列比例得到修正\n \n这一白天视觉修正只在光照度为平均值或更高时有效。\n \n该数值越高越好。",
	u"\n \n当完成该武器的举枪动作时，\n由于附件或武器的本身特点，使用者的\n视觉范围将依照所列比例得到修正\n \n这一高光视觉修正只在光照度过高时有效，\n例如直视闪光弹照亮的\n格子或在正午时分。\n \n该数值越高越好。",
	u"\n \n当完成该武器的举枪动作时，\n由于附件或武器的本身特点，使用者的\n视觉范围将依照所列比例得到修正\n \n这一洞穴视觉修正只在昏暗且位于地下时有效。\n \n该数值越高越好。",
	u"\n \n当完成该武器的举枪动作时，\n将改变使用者的视野范围，视野\n范围减少会导致可视角度变窄。\n \n该数值越高越好。",
	u"\n \n这是射手在点射和连发时，制退后坐力的能力。\n \n该数值越高越好。",
	u"\n \n这是射手频繁估量制退力大小以应对后坐力的能力。\n \n如果武器缺乏点射和连发功能，则此能力无\n效。\n \n低修正值能提高连发的总体精度，此外，由于射手能\n正确制退后坐力，其长点射也更\n加准确。\n \n该数值越低越好。",
	u"\n \n由于所装的附件，弹药或其内置特性，这件武\n器的命中率得到了修正。\n \n命中率的提高使该武器在精瞄时\n更容易命中目标。\n \n该数值越高越好。",
	u"\n \n由于所装的附件，弹药或其内置特性，这件武\n器的精瞄加成得到了修正。\n \n精瞄加成的提高能够使该武器在精瞄时更容易命\n中远距离的目标。\n \n该数值越高越好。",
	u"\n \n单发射击所造成的温度。\n所使用的子弹类型对本值有影响。",
	u"\n \n每回合自动冷却所降低的温度值。",
	u"\n \n当武器温度超过卡壳阈值时，\n卡壳将更容易发生。",
	u"\n \n当武器温度超过损坏阈值时，\n武器将更容易损坏。",
	u"\n \n这个武器的后座力大小因为所使用的弹药，附\n件，或内部构造而获得该比例大小的修正。如\n果没有点射或自动模式，这个值无效。\n后座力越小，枪口在瞄准目标扫射时越稳定。\n该值越低越好。",//L"\n \nThis weapon's recoil strength is being\nmodified by this percentage value by its ammo,\nattachments, or inherent abilities.\n \nThis has no effect if the weapon lacks both\nBurst and Auto-Fire modes.\n \nReducing recoil makes it easier to keep the gun's\nmuzzle pointed at the target during a volley.\n \nLower is better.",
};

// HEADROCK HAM 4: Text for the new CTH indicator.
STR16 gzNCTHlabels[]=
{
	u"单发",
	u"AP",
};
//////////////////////////////////////////////////////
// HEADROCK HAM 4: End new UDB texts and tooltips
//////////////////////////////////////////////////////

// HEADROCK HAM 5: Screen messages for sector inventory sorting reports.
STR16 gzMapInventorySortingMessage[] =
{
	u"已完成 分类并装箱所有的弹药 在区域 %c%d.",
	u"已完成 移除所有物品上的附件 在区域 %c%d.",
	u"已完成 退出所有武器里的子弹 在区域 %c%d.",
	u"已完成 合并后堆叠了所有物品 在区域 %c%d.",
};

STR16 gzMapInventoryFilterOptions[] =
{
	u"全部显示",
	u"枪械",
	u"弹药",
	u"炸药",
	u"格斗武器",
	u"护甲",
	u"携行器",
	u"工具",
	u"杂物",
	u"全部隐藏",
};

// Flugente: Temperature-based text similar to HAM 4's condition-based text.
STR16 gTemperatureDesc[] =
{
	u"当前温度为: ",
	u"很低",
	u"低",
	u"中等",
	u"高",
	u"很高",
	u"危险",
	u"很危险",
	u"致命",
	u"未知",
	u"."
};

// Flugente: food condition texts
STR16 gFoodDesc[] =
{
	u"这食物 ",// Food is
	u"非常新鲜啊",// fresh
	u"看着还行吧",// good
	u"挺一般的哎",// ok
	u"有点难闻了",// stale
	u"都变味了啊",// shabby
	u"快要腐烂了",// rotting
	u"！"// .
};

CHAR16* ranks[] = 
{	u"",			//ExpLevel 0
	u"列兵 ",	//L"Pvt. ",		//ExpLevel 1
	u"下士 ",	//L"Pfc. ",		//ExpLevel 2
	u"中士 ",	//L"Cpl. "		//ExpLevel 3
	u"上士 ",	//L"Sgt. ",		//ExpLevel 4
	u"少尉 ",	//L"Lt. ",		//ExpLevel 5
	u"中尉 ",	//L"Cpt. ",		//ExpLevel 6
	u"上尉 ",	//L"Maj. ",		//ExpLevel 7
	u"少校 ",	//L"Lt.Col. ",	//ExpLevel 8
	u"上校 ",	//L"Col. ",		//ExpLevel 9
	u"将军 "	//L"Gen. "		//ExpLevel 10
};


STR16	gzNewLaptopMessages[]=
{
	u"敬请垂询我们的最新特惠信息！",	//L"Ask about our special offer!",
	u"暂时没货",	//L"Temporarily Unavailable",
	u"这份预览版资料片仅提供最初6个区域的地图。最终版将提供完整支持，请阅读帮助文档获取更多信息。",	//L"This special press preview of Jagged Alliance 2: Unfinished Business contains the only first 6 sector maps. The final version of the game will feature many more - please see the included readme file for details.",
};

STR16	zNewTacticalMessages[]=
{
	//L"目标的距离: %d格, 亮度: %d/%d",
	u"将发报机装到笔记本电脑上。",
	u"你无法支付雇佣%s的费用",
	u"在限定时间内，以上的费用包括了整个行动和下列装备的花费。",
	u"现在就雇请%s吧。您可以享受我们提供的空前的“一次付费，全部服务”的优惠价格。在这个难以置信的出价里，佣兵的随身装备是免费的哦。",	
	u"费用",
	u"在本分区发现有人……",
	//L"枪的射程: %d格， 命中率: %d％",
	u"显示覆盖物",
	u"视距",
	u"新雇请的佣兵无法到达那里。",
	u"由于你的笔记本电脑没有发报机，你无法雇请新的队员。也许你得读取存档或者重新开始游戏！",
	u"%s听到了Jerry的身体下面传来金属的破碎的声音。听起来令人不安，似乎你的笔记本电脑的天线被压断了。", 
	u"看完副指挥官Morris留下的备忘录后，%s觉得有机会了。备忘录里有向Arulco各个城镇发射导弹的基地的坐标。它还给出了这个罪恶计划的发源地的坐标 —— 导弹工厂。",
	u"看到了控制面板后， %s发现它正在倒计时，因此导弹会把这个工厂炸毁。%s得找出个脱逃的路线。使用电梯看起来是最快的办法...",
	u"现在您在铁人模式进行游戏，周围有敌人的时候不能存档。",	
	u"(不能在战斗时存盘)",	
	u"当前的战役名称超过了30个字符。",						
	u"无法找到当前的战役。",											// @@@ new text
	u"战役: 默认 ( %S )",											// @@@ new text
	u"战役: %S",												// @@@ new text
	u"你选择了%S战役。 该战役是原版UB战役的玩家自定义游戏版本。你确认你要在 %S 战役下进行游戏吗?",			
	u"如果你要使用编辑器的话，请选择一个战役，不要用默认战役。",			
	// anv: extra iron man modes
	u"This is a SOFT IRON MAN game and you cannot save during turn-based combat.",	// TODO.Translate	
	u"This is an EXTREME IRON MAN game and you can only save once per day, at %02d:00.",	// TODO.Translate
};

// The_bob : pocket popup text defs
STR16	gszPocketPopupText[]=
{
	u"榴弹发射器",	// POCKET_POPUP_GRENADE_LAUNCHERS,
	u"火箭发射器",	// POCKET_POPUP_ROCKET_LAUNCHERS
	u"格斗&投掷武器",	// POCKET_POPUP_MEELE_AND_THROWN
	u"- 没有合适的弹药 -",	//POCKET_POPUP_NO_AMMO
	u"- 区域存货没有武器 -",	//POCKET_POPUP_NO_GUNS
	u"更多...",		//POCKET_POPUP_MOAR
};

// Flugente: externalised texts for some features
STR16	szCovertTextStr[]=
{
	u"%s 有迷彩油的痕迹！", //L"%s has camo!",
	u"%s 有不合身份的背包！", //L"%s has a backpack!",
	u"%s 被发现携带尸体！", //L"%s is seen carrying a corpse!",
	u"%s's %s 可疑!", // L"%s's %s is suspicious!",
	u"%s's %s 属于军用装备!", // 	L"%s's %s is considered military hardware!",
	u"%s 携带了太多的枪支！", //L"%s carries too many guns!",
	u"%s's %s 对于%s士兵来说太先进了!", //	L"%s's %s is too advanced for an arulcan soldier!",
	u"%s's %s 有太多附件!", //	L"%s's %s has too many attachments!",
	u"%s 被发现有可疑举动！", //L"%s was seen performing suspicious activities!",
	u"%s 被发现不像个平民！", //L"%s does not look like a civilian!",
	u"%s 被发现流血不止了！", //L"%s bleeding was discovered!",
	u"%s 醉醺醺的完全不像个士兵！", //L"%s is drunk and doesn't look like a soldier!",
	u"%s 的伪装在近距离观察下HOLD不住了！", //L"On closer inspection, %s's disguise does not hold!",
	u"%s 不应该出现在这里！", //L"%s isn't supposed to be here!",
	u"%s 不应该在这个时候出现在这里！", //L"%s isn't supposed to be here at this time!",
	u"%s 被发现在新鲜尸体旁边行踪诡秘！", //L"%s was seen near a fresh corpse!",
	u"%s 的装备引起了怀疑！",
	u"%s 被发现正在瞄准 %s！",
	u"%s 识破了 %s 的伪装！",
	u"无法找到对应的衣服信息在 Items.xml 中！", //L"No clothes item found in Items.xml!",
	u"这在传统特性系统下无法工作！", //L"This does not work with the old trait system!",
	u"行动点数（AP）不足！", //L"Not enough Aps!",
	u"色板无效！", //L"Bad palette found!",
	u"你得有伪装技能才能做这个！", //L"You need the covert skill to do this!",
	u"未发现制服！", //L"No uniform found!",
	u"%s 已伪装成平民", //L"%s is now disguised as a civilian.",
	u"%s 已伪装成士兵", //L"%s is now disguised as a soldier.",
	u"%s穿着件破破烂烂的制服！", // L"%s wears a disorderly uniform!",
	u"事后看来，穿着伪装去投降不是什么好主意…", // L"In retrospect, asking for surrender in disguise wasn't the best idea...",
	u"%s被发现了！", // L"%s was uncovered!",
	u"%s的伪装看起来还可以…", // L"%s's disguise seems to be ok...",
	u"%s的伪装要被识破了。", // L"%s's disguise will not hold.",
	u"%s在偷窃的时候被抓了！", // L"%s was caught stealing!",
	u"%s在试图调整%s的物品栏。", // L"%s tried to manipulate %s's inventory."
	u"An elite soldier did not recognize %s!",	// TODO.Translate
	u"A officer knew %s was unfamiliar!",
};

STR16	szCorpseTextStr[]=
{
	u"无法找到对应的头颅信息在 Items.xml 中！", //L"No head item found in Items.xml!",
	u"这尸体无法被斩首！", //L"Corpse cannot be decapitated!",
	u"无法找到对应的肉类信息在 Items.xml 中！", //L"No meat item found in Items.xml!",
	u"这不可能！你这个恶心、变态的家伙！", //L"Not possible, you sick, twisted individual!",
	u"这尸体已无衣可脱！", //L"No clothes to take!",
	u"%s 无法脱掉这尸体的衣服！", //L"%s cannot take clothes off of this corpse!",
	u"这尸体无法被带走！", //L"This corpse cannot be taken!",
	u"没有第三只手携带尸体了！", //L"No free hand to carry corpse!",
	u"无法找到对应的尸体信息在 Items.xml 中！", //L"No corpse item found in Items.xml!",
	u"无效的尸体 ID!", //L"Invalid corpse ID!",
};

STR16	szFoodTextStr[]=
{
	u"%s 不想吃 %s",//L"%s does not want to eat %s",
	u"%s 不想喝 %s",//L"%s does not want to drink %s",
	u"%s 吃了 %s",//L"%s ate %s",
	u"%s 喝了 %s",//L"%s drank %s",
	u"%s 的力量受损，因为吃得太饱，撑得四肢无力！",//L"%s's strength was damaged due to being overfed!",
	u"%s 的力量受损，因为没有吃的，饿得头晕眼花！",//L"%s's strength was damaged due to lack of nutrition!",
	u"%s 的生命受损，因为吃得太饱，撑得肠胃欲裂！",//L"%s's health was damaged due to being overfed!",
	u"%s 的生命受损，因为没有吃的，饿得精神恍惚！",//L"%s's health was damaged due to lack of nutrition!",
	u"%s 的力量受损，因为喝太多水，他水中毒了！",//L"%s's strength was damaged due to excessive drinking!",
	u"%s 的力量受损，因为没有水喝，渴疯了！",//L"%s's strength was damaged due to lack of water!",
	u"%s 的生命受损，因为喝太多水，他水中毒了！",//L"%s's health was damaged due to excessive drinking!",
	u"%s 的生命受损，因为没有水喝，渴疯了！",//L"%s's health was damaged due to lack of water!",
	u"区域供水不可行，食物和生存系统已被关闭"//L"Sectorwide canteen filling not possible, Food System is off!"
};

STR16	szPrisonerTextStr[]=
{
	u"审讯了%d军官，%d精英士兵，%d普通士兵和%d巡逻官。",
	u"%d 名俘虏已支付赎金", //L"%d prisoners paid ransom money.",
	u"%d 名俘虏已供出同伙位置", //L"%d prisoners revealed enemy positions.",
	u"%d军官，%d精英士兵，%d普通士兵和%d巡逻官加入了我方。",
	u"俘虏掀起大规模暴动！在 %s 监狱！", //L"Prisoners start a massive riot in %s!",
	u"%d名俘虏被押送前往 %s 监狱", //L"The army now occupies the prison in %s, the prisoners were freed!",
	u"俘虏已被释放！", //L"Prisoners have been released!",
	u"军队已占领 %s 监狱，俘虏已被释放！", //L"The army now occupies the prison in %s, the prisoners were freed!",
	u"这敌人丫宁死不从！",//L"The enemy refuses to surrender!",
	u"敌人不肯拿你当囚犯 - 他们宁愿你死！",	//L"The enemy refuses to take you as prisoners - they prefer you dead!",
	u"这些可以在 INI 设置关闭。",	// 	L"This behaviour is set OFF in your ini settings.",
	u"%s释放了%s！", //L"%s has freed %s!",
	u"A prisoner revealed the location of a high-ranking army officer in %s!",	// TODO.Translate
};

STR16	szMTATextStr[]=
{
	u"空无一物",
	u"建造掩体", //L"building a fortification",
	u"拆除掩体", //L"removing a fortification",
	u"填满沙包", //L"filling sandbags",
	u"%s必须停止%s", //L"%s had to stop %s.",
    u"所选的路障无法再该分区建造",
};

STR16	szInventoryArmTextStr[]=
{
	u"炸毁 (%d AP)", //L"Blow up (%d AP)",
	u"炸毁", //L"Blow up",
	u"装备 (%d AP)", //L"Arm (%d AP)",
	u"装备", //L"Arm",
	u"解除 (%d AP)", //L"Disarm (%d AP)",
	u"解除", //L"Disarm",
};

STR16		szBackgroundText_Flags[]=
{
	u" 会消耗掉背包中的药品\n", //L" might consume drugs in inventory\n",
	u" 蔑视其他背景的角色\n", //L" disregard for other backgrounds\n",
	u" 在地下分区角色等级+1\n", //L" +1 level in  underground sectors\n",
	u" 会盗窃物品\n", //L" might steal items\n",

	u" 埋设炸弹的陷阱等级+1\n", //L" +1 traplevel to planted bombs\n",
	u" 会导致附近的佣兵腐败\n", //L" spreads corruption to nearby mercs\n",
	u" female only",							// won't show up, text exists for compatibility reasons
	u" male only",								// won't show up, text exists for compatibility reasons

	u" huge loyality penalty in all towns if we die\n",		// TODO.Translate
};

STR16	szBackgroundText_Value[]=
{
	u" 在极地地区%s%d％AP\n", //L" %s%d%% APs in polar sectors\n",
	u" 在沙漠地区%s%d％AP\n",	 //L" %s%d%% APs in desert sectors\n",
	u" 在沼泽地区%s%d％AP\n", //L" %s%d%% APs in swamp sectors\n",
	u" 在城镇地区%s%d％AP\n", //L" %s%d%% APs in urban sectors\n",
	u" 在河流地区%s%d％AP\n", //	L" %s%d%% APs in river sectors\n",
	u" 在热带地区%s%d％AP\n", //L" %s%d%% APs in tropical sectors\n",
	u" 在海岸地区%s%d％AP\n", //L" %s%d%% APs in coastal sectors\n",
	u" 在山地地区%s%d％AP\n", //L" %s%d%% APs in mountainous sectors\n",

	u" %s%d％敏捷值\n", //L" %s%d%% agility stat\n",
	u" %s%d％灵巧值\n", //L" %s%d%% dexterity stat\n",
	u" %s%d％力量值\n", //L" %s%d%% strength stat\n",
	u" %s%d％领导值\n", //L" %s%d%% leadership stat\n",
	u" %s%d％枪法值\n", //L" %s%d%% marksmanship stat\n",
	u" %s%d％机械值\n", //L" %s%d%% mechanical stat\n",
	u" %s%d％爆破值\n", //L" %s%d%% explosives stat\n",
	u" %s%d％医疗值\n", //L" %s%d%% medical stat\n",
	u" %s%d％智慧值\n", //L" %s%d%% wisdom stat\n",

	u" 在房顶%s%d％AP\n", //L" %s%d%% APs on rooftops\n",
	u" 游泳时%s%d％AP\n", //L" %s%d%% APs needed to swim\n",
	u" 筑垒时%s%d％AP\n", //L" %s%d%% APs needed for fortification actions\n",
	u" 发射迫击炮时%s%d％AP\n", //L" %s%d%% APs needed for mortars\n",
	u" 操作背包%s%d％AP\n", //L" %s%d%% APs needed to access inventory\n",
	u" 空降时观望其他方向\n 空降后%s%d％AP\n", //L" looks in other direction on airdrops\n %s%d%% APs after airdrop\n",
	u" 进入战区第一回合%s%d％AP\n", //L" %s%d%% APs on first turn when assaulting a sector\n",
		
	u" %s%d％步走速度\n", //L" %s%d%% travel speed on foot\n",
	u" %s%d％开车速度\n", //L" %s%d%% travel speed on land vehicles\n",
	u" %s%d％坐飞机速度\n", //L" %s%d%% travel speed on air vehicles\n",
	u" %s%d％坐船速度\n", //L" %s%d%% travel speed on water vehicles\n",

	u" %s%d％中毒耐性\n", //L" %s%d%% poison resistance\n",
	u" %s%d％畏惧抵制\n", //L" %s%d%% fear resistance\n",
	u" %s%d％压制忍耐\n", //L" %s%d%% suppression resistance\n",
	u" %s%d％近战抗性\n", //L" %s%d%% physical resistance\n",
	u" %s%d％酒精耐性\n", //L" %s%d%% alcohol resistance\n",
	u" %s%d%% disease resistance\n",	// TODO.Translate

	u" %s%d％审问效率\n", //L" %s%d%% interrogation effectiveness\n",
	u" %s%d％监狱守卫强度\n", //L" %s%d%% prison guard strength\n",
	u" %s%d％买卖弹药武器优惠\n", //L" %s%d%% better prices when trading guns and ammo\n",
	u" %s%d％买卖护甲，携行具，刀具，工具箱等优惠\n", //L" %s%d%% better prices when trading armour, lbe, blades, kits etc.\n",
	u" %s%d％队伍劝降能力\n", //L" %s%d%% team capitulation strength if we lead negotiations\n",
	u" %s%d％跑步速度\n", //L" %s%d%% faster running\n",
	u" %s%d％包扎速度\n", //L" %s%d%% bandaging speed\n",
	u" 饮酒可恢复%s%d％能量\n", //L" drinking restores %s%d%% energy\n",
	u" %s%d％负重能力\n", //L" %s%d%% strength to carry items\n",
	u" %s%d％食物需求\n", //L" %s%d%% food consumption\n",
	u" %s%d％饮水需求\n", //L" %s%d%% water consumption\n",
	u" %s%d睡眠需求\n", //L" %s%d need for sleep\n",
	u" %s%d％近战伤害\n",	 //L" %s%d%% melee damage\n",
	u" %s%d％刺刀准确度(CTH)\n", //L" %s%d%% cth with blades\n",
	u" %s%d％迷彩效果\n", //L" %s%d%% camo effectiveness\n",
	u" %s%d％潜行效果\n", //L" %s%d%% stealth\n",
	u" %s%d％最大准确度(CTH)\n", //L" %s%d%% max CTH\n",
	u" %s%d夜晚听力范围\n", //L" %s%d hearing range during the night\n",
	u" %s%d白天听力范围\n", //L" %s%d hearing range during the day\n",
	u" %s%d解除陷阱效率\n",
 
	u" %s%d％友好对话效果\n", //L" %s%d%% effectiveness to friendly approach\n",
	u" %s%d％直接对话效果\n", //L" %s%d%% effectiveness to direct approach\n",
	u" %s%d％威胁对话效果\n", //L" %s%d%% effectiveness to threaten approach\n",
	u" %s%d％招募对话效果\n", //L" %s%d%% effectiveness to recruit approach\n",

	u" %s%d％暴力开门成功率\n", //L" %s%d%% chance of success with door breaching charges\n",
	u" %s%d％射击生物准确率(CTH)\n", //L" %s%d%% cth with firearms against creatures\n",
	u" %s%d％医疗保证金\n", //L" %s%d%% insurance cost\n",
	u" %s%d％发现狙击手的成功率\n",
	u" %s%d%% effectiveness at diagnosing diseases\n",	// TODO.Translate
	u" %s%d%% effectiveness at treating population against diseases\n",

	u" dislikes some other backgrounds",	// TODO.Translate
};

STR16		szBackgroundTitleText[] =
{
	u"I.M.P.佣兵背景", //L"I.M.P. Background",
};

// Flugente: personality
STR16		szPersonalityTitleText[] =
{
	u"I.M.P.佣兵偏见", //L"I.M.P. Prejudices",
};

STR16		szPersonalityDisplayText[]=
{
	u"你看上去", //L"You look",
	u"而且长相对你而言", //L"and appearance is",
	u"重要。", //L"important to you.",
	u"你举止", //L"You have",
	u"而且", //L"and care",
	u"在乎这些。", //L"about that.",
	u"你是", //L"You are",
	u"并且讨厌所有", //L"and hate everyone",
	u"者。",
	u"种族主义者，讨厌非", //L"racist against non-",
	u"人。", //L"people.",
};

// texts showing up when hovering over the box, used to explain what a selection does. Do not use more than 200 characters!
STR16		szPersonalityHelpText[]=
{
	u"你长得怎样？", //L"How do you look?",
	u"别人的长相对你而言是否重要？", //L"How important are the looks of others to you?",
	u"你行为举止如何？", //L"What are your manners?",
	u"别人的行为举止对你而言是否重要？", //L"How important are the manners of other people to you?",
	u"你是哪个国家的？", //L"What is your nationality?",
	u"你讨厌哪个国家？", //L"What nation o you dislike?",
	u"你有多讨厌那个国家？", //L"How much do you dislike that nation?",
	u"你的种族主义情结如何？", //L"How racist are you?",
	u"你是哪个种族？你讨厌所有非本族人。", //L"What is your race? You will be\nracist against all other races.",
	u"你的性别歧视程度如何？", //L"How sexist are you against the other gender?",
};

STR16		szRaceText[]=
{
	u"白种",
	u"黑种",
	u"亚洲",
	u"爱斯基摩",
	u"拉美裔",
};

STR16		szAppearanceText[]=
{
	u"很普通",
	u"很丑",
	u"是大众脸",
	u"很吸引人",
	u"像个孩子",
};

STR16		szRefinementText[]=
{
	u"正常", //L"average manners",
	u"邋遢", //L"manners of a slob",
	u"讲究", //L"manners of a snob",
};

STR16		szRefinementTextTypes[] =	// TODO.Translate
{
	u"normal people",
	u"slobs",
	u"snobs",
};

STR16		szNationalityText[]=
{
	u"美国人",		// 0
	u"阿拉伯人",
	u"澳大利亚人",
	u"英国人",
	u"加拿大人",
	u"古巴人",			// 5
	u"丹麦人",
	u"法国人",
	u"俄国人",
	u"尼日利亚人",
	u"瑞士人",			// 10
	u"牙买加人",
	u"波兰人",
	u"中国人",
	u"爱尔兰人",
	u"南非人",	// 15
	u"匈牙利人",
	u"苏格兰人",
	u"Arulco人",
	u"德国人",
	u"非洲人",			// 20
	u"意大利人",
	u"荷兰人",
	u"罗马利亚人",
	u"Metavira人",

	// newly added from here on
	u"希腊人",			// 25
	u"爱沙尼亚人",
	u"委内瑞拉人",
	u"日本人",
	u"土耳其人",
	u"印度人",			// 30
	u"墨西哥人",
	u"挪威人",
	u"西班牙人",
	u"巴西人",
	u"芬兰人",			// 35
	u"伊朗人",
	u"以色列人",
	u"保加利亚人",
	u"瑞典人",
	u"伊拉克人",			// 40
	u"叙利亚人",
	u"比利时人",
	u"葡萄牙人",
};

STR16		szNationalityTextAdjective[] = // TODO.Translate
{
	u"americans",		// 0
	u"arabs",
	u"australians",
	u"britains",
	u"canadians",
	u"cubans",			// 5
	u"danes",
	u"frenchmen",
	u"russians",
	u"nigerians",
	u"swiss",			// 10
	u"jamaicans",
	u"poles",
	u"chinese",
	u"irishmen",
	u"south africans",	// 15
	u"hungarians",
	u"scotsmen",
	u"arulcans",
	u"germans",
	u"africans",			// 20
	u"italians",
	u"dutchmen",
	u"romanians",
	u"metavirans",

	// newly added from here on
	u"greek",			// 25
	u"estonians",
	u"venezuelans",
	u"japanese",
	u"turks",
	u"indians",			// 30
	u"mexicans",
	u"norwegians",
	u"spaniards",
	u"brasilians",
	u"finns",			// 35
	u"iranians",
	u"israelis",
	u"bulgarians",
	u"swedes",
	u"iraqis",			// 40
	u"syrians",
	u"belgians",
	u"portoguese",
};


// special text used if we do not hate any nation (value of -1)
STR16		szNationalityText_Special[]=
{
	u"不讨厌别国人。",		// used in personnel.cpp //L"do not hate any other nationality.",
	u"无国籍",		// used in IMP generation //L"of no origin",
};

STR16		szCareLevelText[]=
{
	u"不",
	u"有点",
	u"非常",
};

STR16		szRacistText[]=
{
	u"非",
	u"正常",
	u"极端",
};

STR16		szSexistText[]=
{
	u"非性别歧视",
	u"有些性别歧视",
	u"极端性别歧视",
	u"尊重异性",
};

// Flugente: power pack texts
STR16 gPowerPackDesc[] =
{
	u"电池", //L"Batteries are ",
	u"是满的", //L"full",
	u"正常", //L"good",
	u"剩余一半", //L"at half",
	u"电量低", //L"low",
	u"耗尽了", //L"depleted",
	u"。"
};

// WANNE: Special characters like % or someting else should go here
// We can't put them directly in the CPP code files, because they need special encoding (UTF8) for some languages (e.g: Chinese)
STR16 sSpecialCharacters[] =
{
	u"％",		// Percentage character
};

STR16	szSoldierClassName[]=
{
	u"佣兵",
	u"新手民兵",
	u"常规民兵",
	u"精英民兵",

	u"市民",

	u"地方督查",
	u"军队士兵",
	u"精英士兵",
	u"坦克",

	u"生物",
	u"僵尸",
};

STR16	szCampaignHistoryWebSite[]=
{
	u"%s新闻议会",
	u"%s情报配送部门",
	u"%s革命运动",
	u"时代国际版",
	u"国际时代",
	u"R.I.S. (情报侦察服务)",

	u"%s媒体资源集",
	u"我们是中立情报部门。我们从%s搜集各种新闻报道。我们不会对这些资料进行评估——我们仅仅将它们发表出来供你自己评估。我们从各类资源中发布文章",
	
	u"战斗总结",
	u"战役报告",
	u"新闻",
	u"关于我们",
};

STR16	szCampaignHistoryDetail[]=
{
	u"%s, %s %s %s 于 %s.",

	u"反抗军",
	u"女王部队",

	u"进攻了",
	u"袭击了",
	u"空袭了",

	u"敌人从%s攻入。",
	u"%s获得了来自%s的支援。",
	u"敌人从%s攻入,%s获得了来自%s的支援。",
	u"北方",
	u"东方",
	u"南方",
	u"西方",
	u"和",
	u"未知地区",

	u"该分区的建筑遭到了破坏。",
	u"在战斗中,该地区建筑物被损坏,计有%d位平民遭到杀害，%d位负伤。",  //In the fighting, buildings in the sector were damaged, and %d civilians were killed and %d wounded.
	u"在战斗中，%s和%s呼叫了支援。",
	u"在战斗中，%s呼叫了支援。",
	u"目击者报道交战双方都使用了化学武器。",
	u"%s使用了化学武器。",
	u"在交战大规模升级过程中，双方都部署了坦克。",
	u"%d辆坦克由%s部署，%d辆坦克在激烈的交火中被摧毁。",
	u"据称双方都部署了狙击手。",
	u"未经证实的消息称有%s名狙击手参与了交火。",
	u"这一分区战略意义十分重大，它拥有%s军队的大量地对空导弹设备。空中侦察摄影给指挥中心带来严重的伤害。这将导致从此途径%s的航班无法受到保护。",
	u"地面情况更加不明朗，看起来反抗军混战达到了新的高度。我们已经确认了反抗军民兵部队同国外佣兵一起组织了主动进攻。",
	u"保皇党在当地的地位比之前预期的更加糟糕。报告显示出现了内部分歧，军方人员互相火并。",
};

STR16	szCampaignHistoryTimeString[]=
{
	u"深夜",		// 23 - 3
	u"黎明",					// 3 - 6
	u"早晨",	// 6 - 8
	u"上午",	// 8 - 11
	u"正午",					// 11 - 14
	u"下午",		// 14 - 18
	u"傍晚",			// 18 - 21
	u"晚上",		// 21 - 23
};

STR16	szCampaignHistoryMoneyTypeString[]=
{
	u"初始资金",
	u"矿场收入",
	u"贸易",
	u"其他来源",
};

STR16	szCampaignHistoryConsumptionTypeString[]=
{
	u"弹药",
	u"炸药",
	u"食物",
	u"医疗器械",
	u"物品维护",
};

STR16	szCampaignHistoryResultString[]=
{
	u"在这场实力悬殊的战役中，女王部队毫无抵抗地被完全歼灭了。",

	u"反抗军轻易地击败了女王部队，使其遭到巨大损失。",
	u"反抗军毫不费力地沉重打击了女王部队，并且俘虏了一些敌人。",

	u"在这场血战中，反抗军最终战胜了对手。女王部队损失巨大。",
	u"反抗军略有损失，最终击败了精英部队。未证实消息称一些士兵可能被俘虏。",

	u"在一场皮洛士式胜利中，反抗军击退了精英部队，但是自己也损失惨重。很难肯定他们在这样的连续攻势下能否坚持得住。",
	
	u"女王部队占尽了天时地利人和。反抗军毫无逆天之力，他们如不撤退则被俘虏或杀死。",
	u"尽管反抗军在人数上占用优势，女王部队还是轻易地击退了他们。",

	u"反抗军显然对装备精良且为数众多的女王部队毫无准备，他们被轻易地击败了。",
	u"虽然反抗军在人数上占有优势，但是女王部队装备精良。反抗军显然落败了。",

	u"在激烈的战斗中双方都遭到了巨大损失，不过最终，女王部队以人数上的优势决定了战役的胜利。反抗军被击溃。至于有没有幸存者，我们目前还无法核实。",
	u"在激烈的交火中，女王部队的优秀训练起到了关键性作用。反抗军被迫撤退。",
	
	u"双方都不愿轻易认输。虽然女王部队最终扫除了当地的反抗军威胁，但是巨大的损失使得女王军队本身名存实亡。不过很显然，如果女王军队能够耗得起的话，反抗军很快就会消失得一干二净了。",
};

STR16	szCampaignHistoryImportanceString[]=
{
	u"无关的",
	u"不重要的",
	u"不无价值的",
	u"值得注意的",
	u"明显的",
	u"有趣的",
	u"重要的",
	u"相当重要的",
	u"十分重要的",
	u"极为重要的",
	u"意义重大的",
};

STR16	szCampaignHistoryWebpageString[]=
{
	u"杀死",
	u"受伤",
	u"俘虏",
	u"射击次数",

	u"获益",
	u"消费",
	u"损失",
	u"参与者",

	u"晋升",
	u"总结",
	u"细节",
	u"上一个",

	u"下一个",
	u"事件",
	u"天",
};

STR16	szCampaignStatsOperationPrefix[] =	// TODO.Translate
{
	u"Glorious %s",
	u"Mighty %s",
	u"Awesome %s",
	u"Intimidating %s",

	u"Powerful %s",
	u"Earth-Shattering %s",
	u"Insidious %s",
	u"Swift %s",

	u"Violent %s",
	u"Brutal %s",
	u"Relentless %s",
	u"Merciless %s",

	u"Cannibalistic %s",
	u"Gorgeous %s",
	u"Rogue %s",
	u"Dubious %s",

	u"Sexually Ambigious %s",
	u"Burning %s",
	u"Enraged %s",
	u"Visonary %s",

	// 20
	u"Gruseome %s",
	u"International-law-ignoring %s",
	u"Provoked %s",
	u"Ceaseless %s",

	u"Inflexible %s",
	u"Unyielding %s",
	u"Regretless %s",
	u"Remorseless %s",

	u"Choleric %s",
	u"Unexpected %s",
	u"Democratic %s",
	u"Bursting %s",

	u"Bipartisan %s",
	u"Bloodstained %s",
	u"Rouge-wearing %s",
	u"Innocent %s",

	u"Hateful %s",
	u"Underwear-staining %s",
	u"Civilian-devouring %s",
	u"Unflinching %s",

	// 40
	u"Expect No Mercy From Our %s",
	u"Very Mad %s",
	u"Ultimate %s",
	u"Furious %s",

	u"Its best to Avoid Our %s",
	u"Fear the %s",
	u"All Hail the %s!",
	u"Protect the %s",

	u"Beware the %s",
	u"Crush the %s",
	u"Backstabbing %s",
	u"Vicious %s",

	u"Sadistic %s",
	u"Burning %s",
	u"Wrathful %s",
	u"Invincible %s",

	u"Guilt-ridden %s",
	u"Rotting %s",
	u"Sanitized %s",
	u"Self-doubting %s",

	// 60
	u"Ancient %s",
	u"Very Hungry %s",
	u"Sleepy %s",
	u"Demotivated %s",

	u"Cruel %s",
	u"Annoying %s",
	u"Huffy %s",
	u"Bisexual %s",

	u"Screaming %s",
	u"Hideous %s",
	u"Praying %s",
	u"Stalking %s",

	u"Cold-blooded %s",
	u"Fearsome %s",
	u"Trippin' %s",
	u"Damned %s",

	u"Vegetarian %s",
	u"Grotesque %s",
	u"Backward %s",
	u"Superior %s",

	// 80
	u"Inferior %s",
	u"Okay-ish %s",
	u"Porn-consuming %s",
	u"Poisoned %s",

	u"Spontaneous %s",
	u"Lethargic %s",
	u"Tickled %s",
	u"The %s is a dupe!",

	u"%s on Steroids",
	u"%s vs. Predator",
	u"A %s with a twist",
	u"Self-Pleasuring %s",

	u"Man-%s hybrid",
	u"Inane %s",
	u"Overpriced %s",
	u"Midnight %s",

	u"Capitalist %s",
	u"Communist %s",
	u"Intense %s",
	u"Steadfast %s",

	// 100
};

STR16	szCampaignStatsOperationSuffix[] =
{
	u"Dragon",
	u"Mountain Lion",
	u"Copperhead Snake",
	u"Jack Russell Terrier",

	u"Arch-Nemesis",
	u"Basilisk",
	u"Blade",
	u"Shield",

	u"Hammer",
	u"Spectre",
	u"Congress",
	u"Oilfield",

	u"Boyfriend",
	u"Girlfriend",
	u"Husband",
	u"Stepmother",

	u"Sand Lizard",
	u"Bankers",
	u"Anaconda",
	u"Kitten",

	// 20
	u"Congress",
	u"Senate",
	u"Cleric",
	u"Badass",

	u"Bayonet",
	u"Wolverine",
	u"Soldier",
	u"Tree Frog",

	u"Weasel",
	u"Shrubbery",
	u"Tar pit",
	u"Sunset",

	u"Hurricane",
	u"Ocelot",
	u"Tiger",
	u"Defense Industry",

	u"Snow Leopard",
	u"Megademon",
	u"Dragonfly",
	u"Rottweiler",

	// 40
	u"Cousin",
	u"Grandma",
	u"Newborn",
	u"Cultist",

	u"Disinfectant",
	u"Democracy",
	u"Warlord",
	u"Doomsday Device",

	u"Minister",
	u"Beaver",
	u"Assassin",
	u"Rain of Burning Death",

	u"Prophet",
	u"Interloper",
	u"Crusader",
	u"Administration",

	u"Supernova",
	u"Liberty",
	u"Explosion",
	u"Bird of Prey",

	// 60
	u"Manticore",
	u"Frost Giant",
	u"Celebrity",
	u"Middle Class",

	u"Loudmouth",
	u"Scape Goat",
	u"Warhound",
	u"Vengeance",

	u"Fortress",
	u"Mime",
	u"Conductor",
	u"Job-Creator",

	u"Frenchman",
	u"Superglue",
	u"Newt",
	u"Incompetency",

	u"Steppenwolf",
	u"Iron Anvil",
	u"Grand Lord",
	u"Supreme Ruler",

	// 80
	u"Dictator",
	u"Old Man Death",
	u"Shredder",
	u"Vacuum Cleaner",

	u"Hamster",
	u"Hypno-Toad",
	u"Discjockey",
	u"Undertaker",

	u"Gorgon",
	u"Child",
	u"Mob",
	u"Raptor",

	u"Goddess",
	u"Gender Inequality",
	u"Mole",
	u"Baby Jesus",

	u"Gunship",
	u"Citizen",
	u"Lover",
	u"Mutual Fund",

	// 100
};

STR16	szMercCompareWebSite[] =	// TODO.Translate
{
	// main page
	u"Mercs Love or Dislike You",
	u"Your #1 teambuilding experts on the web",

	u"About us",
	u"Analyse a team",
	u"Pairwise comparison",
	u"Customer voices",

	u"If your business provides innovative solutions for critical applications with realtime demands, perhaps some of these observations sound familiar to you:",
	u"Your team struggles with itself.",
	u"Your employees waste time working against each other.",
	u"Your workforce experiences a high fluctuation rate.",
	u"You constantly receive low marks on workplace satisfaction ratings.",	
	u"If you can say 'yes' to one or more of these statements, then you might have a problem in your business. Your employees likely won't work at peak perfection. Thanks to our patented, easy-to-understand MeLoDY system, you can bring productivity back up in no time, and a happy smile on the faces all your staff!",

	// customer quotes
	u"A few citations from our satisfied customers:",
	u"My last relationship was terrible. I blamed myself... but now I know better. All men deserve a violent death! Thanks, MeLoDY, for enlightening me!",
	u"-Louisa G., Novelist-",
	u"I never got along with my brothers to start with, and recently its gotten worse. You've shown me that our trust problem with father is to blame. Thank you for that! I have to make a bold statement to open his eyes to the facts.",
	u"-Konrad C., Corrective law enforcement-",
	u"I've always been a loner, so joining a team was hard for me. Your insight showed me how to become part of a team. You've been a big help!",
	u"-Grant W., Snake charmer-",
	u"In my line of work, you need to trust every member of your team 100%. That's why we went to the experts - we went to MeLoDY.",
	u"-Halle L., SPK-",
	u"I'll be the first to admit our crew was a rather illustrious assortion of characters, and we ran into some scuffles. But we learned to respect each other, and now complement each other perfectly.",
	u"-Michael C., NASA-",
	u"I fully recommend this site!",
	u"-Kasper H., H&C logistic Inc-",
	u"Our training process has to be very quick, so we need to know whom we're dealing with. MeLoDY were the logical choice for this.",
	u"-Stan Duke, Kerberus Inc-",

	// analyze
	u"Choose your employee",
	u"Choose your squad",

	// error messages
	u"You currently have no employees at their workplace. Sub-par morale often results in a high rate of absent staff.",
};

// TODO.Translate
STR16	szMercCompareEventText[]=
{
	u"%s shot at me!",
	u"%s is scheming behind my back",
	u"%s interfered in my business",
	u"%s is friends with my enemy",

	u"%s got a contract before I did",
	u"%s ordered a shameful retreat",
	u"%s massacred the innocent",
	u"%s slows us down",

	u"%s doesn't share food",
	u"%s jeopardizes the mission",
	u"%s is a drug addict",
	u"%s is thieving scum",

	u"%s is an incompetent commander",
	u"%s is overpaid",
	u"%s gets all the good stuff",
	u"%s mounted a gun on me",

	u"%s treated my wounds",
	u"Had a good drink with %s",
	u"%s is fun to get wasted with",
	u"%s is annoying when drunk",

	u"%s is an idiot when drunk",
	u"%s opposed our view in an argument",
	u"%s supported our position",
	u"%s agrees to our reasoning",

	u"%s's beliefs are contrary to ours",
	u"%s knows how to calm down people",
	u"%s is insensitive",
	u"%s puts people in their places",

	u"%s is way too impulsive",
	u"%s is disease-ridden",
	u"%s treated my diseases",
	u"%s does not hold back in combat",

	u"%s enjoys combat a bit too much",
	u"%s is a good teacher",
};

STR16	szWHOWebSite[] =
{
	// main page
	u"World Health Organization",
	u"Bringing health to life",

	// links to other pages
	u"About WHO",
	u"Disease in Arulco",
	u"About diseases",

	// text on the main page
	u"WHO is the directing and coordinating authority for health within the United Nations system.",
	u"It is responsible for providing leadership on global health matters, shaping the health research agenda, setting norms and standards, articulating evidence-based policy options, providing technical support to countries and monitoring and assessing health trends.",
	u"In the 21st century, health is a shared responsibility, involving equitable access to essential care and collective defence against transnational threats.",

	// contract page
	u"The small country of Arulco is currently experiencing an outbreak of the deadly arulcan plague.",
	u"Due to the catastrophic state of the state's health system, only the armies' medical corps is there to combat the deadly disease.",
	u"With the country being of limits to UN affiliates, all we can currently do is provide detailed maps on the current status of infection in Arulco. Due to the difficulty in dealing with Arulco, we regret to have to ask for a daily fee of %d$ for anyone wishing to obtain these maps.",
	u"Do you wish to acquire detailed data on the current status of diease in Arulco? You can access this data on the strategic map once aquired.",
	u"You currently do not have access to WHO data on the arulcan plague.",
	u"You have acquired detailed maps on the status of the disease.",
	u"Subscribe to map updates",
	u"Unsubscribe map updates",

	// helpful tips page
	u"The arulcan plague is a deadly strain of the plague unique to the small country of Arulco. In a typical outbreak, the first victims get infected by a mosquito in a swamp or tropical sector. These first victims then inadvertently infect the population of nearby cities.",
	u"You won't immediately notice when you are infected - it might take days for the symptoms to show.",
	u"You can see the current effects of known diseases your mercs suffer from by hovering over their portrait in the strategic map.",
	u"Most diseases get worse over time, be sure to assign a doctor as soon as possible.",
	u"Some diseases can be treated with special medicine. You might find some in a well-equipped drugstore.",
	u"Doctors can be ordered to check on all local teammates for diseases. You can find out about a disease before it breaks out!",
	u"Doctors have a much higher chance to be infected when treating infected patients. Protective gear is very useful.",
	u"If a blade weapon hits an infected person, the blade becomes infected, and can be used to spread the infection further.",
};

STR16	szPMCWebSite[] =
{
	// main page
	u"Kerberus",
	u"Experience In Security",

	// links to other pages
	u"What is Kerberus?",
	u"Team Contracts",
	u"Individual Contracts",

	// text on the main page
	u"Kerberus is a well known international private military contractor. Founded in 1983, we provide security and armed forces training around the world.",
	u"Our extensively trained personnel provides security for over 30 governments areound the world. This includes several conflict zones.",
	u"We have several training centres around the globe, including in Indonesia, Colombia, Katar, South Africa and Romania. As a result, we can usually fulfil your contract requirements within 24 hours.",
	u"Under 'Individual Contracts', we offer individual contracts with experienced veterans in the field of security.",
	u"You can also hire an entire security team. In the 'Team Contracts' page, you can select how many of our personnel you want to hire, and where you require their services. Due to regrettable incidents in the past, we have to insist that the landing zone be under your control prior to debarkation.",
	u"Our team can deploy by air, in which case, of course, an airport is required. Depending on the country our services are required in, insetion via harbours or border posts is also possible.",
	u"An advance payment is required. After that, the daily fee for our personnel will be deducted from your account.",

	// militia contract page
	u"You can select the type and number of personnel you want to hire here:",
	u"Initial deployment",
	u"Regular personnel",
	u"Veteran personnel",

	u"%d available, %d$ each",
	u"Hire: %d",
	u"Cost: %d$",

	u"Select the initial operational area:",
	u"Total Cost: %d$",
	u"ETA: %02d:%02d",
	u"Close Contract",

	u"Thank you! Our personnel will be on site on %02d:%02d tomorrow.",
	u"Kerberus reinforcements have arrived in %s.",
	u"Next deployment: %d regulars and %d veterans at %s on %02d:%02d, day %d.",
	u"You do not control any location through which we could insert troops!",

	// individual contract page
};

STR16   szTacticalInventoryDialogString[]=
{
        u"操作背包",

        u"夜视仪",
        u"全部装弹",
        u"移动",
        u"",

        u"分类",
        u"合并",
        u"分离",
        u"整理",

        u"箱",
        u"盒",
        u"放下B/P",
        u"捡起B/P",

        u"",
        u"",
        u"",
        u"",
};

STR16   szTacticalCoverDialogString[]=
{
        u"显示掩护模式",

        u"关闭",
        u"敌人",
        u"佣兵",
        u"",

        u"Roles",	// TODO.Translate
        u"",
        u"",
        u"",

        u"陷阱",
        u"绊线网",
        u"检测器",
        u"",

        u"A网",
        u"B网",
        u"C网",
        u"D网",
};

STR16   szTacticalCoverDialogPrintString[]=
{
        
        u"关闭掩护/陷阱显示模式",
        u"显示危险区域",
        u"显示佣兵视野",
        u"",

        u"",
        u"",
        u"",
        u"",

        u"显示绊线网络",
        u"显示绊线网络颜色",
        u"显示附近的陷阱",
        u"",

        u"显示绊线网络A",
        u"显示绊线网络B",
        u"显示绊线网络C",
        u"显示绊线网络D",
};

// TODO.Translate
STR16	szDynamicDialogueText[34][17] =	// TODO.Translate
{
	// OPINIONEVENT_FRIENDLYFIRE
	u"What the hell! $CAUSE$ shot me!",
	u"",
	u"",
	u"What? Me? No way, I'm shooting at the enemy!",
	u"Oops.",
	u"",
	u"",
	u"$CAUSE$ has shot $VICTIM$. What do you do?",
	u"Nah, that must have been enemy fire!",
	u"Yeah, I saw it too!",
	u"Don't play stupid, $CAUSE$. You had a clear line of sight! What side are you on?",
	u"I saw it, it was clearly enemy fire!",
	u"In the heat of battle, this can happen. Just be more careful next time, $CAUSE$.",
	u"This is war! People get shot all the time! Speaking of... shoot more people, people!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SNITCHSOLDMEOUT
	u"Hey! Keep your mouth shut, $CAUSE$! Freakin' snitch!",
	u"",
	u"",
	u"I would if you weren't such a wussy!",
	u"You heard that? Dammit.",
	u"",
	u"",
	u"$VICTIM$ is angry with $CAUSE$ because $CAUSE_GENDER$ spoke to you. What do you do?",
	u"Nono, $CAUSE$, speak up... What did $VICTIM$ do?",
	u"Yeah, mind your own business, $CAUSE$!",
	u"This isn't girls college, keep your snickerin to yourself, &CAUSE$.",
	u"Yeah. Man up!",
	u"I'm not sure wether it was the correct way, but $CAUSE_GENDER$ does have a point...",
	u"This again? Keep your bickering to yourself, we have no time for this!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SNITCHINTERFERENCE
	u"$CAUSE$ is bullying me again!",
	u"",
	u"",
	u"You're jeopardising the entire mission, and I won't let that stand any longer!",
	u"Hey, it's for your own good. You'll thank me later.",
	u"",
	u"",
	u"$CAUSE$ has stopped $VICTIM$ from misbehaving, and $VICTIM_GENDER$ is out for revenge. What do you do?",
	u"Then stop giving reasons for that!",
	u"Drop it, $CAUSE$, who are you to tell us hat to do?!",
	u"You won't let that stand? Cute. Who ever made you the boss?",
	u"Agreed. We can't let our guard down for a single moment!",
	u"Can't you two sort this out?",
	u"Meh meh meh. Have any of you losers lost their bib? You're pathetic. ",
	u"",
	u"",
	u"",

	// OPINIONEVENT_FRIENDSWITHHATED
	u"Hmpf. Typical $CAUSE$, figured $CAUSE_GENDER$ would hang out with the wrong crowd!",
	u"",
	u"",
	u"My friends are none of your business!",
	u"Can't you two all get along, $VICTIM$?",
	u"",
	u"",
	u"$VICTIM$ doesn't like $CAUSE$'s friend. What do you do?",
	u"Everybody can hang out with whom $CAUSE_GENDER$ wants!",
	u"Yeah, you guys are ugly!",
	u"Then you should change your business. 'Cause its bad.",
	u"What's that to you, $VICTIM$?",
	u"Yeah yeah, terrible business, that. Are you sure that is the MOST PRESSING issue right now?",
	u"Nobody wants to hear all this crap...",
	u"",
	u"",
	u"",

	// OPINIONEVENT_CONTRACTEXTENSION
	u"Yeah, sure. My contract's about to end, but no, gotta take care of $CAUSE$ first.",
	u"",
	u"",
	u"Oh yeah? I'm actually useful. Perhaps that's why you didn't get an extension.",
	u"I'm sure you'll get your extension soon. You know how odd online banking can be.",
	u"",
	u"",
	u"$VICTIM$ is jealous as we extended $CAUSE$'s contract early. What do you do?",
	u"You are still getting paid, no? What does it matter as long as you get the money?",
	u"And your contract ends so soon, $CAUSE$... I hope you get an extension.",
	u"Yeah. All that worth hasn't shown yet though.",
	u"Aww, that burns, doesn't it, $VICTIM$?",
	u"We have limited funds. Someone needs to get paid first, right?",
	u"You'll all get paid in time. Unless you continue like this. I'm sure there are less annoying mercs out there.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_ORDEREDRETREAT
	u"Nice command, $CAUSE$! Why would you order retreat?",
	u"",
	u"",
	u"I just got us out of that hellhole, you should thank me for saving your life.",
	u"They were flanking us, there was no other way!",
	u"",
	u"",
	u"$VICTIM$ dislikes the retreat command $CAUSE$ gave. What do you do?",
	u"You know you can go back if you want... nobody's stopping you.",
	u"We were rockin' it until that point.",
	u"Oh, now YOU got us out? By being the first to leave? How noble of you.",
	u"I sure did, $CAUSE$. Man, I don't want to go back THERE again.",
	u"We're still alive, this is what counts.",
	u"The more pressing issue is when will we go back, and finish the job?",
	u"",
	u"",
	u"",

	// OPINIONEVENT_CIVKILLER
	u"What the hell is wrong with you, $CAUSE$? You just killed an innocent!",
	u"",
	u"",
	u"He had a gun, I saw it!",
	u"Oh god. No! What have I done?",
	u"",
	u"",
	u"$VICTIM$ is furious: $CAUSE$ killed a civilian. What do you do?",
	u"Better safe than sorry I say...",
	u"Yeah. The poor sod never had a chance. Damn.",
	u"Don't talk crap. That was an unarmed civilian. We are here to protect these people!",
	u"And you took him down nice and clean, good job!",
	u"This is war. People die all the time... though I'd prefer it if it were less obvious that we are so, ehm, proactive.",
	u"Who cares? Can't make a cake without breaking a few eggs.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SLOWSUSDOWN
	u"Can we get rid of $CAUSE$, please? That slowpoke is holding us back.",
	u"",
	u"",
	u"I wouldn't if you would carry your fair share of the gear, $VICTIM$!",
	u"It's all this stuff, it's so heavy!",
	u"",
	u"",
	u"$VICTIM$ feels $CAUSE$ slows down the team. What do you do?",
	u"We leave nobody behind, not even $CAUSE$!",
	u"We have to move fast, the enemy isn't far behind!",
	u"Everybody carries his gear. How do you expect to fight if you can't even carry your gun?",
	u"Aye, stop complaining. We go through this together or we don't do it at all.",
	u"If you are so annoyed that $CAUSE$ is slow, $VICTIM$, maybe you could lend a hand.",
	u"If you still have enough breath left to complain, $VICTIM$, you should lend $CAUSE_GENDER$ a hand.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_NOSHARINGFOOD
	u"Damn $CAUSE$, $CAUSE_GENDER$ is keeping all that tasty food to $CAUSE_PRONOUN$self...",
	u"",
	u"",
	u"Not my problem if you already ate all your rations.",
	u"Oh $VICTIM$, why didn't you say something then?",
	u"",
	u"",
	u"$VICTIM$ wants $CAUSE$'s food. What do you do?",
	u"We all get the same. If you used up yours already that's your problem.",
	u"If $CAUSE$ shares, I want some too!",
	u"Why do you have so much food anyway? Do I smell extra rations there?.",
	u"Right, everyone got enough back at the base...",
	u"There's enough food left at the base, so no need to fight, ok?",
	u"I wouldn't call that stuff 'tasty', but if you ladies wanna fight about it, fine by me.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_ANNOYINGDISABILITY
	u"Oh, come on, $CAUSE$. It's not a good moment!",
	u"",
	u"",
	u"Just what I need. Good advice. Thanks, $VICTIM$, you are a big help.",
	u"It's my only weakness, I can't help it!",
	u"",
	u"",
	u"$CAUSE$' tick is getting on $VICTIM$'s nerves. What do you do?",
	u"What does it even matter to you? Don't you have something to do?",
	u"Really $CAUSE$. This is a military organization and not a ward.",
	u"Well, we are pros, an you're not, $CAUSE$.",
	u"Don't be such a snob, $VICTIM$.",
	u"Uhm. Is $CAUSE_GENDER$ okay?",
	u"Bla bla blah. Another notable moment of the crazies squad.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_ADDICT
	u"$CAUSE$ is high like a zeppelin! How am I supposed to work with that junkie?",
	u"",
	u"",
	u"Taking the stick out of your butt would be a starter, jeez...",
	u"I've seen things man. And some... stuff!",
	u"",
	u"",
	u"$CAUSE$ took drugs and $VICTIM$ saw it. What do you do?",
	u"Hey, $CAUSE$ needs to ease the stress, ok?",
	u"How unprofessional.",
	u"This is war and not a stoner party. Cut it out, $CAUSE$!",
	u"Hehe. So true.",
	u"I am sure there is a good explanation for this. Am I right, $CAUSE$?",
	u"You can inject yourself with whatever you like, but only after the battle is over.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_THIEF
	u"What the... Hey! $CAUSE$! Give it back, you damn thief!",
	u"",
	u"",
	u"Have you been drinking? What the hell is your problem?",
	u"You noticed? Dammit... 50/50?",
	u"",
	u"",
	u"$VICTIM$ saw $CAUSE$ steal an item. What do you do?",
	u"If you don't have any proof, don't throw around accusations, $VICTIM$.",
	u"So that's the kind of people were stuck with, $VICIM$? I better watch my wallet then.",
	u"HEY! You put that back right now!",
	u"No idea. All of a sudden $VICTIM$ is all drama.",
	u"Perhaps we could get a raise to resolve this... issue?",
	u"Shut up! There is more than enough loot for all of us!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_WORSTCOMMANDEREVER
	u"What a disaster. That was worst command ever, $CAUSE$!",
	u"",
	u"",
	u"I don't have to take that from a grunt like you!",
	u"Dream on, $VICTIM$. I'm worth every penny, and you know it!",
	u"",
	u"",
	u"$CAUSE$ does not trust $VICTIM$'s orders. What do you do?",
	u"Someone had take the lead and $CAUSE$ did it. Did you have a better plan?",
	u"Well, we sure aren't going to win the war at this rate...",
	u"Then take it from me... that wasn't 'commanding' as much as 'handwaving'.",
	u"We have a clear chain of command, and you sure as hell aren't on top, $VICTIM$!",
	u"We will not forget their sacrifice. They died so we could fight on.",
	u"What? This is the business. Screw up and you're dead. They knew the risks. Move on.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_RICHGUY
	u"How can $CAUSE$ earn this much? It's not fair!",
	u"",
	u"",
	u"Dream on, $VICTIM$. I'm worth every penny, and you know it!",
	u"You don't expect me to complain, do you?",
	u"",
	u"",
	u"$CAUSE$ is jealous of $VICTIM$'s paycheck. What do you do?",
	u"Quit whining about the money, you get more than enough yourself!",
	u"In all honesty, $VICTIM$, I think you should adjust your rate!",
	u"Worth it? All you do is pose!",
	u"Relax. At least some of us appreciate your service, $CAUSE$.",
	u"Perhaps $CAUSE_GENDER$ is just good at salary negotiations?",
	u"Everybody gets what the deserve. If you complain, you deserve less.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BETTERGEAR
	u"$CAUSE$ is stocking the good gear for $CAUSE_PRONOUN$self. Not fair!",
	u"",
	u"",
	u"Contrary to you, I actually know how to use them.",
	u"Well, someone has to use it, right? Better luck next time!",
	u"",
	u"",
	u"$CAUSE$ is jealous of $VICTIM$'s equipment. What do you do?",
	u"You're just making up an excuse for your poor marksmanship.",
	u"Yeah, this smells of cronyism to me.",
	u"If by 'use' you mean 'waste a lot bullets', then yeah, you are a pro.",
	u"I'll second that!",
	u"Is that so? Well, I expect superior marksmanship from $CAUSE_GENDER$ from now on.",
	u"Did it ever occur to you that our supplies are limited? We can't ALL get the one good gun.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_YOUMOUNTEDAGUNONMYBREASTS
	u"Do I look like a bipod? Get that thing off me, $CAUSE$!",
	u"",
	u"",
	u"Don't be such a wuss. This is war!",
	u"Oh. Didn't see you for a minute there.",
	u"",
	u"",
	u"$CAUSE$ used $VICTIM$'s chest as a gun rack. How odd. What do you do?",
	u"Don't be such a wuss. This is war!",
	u"Wow. Are you trying to be a jerk, $CAUSE$, or is this normal for you?",
	u"You are and always will be an insensitive jerk, $CAUSE$.",
	u"Sometimes you just have to use your surroundings!",
	u"Ehm... what are you two DOING?",
	u"This is hardly the time to fondle each other, dammit.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BANDAGED
	u"Thanks, $CAUSE$. I thought I was gonna bleed out.",
	u"",
	u"",
	u"I'm doing my job. Get back to yours!",
	u"Hey, we have to look after each other. You'd do the same, $VICTIM$.",
	u"",
	u"",
	u"$CAUSE$ has bandaged $VICTIM$. What do you do?",
	u"Patched together again? Good, now move!",
	u"You're welcome.",
	u"Jeez. Woken up on the wrong foot today?",
	u"Talk about a no-nonsense approach...",
	u"How did you even get wounded? Where did the attack come from?",
	u"You need to be more careful. Now, where did the attack come from?",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_GOOD
	u"Yeah, $CAUSE$! You get it! How 'bout next round?",
	u"",
	u"",
	u"Pah. I think you've had enough.",
	u"Sure. Bring it on!",
	u"",
	u"",
	u"Drunk $VICTIM$ likes $CAUSE$. What do you do?",
	u"Yeah, enough booze for you today.",
	u"Hoho, party!",
	u"Party pooper!",
	u"You sure like to keep a cool head, $CAUSE$.",
	u"Alright, ladies, party's over, move on!",
	u"Who told you to slack off? You have a job to do!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_SUPER
	u"$CAUSE$... you're... you are... hic... you're the best!",
	u"",
	u"",
	u"Tehehe. $VICTIM$, you are soooo wasted. You.. hic. You need to restrain yourself. Discipline, you know? Like me!",
	u"Hic... yeah. You too, $VICTIM$. You. hic.. too!",
	u"",
	u"",
	u"Drunk $VICTIM$ dislikes $CAUSE$. What do you do?",
	u"Whatever. We still have a job to do, so this party is over for you, $VICTIM$.",
	u"Heeeey... this is actually kinda nice for a change.",
	u"'I know discipline', said the clueless drunk...",
	u"Yeargh. Dis... gulp! Disciplined like... ehm... us!",
	u"Drink one for me too! But not now, because war.",
	u"You celebrate already ? This in't over yet. Not by a longshot!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_BAD
	u"Damn, $CAUSE$! You... you got enough... Learn to keep your liquor...",
	u"",
	u"",
	u"Cut it out, $VICTIM$! You clearly don't know when to stop!",
	u"Tehehe. You are RIGHT. Hehe. Always right. Hic!",
	u"",
	u"",
	u"$VICTIM$ is wasted and wants to be $VICTIM$'s buddy. What do you do?",
	u"Relax, it's just a bit of booze.",
	u"Hey keep it down over there, okay?",
	u"You're just as drunk. Beat it, &CAUSE$!",
	u"Leave alcohol to the big ones, okay?",
	u"Later, ok?",
	u"We might've won this battle, but not this godamn war. So move it, soldier!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DRINKBUDDIES_WORSE
	u"What the hell, $CAUSE$! Ugh... I'm never drinking with you again, you sicko.",
	u"",
	u"",
	u"Oh SHUT UP $VICTIM$! You don't know how to beh.. beha... beha? Ehm... You make no sense. At all. Yeah. You're no fun.",
	u"Well you're no fu... fu... fu? Fun! You are not. Hic!. No.",
	u"",
	u"",
	u"$VICTIM$ is wasted and wants to tear $VICTIM$ a new one. What do you do?",
	u"Jeez $VICTIM$, why so uptight all of a sudden? Anything happened?",
	u"This party was cool until $CAUSE$ ruined it!",
	u"$CAUSE$! Shut it! You are a disgrace for this unit. Get out and sober up!",
	u"Word!",
	u"Why don't you two sober up? You're pretty wasted...",
	u"Both of you, shut up! You are a disgrace to this unit!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_AGAINST_US
	u"I knew I couldn't depend on you, $CAUSE$!",
	u"",
	u"",
	u"Depend? It was all your fault!",
	u"Touched a nerve there, didn't I?",
	u"",
	u"",
	u"$VICTIM$ does not like was $CAUSE$ has to say. What do you do?",
	u"So you depend on others to do your job? Then what good are you?!",
	u"Indeed. Way to let $VICTIM$ hang!",
	u"This isn't some schoolyard sympathy crap. It WAS your fault!",
	u"Yeah, what's with the attitude?",
	u"Zip it, both of you!",
	u"Silence, now!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_FOR_US
	u"Ha! See? Even $CAUSE$ agrees with me.",
	u"",
	u"",
	u"'Even'? What does that mean?",
	u"Yeah. I'm 100%% with $VICTIM$ on this.",
	u"",
	u"",
	u"$VICTIM$ likes what $CAUSE$ has to say about $VICTIM_GENDER$. What do you do?",
	u"Don't let it go to your head.",
	u"Hey, don't forget about me!",
	u"Apparently, sometimes even $CAUSE$ is deemed important...",
	u"Do I smell trouble here??",
	u"This is pointless! Discuss that in private, but not now.",
	u"$VICTIM$! $CAUSE$! Less talk, more action, please!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_AGAINST_ENEMY
	u"Yeah, $CAUSE$ saw you do it!",
	u"",
	u"",
	u"No I did not!",
	u"And we won't be quiet about it, no sir!",
	u"",
	u"",
	u"$VICTIM$ likes what $CAUSE$ said about the others. What do you do?",
	u"I don't think so...",
	u"Yeah, totally!",
	u"Hu? You said you did.",
	u"Yeah, don't twist what happened!",
	u"Who cares? We have a job to do.",
	u"If you ladies keep this on, we're going to have a real problem soon.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_FOR_ENEMY
	u"I can't believe you wouldn't agree with me on this, $CAUSE$.",
	u"",
	u"",
	u"It's because you're wrong, that's why.",
	u"I'm surprised too, but that's how it is.",
	u"",
	u"",
	u"$VICTIM$ does not like $CAUSE$ siding with the others. What do you do?",
	u"Ugh. What now...",
	u"Hum. Never saw that coming.",
	u"Oh come down from your high horse, $CAUSE$.",
	u"Yeah, you are wrong, $VICTIM$!",
	u"Can I shut down squad radio, so I don't have to listen to you?",
	u"Yes, very melodramatic. How is any of this relevant?",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_REASON_GOOD
	u"Yeah... you're right, $CAUSE$. Peace?",
	u"",
	u"",
	u"No. I won't let this go.",
	u"Hmm... ok!",
	u"",
	u"",
	u"$VICTIM$ appreciates $CAUSE$'s conflict resolution. What do you do?",
	u"You're not getting away this easy.",
	u"Glad you guys are not angry anymore.",
	u"Oh come on. $VICTIM$ is letting it go, what's your issue now?",
	u"You tell 'em, $CAUSE$!",
	u"*Sigh* Shake hands or whatever you people do, and then back to business.",
	u"Yes, please. Discuss your petty grievings in full detail, we are all DYING to hear it.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_REASON_BAD
	u"No. This is a matter of principle.",
	u"",
	u"",
	u"As if you had any to start with.",
	u"Suit yourself then..",
	u"",
	u"",
	u"$VICTIM$ does not like $CAUSE$'s appeal. What do you do?",
	u"You're just asking for trouble, right?",
	u"Guess you're not getting away that easy, $CAUSE$.",
	u"Don't be so flippant.",
	u"Who needs principles anyway?",
	u"Now that this is out of the way, perhaps we could continue?",
	u"Shut up, both of you!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_AGGRESSIVE_GOOD
	u"Alright alright. Jeez. I'm over it, okay?",
	u"",
	u"",
	u"Cut it, drama queen.",
	u"As long as it does not happen again.",
	u"",
	u"",
	u"$VICTIM$ was reined in by $CAUSE$. What do you do?",
	u"No reason to be so stiff about it.",
	u"Yeah, keep it down, will ya?",
	u"Pah. You're the one making all the fuss about it...",
	u"Yeah, drop that attitude, $VICTIM$.",
	u"*Sigh* More of this?",
	u"Why am I even listening to you people...",
	u"",
	u"",
	u"",

	// OPINIONEVENT_SOLVECONFLICT_AGGRESSIVE_BAD
	u"Who do you think you are, $CAUSE$? No, I won't be quiet about this!",
	u"",
	u"",
	u"I'm the one who tells you to shut up! I'm your superior, $VICTIM$!",
	u"The two of us are going to have real problem soon, $VICTIM$.",
	u"",
	u"",
	u"$VICTIM$ did not take $CAUSE$'s words of action well. What do you do?",
	u"Pfft. Don't make a fuss out of it.",
	u"Yeah, you won't boss us around anymore!",
	u"You are certainly nobodies superior!",
	u"Not sure about that, but yep!",
	u"Hey. Hey! Both of you, cut it out! What are you doing?",
	u"If anybody is superior here, then that's me... and I'm ordering you to stand down!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DISEASE_DISGUSTING
	u"Ewww! $CAUSE$ is sick! Get away from me, that looks disgusting!",
	u"",
	u"",
	u"Oh yeah? Back off, before I cough on you!",
	u"It really is. I... *cough* don't feel so well...",
	u"",
	u"",
	u"$VICTIM$ is offended by $CAUSE$ diseases. What do you do?",
	u"Stop behaving like a first grader. We need to get $CAUSE$ to a doctor!",
	u"This does look unhealthy. That better not be contagious!",
	u"Stop it!  We don't need more of whatever it is you have!",
	u"Yeah, there's nothing you can do against this stuff, right?",
	u"The important thing is to get $CAUSE$ to a doctor, and to make sure $CAUSE_GENDER$ doesn't infect anybody else.",
	u"Stop whining! $CAUSE$, get that treated, and the rest of you, back to business!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_DISEASE_TREATMENT
	u"Thanks, $CAUSE$. I'm already feeling better.",
	u"",
	u"",
	u"How did you get that in the first place? Did you forget to wash your hands again?",
	u"No problem, we can't have you running around coughing blood, right? Riiight?",
	u"",
	u"",
	u"$VICTIM$ has treated $CAUSE$'s diseases. What do you do?",
	u"Where did you get that stuff from in the first place?",
	u"Great. Are you sure it's fully treated now?",
	u"The important thing is that it's gone now... It is, right?",
	u"I told you people before... this country a dirty place, so beware of what you touch.",
	u"We have to be careful. The army isn't the only thing that wants us dead.",
	u"Great. Everything done? Then let's get back to shooting stuff!",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BRUTAL_GOOD
	u"Nice one, $CAUSE$!",
	u"",
	u"",
	u"Whoa. Are you really getting off on that?",
	u"Now THIS is action!",
	u"",
	u"",
	u"$VICTIM$ applauds $CAUSE$'s excessive violence. Does that seem good to you?",
	u"This isn't a video game, kid...",
	u"That was so wicked!",
	u"What are you apologizing for? That was awesome!",
	u"You are sick, $VICTIM$.",
	u"Killing them is enough. No need to make a show out of it.",
	u"Cross us, and this is what you get. Waste the rest of these guys.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_BRUTAL_BAD
	u"Dammit, $CAUSE$, your supposed to kill them, not evaporate them!",
	u"",
	u"",
	u"Is there a difference?",
	u"Oops. This thing is powerful!",
	u"",
	u"",
	u"$VICTIM$ is appalled by $CAUSE$'s excessive violence. What do you think?",
	u"Don't tell me you've never seen blood before...",
	u"That was a bit excessive...",
	u"Does that mean you aren't even remotely familiar with your gun?",
	u"On the plus side, I doubt this guy is going to complain.",
	u"Don't waste ammunition, $CAUSE$.",
	u"They put up a fight, we put them in a bag. End of story.",
	u"",
	u"",
	u"",

	// OPINIONEVENT_TEACHER
	u"Thanks for giving me a few pointers, $CAUSE$. I've learned a lot from you.",
	u"",
	u"",
	u"About that... you still have a lot to learn, $VICTIM$.",
	u"You're welcome!",
	u"",
	u"",
	u"$CAUSE$ is unimpressed by $VICTIM$'s progress. what do you think?",
	u"At some point you'll have to do on your own though.",
	u"Yeah, you better stick to $CAUSE$.",
	u"Nah, $VICTIM_GENDER$ is doing fine.",
	u"Yes, $VICTIM_GENDER$ still needs training.",
	u"This training is a good preparation, keep up the good work.",
	u"We need everybody at full capacity if we're going to win this campaign, so keep it up.",
	u"",
	u"",
	u"",
};


STR16	szDynamicDialogueText_DOST_VICTIM_TO_INTERJECTOR_DENY[] =
{
	u"What?!",
	u"No!",
	u"That is false!",
	u"That is not true!",

	u"Lies, lies, lies. Nothing but lies!",
	u"Liar!",
	u"Traitor!",
	u"You watch your mouth!",

	u"This is none of your business.",
	u"Who ever invited you?",
	u"Nobody asked for your opinion, $INTERJECTOR$.",
	u"You stay away from me.",

	u"Why are you all against me?",
	u"Why are you against me, $INTERJECTOR$?",
	u"I knew it! $VICTIM$ and $INTERJECTOR$ are in cahoots!",
	u"Not listening...!",

	u"I hate this psycho circus.",
	u"I hate this freak show.",
	u"Back off!",
	u"Lies, lies, lies...",

	u"No way!",
	u"So not true.",
	u"That is so not true.",
	u"I know what I saw.",

	u"I don't know what $INTERJECTOR_GENDER$ is talking off.",
	u"Don't listen to $INTERJECTOR_PRONOUN$!",
	u"Nope.",
	u"You are mistaken.",
};

STR16	szDynamicDialogueText_DOST_VICTIM_TO_INTERJECTOR_AGREE[] =
{
	u"I knew you'd back me, $INTERJECTOR$",
	u"I knew $INTERJECTOR$ would back me.",
	u"What $INTERJECTOR$ said.",
	u"What $INTERJECTOR_GENDER$ said.",

	u"Thanks, $INTERJECTOR$!",
	u"Once again I'm right!",
	u"See, $CAUSE$? I am right!",
	u"Once again $SPEAKER$ is right!",

	u"Aye.",
	u"Yup.",
	u"Yep",
	u"Yes.",

	u"Indeed.",
	u"True.",
	u"Ha!",
	u"See?",

	u"Exactly!",
};

STR16	szDynamicDialogueText_DOST_SIDEWITH_VICTIM[] =
{
	u"That's right!",
	u"Indeed!",
	u"Exactly that.",
	u"$CAUSE$ does that all the time.",

	u"$VICTIM$ is right!",
	u"I was gonna' point that out, too!",
	u"Glad to see I'm not the only one spooked by $CAUSE$.",
	u"Ha! So it WAS you, $CAUSE$.",

	u"You're not exactly a teamplayer, huh, $CAUSE$?",
	u"Now THIS is goin to be interesting...",
	u"You tell'em, $VICTIM$!",
	u"Agreeing with $VICTIM$ here...",

	u"Once again, $CAUSE$ is to blame.",
	u"I couldn't have said it better myself.",
	u"That is exactly what happened.",
	u"Agreed!",

	u"Yup.",
	u"True.",
	u"Bingo.",
};

STR16	szDynamicDialogueText_DOST_SIDEWITH_CAUSE[] =
{
	u"Now wait a minute...",
	u"Wait a sec, that's not what right...",
	u"What? No.",
	u"That is not what happened.",

	u"Hey, stop blaming $CAUSE$!",
	u"Oh shut up, $VICTIM$!",
	u"Nonono, you got that wrong.",
	u"Whoa. Why so stiff all of a sudden, $VICTIM$?",

	u"And I suppose you never did, $VICTIM$?",
	u"Hmmmm... no.",
	u"Great. Let's have an argument. It's not like we have other things to do...",
	u"You are mistaken!",

	u"You are wrong!",
	u"Me and $CAUSE$ would never do such a thing.",
	u"Nah, can't be.",
	u"I don't think so.",

	u"Why bring that up now?",
	u"Really, $VICTIM$? Is this necessary?",
};

STR16	szDynamicDialogueText_DOST_INTERJECTOR_DIALOGUESELECTION_SHORTTEXT[] =
{
	u"Keep silent",
	u"Support $VICTIM$",
	u"Support $CAUSE$",
	u"Appeal to reason",
	u"Shut them up",
};

STR16	szDynamicDialogueText_GenderText[] =
{
	u"he",
	u"she",
	u"him",
	u"her",
};

STR16	szDiseaseText[] =
{
	u" %s%d%% agility stat\n",
	u" %s%d%% dexterity stat\n",
	u" %s%d%% strength stat\n",
	u" %s%d%% wisdom stat\n",
	u" %s%d%% effective level\n",

	u" %s%d%% APs\n",
	u" %s%d maximum breath\n",
	u" %s%d%% strength to carry items\n",
	u" %s%2.2f life regeneration/hour\n",
	u" %s%d need for sleep\n",
	u" %s%d%% water consumption\n",
	u" %s%d%% food consumption\n",

	u"%s was diagnosed with %s!",
	u"%s is cured of %s!",

	u"Diagnosis",
	u"Treatment",
	u"Cancel",
};

STR16 szIMPGearWebSiteText[] =	// TODO.Translate
{
	// IMP Gear Entrance
	u"How should gear be selected?",
	u"Old method: Random gear according to your choices",
	u"New method: Free selection of gear",
	u"Old method",
	u"New method",

	// IMP Gear Entrance
	u"I.M.P. Equipment",
	u"Equipment cost: %d$",
};

STR16 szIMPGearDropDownText[] =
{
	u"Select LBE vest",
	u"Select LBE combat pack",
	u"Select LBE backpack",
	u"Select LBE holster",
	u"Select LBE holster",

	u"Select main gun",
	u"Select ammo",
	u"Select sidearm",
	u"Select additional ammo",
	u"Select melee weapon",

	u"Select helmet",
	u"Select vest",
	u"Select pants",
	u"Select face gear",
	u"Select face gear",

	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
	u"Select additional items",
};

STR16 szIMPGearDropDownNoneText[] =
{
	u"No LBE vest",
	u"No LBE combat pack",
	u"No LBE backpack",
	u"No LBE holster",
	u"No LBE holster",

	u"No gun",
	u"No ammo",
	u"No gun",
	u"No ammo",
	u"No weapon",

	u"No helmet",
	u"No vest",
	u"No pants",
	u"No face gear",
	u"No face gear",

	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
	u"No additional items",
};

// WANNE: Some Chinese specific strings that needs to be in unicode!
STR16 ChineseSpecString1 = u"％";			//defined in _ChineseText.cpp as this file is already unicode
STR16 ChineseSpecString2 = u"*%3d％";	//defined in _ChineseText.cpp as this file is already unicode
STR16 ChineseSpecString3 = u"%d％";		//defined in _ChineseText.cpp as this file is already unicode
STR16 ChineseSpecString4 = u"%s (%s) [%d％]\n%s %d\n%s %d\n%s %d (%d)\n%s (%d) %s\n%s %1.1f %s";
STR16 ChineseSpecString5 = u"%s [%d％]\n%s %d\n%s %d\n%s %1.1f %s";
STR16 ChineseSpecString6 = u"%s [%d％]\n%s %d％ (%d/%d)\n%s %d％\n%s %1.1f %s";
STR16 ChineseSpecString7 = u"%s [%d％]\n%s %1.1f %s";
STR16 ChineseSpecString8 = u"%s (%s) [%d％(%d％)]\n%s %d\n%s %d\n%s %d (%d)\n%s (%d) %s\n%s %1.1f %s\n%s %.2f%%";	// added by Flugente
STR16 ChineseSpecString9 = u"%s [%d％(%d％)]\n%s %d\n%s %d\n%s %1.1f %s";								// added by Flugente
STR16 ChineseSpecString10 = u"%s [%d％(%d％)]\n%s %d％ (%d/%d)\n%s %d％\n%s %1.1f %s";						// added by Flugente
STR16 ChineseSpecString11 = u"%s (%s) [%d％(%d％)]\n%s %d\n%s %d\n%s %d (%d)\n%s (%d) %s\n%s %1.1f %s";	// added by Flugente
STR16 ChineseSpecString12 = u"%s (%s) [%d％]\n%s %d\n%s %d\n%s %d (%d)\n%s (%d) %s\n%s %1.1f %s\n%s %.2f%%";	// added by Flugente

#endif //CHINESE