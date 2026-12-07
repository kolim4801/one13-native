// Modified 2026-10-30 by the JA2 Native Port contributors: wide string literals as char16_t (u""), include paths in on-disk case; see git log.
#include "ExportStrings.h"
#include "LocalizedStrings.h"
#include "Map Screen Interface.h"
#include "personnel.h"
#include "soldier profile type.h"
#include "Interface.h"
#include "Keys.h"
#include "Merc Contract.h"
#include "Campaign Types.h"
#include "finances.h"
#include "laptop.h"

#include <vfs/Core/vfs_string.h>
#include <vfs/Tools/vfs_tools.h>
#include <vfs/Tools/vfs_parser_tools.h>
#include <vfs/Tools/vfs_property_container.h>

namespace Loc
{
	bool Translate(vfs::String::char_t* str, int len, Language lang);

	void ExportMercBio();
	void ExportAIMHistory();
	void ExportAIMPolicy();
	void ExportAlumniName();
	void ExportDialogues();
	void ExportNPCDialogues();
};

//////////////////////////////////////////////////////////

//#define GERMAN
#include "Text.h"
namespace Loc
{
#ifdef CHINESE
#	include "_ChineseText.cpp"
	static Loc::Language gs_Lang = Loc::Chinese;
#endif
#ifdef DUTCH
#	include "_DutchText.cpp"
	static Loc::Language gs_Lang = Loc::Dutch;
#endif
#ifdef ENGLISH
#	include "_EnglishText.cpp"
	static Loc::Language gs_Lang = Loc::English;
#endif
#ifdef FRENCH
#	include "_FrenchText.cpp"
	static Loc::Language gs_Lang = Loc::French;
#endif
#ifdef GERMAN
#	include "_GermanText.cpp"
	static Loc::Language gs_Lang = Loc::German;
#endif
#ifdef ITALIAN
#	include "_ItalianText.cpp"
	static Loc::Language gs_Lang = Loc::Italian;
#endif
#ifdef POLISH
#	include "_PolishText.cpp"
	static Loc::Language gs_Lang = Loc::Polish;
#endif
#ifdef RUSSIAN
#	include "_RussianText.cpp"
	static Loc::Language gs_Lang = Loc::Russian;
#endif
}

#include "Assignments.h"
#include "history.h"

template<typename T>
void ExportSection(vfs::PropertyContainer& props, const vfs::String::char_t* section_name, T* strings, int min, int max)
{
	for(int i = min; i < max; ++i)
	{
		vfs::String str(strings[i]);
		//Loc::Translate(&str.r_wcs()[0],str.length(), gs_Lang);
		if(!str.empty())
		{
			props.setStringProperty(section_name, vfs::toString<wchar_t>(i), str);
		}
	}
}

template<>
void ExportSection<wchar_t>(vfs::PropertyContainer& props, const vfs::String::char_t* section_name, wchar_t* strings, int min, int max)
{
	ExportSection(props,section_name, &strings, min, max);
}


bool Loc::ExportStrings()
{
	vfs::PropertyContainer::TagMap tmap;
	//tmap.Container(L"LocalizedStrings");
	//tmap.Section(L"Topic");
	//tmap.SectionID(L"name");
	//tmap.Key(L"msg");
	//tmap.KeyID(L"index");

	vfs::PropertyContainer props;

	//not_required ExportSection(props, L"Ja2Credits", Loc::pCreditsJA2113, 0, 7);
	ExportSection(props, u"WeaponType",					Loc::WeaponType,					0,	MAXITEMS);
	ExportSection(props, u"TeamTurn",					Loc::TeamTurnString,				0,	10);
	ExportSection(props, u"Message",					Loc::Message,						0,	TEXT_NUM_STR_MESSAGE);
	ExportSection(props, u"TownNames",					Loc::pTownNames,					0,	MAX_TOWNS);
	ExportSection(props, u"Time",						Loc::sTimeStrings,					0,	6);
	ExportSection(props, u"Assignment",					Loc::pAssignmentStrings,			0,	NUM_ASSIGNMENTS);
	ExportSection(props, u"PersonnelAssignment",		Loc::pPersonnelAssignmentStrings,	0,	NUM_ASSIGNMENTS);
	ExportSection(props, u"LongAssignment",				Loc::pLongAssignmentStrings,		0,	NUM_ASSIGNMENTS);
	ExportSection(props, u"Militia",					Loc::pMilitiaString,				0,	3);

	ExportSection(props, u"MilitiaButton",				Loc::pMilitiaButtonString,			0,	2);
	ExportSection(props, u"Condition",					Loc::pConditionStrings,				0,	9);
	ExportSection(props, u"EpcMenu",					Loc::pEpcMenuStrings,				0,	MAX_EPC_MENU_STRING_COUNT);
	ExportSection(props, u"Contract",					Loc::pContractStrings,				0,	MAX_CONTRACT_MENU_STRING_COUNT);
	ExportSection(props, u"POW",						Loc::pPOWStrings,					0,	2);
	ExportSection(props, u"InvPanelTitle",				Loc::pInvPanelTitleStrings,			0,	5);
	ExportSection(props, u"LongAttribute",				Loc::pLongAttributeStrings,			0,	10);
	ExportSection(props, u"ShortAttribute",				Loc::pShortAttributeStrings,		0,	10);
	ExportSection(props, u"UpperLeftMapScreen",			Loc::pUpperLeftMapScreenStrings,	0,	6);
	ExportSection(props, u"Training",					Loc::pTrainingStrings,				0,	4);

	ExportSection(props, u"GuardMenu",					Loc::pGuardMenuStrings,				0,	10);
	ExportSection(props, u"OtherGuardMenu",				Loc::pOtherGuardMenuStrings,		0,	10);
	ExportSection(props, u"AssignMenu",					Loc::pAssignMenuStrings,			0,	MAX_ASSIGN_STRING_COUNT);
	ExportSection(props, u"MilitiaControlMenu",			Loc::pMilitiaControlMenuStrings,	0,	MAX_MILCON_STRING_COUNT);
	ExportSection(props, u"RemoveMerc",					Loc::pRemoveMercStrings,			0,	MAX_REMOVE_MERC_COUNT);
	ExportSection(props, u"AttributeMenu",				Loc::pAttributeMenuStrings,			0,	MAX_ATTRIBUTE_STRING_COUNT);
	ExportSection(props, u"TrainingMenu",				Loc::pTrainingMenuStrings,			0,	MAX_TRAIN_STRING_COUNT);
	ExportSection(props, u"SquadMenu",					Loc::pSquadMenuStrings,				0,	MAX_SQUAD_MENU_STRING_COUNT);

	ExportSection(props, u"SnitchMenu",					Loc::pSnitchMenuStrings,			0,	MAX_SNITCH_MENU_STRING_COUNT);
	ExportSection(props, u"SnitchMenuDesc",				Loc::pSnitchMenuDescStrings,		0,	MAX_SNITCH_MENU_STRING_COUNT-1);
	ExportSection(props, u"SnitchToggleMenu",			Loc::pSnitchToggleMenuStrings,		0,	MAX_SNITCH_TOGGLE_MENU_STRING_COUNT);
	ExportSection(props, u"SnitchToggleMenuDesc",		Loc::pSnitchToggleMenuDescStrings,	0,	MAX_SNITCH_TOGGLE_MENU_STRING_COUNT-1);
	ExportSection(props, u"SnitchSectorMenu",			Loc::pSnitchSectorMenuStrings,		0,	MAX_SNITCH_SECTOR_MENU_STRING_COUNT);
	ExportSection(props, u"SnitchSectorMenuDesc",		Loc::pSnitchSectorMenuDescStrings,	0,	MAX_SNITCH_SECTOR_MENU_STRING_COUNT-1);
	ExportSection(props, u"PrisonerMenu",				Loc::pPrisonerMenuStrings,			0,  MAX_PRISONER_MENU_STRING_COUNT );
	ExportSection(props, u"PrisonerMenuDesc",			Loc::pPrisonerMenuDescStrings,		0,  MAX_PRISONER_MENU_STRING_COUNT - 1 );
	ExportSection(props, u"SnitchPrisonExposed",		Loc::pSnitchPrisonExposedStrings,	0,	NUM_SNITCH_PRISON_EXPOSED);
	ExportSection(props, u"SnitchGatheringRumoursResult",	Loc::pSnitchGatheringRumoursResultStrings,	0,	NUM_SNITCH_GATHERING_RUMOURS_RESULT);

	ExportSection(props, u"PersonnelTitle",				Loc::pPersonnelTitle,				0,	1);
	ExportSection(props, u"PersonnelScreen",			Loc::pPersonnelScreenStrings,		0,	TEXT_NUM_PRSNL);

	ExportSection(props, u"MercSkill",					Loc::gzMercSkillText,				0,	NUM_SKILLTRAITS_OT);
	ExportSection(props, u"TacticalPopupButton",		Loc::pTacticalPopupButtonStrings,	0,	NUM_ICONS);
	ExportSection(props, u"DoorTrap",					Loc::pDoorTrapStrings,				0,	NUM_DOOR_TRAPS);
	ExportSection(props, u"ContractExtend",				Loc::pContractExtendStrings,		0,	NUM_CONTRACT_EXTEND);
	ExportSection(props, u"MapScreenMouseRegionHelp",	Loc::pMapScreenMouseRegionHelpText,	0,	6);
	ExportSection(props, u"NoiseVol",					Loc::pNoiseVolStr,					0,	4);
	ExportSection(props, u"NoiseType",					Loc::pNoiseTypeStr,					0,	12);
	ExportSection(props, u"Direction",					Loc::pDirectionStr,					0,	8);
	ExportSection(props, u"LandType",					Loc::pLandTypeStrings,				0,	NUM_TRAVTERRAIN_TYPES);
	ExportSection(props, u"Strategic",					Loc::gpStrategicString,				0,	TEXT_NUM_STRATEGIC_TEXT);

	ExportSection(props, u"GameClock",					Loc::gpGameClockString,				0,	TEXT_NUM_GAMECLOCK);
	ExportSection(props, u"KeyDescription",				Loc::sKeyDescriptionStrings,		0,	2);
	ExportSection(props, u"WeaponStatsDesc",			Loc::gWeaponStatsDesc,				0,	17);	
	ExportSection(props, u"WeaponStatsFasthelpTactical",Loc::gzWeaponStatsFasthelpTactical, 0,	29);
	ExportSection(props, u"MiscItemStatsFasthelp",		Loc::gzMiscItemStatsFasthelp,		0,	34);
	ExportSection(props, u"MoneyStatsDesc",				Loc::gMoneyStatsDesc,				0,	TEXT_NUM_MONEY_DESC);

	ExportSection(props, u"Health",						Loc::zHealthStr,					0,	7);
	ExportSection(props, u"MoneyAmounts",				Loc::gzMoneyAmounts,				0,	6);
	ExportSection(props, u"ProsLabel",					Loc::gzProsLabel,					0,	1);
	ExportSection(props, u"ConsLabel",					Loc::gzConsLabel,					0,	1);
	ExportSection(props, u"TalkMenu",					Loc::zTalkMenuStrings,				0,	6);
	ExportSection(props, u"Dealer",						Loc::zDealerStrings,				0,	4);
	ExportSection(props, u"DialogActions",				Loc::zDialogActions,				0,	1);
	ExportSection(props, u"Vehicle",					Loc::pVehicleStrings,				0,	6);
	ExportSection(props, u"ShortVehicle",				Loc::pShortVehicleStrings,			0,	6);
	ExportSection(props, u"VehicleName",				Loc::zVehicleName,					0,	6);
	ExportSection(props, u"VehicleSeatsStrings",		Loc::pVehicleSeatsStrings,			0,	2);

	ExportSection(props, u"Tactical",					Loc::TacticalStr,					0,	TEXT_NUM_TACTICAL_STR);
	ExportSection(props, u"ExitingSectorHelp",			Loc::pExitingSectorHelpText,		0,	TEXT_NUM_EXIT_GUI);
	ExportSection(props, u"Repair",						Loc::pRepairStrings,				0,	4);
	ExportSection(props, u"PreStatBuild",				Loc::sPreStatBuildString,			0,	6);
	ExportSection(props, u"StatGain",					Loc::sStatGainStrings,				0,	11);
	ExportSection(props, u"HelicopterEta",				Loc::pHelicopterEtaStrings,			0,	TEXT_NUM_STR_HELI_ETA);
	ExportSection(props, u"HelicopterRepair",			Loc::pHelicopterRepairRefuelStrings,		0,	TEXT_NUM_STR_HELI_REPAIRS);
	ExportSection(props, u"MapLevel",					Loc::sMapLevelString,				0,	1);
	ExportSection(props, u"Loyal",						Loc::gsLoyalString,					0,	1);
	ExportSection(props, u"Underground",				Loc::gsUndergroundString,			0,	1);
	ExportSection(props, u"TimeStings",					Loc::gsTimeStrings,					0,	1);

	ExportSection(props, u"Facilities",					Loc::sFacilitiesStrings,			0,	7);
	ExportSection(props, u"MapPopUpInventory",			Loc::pMapPopUpInventoryText,		0,	2);
	ExportSection(props, u"TownInfo",					Loc::pwTownInfoStrings,				0,	12);
	ExportSection(props, u"Mine",						Loc::pwMineStrings,					0,	14);
	ExportSection(props, u"MiscSector",					Loc::pwMiscSectorStrings,			0,	7);
	ExportSection(props, u"MapInventoryError",			Loc::pMapInventoryErrorString,		0,	7);
	ExportSection(props, u"MapInventory",				Loc::pMapInventoryStrings,			0,	2);
	ExportSection(props, u"MapScreenFastHelp",			Loc::pMapScreenFastHelpTextList,	0,	10);
	ExportSection(props, u"MovementMenu",				Loc::pMovementMenuStrings,			0,	4);
	ExportSection(props, u"UpdateMerc",					Loc::pUpdateMercStrings,			0,	6);

	ExportSection(props, u"MapScreenBorderButtonHelp",	Loc::pMapScreenBorderButtonHelpText,0,	6);
	ExportSection(props, u"MapScreenBottomFastHelp",	Loc::pMapScreenBottomFastHelp,		0,	8);
	ExportSection(props, u"MapScreenBottom",			Loc::pMapScreenBottomText,			0,	1);
	ExportSection(props, u"MercDead",					Loc::pMercDeadString,				0,	1);
	ExportSection(props, u"Day",						Loc::pDayStrings,					0,	1);
	ExportSection(props, u"SenderName",					Loc::pSenderNameList,				0,	51);
	ExportSection(props, u"Traverse",					Loc::pTraverseStrings,				0,	2);
	ExportSection(props, u"NewMail",					Loc::pNewMailStrings,				0,	1);
	ExportSection(props, u"DeleteMail",					Loc::pDeleteMailStrings,			0,	2);
	ExportSection(props, u"EmailHeader",				Loc::pEmailHeaders,					0,	3);

	ExportSection(props, u"EmailTitle",					Loc::pEmailTitleText,				0,	1);
	ExportSection(props, u"FinanceTitle",				Loc::pFinanceTitle,					0,	1);
	ExportSection(props, u"FinanceSummary",				Loc::pFinanceSummary,				0,	12);
	ExportSection(props, u"FinanceHeader",				Loc::pFinanceHeaders,				0,	7);
	ExportSection(props, u"Transaction",				Loc::pTransactionText,				0,	TEXT_NUM_FINCANCES);
	ExportSection(props, u"TransactionAlternate",		Loc::pTransactionAlternateText,		0,	4);
	ExportSection(props, u"Skyrider",					Loc::pSkyriderText,					0,	7);
	ExportSection(props, u"Moral",						Loc::pMoralStrings,					0,	6);
	ExportSection(props, u"LeftEquipment",				Loc::pLeftEquipmentString,			0,	2);
	ExportSection(props, u"MapScreenStatus",			Loc::pMapScreenStatusStrings,		0,	5);

	ExportSection(props, u"MapScreenPrevNextCharButtonHelp",	Loc::pMapScreenPrevNextCharButtonHelpText,	0,	2);
	ExportSection(props, u"Eta",								Loc::pEtaString,							0,	1);
	ExportSection(props, u"TrashItem",							Loc::pTrashItemText,						0,	2);
	ExportSection(props, u"MapError",							Loc::pMapErrorString,						0,	50);
	ExportSection(props, u"MapPlot",							Loc::pMapPlotStrings,						0,	5);
	ExportSection(props, u"Bullseye",							Loc::pBullseyeStrings,						0,	5);
	ExportSection(props, u"MiscMapScreenMouseRegionHelp",		Loc::pMiscMapScreenMouseRegionHelpText,		0,	3);
	ExportSection(props, u"MercHeLeave",						Loc::pMercHeLeaveString,					0,	5);
	ExportSection(props, u"MercSheLeave",						Loc::pMercSheLeaveString,					0,	5);
	ExportSection(props, u"MercContractOver",					Loc::pMercContractOverStrings,				0,	5);

	ExportSection(props, u"ImpPopUp",					Loc::pImpPopUpStrings,				0,	12);
	ExportSection(props, u"ImpButton",					Loc::pImpButtonText,				0,	26);
	ExportSection(props, u"ExtraIMP",					Loc::pExtraIMPStrings,				0,	4);
	ExportSection(props, u"FilesTitle",					Loc::pFilesTitle,					0,	1);
	ExportSection(props, u"FilesSender",				Loc::pFilesSenderList,				0,	7);
	ExportSection(props, u"HistoryTitle",				Loc::pHistoryTitle,					0,	1);
	ExportSection(props, u"HistoryHeader",				Loc::pHistoryHeaders,				0,	5);
	//ExportSection(props, L"History",					Loc::pHistoryStrings,				0,	TEXT_NUM_HISTORY);
	ExportSection(props, u"HistoryLocation",			Loc::pHistoryLocations,				0,	1);
	ExportSection(props, u"LaptopIcon",					Loc::pLaptopIcons,					0,	8);

	ExportSection(props, u"BookMark",					Loc::pBookMarkStrings,				0,	TEXT_NUM_LAPTOP_BOOKMARKS);
	ExportSection(props, u"BookmarkTitle",				Loc::pBookmarkTitle,				0,	2);
	ExportSection(props, u"Download",					Loc::pDownloadString,				0,	2);
	ExportSection(props, u"AtmSideButton",				Loc::gsAtmSideButtonText,			0,	5);
	ExportSection(props, u"AtmStartButton",				Loc::gsAtmStartButtonText,			0,	4);
	ExportSection(props, u"ATM",						Loc::sATMText,						0,	6);
	ExportSection(props, u"Error",						Loc::pErrorStrings,					0,	5);
	ExportSection(props, u"Personnel",					Loc::pPersonnelString,				0,	1);
	ExportSection(props, u"WebTitle",					Loc::pWebTitle,						0,	1);
	ExportSection(props, u"WebPagesTitle",				Loc::pWebPagesTitles,				0,	36);

	ExportSection(props, u"ShowBookmark",				Loc::pShowBookmarkString,				0,	2);
	ExportSection(props, u"LaptopTitle",				Loc::pLaptopTitles,						0,	5);
	ExportSection(props, u"PersonnelDepartedState",		Loc::pPersonnelDepartedStateStrings,	0,	TEXT_NUM_DEPARTED);
	ExportSection(props, u"PersonelTeam",				Loc::pPersonelTeamStrings,				0,	8);
	ExportSection(props, u"PersonnelCurrentTeamStats",	Loc::pPersonnelCurrentTeamStatsStrings, 0,	3);
	ExportSection(props, u"PersonnelTeamStats",			Loc::pPersonnelTeamStatsStrings,		0,	11);
	ExportSection(props, u"MapVertIndex",				Loc::pMapVertIndex,						0,	17);
	ExportSection(props, u"MapHortIndex",				Loc::pMapHortIndex,						0,	17);
	ExportSection(props, u"MapDepthIndex",				Loc::pMapDepthIndex,					0,	4);
	ExportSection(props, u"ContractButton",				Loc::pContractButtonString,				0,	1);

	ExportSection(props, u"UpdatePanelButton",			Loc::pUpdatePanelButtons,			0,	2);
	ExportSection(props, u"LargeTactical",				Loc::LargeTacticalStr,				0,	TEXT_NUM_LARGESTR);
	ExportSection(props, u"InsContract",				Loc::InsContractText,				0,	TEXT_NUM_INS_CONTRACT);
	ExportSection(props, u"InsInfo",					Loc::InsInfoText,					0,	TEXT_NUM_INS_INFO);
	ExportSection(props, u"MercAccount",				Loc::MercAccountText,				0,	TEXT_NUM_MERC_ACCOUNT);
	ExportSection(props, u"MercAccountPage",			Loc::MercAccountPageText,			0,	2);
	ExportSection(props, u"MercInfo",					Loc::MercInfo,						0,	TEXT_NUM_MERC_FILES);
	ExportSection(props, u"MercNoAccount",				Loc::MercNoAccountText,				0,	TEXT_NUM_MERC_NO_ACC);
	ExportSection(props, u"MercHomePage",				Loc::MercHomePageText,				0,	TEXT_NUM_MERC);
	ExportSection(props, u"Funeral",					Loc::sFuneralString,				0,	TEXT_NUM_FUNERAL);

	ExportSection(props, u"Florist",					Loc::sFloristText,					0,	TEXT_NUM_FLORIST);
	ExportSection(props, u"OrderForm",					Loc::sOrderFormText,				0,	TEXT_NUM_FLORIST_ORDER);
	ExportSection(props, u"FloristGallery",				Loc::sFloristGalleryText,			0,	TEXT_NUM_FLORIST_GALLERY);
	ExportSection(props, u"FloristCards",				Loc::sFloristCards,					0,	TEXT_NUM_FLORIST_CARDS);
	ExportSection(props, u"BobbyROrderForm",			Loc::BobbyROrderFormText,			0,	TEXT_NUM_BOBBYR_MAILORDER);
	ExportSection(props, u"BobbyRFilter",				Loc::BobbyRFilter,					0,	TEXT_NUM_BOBBYR_FILTER);
	ExportSection(props, u"BobbyR",						Loc::BobbyRText,					0,	TEXT_NUM_BOBBYR_GUNS);
	ExportSection(props, u"BobbyRaysFront",				Loc::BobbyRaysFrontText,			0,	TEXT_NUM_BOBBYR);
	ExportSection(props, u"AimSort", Loc::AimSortText, 0, TEXT_NUM_AIM_SORT);
	ExportSection(props, u"AimPolicy", Loc::AimPolicyText, 0, TEXT_NUM_AIM_POLICIES);

	ExportSection(props, u"AimMember",					Loc::AimMemberText,					0,	4);
	ExportSection(props, u"CharacterInfo",				Loc::CharacterInfo,					0,	TEXT_NUM_AIM_MEMBER_CHARINFO);
	ExportSection(props, u"VideoConfercing",			Loc::VideoConfercingText,			0,	TEXT_NUM_AIM_MEMBER_VCONF);
	ExportSection(props, u"AimPopUp",					Loc::AimPopUpText,					0,	TEXT_NUM_AIM_MEMBER_POPUP);
	ExportSection(props, u"AimLink",					Loc::AimLinkText,					0,	TEXM_NUM_AIM_LINK);
	ExportSection(props, u"AimHistory",					Loc::AimHistoryText,				0,	TEXT_NUM_AIM_HISTORY);
	ExportSection(props, u"AimFi",						Loc::AimFiText,						0,	TEXT_NUM_AIM_FI);
	ExportSection(props, u"AimAlumni",					Loc::AimAlumniText,					0,	TEXT_NUM_AIM_ALUMNI);
	ExportSection(props, u"AimScreen",					Loc::AimScreenText,					0,	TEXT_NUM_AIM_SCREEN);
	ExportSection(props, u"AimBottomMenu",				Loc::AimBottomMenuText,				0,	TEXT_NUM_AIM_MENU);

	ExportSection(props, u"SKI",						Loc::SKI_Text,						0, TEXT_NUM_SKI_TEXT);
	ExportSection(props, u"SkiAtm",						Loc::SkiAtmText,					0, NUM_SKI_ATM_BUTTONS);
	ExportSection(props, u"SkiAtmText",					Loc::gzSkiAtmText,					0, TEXT_NUM_SKI_ATM_MODE_TEXT);
	ExportSection(props, u"SkiMessageBox",				Loc::SkiMessageBoxText,				0, TEXT_NUM_SKI_MBOX_TEXT);
	ExportSection(props, u"Options",					Loc::zOptionsText,					0, TEXT_NUM_OPT_TEXT);
	ExportSection(props, u"SaveLoad",					Loc::zSaveLoadText,					0, TEXT_NUM_SLG_TEXT);
	ExportSection(props, u"MarksMapScreen",				Loc::zMarksMapScreenText,			0, 25);
	ExportSection(props, u"LandMarkInSector",			Loc::pLandMarkInSectorString,		0, 1);
	ExportSection(props, u"MilitiaConfirm",				Loc::pMilitiaConfirmStrings,		0, 11);
	ExportSection(props, u"MoneyWithdrawMessage",		Loc::gzMoneyWithdrawMessageText,	0, TEXT_NUM_MONEY_WITHDRAW);

	ExportSection(props, u"Copyright",					Loc::gzCopyrightText,				0,	1);
	ExportSection(props, u"OptionsToggle",				Loc::zOptionsToggleText,			0,	49);
	ExportSection(props, u"OptionsScreenHelp",			Loc::zOptionsScreenHelpText,		0,	49);
	ExportSection(props, u"GIOScreen",					Loc::gzGIOScreenText,				0,	TEXT_NUM_GIO_TEXT);
	ExportSection(props, u"MPJScreen",					Loc::gzMPJScreenText,				0,	TEXT_NUM_MPJ_TEXT);
	ExportSection(props, u"MPJHelpText",				Loc::gzMPJHelpText,					0,	10);
	ExportSection(props, u"MPHScreen",					Loc::gzMPHScreenText,				0,	TEXT_NUM_MPH_TEXT);	
	ExportSection(props, u"DeliveryLocation",			Loc::pDeliveryLocationStrings,		0,	17);
	ExportSection(props, u"SkillAtZeroWarning",			Loc::pSkillAtZeroWarning,			0,	1);
	ExportSection(props, u"IMPBeginScreen",				Loc::pIMPBeginScreenStrings,		0,	1);
	ExportSection(props, u"IMPFinishButton",			Loc::pIMPFinishButtonText,			0,	1);

	ExportSection(props, u"IMPFinish",					Loc::pIMPFinishStrings,				0,	1);
	ExportSection(props, u"IMPVoices",					Loc::pIMPVoicesStrings,				0,	1);
	ExportSection(props, u"DepartedMercPortrait",		Loc::pDepartedMercPortraitStrings,	0,	3);
	ExportSection(props, u"PersTitle",					Loc::pPersTitleText,				0,	1);
	ExportSection(props, u"PausedGame",					Loc::pPausedGameText,				0,	3);
	ExportSection(props, u"MessageStrings",				Loc::pMessageStrings,				0,	TEXT_NUM_MSG);
	ExportSection(props, u"ItemPickupHelpPopup",		Loc::ItemPickupHelpPopup,			0,	5);
	ExportSection(props, u"DoctorWarning",				Loc::pDoctorWarningString,			0,	2);
	ExportSection(props, u"MilitiaButtonsHelp",			Loc::pMilitiaButtonsHelpText,		0,	4);
	ExportSection(props, u"MapScreenJustStartedHelp",	Loc::pMapScreenJustStartedHelpText,	0,	2);

	ExportSection(props, u"AntiHacker",					Loc::pAntiHackerString,				0,	TEXT_NUM_ANTIHACKERSTR);
	ExportSection(props, u"LaptopHelp",					Loc::gzLaptopHelpText,				0,	TEXT_NUM_LAPTOP_BN_BOOKMARK_TEXT);
	ExportSection(props, u"HelpScreen",					Loc::gzHelpScreenText,				0,	TEXT_NUM_HLP);
	ExportSection(props, u"NonPersistantPBI",			Loc::gzNonPersistantPBIText,		0,	10);
	ExportSection(props, u"MiscString",					Loc::gzMiscString,					0,	5);
	ExportSection(props, u"IntroScreen",				Loc::gzIntroScreen,					0,	1);
	ExportSection(props, u"NewNoise",					Loc::pNewNoiseStr,					0,	11/*MAX_NOISES*/);
	ExportSection(props, u"MapScreenSortButtonHelp",	Loc::wMapScreenSortButtonHelpText,	0,	6);
	ExportSection(props, u"BrokenLink",					Loc::BrokenLinkText,				0,	TEXT_NUM_BROKEN_LINK);
	ExportSection(props, u"BobbyRShipment",				Loc::gzBobbyRShipmentText,			0,	TEXT_NUM_BOBBYR_SHIPMENT);

	ExportSection(props, u"CreditNames",				Loc::gzCreditNames,					0,	15);
	ExportSection(props, u"CreditNameTitle",			Loc::gzCreditNameTitle,				0,	15);
	ExportSection(props, u"CreditNameFunny",			Loc::gzCreditNameFunny,				0,	15);
	ExportSection(props, u"RepairsDone",				Loc::sRepairsDoneString,			0,	7);
	ExportSection(props, u"GioDifConfirm",				Loc::zGioDifConfirmText,			0,	TEXT_NUM_GIO_CFS);
	ExportSection(props, u"LateLocalized",				Loc::gzLateLocalizedString,			0,	64);
	ExportSection(props, u"CWStrings",					Loc::gzCWStrings,					0,	1);
	ExportSection(props, u"TooltipStrings",				Loc::gzTooltipStrings,				0,	TEXT_NUM_STR_TT);
	ExportSection(props, u"New113Message",				Loc::New113Message,					0,	TEXT_NUM_MSG113);

	ExportSection(props, u"New113HAMMessage",			Loc::New113HAMMessage,				0,	25);
	ExportSection(props, u"New113MERCMercMail",			Loc::New113MERCMercMailTexts,		0,	4);
	ExportSection(props, u"New113AIMMercMail",			Loc::New113AIMMercMailTexts,		0,	16);
	ExportSection(props, u"MissingIMPSkills",			Loc::MissingIMPSkillsDescriptions,	0,	2);
	ExportSection(props, u"NewInvMessage",				Loc::NewInvMessage,					0,	TEXT_NUM_NIV);
	ExportSection(props, u"MPServerMessage",			Loc::MPServerMessage,				0,	13);
	ExportSection(props, u"MPClientMessage",			Loc::MPClientMessage,				0,	69);	
	ExportSection(props, u"MPEdges",					Loc::gszMPEdgesText,				0,	5);
	ExportSection(props, u"MPTeamName",					Loc::gszMPTeamNames,				0,	5);
	ExportSection(props, u"MPMapscreen",				Loc::gszMPMapscreenText,			0,	9);

	ExportSection(props, u"MPSScreen",					Loc::gzMPSScreenText,				0,	TEXT_NUM_MPS_TEXT);
	ExportSection(props, u"MPCScreen",					Loc::gzMPCScreenText,				0,	TEXT_NUM_MPC_TEXT);
	ExportSection(props, u"MPChatToggle",				Loc::gzMPChatToggleText,			0,	2);
	ExportSection(props, u"MPChatbox",					Loc::gzMPChatboxText,				0,	2);

	props.writeToXMLFile(u"Localization/GameStrings.xml",tmap);
	props.writeToIniFile(u"Localization/GameStrings.ini",true);

	Loc::ExportMercBio();
	Loc::ExportAIMHistory();
	Loc::ExportAIMPolicy();
	Loc::ExportAlumniName();
	Loc::ExportDialogues();
	Loc::ExportNPCDialogues();

	return true;
}

#include <vfs/Core/vfs_file_raii.h>
#include "Encrypted File.h"

namespace Loc
{
	wchar_t ToPolish(wchar_t siChar)
	{
		switch( siChar )
		{
			case 165:          siChar = 260;          break;
			case 198:          siChar = 262;          break;
			case 202:          siChar = 280;          break;
			case 163:          siChar = 321;          break;
			case 209:          siChar = 323;          break;
			case 211:          siChar = 211;          break;

			case 140:          siChar = 346;          break;
			case 175:          siChar = 379;          break;
			case 143:          siChar = 377;          break;
			case 185:          siChar = 261;          break;
			case 230:          siChar = 263;          break;
			case 234:          siChar = 281;          break;

			case 179:          siChar = 322;          break;
			case 241:          siChar = 324;          break;
			case 243:          siChar = 243;          break;
			case 156:          siChar = 347;          break;
			case 191:          siChar = 380;          break;
			case 159:          siChar = 378;          break;
		}
		return siChar;
	}

	wchar_t ToRussian(wchar_t siChar)
	{
		switch( siChar )
		{
			//capital letters
			case 168:          siChar = 1025;  break;	//U+0401		   d0 81     CYRILLIC CAPITAL LETTER IO
			case 192:          siChar = 1040;  break; //U+0410     A     d0 90     CYRILLIC CAPITAL LETTER A
			case 193:          siChar = 1041;  break;
			case 194:          siChar = 1042;  break;
			case 195:          siChar = 1043;  break;
			case 196:          siChar = 1044;  break;
			case 197:          siChar = 1045;  break;
			case 198:          siChar = 1046;  break;
			case 199:          siChar = 1047;  break;
			case 200:          siChar = 1048;  break;
			case 201:          siChar = 1049;  break;
			case 202:          siChar = 1050;  break;
			case 203:          siChar = 1051;  break;
			case 204:          siChar = 1052;  break;
			case 205:          siChar = 1053;  break;
			case 206:          siChar = 1054;  break;
			case 207:          siChar = 1055;  break;
			case 208:          siChar = 1056;  break;
			case 209:          siChar = 1057;  break;
			case 210:          siChar = 1058;  break;
			case 211:          siChar = 1059;  break;
			case 212:          siChar = 1060;  break;
			case 213:          siChar = 1061;  break;
			case 214:          siChar = 1062;  break;
			case 215:          siChar = 1063;  break;
			case 216:          siChar = 1064;  break;
			case 217:          siChar = 1065;  break;
			case 218:          siChar = 1066;  break;
			case 219:          siChar = 1067;  break;
			case 220:          siChar = 1068;  break;
			case 221:          siChar = 1069;  break;
			case 222:          siChar = 1070;  break;
			case 223:          siChar = 1071;  break; //U+042F           d0 af     CYRILLIC CAPITAL LETTER YA

			//small letters
			case 185:          siChar = 8470;  break;		// ¹
			case 178:          siChar = 1030;  break;		// ²
			case 161:          siChar = 1038;  break;		// ¡
			case 179:          siChar = 1110;  break;		// ³
			case 162:          siChar = 1118;  break;		// ¢
			case 165:          siChar = 1168;  break;		// ¥
			case 170:          siChar = 1028;  break;		// ª
			case 175:          siChar = 1031;  break;		// ¯
			case 180:          siChar = 1169;  break;		// ´
			case 186:          siChar = 1108;  break;		// º
			case 191:          siChar = 1111;  break;		// ¿

			case 184:          siChar = 1105;  break; //U+0451           d1 91     CYRILLIC SMALL LETTER IO
			case 224:          siChar = 1072;  break; //U+0430     a     d0 b0     CYRILLIC SMALL LETTER A
			case 225:          siChar = 1073;  break;
			case 226:          siChar = 1074;  break;
			case 227:          siChar = 1075;  break;
			case 228:          siChar = 1076;  break;
			case 229:          siChar = 1077;  break;
			case 230:          siChar = 1078;  break;
			case 231:          siChar = 1079;  break;
			case 232:          siChar = 1080;  break;
			case 233:          siChar = 1081;  break;
			case 234:          siChar = 1082;  break;
			case 235:          siChar = 1083;  break;
			case 236:          siChar = 1084;  break;
			case 237:          siChar = 1085;  break;
			case 238:          siChar = 1086;  break;
			case 239:          siChar = 1087;  break; //U+043F           d0 bf     CYRILLIC SMALL LETTER PE
			case 240:          siChar = 1088;  break; //U+0440     p     d1 80     CYRILLIC SMALL LETTER ER
			case 241:          siChar = 1089;  break;
			case 242:          siChar = 1090;  break;
			case 243:          siChar = 1091;  break;
			case 244:          siChar = 1092;  break;
			case 245:          siChar = 1093;  break;
			case 246:          siChar = 1094;  break;
			case 247:          siChar = 1095;  break;
			case 248:          siChar = 1096;  break;
			case 249:          siChar = 1097;  break;
			case 250:          siChar = 1098;  break;
			case 251:          siChar = 1099;  break;
			case 252:          siChar = 1100;  break;
			case 253:          siChar = 1101;  break;
			case 254:          siChar = 1102;  break;
			case 255:          siChar = 1103;  break; //U+044F           d1 8f     CYRILLIC SMALL LETTER YA                
		}
		return siChar;
	}
	bool Translate(vfs::String::char_t* str, int len, Language lang)
	{
		if(lang == English || lang == German)
		{
			return true;
		}
		else if(lang == Russian)
		{
			for(int i=0; i<len; i++) str[i] = ToRussian(str[i]);
			return true;
		}
		else if(lang == Polish)
		{
			for(int i=0; i<len; i++) str[i] = ToPolish(str[i]);
			return true;
		}
		return false;
	}
}; // namespace Loc

void Loc::ExportMercBio()
{
	Loc::Language lang = gs_Lang;
	#define	SIZE_MERC_BIO_INFO				400	* 2
	#define SIZE_MERC_ADDITIONAL_INFO		160 * 2

	vfs::String::char_t pInfoString[SIZE_MERC_BIO_INFO];
	vfs::String::char_t pAddInfo[SIZE_MERC_ADDITIONAL_INFO];
	vfs::COpenReadFile rfile("BINARYDATA\\aimbios.edt");
	vfs::tReadableFile& file = rfile.file();

	vfs::PropertyContainer props; 
	for(int i=0; i<40; ++i)
	{
		memset(pInfoString,0,SIZE_MERC_BIO_INFO*sizeof(wchar_t));
		memset(pAddInfo,0,SIZE_MERC_ADDITIONAL_INFO*sizeof(wchar_t));
		//
		file.read((vfs::Byte*)pInfoString, SIZE_MERC_BIO_INFO);
		DecodeString(pInfoString,SIZE_MERC_BIO_INFO);
		Loc::Translate(pInfoString, SIZE_MERC_BIO_INFO, lang);
		props.setStringProperty(u"Bio", vfs::toString<wchar_t>(i), pInfoString);
		
		file.read((vfs::Byte*)pAddInfo, SIZE_MERC_ADDITIONAL_INFO);
		DecodeString(pAddInfo, SIZE_MERC_ADDITIONAL_INFO);
		Loc::Translate(pAddInfo, SIZE_MERC_ADDITIONAL_INFO, lang);
		props.setStringProperty(u"Add", vfs::toString<wchar_t>(i), pAddInfo);
	}
	props.writeToXMLFile(u"Localization/AimBiographies.xml", vfs::PropertyContainer::TagMap());
}

void Loc::ExportAIMHistory()
{
	Loc::Language lang = gs_Lang;
	#define AIM_HISTORY_LINE_SIZE 400 * 2
	vfs::String::char_t pHistLine[AIM_HISTORY_LINE_SIZE];
	vfs::COpenReadFile rfile("BINARYDATA\\AimHist.edt");
	vfs::tReadableFile& file = rfile.file();

	vfs::PropertyContainer props; 
	for(int i=0; i<23; ++i)
	{
		memset(pHistLine,0,AIM_HISTORY_LINE_SIZE*sizeof(wchar_t));
		//
		file.read((vfs::Byte*)pHistLine, AIM_HISTORY_LINE_SIZE);
		DecodeString(pHistLine,AIM_HISTORY_LINE_SIZE);
		Loc::Translate(pHistLine, AIM_HISTORY_LINE_SIZE, lang);
		props.setStringProperty(u"Line", vfs::toString<wchar_t>(i), pHistLine);
	}
	props.writeToXMLFile(u"Localization/AimHistory.xml", vfs::PropertyContainer::TagMap());
}
	
	
void Loc::ExportAIMPolicy()
{
	Loc::Language lang = gs_Lang;
	#define AIM_HISTORY_LINE_SIZE 400 * 2
	vfs::String::char_t pPolLine[AIM_HISTORY_LINE_SIZE];
	vfs::COpenReadFile rfile("BINARYDATA\\AimPol.edt");
	vfs::tReadableFile& file = rfile.file();

	vfs::PropertyContainer props; 
	for(int i=0; i<46; ++i)
	{
		memset(pPolLine,0,400*sizeof(wchar_t));
		//
		file.read((vfs::Byte*)pPolLine, AIM_HISTORY_LINE_SIZE);
		DecodeString(pPolLine,AIM_HISTORY_LINE_SIZE);
		Loc::Translate(pPolLine, AIM_HISTORY_LINE_SIZE, lang);
		props.setStringProperty(u"Line", vfs::toString<wchar_t>(i), pPolLine);
	}
	props.writeToXMLFile(u"Localization/AimPolicy.xml", vfs::PropertyContainer::TagMap());
}

void Loc::ExportAlumniName()
{
	Loc::Language lang = gs_Lang;
	#define AIM_ALUMNI_NAME_SIZE 80 * 2
	vfs::String::char_t pAlumniName[AIM_ALUMNI_NAME_SIZE];
	vfs::COpenReadFile rfile("BINARYDATA\\AlumName.edt");
	vfs::tReadableFile& file = rfile.file();

	vfs::PropertyContainer props; 
	for(int i=0; i<51; ++i)
	{
		memset(pAlumniName,0,AIM_ALUMNI_NAME_SIZE*sizeof(wchar_t));
		//
		file.read((vfs::Byte*)pAlumniName, AIM_ALUMNI_NAME_SIZE);
		DecodeString(pAlumniName,AIM_ALUMNI_NAME_SIZE);
		Loc::Translate(pAlumniName, AIM_ALUMNI_NAME_SIZE, lang);
		props.setStringProperty(u"Line", vfs::toString<wchar_t>(i), pAlumniName);
	}
	props.writeToXMLFile(u"Localization/AlumniName.xml", vfs::PropertyContainer::TagMap());
}

#include <vfs/Core/vfs.h>

void Loc::ExportDialogues()
{
	Loc::Language lang = gs_Lang;
	#define DIALOGUESIZE		480
	vfs::String::char_t pDiagLine[DIALOGUESIZE];

	vfs::CVirtualFileSystem::Iterator it = getVFS()->begin(u"MercEdt/*.edt");
	for(; !it.end(); it.next())
	{
		vfs::PropertyContainer props;
		vfs::COpenReadFile rfile(it.value());
		vfs::tReadableFile& file = rfile.file();

		std::wstringstream wss;
		wss.str(file.getName().c_str());
		int id=0;
		wss >> id;

		for(int i=0; i<200; ++i)
		{
			memset(pDiagLine,0,DIALOGUESIZE*sizeof(wchar_t));
			//
			if(file.read((vfs::Byte*)pDiagLine, DIALOGUESIZE) > 0)
			{
				DecodeString(pDiagLine,DIALOGUESIZE);
				Loc::Translate(pDiagLine, DIALOGUESIZE, lang);
				if(wcslen(pDiagLine))
				{
					props.setStringProperty(vfs::toString<wchar_t>(id),vfs::toString<wchar_t>(i), pDiagLine);
				}
			}
		}
		vfs::Path x(u"Localization/Dialogue");
		x += vfs::Path(file.getName().c_wcs() + u".xml");
		props.writeToXMLFile(x, vfs::PropertyContainer::TagMap());
	}
}

void Loc::ExportNPCDialogues()
{
	Loc::Language lang = gs_Lang;
	#define DIALOGUESIZE		480
	#define CIVQUOTESIZE		320
	vfs::String::char_t pDiagLine[DIALOGUESIZE];

	vfs::CVirtualFileSystem::Iterator it = getVFS()->begin(u"npcdata/*.edt");
	for(; !it.end(); it.next())
	{
		vfs::PropertyContainer props;
		vfs::COpenReadFile rfile(it.value());
		vfs::tReadableFile& file = rfile.file();

		vfs::String::str_t const& ws = file.getName().c_wcs();
		vfs::String::str_t::size_type pos = ws.find_first_of(u".");
		vfs::String id = ws.substr(0,pos);

		int SIZE;
		if(vfs::matchPattern(u"civ*", id))
		{
			SIZE = CIVQUOTESIZE;
		}
		else
		{
			SIZE = DIALOGUESIZE;
		}

		for(int i=0; i<200; ++i)
		{
			memset(pDiagLine,0,DIALOGUESIZE*sizeof(wchar_t));
			//
			if(file.read((vfs::Byte*)pDiagLine, SIZE) > 0)
			{
				DecodeString(pDiagLine,SIZE);
				Loc::Translate(pDiagLine, SIZE, lang);
				if(wcslen(pDiagLine))
				{
					props.setStringProperty(id,vfs::toString<wchar_t>(i), pDiagLine);
				}
			}
		}
		vfs::Path x(u"Localization/NpcDialogue");
		x += vfs::Path(file.getName().c_wcs() + u".xml");
		props.writeToXMLFile(x, vfs::PropertyContainer::TagMap());
	}
}
