// Modified 2026-12-16 by the JA2 Native Port contributors: fix UTF-8 replacement character in gzDisplayCoverText. Previously modified 2026-10-30 for char16_t literals and on-disk include path case.
// WANNE: Yes, this should be disabled, otherwise we get weird behavior when running the game with a VS 2005 build!
//#pragma setlocale("FRENCH")

#ifdef PRECOMPILEDHEADERS
	#include "Utils All.h"
	#include "_Ja25FrenchText.h"
#else
	#include "Language Defines.h"
	#ifdef FRENCH
		#include "Text.h"
		#include "FileMan.h"
	#endif
#endif

//suppress : warning LNK4221: no public symbols found; archive member will be inaccessible
void this_is_the_Ja25FrenchText_public_symbol(void){;}

#ifdef FRENCH

// VERY TRUNCATED FILE COPIED FROM JA2.5 FOR ITS FEATURES FOR JA2 GOLD


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// SANDRO - New STOMP laptop strings
//these strings match up with the defines in IMP Skill trait.cpp
STR16 gzIMPSkillTraitsText[]=
{
	u"Crochetage",
	u"Corps à corps",
	u"Électronique",
	u"Opérations de nuit",
	u"Lancer",
	u"Instructeur",
	u"Armes lourdes",
	u"Armes automatiques",
	u"Discrétion",
	u"Ambidextre",
	u"Couteau",
	u"Tireur isolé",
	u"Camouflage",
	u"Arts martiaux",

	u"aucune",
	u"IMP : Spécialtés",
	u"(Expert)",

};

//added another set of skill texts for new major traits
STR16 gzIMPSkillTraitsTextNewMajor[]=
{
	u"Armes automatiques",
	u"Armes lourdes",
	u"Tireur d'élite",
	u"Éclaireur",
	u"Flingueur",
	u"Arts martiaux",
	u"Meneur",
	u"Technicien",
	u"Médecin",
	u"Déguisement",

	u"Personne",
	u"IMP : Traits pincipaux",
	// second names
	u"Mitrailleur",
	u"Bombardier",
	u"Sniper",
	u"Chasseur",
	u"Combattant",
	u"Arts martiaux",
	u"Commandant",
	u"Ingénieur",
	u"Chirurgien",
	u"Espion",
};

//added another set of skill texts for new minor traits
STR16 gzIMPSkillTraitsTextNewMinor[]=
{
	u"Ambidextre",
	u"Mêlée",
	u"Le lancer",
	u"Opérations de nuit",
	u"Discrétion",
	u"Athlétique",
	u"Culturiste",
	u"Sabotage",
	u"Instructeur",
	u"Reconnaissance",
	u"Opérateur radio",

	u"Personne",
	u"IMP : Traits mineurs",
};

//these texts are for help popup windows, describing trait properties
STR16 gzIMPMajorTraitsHelpTextsAutoWeapons[]=
{
	u"+%d%s de chance de toucher avec un fusil d'assaut\n",
	u"+%d%s de chance de toucher avec un pistolet mitrailleur\n",
	u"+%d%s de chance de toucher avec une mitrailleuse légère\n",
	u"-%d%s du nombre de PA nécessaire pour tirer avec une mitrailleuse légère\n",
	u"-%d%s du nombre de PA nécessaire pour préparer une arme automatique légère\n",
	u"La pénalité due au mode rafale/auto, est réduite de %d%s\n",
	u"Réduire la probabilité de tirer plus de balles que prévu en mode auto\n",

};
STR16 gzIMPMajorTraitsHelpTextsHeavyWeapons[]=
{
	u"-%d%s du nombre de PA nécessaire pour lancer une grenade\n",
	u"-%d%s du nombre de PA nécessaire pour tirer une roquette\n",
	u"+%d%s de chance de toucher avec une grenade\n",
	u"+%d%s de chance de toucher avec une roquette\n",
	u"-%d%s du nombre de PA nécessaire pour tirer au mortier\n",
	u"Réduit la pénalité de chance de toucher du mortier de %d%s\n",
	u"+%d%s dégâts fait à un char avec une arme lourde, grenades ou explosifs\n",
	u"+%d%s dégâts fait sur les autres cibles avec une arme lourde\n",

};
STR16 gzIMPMajorTraitsHelpTextsSniper[]=
{
	u"+%d%s de chance de toucher avec un fusil\n",
	u"+%d%s de chance de toucher avec une arme de précision\n",
	u"-%d%s de la distance effective de toutes les armes pour viser\n",
	u"+%d%s de bonus par niveau de visée (excepté pour les pistolets)\n",
	u"+%d%s de dégâts sur tir",
	u" plus",
	u" pour chaque niveau",
	u" après le premier",
	u" après le deuxième",
	u" après le troisième",
	u" après le quatrième",
	u" après le cinquième",
	u" après le sixième",
	u" après le septième",
	u"-%d%s du nombre de PA nécessaire pour recharger avec un fusil à action manuelle\n",
	u"Ajoute un niveau de visée en plus pour chaque fusil\n",
	u"Ajoute %d niveau(x) de visée pour chaque fusil\n",

	u"Fait viser plus rapidement avec un : réduit d'un niveau de visée\n",
	u"Fait viser plus rapidement avec un fusil : réduit de %d niveau(x) de visée\n",

};
STR16 gzIMPMajorTraitsHelpTextsRanger[]=
{
	u"+%d%s de chance de toucher avec un fusil\n",
	u"+%d%s de chance de toucher avec un fusil à pompe\n",
	u"-%d%s du nombre de PA nécessaire pour recharger le fusil à pompe\n",
	u"-%d%s PA pour tirer avec les fusils à pompe\n",
	u"Ajoute un niveau de visée pour les fusils à pompe\n",
	u"Ajoute %d niveaux de visée pour les fusils à pompe\n",
	u"+%d%s de vitesse de déplacement du groupe entre les secteurs, s'ils sont à pied\n",
	u"+%d%s de vitesse de déplacement du groupe entre les secteurs, s'ils sont dans un véhicule (sauf l'hélicoptère)\n",
	u"-%d%s d'énergies nécessaire pour traverser les secteurs\n",
	u"-%d%s de pénalités du temps\n",
	u"+%d%s d'efficacité du camouflage\n",
	u"-%d%s de l'usure du camouflage due au temps ou à l'eau\n",

};
STR16 gzIMPMajorTraitsHelpTextsGunslinger[]=
{
	u"-%d%s du nombre de PA nécessaire pour tirer avec un pistolet ou un revolver\n",
	u"+%d%s de la distance effective avec un pistolet ou un revolver pour viser\n",
	u"+%d%s de chance de toucher avec un pistolet ou un revolver\n",
	u"+%d%s de chance de toucher avec un pistolet automatique",
	u" (en tir manuel seulement)",
	u"+%d%s de bonus par niveau de visée avec un pistolet, pistolet automatique ou un revolver\n",
	u"-%d%s du nombre de PA nécessaire pour dégainer un pistolet, pistolet automatique ou un revolver\n",
	u"-%d%s du nombre de PA nécessaire pour recharger un pistolet, pistolet automatique ou un revolver\n",
	u"Ajoute un niveau de visée pour les pistolets, les pistolets automatiques ou les revolvers\n",
	u"Ajoute %d niveaux de visée pour les pistolets, les pistolets automatiques ou les revolvers\n",

};
STR16 gzIMPMajorTraitsHelpTextsMartialArts[]=
{
	u"-%d%s du nombre de PA nécessaire pour les attaques au corps à corps (mains nues ou avec un coup de poing américain)\n",
	u"+%d%s de chance de toucher avec les mains nues\n",
	u"+%d%s de chance de toucher avec un coup de poing américain\n",
	u"+%d%s de dégâts des attaques au corps à corps (mains nues ou avec un coup de poing américain)\n",
	u"+%d%s de dégâts sur le souffle des attaques au corps à corps (mains nues ou avec un coup de poing américain)\n",
	u"L'ennemi est abasourdi en raison de votre attaque au corps à corps et prend en peu de temps à récupérer\n",
	u"L'ennemi est abasourdi en raison de votre attaque au corps à corps et prend un peu plus de temps à récupérer\n",
	u"L'ennemi est abasourdi en raison de votre attaque au corps à corps et prend plus de temps à récupérer\n",
	u"L'ennemi est abasourdi en raison de votre attaque au corps à corps et prend beaucoup plus de temps à récupérer\n",
	u"L'ennemi est abasourdi en raison de votre attaque au corps à corps et prend énormément de temps à récupérer\n",
	u"L'ennemi est abasourdi en raison de votre attaque au corps à corps et met des heures à récupérer\n",
	u"L'ennemi est abasourdi en raison de votre attaque au corps à corps et va sûrement ne pas se relever\n",
	u"Le coups de poing va faire +%d%s de dégâts en plus\n",
	u"Votre coup de pied spécial va faire +%d%s de dégâts en plus\n",
	u"+%d%s de chance d'esquiver une attaque au corps à corps\n",
	u"+%d%s de chance d'esquiver une attaque au corps à corps à mains nues",
	u" ou avec le coup de poing américain",
	u" (+%d%s avec le coup de poing américain)",
	u"+%d%s de chance d'esquiver une attaque au corps à corps avec un coup de poing américain\n",
	u"+%d%s de chance d'esquiver une attaque de n'importe quelle arme de mêlée\n",
	u"-%d%s du nombre de PA nécessaire pour voler l'arme de son ennemi\n",
	u"-%d%s du nombre de PA nécessaire pour changer de posture (debout, accroupie, coucher), se retourner, monter/descendre du toit et sauter les obstacles\n",
	u"-%d%s du nombre de PA nécessaire pour changer de posture (debout, accroupie, coucher)\n",
	u"-%d%s du nombre de PA nécessaire pour se retourner\n",
	u"-%d%s du nombre de PA nécessaire pour monter/descendre du toit et sauter les obstacles\n",
	u"+%d%s de chance d'ouvrir la porte\n",
	u"Vous obtenez une animation spéciale pour votre combat au corps à corps\n",
	u"-%d%s de chance d'être interrompu quand vous bougez\n",

};
STR16 gzIMPMajorTraitsHelpTextsSquadleader[]=
{
	u"+%d%s de PA par tour pour les mercenaires aux alentours\n",
	u"+%d d'expérience effective pour les mercenaires aux alentours possédant un niveau plus bas que : %s\n",
	u"+%d d'expérience effective pour le calcul de l'aide apportée à un coéquipier avec un tir de couverture\n",
	u"+%d%s de tolérance aux tirs de couverture pour les mercenaires aux alentours et %s pour soi\n",
	u"+%d de gain de moral pour les mercenaires aux alentours\n",
	u"-%d de perte de moral pour les mercenaires aux alentours\n",
	u"Bonus valables pour %d cases aux alentours",
	u" (%d cases pour en encadrement élargi)",
	u"(Le maximum de bonus simultané pour un joueur est de %d)\n",
	u"+%d%s de résistance à la peur du %s\n",
	u"Inconvénient : %dx perte de moral à la mort du %s pour les autres mercenaires\n",
	u"+%d%s chance de déclencher des interruptions de groupe\n",

};
STR16 gzIMPMajorTraitsHelpTextsTechnician[]=
{
	u"+%d%s de vitesse de réparation\n",
	u"+%d%s pour le crochetage (serrure normale/électronique)\n",
	u"+%d%s pour désactiver un piège électronique\n",
	u"+%d%s pour attacher un objet spécial ou combiner différents objets\n",
	u"+%d%s pour débloquer une arme en plein combat\n",
	u"Réduit la pénalité pour réparer les objets électroniques de %d%s\n",
	u"Augmente la chance de repérer les mines et les pièges (+%d par niveau de détection)\n",
	u"+%d%s de chance de toucher avec le robot contrôlé par %s\n",
	u"%s vous accorde la capacité de réparer le robot\n",
	u"Pénalité réduite sur la vitesse à réparer le robot de %d%s\n",
};
STR16 gzIMPMajorTraitsHelpTextsDoctor[]=
{
	u"A les talents pour faire une opération chirurgicale, en utilisant une trousse médicale, sur le soldat blessé\n",
	u"La chirurgie rend immédiatement %d%s de santé perdue.",
	u" (Cela consomme une grande partie de la trousse médicale.)",
	u"Peut guérir des stats perdues par les coups critiques par le",
	u" chirurgien ou",
	u" le docteur assigné.\n",
	u"+%d%s de l'efficacité du docteur assigné\n",
	u"+%d%s de vitesse de bandage\n",
	u"+%d%s de la vitesse de régénération naturelle de tous soldats présent dans le même secteur",
	u" (un maximum de %d bonus par secteur)",

};
STR16 gzIMPMajorTraitsHelpTextsCovertOps[]=		
{
	u"Peut se déguiser en civil ou en soldat pour se glisser derrière les lignes ennemies\n",
	u"Sera détecté(e) par des actions suspectes ou un paquetage douteux\nou d'être près d'un cadavre encore chaud\n",
	u"Sera automatiquement détecté(e) avec un\ndéguisement de soldat à %d cases d'un ennemi\n",
	u"Sera automatiquement détecté(e) avec un déguisement de soldat à %d cases d'un cadavre encore chaud\n",
	u"+%d%s de chance de toucher avec une arme d'espion\n",
	u"+%d%s de chance de tuer un ennemi instantanément avec une arme d'espion\n",
	u"Le nombre de PA pour se déguiser, est réduit de %d%s\n",
};

STR16 gzIMPMajorTraitsHelpTextsRadioOperator[]= 
{
	u"Peut utiliser du matériel de communication\n", 
	u"Peut demander des tirs d'artillerie alliés des secteurs voisins.\n",
	u"Via l'assignation 'Balayer les fréquences', les patrouilles ennemies seront localisées.\n",
	u"Les communications peuvent être brouillées à l'échelle d'un secteur.\n",
	u"Si les communications sont brouillées, l'opérateur peut rechercher la source du brouillage.\n",
	u"Peut appeler la milice des secteurs voisins en renfort.\n",
};

STR16 gzIMPMajorTraitsHelpTextsNone[]=
{
	u"Pas de bonus",
};

STR16 gzIMPMinorTraitsHelpTextsAmbidextrous[]=
{
	u"Réduit la pénalité de tirer avec deux armes de %d%s\n",
	u"+%d%s de vitesse de rechargement d'une arme avec un chargeur\n",
	u"+%d%s de vitesse de rechargement d'une arme avec des cartouches\n",
	u"-%d%s du nombre de PA nécessaire pour prendre un objet\n",
	u"-%d%s du nombre de PA nécessaire pour utiliser le sac à dos\n",
	u"-%d%s du nombre de PA nécessaire pour ouvrir une porte\n",
	u"-%d%s du nombre de PA nécessaire pour poser/retirer un explosif ou une mine\n",
	u"-%d%s du nombre de PA nécessaire pour attacher des objets entre eux\n",
};
STR16 gzIMPMinorTraitsHelpTextsMelee[]=
{
	u"-%d%s du nombre de PA nécessaire pour attaquer avec une arme blanche\n",
	u"+%d%s de chance de toucher avec une arme blanche\n",
	u"+%d%s de chance de toucher avec une arme de mêlée\n",
	u"+%d%s de dégâts par une arme blanche\n",
	u"+%d%s de dégâts par une arme de mêlée\n",
	u"L'attaque visée par n'importe quelle arme de mêlée cause +%d%s de dégâts\n",
	u"+%d%s de chance d'esquiver des attaques avec une arme blanche\n",
	u"+%d%s de chance d'esquiver une attaque avec une arme blanche, si vous avez une arme blanche à la main\n",
	u"+%d%s de chance d'esquiver une attaque avec une arme de mêlée\n",
	u"+%d%s de chance d'esquiver une attaque avec une arme de mêlée, si vous avez une arme de mêlée à la main\n",

};
STR16 gzIMPMinorTraitsHelpTextsThrowing[]=
{
	u"-%d%s du nombre de PA nécessaire pour lancer un couteau\n",
	u"+%d%s de distance maximum quand vous lancez un couteau\n",
	u"+%d%s de chance de toucher votre cible en lançant un couteau\n",
	u"+%d%s de chance de toucher votre cible par niveau de visée en lançant un couteau\n",
	u"+%d%s de dégâts avec votre lancer de couteau\n",
	u"+%d%s de dégâts avec votre lancer de couteau par niveau de visée\n",
	u"+%d%s de chance d'infliger des dégâts critiques en lançant un couteau, si vous n'êtes pas vue ou entendu\n",
	u"+%d de dégâts critiques, si vous lancez plusieurs couteaux\n",
	u"Ajoute %d niveau(x) de visée pour lancer un couteau\n",
	u"Ajoute %d niveau(x) de visée pour lancer un couteau\n",

};
STR16 gzIMPMinorTraitsHelpTextsNightOps[]=
{
	u"Vue effective augmentée de +%d pendant la nuit\n",
	u"Audition augmentée de +%d\n",
	u"Audition augmentée de +%d lorsque vous êtes en hauteur\n",
	u"+%d de chance d'interrompre une action d'un ennemi pendant la nuit\n",
	u"Le besoin de dormir est réduit de -%d\n",

};
STR16 gzIMPMinorTraitsHelpTextsStealthy[]=
{
	u"-%d%s du nombre de PA nécessaire pour bouger silencieusement\n",
	u"+%d%s de chance de bouger silencieusement\n",
	u"+%d%s en discrétion (étant invisible, si inaperçu)\n",
	u"Réduit la pénalité due au déplacement discrétion de %d%s\n",
	u"-%d%s de chances d'être interrompu\n",

};
STR16 gzIMPMinorTraitsHelpTextsAthletics[]=
{
	u"-%d%s du nombre de PA nécessaire pour bouger (courir, marcher, s'accroupir, ramper, nager, etc.)\n",
	u"-%d%s d'énergie dépensée pour les mouvements, monter sur les toits, sauter les obstacles, etc.\n",
};
STR16 gzIMPMinorTraitsHelpTextsBodybuilding[]=
{
	u"A %d%s de résistance aux dégâts\n",
	u"+%d%s de force effective pour porter de lourdes charges\n",
	u"Réduit la perte d'énergie lorsque vous êtes touché au corps à corps de %d%s\n",
	u"Augmente de %d%s les dégâts nécessaires pour tomber à terre quand vous êtes touché aux jambes\n",

};
STR16 gzIMPMinorTraitsHelpTextsDemolitions[]=
{
	u"-%d%s du nombre de PA nécessaire pour lancer une grenade\n",
	u"+%d%s de la portée maximale d'une grenade\n",
	u"+%d%s de chance de toucher votre cible avec une grenade\n",
	u"+%d%s de dégâts causés par un explosif ou une mine\n",
	u"+%d%s pour contrôler un détonateur\n",
	u"+%d%s pour placer/retirer un contrôleur d'explosif\n",
	u"Diminue la chance que l'ennemi puisse détecter vos explosifs/mines (+%d par niveau d'explosif)\n",
	u"Augmente la chance de former une plus grosse détonation quand l'ennemi ouvrira une porte piégée (dégâts multipliés par %d)\n",

};
STR16 gzIMPMinorTraitsHelpTextsTeaching[]=
{
	u"+%d%s de bonus pour entraîner la milice\n",
	u"+%d%s de bonus en commandement pour entraîner la milice\n",
	u"+%d%s de bonus pour entraîner d'autres mercenaires\n",
	u"Il faut que votre compétence soit supérieure à +%d pour être capable d'enseigner cette habilité à un autre mercenaire\n",
	u"+%d%s de bonus lorsque vous vous entraînez tout seul\n",

};
STR16 gzIMPMinorTraitsHelpTextsScouting[]=
{
	u"+%d de distance effective avec une lunette de visée sur votre arme\n",
	u"+%d de distance effective avec vos jumelles (et la lunette de visée séparée de votre arme)\n",
	u"-%d de vues étroites avec vos jumelles (et la lunette de visée séparée de votre arme)\n",
	u"Si vous êtes dans le secteur, vous saurez le nombre exact d'ennemis présents dans les secteurs alentours\n",
	u"Si vous êtes dans le secteur, vous saurez la présence au non d'ennemis dans les secteurs alentours\n",
	u"Empêche l'ennemi de prendre en embuscade votre escouade\n",
	u"Empêche les chats sauvages de prendre en embuscade votre escouade\n",
};
STR16 gzIMPMinorTraitsHelpTextsSnitch[]=
{
	u"Vous informera à l'occasion sur les opinions de ses coéquipiers.\n",
	u"Dénoncer la mauvaise conduite de ses équipiers (drogue, alcool et chapardage).\n",
	u"Peut faire de la propagande dans les villes.\n",
	u"Peut recueillir les rumeurs dans les villes.\n",
	u"Peut infiltrer les prisons.\n",
	u"Augmente votre réputation de %d tous les jours si le moral est bon.\n",
	u"+ %d de portée auditive\n",
};
STR16 gzIMPMinorTraitsHelpTextsNone[]=
{
	u"Pas de bonus",
};

STR16 gzIMPOldSkillTraitsHelpTexts[]=
{
	u"+%d%s de bonus de crochetage\n",	// 0
	u"+%d%s de chance de toucher au corps à corps\n",
	u"+%d%s de dégâts au corps à corps\n",
	u"+%d%s de chance d'esquiver une attaque au corps à corps\n",
	u"Élimine la pénalité due à la réparation et à la manipulation\nd'objets électriques (serrures, pièges, détonateurs, etc.)\n",
	u"+%d de vision effective pendant la nuit\n",
	u"+%d d'audition effective pendant la nuit\n",
	u"+%d d'audition effective pendant la nuit sur un toit\n",
	u"+%d de chance d'interrompre un ennemi pendant la nuit\n",
	u"Le besoin de dormir est réduit de -%d\n",
	u"+%d%s de distance maximale lors d'un lancer quelconque\n",	// 10
	u"+%d%s de chance de toucher lors d'un lancer quelconque\n",
	u"+%d%s de chance de tuer instantanément en lançant un couteau, si vous n'êtes pas vu ou entendu\n",
	u"+%d%s de bonus pour entraîner la milice et enseigner les autres mercenaires\n",
	u"+%d%s en commandement lors de l'entraînement de la milice mobile\n",
	u"+%d%s de chance de toucher votre cible avec une roquette/grenade ou un mortier\n",
	u"La pénalité due au tir en mode automatique est réduite de %d\n",
	u"Réduit la probabilité d'un tir en mode automatique non voulu\n",
	u"+%d%s de chance de bouger silencieusement\n",
	u"+%d%s en ruse (étant invisible, si inaperçu)\n",
	u"Élimine la pénalité lorsque vous tirez avec une arme dans chaque main à la suite\n",	// 20
	u"+%d%s de chance de toucher avec une arme de mêlée\n",
	u"+%d%s de chance d'esquiver une attaque de mêlée, si vous avez une arme blanche dans la main\n",
	u"+%d%s de chance d'esquiver une attaque de mêlée, si vous avez quelque chose d'autre dans la main\n",
	u"+%d%s de chance d'esquiver une attaque au corps à corps, si vous avez une arme blanche dans la main\n",
	u"-%d%s de distance effective nécessaire pour viser votre cible avec n'importe quelle arme\n",
	u"+%d%s de bonus par niveau de visée\n",
	u"Fournit un camouflage permanent\n",
	u"+%d%s de chance de toucher au corps à corps\n",
	u"+%d%s de dégâts au corps à corps\n",
	u"+%d%s de chance d'esquiver une attaque au corps à corps, si vous avez les mains vides\n",	// 30
	u"+%d%s de chance d'esquiver une attaque au corps à corps, si vous n'avez pas les mains vides\n",
	u"+%d%s de chance d'esquiver une attaque avec une arme de mêlée\n",
	u"Peut faire un coup de pied à des ennemis affaiblis qui fera le double de dégâts\n",
	u"Vous obtenez une animation spéciale pour votre combat au corps à corps\n",
	u"Pas de bonus",
};

STR16 gzIMPNewCharacterTraitsHelpTexts[]=
{
	u"+ : Pas d'avantages.\n- : Pas de désavantages.",
	u"+ : A de meilleures performances lorsque deux ou trois mercenaires sont proches.\n- : Ne gagne aucun moral quand aucun mercenaire est proche de lui.",
	u"+ : A de meilleures performances quand il est tout seul.\n- : Ne gagne aucun moral quand il est en groupe.",
	u"+ : Son moral diminue plus doucement et remonte plus rapidement que la normale.\n- : A moins de chance de détecter les mines et les pièges.",
	u"+ : Obtiens un bonus lorsqu'il entraîne la milice et à une meilleure communication.\n- : Ne gagne aucun moral pour les actions des autres mercenaires.",
	u"+ : Apprend plus rapidement en étant le professeur ou l'élève.\n- : A moins de résistance à la peur lors d'un tir de couverture.",
	u"+ : Son énergie descend un peu plus lentement sauf lorsqu'il est docteur, qu'il répare, qu'il entraîne ou qu'il apprend.\n- : Ses compétences en sagesse, commandement, explosifs, mécanique et médecine s'améliorent légèrement plus lentement.",
	u"+ : A un peu plus de chance de toucher lors d'un tir automatique et inflige plus de dégâts au corps à corps.\n    Obtiens un peu plus de morale lors d'un décès.\n- : A une pénalité lorsqu'il faut de la patience comme réparer des objets, déverrouiller une serrure, enlever des pièges, entraîner la milice.",
	u"+ : A un bonus lorsqu'il faut de la patience comme réparer des objets, déverrouiller une serrure, enlever des pièges, entraîner la milice.\n- : Sa chance d'interrompre une action ennemie est légèrement diminuée.",
	u"+ : Augmente la résistance à la peur lors d'un tir de couverture.\n    La perte de moral due aux dégâts reçus et à la mort d'un mercenaire est moindre.\n- : Vous êtes plus facilement vulnérable et l'ennemi a sa pénalité due à votre mouvement, réduite.",
	u"+ : Gagne du moral lorsque vous faites une mission qui n'est pas liée au combat (excepté l'entraînement de milice).\n- : Pas de gains lorsque vous tuez quelqu'un.",
	u"+ : A plus de chance d'infliger des pertes de stats sur l'ennemi, qui peut aussi infliger de lourds dégâts.\n    Gagne du moral lorsque vous infligez des pertes de stats sur l'ennemi.\n- : A une pénalité pour la communication et son moral baisse plus rapidement lorsqu'il ne combat pas.",
	u"+ : A de meilleures performances lorsqu'un certain type d'ennemi est opposé à lui.\n- : Les mercenaires qui possèdent le même type que l'ennemi gagne moins de moral.",

};

STR16 gzIMPDisabilitiesHelpTexts[]=
{
	u"Pas d'effets.",
	u"A des problèmes de souffle/respiration et ses performances globales\nsont diminuées lorsqu'il est dans des zones tropicales ou désertiques.",
	u"Peut souffrir de panique, s'il est laissé seul dans certaines situations.",
	u"Ses performances globales sont réduites, s'il se trouve dans un sous-sol.",
	u"Peut facilement se noyer, s'il essaye de nager.",
	u"La vue de gros insectes, peut lui poser de gros problèmes\net être dans une zone tropicale lui réduit aussi\nlégèrement ses performances globales.",
	u"Peut parfois perdre les ordres donnés et ainsi perdre des PA lors d'un combat.",
	u"Il peut devenir psychopathe et tirer comme un fou de temps en temps\net peut perdre du moral, s'il n'est pas capable d'utiliser son arme.",
	u"Audition considérablement réduite.",
	u"Distance de vision réduit.",
};



STR16 gzIMPProfileCostText[]=
{
	u"Ce profil coûte %d$. Voulez-vous autoriser ce paiement ? ",
};

STR16 zGioNewTraitsImpossibleText[]=
{
	u"Vous ne pouvez pas choisir le nouveau système de compétences avec l'outil PROFEX désactivé. Regardez votre fichier JA2_Options.ini avec l'entrée : READ_PROFILE_DATA_FROM_XML.",
};
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//@@@:  New string as of March 3, 2000.
STR16	gzIronManModeWarningText[]=
{
	u"Vous avez choisi le mode IRON MAN. La difficulté du jeu s'en trouvera considérablement augmentée du fait de l'impossibilité de sauvegarder en territoire ennemi. Ce paramètre prendra effet tout au long de la partie. Êtes-vous vraiment sûr de vouloir jouer en mode IRON MAN ?",
	u"You have chosen SOFT IRON MAN mode. This setting makes the game slightly more challenging as you will not be able to save your game during turn-based combat. This setting will affect the entire course of the game.  Are you sure want to play in SOFT IRON MAN mode?",// TODO.Translate
	u"You have chosen EXTREME IRON MAN mode. This setting makes the game way more challenging as you will be able to save your progress only once per day - at %02d:00. This setting will affect the entire course of the game.  Do you seriously want to play in EXTREME IRON MAN mode?",// TODO.Translate
};

STR16 gzDisplayCoverText[]=
{
	u"Contraste : %d/100 %s, Luminosité : %d/100",
	u"Distance de tir : %d/%d cases, chance de toucher : %d/100",
	u"Distance de tir : %d/%d cases, stabilité du canon : %d/100",
	u"Désactivation de la couverture de l'affichage",
	u"Afficher le champ de vision du mercenaire sélectionné.",
	u"Afficher les zones de danger du(es) mercenaire(s)",
	u"Bois", // wanted to use jungle , but wood is shorter in german too (dschungel vs wald)
	u"Urbain",
	u"Désert",
	u"Neige",
	u"Bois et désert",
	u"Bois et urbain",
	u"Bois et neige",
	u"Désert et urbain",
	u"Désert et neige",
	u"Urbain et neige",
	u"-", // yes empty for now
	u"Contraste : %d/100, Luminosité : %d/100",
	u"Footstep volume",// TODO.Translate
	u"Stealth difficulty",// TODO.Translate
	u"Trap level",// TODO.Translate
};


#endif
