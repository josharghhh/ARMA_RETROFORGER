// DOOM_LauncherMenu.c
// Full-screen DOOM-style prototype opened by DOOM_UserAction.
// Current pass: ARGH island base, textured walls/flats, pickups, doors, RUFOR/BLUFOR/zombie enemies,
//               pistol + shotgun + M9 + AK + M4, ADS toggle, weapon bob, per-weapon ammo, HUD.
// Lore: DOOMTEST is Bohemia R&D on Everon. horriblegoat banned you. LOL.

//------------------------------------------------------------------------------------------------
enum DOOM_MenuState
{
	LAUNCHER = 0,
	PLAYING  = 1
}

//------------------------------------------------------------------------------------------------
enum DOOM_EnemyType
{
	FNG          = 0,	// Wild-spray newbie
	HEADGLITCHER = 1,	// Slow ranged burst
	TAC_FLOPPA   = 2,	// Fast strafe thrower
	CAPYBARA     = 3,	// Melee charger, pinky-equiv
	SERGEI       = 4,	// RUFOR soldier, AK74 burst
	BLUFOR_SOLDIER = 5,	// BLUFOR soldier slot
	ZOMBIE       = 6	// Zombie slot
}

//------------------------------------------------------------------------------------------------
enum DOOM_WeaponType
{
	PISTOL  = 0,
	SHOTGUN = 1,
	M9      = 2,	// ARGH M9 pistol — own ammo pool, ADS supported
	AK      = 3,	// ARGH AK assault rifle — own ammo pool, ADS supported
	M4      = 4	// ARGH M4 assault rifle — own ammo pool, ADS supported
}

//------------------------------------------------------------------------------------------------
enum DOOM_ThingType
{
	DECOR_BARREL = 0,
	PICKUP_HEALTH = 1,
	PICKUP_AMMO = 2,
	PICKUP_BLUE_KEY = 3,
	PICKUP_RED_KEY = 4,
	PICKUP_YELLOW_KEY = 5,
	// arghguns pickups — each ammo box gives +30 rounds for its weapon; gun drops unlock the weapon.
	PICKUP_M9_AMMO = 6,
	PICKUP_AK_AMMO = 7,
	PICKUP_M4_AMMO = 8,
	PICKUP_AK_GUN  = 9,
	PICKUP_M4_GUN  = 10,
	PICKUP_ARMOR   = 11	// arghguns armor plate — +25 armor, capped at 100
}

//------------------------------------------------------------------------------------------------
class DOOM_Thing
{
	float m_fX;
	float m_fY;
	int m_iType;
	bool m_bActive;

	void DOOM_Thing(float x, float y, int thingType)
	{
		m_fX = x;
		m_fY = y;
		m_iType = thingType;
		m_bActive = true;
	}
}

//------------------------------------------------------------------------------------------------
class DOOM_EnemyStats
{
	int   m_iMaxHealth;
	float m_fSpeed;
	float m_fAttackRange;
	float m_fAttackCooldownMax;
	int   m_iDamage;
	int   m_iColorTint;		// ARGB multiply tint for billboard (0xFFFFFFFF = no tint)

	void DOOM_EnemyStats(int hp, float speed, float range, float cd, int dmg, int tint)
	{
		m_iMaxHealth         = hp;
		m_fSpeed             = speed;
		m_fAttackRange       = range;
		m_fAttackCooldownMax = cd;
		m_iDamage            = dmg;
		m_iColorTint         = tint;
	}
}

//------------------------------------------------------------------------------------------------
class DOOM_Enemy
{
	float         m_fX;
	float         m_fY;
	int           m_iHealth;
	float         m_fAttackCooldown;
	float         m_fPainTimer;
	float         m_fDeathTimer;
	bool          m_bAlive;
	DOOM_EnemyType m_iType;

	void DOOM_Enemy(float x, float y, DOOM_EnemyType type = DOOM_EnemyType.FNG)
	{
		m_fX              = x;
		m_fY              = y;
		m_iType           = type;
		m_iHealth         = 70;		// overwritten by BuildLevel via ApplyEnemyStats
		m_fAttackCooldown = 1.0;
		m_fPainTimer      = 0;
		m_fDeathTimer     = 0;
		m_bAlive          = true;
	}
}

//------------------------------------------------------------------------------------------------
class DOOM_TilePlanJson
{
	int version;
	int mapSize;
	int mapWidth;
	int mapHeight;
	ref array<ref array<string>> floors;
	ref array<ref array<string>> walls;
	ref array<ref array<string>> markers;
	ref array<ref array<string>> fenceH;
	ref array<ref array<string>> fenceV;
}

//------------------------------------------------------------------------------------------------
class DOOM_LauncherButtonHandler : ScriptedWidgetEventHandler
{
	protected DOOM_LauncherMenu m_Menu;
	protected string m_Action;

	void Init(DOOM_LauncherMenu menu, string action)
	{
		m_Menu = menu;
		m_Action = action;
	}

	override bool OnClick(Widget w, int x, int y, int button)
	{
		if (!m_Menu || button != 0)
			return false;

		m_Menu.HandleAction(m_Action);
		return true;
	}
}

//------------------------------------------------------------------------------------------------
class DOOM_LauncherMenu : MenuBase
{
	protected Widget m_Root;
	protected InputManager m_InputManager;
	protected ref array<ref ScriptedWidgetEventHandler> m_Handlers;

	protected static const string WIDGET_PLAY_BUTTON    = "PlayButton";
	protected static const string WIDGET_QUIT_BUTTON    = "QuitButton";
	protected static const string WIDGET_CREDITS_BUTTON = "CreditsButton";
	protected static const string WIDGET_CANVAS         = "DoomCanvas";
	protected static const string WIDGET_CENTER_OVERLAY = "CenterOverlay";
	protected static const string WIDGET_MENU_LOGO      = "MenuLogo";
	protected static const string WIDGET_MENU_LOGO_SHADOW = "MenuLogoShadow";
	protected static const string WIDGET_BACKGROUND     = "Background";
	protected static const string WIDGET_TITLE_TEXT     = "TitleText";
	protected static const string WIDGET_SUBTITLE_TEXT  = "SubtitleText";
	protected static const string WIDGET_HERO_IMG       = "DoomGuyHero";
	protected static const string BG_IMAGE_PATH         = "{61CD80AFA2522C8F}UI/Textures/DOOM/arghmenu/background.edds";
	protected static const string MENU_LOGO_IMAGE_PATH  = "{B9F6D11956973A0B}UI/Textures/DOOM/arghmenu/menulogo.edds";
	protected static const string WIDGET_HUD_SCORE_TEXT = "HudScoreText";
	protected static const string WIDGET_HUD_KILLS_TEXT = "HudKillsText";
	protected static const string WIDGET_HUD_DEATH_TEXT = "HudDeathText";
	protected static const string WIDGET_HUD_FPS_TEXT     = "HudFpsText";
	protected static const string WIDGET_HUD_CONSOLE_TEXT = "HudConsoleText";
	protected static const string WIDGET_HUD_CONSOLE_BG   = "HudConsoleBg";
	protected static const string WIDGET_HUD_CONSOLE_EDIT = "HudConsoleEdit";
	protected static const string WIDGET_HUD_AMMO_TEXT   = "HudAmmoText";
	protected static const string WIDGET_HUD_HEALTH_TEXT = "HudHealthText";
	protected static const string WIDGET_HUD_FRAGS_TEXT  = "HudFragsText";
	protected static const string WIDGET_HUD_ARMOR_TEXT  = "HudArmorText";

	// arghstbar custom status bar background (replaces Freedoom stbar)
	protected static const string ARGH_STBAR_PATH = "{763BE09E9319D22D}UI/Textures/DOOM/arghflats/arghstbar.edds";

	// arghstbar slot anchors in DOOM-space (320-unit wide coordinate system).
	// Re-tuned visually against the RENDERED bar (each baked label center = box center).
	// ARMOR/KEYS were already correct; AMMO/HEALTH/FRAGS/FACE corrected from the prior
	// (mis-measured) source-PNG values. ARMOR landing dead-on validated the new values.
	//   AMMO -> 28   HEALTH -> 78   FRAGS -> 124   FACE -> 160 (goat)
	//   ARMOR -> 206 (unchanged)    KEYS -> 267 (unchanged)
	protected static const float HUD_DOOM_X_AMMO   = 28.0;
	protected static const float HUD_DOOM_X_HEALTH = 78.0;
	protected static const float HUD_DOOM_X_FRAGS  = 124.0;
	protected static const float HUD_DOOM_X_FACE   = 161.5;
	protected static const float HUD_DOOM_X_ARMOR  = 206.0;
	protected static const float HUD_DOOM_X_KEYS   = 267.0;

	// Toggle: set true to fill face slot with a health-reactive color block instead of a sprite.
	// Can be toggled to false in future if a face sprite is added for arghstbar.
	protected static const bool HUD_FACE_USE_COLOR_BLOCK = false;
	protected static const string WIDGET_CREDITS_LINE   = "CreditsLine";
	protected static const string DOOM_FONT_RESOURCE    = "{C23938F7699AA735}Fonts/slug2.fnt";
	protected static const string DOOM_AUDIO_PROJECT_RESOURCE = "{D001AA57C01D0A01}UI/Sounds/DOOM/DOOM_Minigame.acp";
	protected static const string DOOM_MENU_MUSIC_WAV = "{AC1211495992DCC8}UI/Sounds/music/Cold War Gridlock.wav";
	protected static const int DOOM_MENU_MUSIC_LOOP_MS = 214500;
	protected static const string DOOM_EVENT_GUN_M9 = "DOOM_GUN_M9";
	protected static const string DOOM_EVENT_GUN_AK = "DOOM_GUN_AK";
	protected static const string DOOM_EVENT_GUN_M4 = "DOOM_GUN_M4";
	// Shotgun fire: standalone WAV played directly via AudioSystem.PlaySound (no ACP event).
	protected static const string SHOTGUN_FIRE_SOUND = "{C3EDA757B14D60DD}UI/Sounds/guns/16-bit_shotgun_single.wav";
	protected static const string SHOTGUN_PUMP_SOUND = "{BBE3E5BCA4502292}UI/Sounds/guns/16-bit_shotgun_pump.wav";
	protected static const string DOOM_EVENT_PICKUP_ARMOR = "DOOM_PICKUP_ARMOR";
	protected static const string DOOM_EVENT_PICKUP_HEALTH = "DOOM_PICKUP_HEALTH";
	protected static const string DOOM_EVENT_PICKUP_ITEM1 = "DOOM_PICKUP_ITEM1";
	protected static const string DOOM_EVENT_PICKUP_ITEM2 = "DOOM_PICKUP_ITEM2";
	protected static const string DOOM_EVENT_PICKUP_ITEM3 = "DOOM_PICKUP_ITEM3";
	protected static const string DOOM_EVENT_PICKUP_ITEM4 = "DOOM_PICKUP_ITEM4";
	protected static const string DOOM_EVENT_ENEMY_DEATH0 = "DOOM_ENEMY_DEATH0";
	protected static const string DOOM_EVENT_ENEMY_DEATH1 = "DOOM_ENEMY_DEATH1";
	protected static const string DOOM_EVENT_ENEMY_DEATH2 = "DOOM_ENEMY_DEATH2";
	protected static const string DOOM_EVENT_ENEMY_DEATH3 = "DOOM_ENEMY_DEATH3";
	protected static const string DOOM_EVENT_ENEMY_DEATH4 = "DOOM_ENEMY_DEATH4";
	protected static const string DOOM_EVENT_ENEMY_HIT0 = "DOOM_ENEMY_HIT0";
	protected static const string DOOM_EVENT_ENEMY_HIT1 = "DOOM_ENEMY_HIT1";
	protected static const string DOOM_EVENT_ENEMY_HIT2 = "DOOM_ENEMY_HIT2";
	protected static const string DOOM_EVENT_ENEMY_HIT3 = "DOOM_ENEMY_HIT3";
	protected static const string DOOM_EVENT_PLAYER_HIT0 = "DOOM_PLAYER_HIT0";
	protected static const string DOOM_EVENT_PLAYER_HIT1 = "DOOM_PLAYER_HIT1";
	protected static const string DOOM_EVENT_PLAYER_HIT2 = "DOOM_PLAYER_HIT2";
	protected static const string DOOM_EVENT_PLAYER_HIT3 = "DOOM_PLAYER_HIT3";
	protected static const float DOOM_ENEMY_PAIN_SOUND_COOLDOWN = 0.16;
	protected static const float DOOM_ENEMY_DEATH_SOUND_COOLDOWN = 0.12;
	protected static const float DOOM_PLAYER_PAIN_SOUND_COOLDOWN = 0.32;

	// ARGH soldier frames cropped from the RUFOR/BLUFOR sheets.
	protected static const string REDFOR_IDLE_PATH  = "{112A9804AC92C5ED}UI/Textures/DOOM/arghenemies/Red/redfor_idle.edds";
	protected static const string REDFOR_WALK_PATH  = "{7BDD3E3D94442E66}UI/Textures/DOOM/arghenemies/Red/redfor_walk.edds";
	protected static const string REDFOR_SHOOT_PATH = "{DAB7BD5BFC4070DE}UI/Textures/DOOM/arghenemies/Red/redfor_shoot.edds";
	protected static const string REDFOR_PAIN_PATH  = "{9EC3FE781E5F4DFC}UI/Textures/DOOM/arghenemies/Red/redfor_pain.edds";
	protected static const string REDFOR_DEATH_PATH = "{CCA23260E7818104}UI/Textures/DOOM/arghenemies/Red/redfor_death.edds";

	protected static const string BLUFOR_IDLE_PATH  = "{406A677EBBC30808}UI/Textures/DOOM/arghenemies/Blu/blufor_idle.edds";
	protected static const string BLUFOR_WALK_PATH  = "{2A9DC1478315E383}UI/Textures/DOOM/arghenemies/Blu/blufor_walk.edds";
	protected static const string BLUFOR_SHOOT_PATH = "{64805C4D7EEA078D}UI/Textures/DOOM/arghenemies/Blu/blufor_shoot.edds";
	protected static const string BLUFOR_PAIN_PATH  = "{CF830102090E8019}UI/Textures/DOOM/arghenemies/Blu/blufor_pain.edds";
	protected static const string BLUFOR_DEATH_PATH = "{7295D376652BF657}UI/Textures/DOOM/arghenemies/Blu/blufor_death.edds";

	protected static const string ZOMBIE_IDLE_PATH   = "{5C7839CD0D871250}UI/Textures/DOOM/arghenemies/zombie1/split/sheet1_frame1.edds";
	protected static const string ZOMBIE_WALK1_PATH  = "{0290108EB20A9C5F}UI/Textures/DOOM/arghenemies/zombie1/split/sheet1_frame2.edds";
	protected static const string ZOMBIE_WALK2_PATH  = "{F6985716BFD7F42B}UI/Textures/DOOM/arghenemies/zombie1/split/sheet1_frame3.edds";
	protected static const string ZOMBIE_ATTACK_PATH = "{BF404209CD118041}UI/Textures/DOOM/arghenemies/zombie1/split/sheet1_frame4.edds";
	protected static const string ZOMBIE_CRAWL_PATH  = "{1CD98B6B3792E157}UI/Textures/DOOM/arghenemies/zombie1/split/sheet2_frame1.edds";
	protected static const string ZOMBIE_DEATH_PATH  = "{0BE9B737FAD91B32}UI/Textures/DOOM/arghenemies/zombie1/split/sheet2_frame5.edds";

	protected CanvasWidget m_wCanvas;
	protected Widget m_wCenterOverlay;
	protected Widget m_wMenuLogo;
	protected Widget m_wMenuLogoShadow;
	protected Widget m_wBackground;
	protected Widget m_wTitleText;
	protected Widget m_wSubtitleText;
	protected Widget m_wHeroImage;
	protected float m_fMenuLogoAnimTime;
	protected float m_fPrevMenuTickTime;
	protected RichTextWidget m_wHudScoreText;
	protected RichTextWidget m_wHudKillsText;
	protected RichTextWidget m_wHudDeathText;
	protected RichTextWidget m_wHudFpsText;
	protected RichTextWidget m_wHudAmmoText;
	protected RichTextWidget m_wHudHealthText;
	protected RichTextWidget m_wHudFragsText;
	protected RichTextWidget m_wHudArmorText;
	protected float m_fFpsSmoothed;
	protected float m_fFrameMsSmoothed;
	protected RichTextWidget m_wHudConsoleText;
	protected Widget m_wHudConsoleBg;
	protected EditBoxWidget m_wHudConsoleEdit;
	protected bool m_bConsoleEditWasInWriteMode;
	protected Widget m_wCreditsLine;
	protected ref array<ref CanvasWidgetCommand> m_aDrawCommands;
	protected AudioHandle m_hDoomMusic = AudioHandle.Invalid;
	protected AudioHandle m_hEnemyPainSound = AudioHandle.Invalid;
	protected AudioHandle m_hEnemyDeathSound = AudioHandle.Invalid;
	protected AudioHandle m_hPlayerPainSound = AudioHandle.Invalid;
	protected bool m_bDoomMusicStarted;
	protected bool m_bDoomAudioEnabled = true;
	protected float m_fNextEnemyPainSoundTime;
	protected float m_fNextEnemyDeathSoundTime;
	protected float m_fNextPlayerPainSoundTime;

	protected DOOM_MenuState m_eState;

	// Map values: 0 = open, 1..27 = wall texture ID. Door cells use TEX_DOOR plus door-state arrays.
	protected static const int MAP_SIZE = 64;
	protected static const int GENERATED_MAP_SIZE = 128;
	protected int m_iMapWidth = MAP_SIZE;
	protected int m_iMapHeight = MAP_SIZE;
	protected static const int TEX_STONE   = 1;
	protected static const int TEX_BASE    = 2;
	protected static const int TEX_METAL   = 3;
	protected static const int TEX_DOOR    = 4;
	protected static const int TEX_WOOD    = 5;
	protected static const int TEX_TECH    = 6;
	protected static const int TEX_SUPPORT = 7;
	protected static const int TEX_LIGHT   = 8;
	protected static const int TEX_BORDER  = 9;
	protected static const int TEX_MOUNTAIN = 10;
	protected static const int TEX_BORDER_ALPHA = 11;
	protected static const int TEX_CONCRETE_WALL = 12;
	protected static const int TEX_WOODEN_WALL = 13;
	protected static const int TEX_WIRED_FENCE = 14;
	protected static const int TEX_ARMAPBR_WALL = 15;
	protected static const int TEX_GARAGE_OUTSIDE = 16;
	protected static const int TEX_GARAGE_INSIDE = 17;
	protected static const int TEX_BARN_MIXED = 18;
	protected static const int TEX_HOUSE_INSIDE = 19;
	protected static const int TEX_HOUSE_WALLPAPER = 20;
	protected static const int TEX_HOUSE_PHOTO_WALL = 21;
	protected static const int TEX_MIL_CONCRETE_EXT = 22;
	protected static const int TEX_MIL_CONCRETE_PANEL = 23;
	protected static const int TEX_MIL_GREEN_INSIDE = 24;
	protected static const int TEX_MIL_WALL2_INSIDE = 25;
	protected static const int TEX_MIL_WALL2_OUTSIDE = 26;
	protected static const int TEX_MIL_WINDOW_INSIDE = 27;

	protected static const int FLOOR_GRASS    = 1;
	protected static const int FLOOR_CONCRETE = 2;
	protected static const int FLOOR_DIRT     = 3;
	protected static const int FLOOR_WATER    = 4;
	protected static const int FLOOR_PSKY     = 5; // p-sky floor: samples m_pSkyTexture directly for seamless horizon
	protected static const int FLOOR_GRASS2   = 6;
	protected static const int FLOOR_DIRT2    = 7;
	protected static const int FLOOR_GARAGE_CONCRETE = 8;
	protected static const int FLOOR_CARPET_BUILDING = 9;
	protected static const int FLOOR_TILE_ROUND = 10;
	protected static const int FLOOR_TILES    = 11;

	// Flat-shaded colours for the floor bands — Reforger-palette vibrancy.
	// ARGB hex, full alpha.
	protected static const int FLOOR_COLOR_GRASS         = 0xFF7BC53A; // brighter, more saturated Arma grass
	protected static const int FLOOR_COLOR_DIRT          = 0xFFB89060; // lighter sandy
	protected static const int FLOOR_COLOR_CONCRETE      = 0xFF8A8A8A; // muted grey (unchanged)
	protected static const int FLOOR_COLOR_WATER         = 0xFF1E5285; // deeper ocean, more saturated
	protected static const int FLOOR_COLOR_WATER_FAR     = 0xFF7AAFD0; // distant ocean blue
	protected static const int FLOOR_COLOR_HORIZON_HAZE  = 0xFF7AAFD0; // match far ocean mist instead of pale white
	protected static const float FLOOR_WALL_CLIP_EPSILON = 0.08;
	protected static const float FLOOR_FAR_OCEAN_START = 18.0;
	protected static const float FLOOR_FAR_OCEAN_LOOKAHEAD = 22.0;
	protected static const float FLOOR_TEXTURE_MAX_DIST = 12.0;
	protected static const float FLOOR_TEXTURE_UV_SPAN = 0.18;
	protected static const float HORIZON_MOUNTAIN_HEIGHT_SCREEN = 0.075;
	protected static const float HORIZON_MOUNTAIN_OVERLAP_SCREEN = 0.010;
	protected static const float SKY_PANORAMA_TILE_X = 2.0;
	protected static const float MOUNTAIN_PANORAMA_TILE_X = 10.0;
	protected static const float MOUNTAIN_UV_TOP = 0.45;
	protected static const float MOUNTAIN_UV_BOTTOM = 1.0;

	protected ref array<int> m_aMap;
	protected ref array<int> m_aFloorMap;
	protected ref array<int> m_aFenceH;
	protected ref array<int> m_aFenceV;
	protected ref array<int> m_aDoorCells;
	protected ref array<int> m_aDoorOpening;
	protected ref array<float> m_aDoorOpen;

	protected float m_fPlayerX;
	protected float m_fPlayerY;
	protected float m_fPlayerAngle;
	protected float m_fMouseTurnAccum;
	protected float m_fMouseAbsLastX;
	protected bool m_bMouseAbsPrimed;
	protected bool m_bIgnoreNextMouseAbs;
	protected bool m_bMouseRelActive;
	protected int m_iPlayerHealth;
	protected int m_iAmmo;
	protected int m_iArmor;
	protected int m_iKeys;
	protected int m_iKills;
	protected int m_iScore;

	protected static const int   NUM_COLUMNS    = 160;
	protected static const int   FLAT_BANDS     = 36;
	protected static const int   FLOOR_STRIPS   = 56;
	protected static const float FOV            = 1.0472;
	protected static const float MOVE_SPEED     = 3.8;
	protected static const float STRAFE_SPEED   = 3.2;
	protected static const float TURN_SENSITIVITY = 0.0015;
	protected static const string INPUT_FORWARD = "CharacterForward";
	protected static const string INPUT_RIGHT = "CharacterRight";
	protected static const string INPUT_MOUSE_X = "MouseX";
	protected static const string INPUT_TURN_RIGHT = "CharacterTurnRight";
	protected static const string INPUT_MOUSE_X_REL = "MouseXRel";
	protected static const string INPUT_MENU_UP = "MenuUp";
	protected static const string INPUT_MENU_DOWN = "MenuDown";
	protected static const string INPUT_MENU_LEFT = "MenuLeft";
	protected static const string INPUT_MENU_RIGHT = "MenuRight";
	protected static const string INPUT_MENU_TAB_RIGHT = "MenuTabRight";
	protected static const string INPUT_WEAPON_SLOT_1 = "InventoryQuickSlot1";
	protected static const string INPUT_WEAPON_SLOT_2 = "InventoryQuickSlot2";
	protected static const string INPUT_WEAPON_SLOT_3 = "InventoryQuickSlot3";
	protected static const string INPUT_WEAPON_SLOT_4 = "InventoryQuickSlot4";
	protected static const string INPUT_CONTEXT_DEBUG_MOUSE = "DebugMouseContext";
	protected static const float COLLISION_RADIUS = 0.25;
	protected static const float MAX_RAY_DIST   = 42.0;
	protected static const float CEILING_MAX_DIST = 5.0;	// ceiling bands beyond this dist are tiny/dark — skip to save draw commands
	protected static const int   MAX_DDA_STEPS   = 96;
	protected static const float WALL_SCALE     = 0.85;	// was 0.7 — base wall height multiplier; bumped so distant walls don't read as short platforms
	protected static const float BUILDING_WALL_HEIGHT_SCALE = 2.0;	// was 1.24 — buildings now project ~60% taller; eliminates the sky gap above building rooflines
	protected static const float FENCE_WALL_HEIGHT_SCALE = 1.05;
	protected static const int   FENCE_MAX_RAY_HITS = 1;
	protected static const float BORDER_WALL_HEIGHT_SCALE = 1.55;
	protected static const float BORDER_WALL_BASE_SINK_SCREEN = 0.095;
	protected static const float BORDER_WALL_BASE_SINK_WALL_FACTOR = 0.22;
	protected static const float BORDER_WALL_CONTACT_FILL_SCREEN = 0.018;
	protected static const int BORDER_WALL_CONTACT_FILL_COLOR = 0xFF2A2D1C;
	protected static const float WALL_COL_U_WIDTH = 1.0 / NUM_COLUMNS;
	protected static const int NUM_SHADES = 24;

	protected float m_fCanvasW;
	protected float m_fCanvasH;
	protected int m_iScreenCenterX;
	protected int m_iScreenCenterY;
	protected float m_fPrevTickTime;
	protected float m_fDt;

	protected bool m_bUseWasDown;
	protected float m_fMenuUpInputHeld;
	protected float m_fMenuDownInputHeld;
	protected float m_fMenuLeftInputHeld;
	protected float m_fMenuRightInputHeld;
	protected bool m_bHasCapturedCharacterOrigin;
	protected vector m_vCapturedCharacterOrigin;
	// Hidden cheat console — activate with backtick (`), type a command, press Enter.
	// Supported commands: "god_mode = 1" / "god_mode = 0"
	protected bool m_bGodMode;
	protected bool m_bConsoleOpen;
	protected string m_sConsoleBuffer;
	protected ref map<int, bool> m_mConsoleKeyDown;
	protected float m_fFireCooldown;
	protected float m_fWeaponFlash;
	protected float m_fDamageFlash;
	protected int m_iSkyDbgCounter; // throttle sky debug Print to ~1/sec

	protected ref array<int> m_aShadeEW;
	protected ref array<int> m_aShadNS;
	protected ref array<float> m_aZBuffer;

	protected static const string WALL_TEX_STONE   = "stone2";
	protected static const string WALL_TEX_BASE    = "startan3";
	protected static const string WALL_TEX_METAL   = "metal2";
	protected static const string WALL_TEX_DOOR    = "bigdoor2";
	protected static const string WALL_TEX_WOOD    = "wood12";
	protected static const string WALL_TEX_TECH    = "tekgren2";
	protected static const string WALL_TEX_SUPPORT = "support3";
	protected static const string WALL_TEX_LIGHT   = "lite3";

	protected static const string ARGH_CAMO_PATH          = "{B912D276761348F6}UI/Textures/DOOM/arghflats/camo.edds";
	protected static const string ARGH_CONCRETE_PATH      = "{B0F4269803E74220}UI/Textures/DOOM/arghflats/concrete.edds";
	protected static const string ARGH_DIRT_PATH          = "{209A1D8B68058B35}UI/Textures/DOOM/arghflats/_required_import_pngs/dirt.edds";
	protected static const string ARGH_BUILDING_DOOR_PATH = "{D435A77E29EE0CF7}UI/Textures/DOOM/arghflats/door building.edds";
	protected static const string ARGH_GRASS_PATH         = "{34F02357146CDD4F}UI/Textures/DOOM/arghflats/_required_import_pngs/grass.edds";
	protected static const string ARGH_BUILDING_WALL_PATH = "{88DE3D7651806CFF}UI/Textures/DOOM/arghflats/_required_import_pngs/wallbuidin.edds";
	protected static const string ARGH_CAMO_WALL_PATH     = "{8FAB4C001F336CE7}UI/Textures/DOOM/arghflats/_required_import_pngs/wallcamo.edds";
	protected static const string ARGH_WATER_PATH         = "{62A4F50945B05278}UI/Textures/DOOM/arghflats/_required_import_pngs/water.edds";
	protected static const string ARGH_BORDER_WALL_PATH   = "{AE9C56CC17A9CFDE}UI/Textures/DOOM/arghflats/borderwall.edds";
	protected static const string ARGH_BORDER_ALPHA_PATH  = "{F4D659E61C0D81BB}UI/Textures/DOOM/arghflats/borderwall_no_sky_alpha.edds";
	protected static const string ARGH_SKY_PATH           = "{9FF72861FA57BCD7}UI/Textures/DOOM/arghflats/SKYbox.edds";
	protected static const string ARGH_MOUNTAIN_PATH      = "{C1ED041251C99024}UI/Textures/DOOM/arghflats/_required_import_pngs/arghmountain.edds";
	protected static const string ARGH2_ARMAPBR_WALL_PATH = "{B5F0D727C698E75F}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/Walls_exterior/concrete.edds";
	protected static const string ARGH2_CARPET_FLOOR_PATH = "{978340FC24C2CD28}UI/Textures/DOOM/arghflats/_required_import_pngs/House1/carpet buildinghouseground.edds";
	protected static const string ARGH2_GARAGE_FLOOR_PATH = "{2DAA4F90101B0970}UI/Textures/DOOM/arghflats/_required_import_pngs/garage/concretegaragemilitarygroundbuilding.edds";
	protected static const string ARGH2_DIRT_PATH         = "{13737FEFA4E807BC}UI/Textures/DOOM/arghflats/_required_import_pngs/terrain/dirt2.edds";
	protected static const string ARGH2_GRASS_PATH        = "{9B818ED097522262}UI/Textures/DOOM/arghflats/_required_import_pngs/terrain/grass2.edds";
	protected static const string ARGH2_TILE_ROUND_FLOOR_PATH = "{4844D2C6415D2458}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/Walls_exterior/tilebuildinground.edds";
	protected static const string ARGH2_TILES_FLOOR_PATH  = "{E941D91511B14C62}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/inside/tiles.edds";
	protected static const string ARGH2_WIRED_FENCE_PATH  = "{E71F604B9E576637}UI/Textures/DOOM/arghflats/wiredfence.edds";
	protected static const string ARGH2_WOODEN_WALL_PATH  = "{77B8A69DDAFF8DB1}UI/Textures/DOOM/arghflats/_required_import_pngs/terrain/woodenwall.edds";
	protected static const string ARGH_GARAGE_OUTSIDE_PATH = "{C4DF6B3A7F9A6E6A}UI/Textures/DOOM/arghflats/_required_import_pngs/garage/outsidewallgarage.edds";
	protected static const string ARGH_GARAGE_INSIDE_PATH = "{93A0D068F722C7D9}UI/Textures/DOOM/arghflats/_required_import_pngs/garage/insidebarnwall.edds";
	protected static const string ARGH_BARN_MIXED_PATH = "{8CBD8593B38F21BD}UI/Textures/DOOM/arghflats/_required_import_pngs/garage/barninsideoroutside.edds";
	protected static const string ARGH_HOUSE_INSIDE_PATH = "{AECDE43339BEA6DF}UI/Textures/DOOM/arghflats/_required_import_pngs/House1/insidehousewall.edds";
	protected static const string ARGH_HOUSE_WALLPAPER_PATH = "{D7B49DA9B1326BF9}UI/Textures/DOOM/arghflats/_required_import_pngs/House1/insidehousewallpaper.edds";
	protected static const string ARGH_HOUSE_PHOTO_WALL_PATH = "{D84D4B42A45A74BA}UI/Textures/DOOM/arghflats/_required_import_pngs/House1/insidehousewallphoto.edds";
	protected static const string ARGH_MIL_CONCRETE_EXT_PATH = "{B5F0D727C698E75F}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/Walls_exterior/concrete.edds";
	protected static const string ARGH_MIL_GREEN_INSIDE_PATH = "{48DA0E70F6BA22EB}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/inside/walls/insidemilitarywall.edds";
	protected static const string ARGH_MIL_WALL2_INSIDE_PATH = "{BAF1C0CECE3525D0}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/inside/walls/wall2inside.edds";
	protected static const string ARGH_MIL_WALL2_OUTSIDE_PATH = "{284443CC68131FB6}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/inside/walls/wall2outside.edds";
	protected static const string ARGH_MIL_WINDOW_INSIDE_PATH = "{3406A564C995C23F}UI/Textures/DOOM/arghflats/_required_import_pngs/Military/inside/walls/windowwallinside.edds";

	protected ref array<ref SharedItemRef> m_aWallTextures;
	protected ref array<ref SharedItemRef> m_aFloorTextures;
	protected ref SharedItemRef m_pFloorTexture;
	protected ref SharedItemRef m_pCeilingTexture;
	protected ref SharedItemRef m_pSkyTexture;
	protected ref SharedItemRef m_pMountainHorizonTexture;
	protected ref SharedItemRef m_pHudBarTexture;
	protected ref SharedItemRef m_pHudPercentTexture;
	protected ref array<ref SharedItemRef> m_aHudFaceCenter;
	protected ref array<ref SharedItemRef> m_aHudFaceLeft;
	protected ref array<ref SharedItemRef> m_aHudFaceRight;
	protected ref array<ref SharedItemRef> m_aHudFaceKill;
	protected ref array<ref SharedItemRef> m_aHudFaceEvil;
	protected ref SharedItemRef m_pHudFaceDeadTexture;
	protected ref SharedItemRef m_pHudFaceOuchTexture;
	protected ref SharedItemRef m_pHudFaceGodTexture;
	protected ref SharedItemRef m_pWeaponIdleTexture;
	protected ref SharedItemRef m_pWeaponFireTexture;
	protected ref SharedItemRef m_pWeaponFire2Texture;
	protected ref SharedItemRef m_pWeaponFire3Texture;
	protected ref SharedItemRef m_pWeaponFire4Texture;
	protected ref SharedItemRef m_pWeaponMuzzleTexture;
	protected ref SharedItemRef m_pStimTexture;
	protected ref SharedItemRef m_pClipTexture;
	protected ref SharedItemRef m_pBlueKeyTexture;
	protected ref SharedItemRef m_pRedKeyTexture;
	protected ref SharedItemRef m_pYellowKeyTexture;
	protected ref SharedItemRef m_pBarrelTexture;
	// Shared trooper (FNG) sprites — kept for backward compat
	protected ref SharedItemRef m_pEnemyWalkTexture;
	protected ref SharedItemRef m_pEnemyAttackTexture;
	protected ref SharedItemRef m_pEnemyPainTexture;
	protected ref SharedItemRef m_pEnemyDeathTexture;

	// Per-enemy-type sprite sets. Index maps to DOOM_EnemyType values.
	protected ref array<ref SharedItemRef> m_aEnemyWalk;
	protected ref array<ref SharedItemRef> m_aEnemyWalkAlt;
	protected ref array<ref SharedItemRef> m_aEnemyAttack;
	protected ref array<ref SharedItemRef> m_aEnemyPain;
	protected ref array<ref SharedItemRef> m_aEnemyDeath;

	// Shotgun sprites (arghguns — hip + ADS, with post-shot pump/cock frame)
	protected ref SharedItemRef m_pShotgunIdleTexture;      // hip idle
	protected ref SharedItemRef m_pShotgunFireTexture;      // hip fire
	protected ref SharedItemRef m_pShotgunPumpTexture;      // hip pump (post-shot cock)
	protected ref SharedItemRef m_pShotgunAdsIdleTexture;   // ADS idle
	protected ref SharedItemRef m_pShotgunAdsFireTexture;   // ADS fire
	protected ref SharedItemRef m_pShotgunAdsPumpTexture;   // ADS pump
	protected ref SharedItemRef m_pShotgunMuzzleTexture;

	// M9 sprites
	protected ref SharedItemRef m_pM9HipIdleTexture;
	protected ref SharedItemRef m_pM9HipFireTexture;	// dedicated hip-fire frame
	protected ref SharedItemRef m_pM9AdsIdleTexture;
	protected ref SharedItemRef m_pM9AdsFireTexture;
	protected ref SharedItemRef m_pM9MuzzleTexture;		// reuses M4 muzzle flash

	// AK sprites
	protected ref SharedItemRef m_pAKIdleTexture;
	protected ref SharedItemRef m_pAKFireHipTexture;
	protected ref SharedItemRef m_pAKAdsIdleTexture;
	protected ref SharedItemRef m_pAKAdsFireTexture;
	protected ref SharedItemRef m_pAKMuzzleTexture;

	// M4 sprites
	protected ref SharedItemRef m_pM4IdleTexture;
	protected ref SharedItemRef m_pM4HipFireTexture;	// dedicated hip-fire frame
	protected ref SharedItemRef m_pM4AdsIdleTexture;
	protected ref SharedItemRef m_pM4AdsFireTexture;
	protected ref SharedItemRef m_pM4MuzzleTexture;

	// World pickup sprites (ammo boxes + gun drops + health/armor)
	protected ref SharedItemRef m_pM9AmmoBoxTexture;
	protected ref SharedItemRef m_pAKAmmoBoxTexture;
	protected ref SharedItemRef m_pM4AmmoBoxTexture;
	protected ref SharedItemRef m_pAKGunDropTexture;
	protected ref SharedItemRef m_pM4GunDropTexture;
	protected ref SharedItemRef m_pHealthItemTexture;	// arghguns health icon (overrides freedoom stim sprite)
	protected ref SharedItemRef m_pArmorItemTexture;	// arghguns armor plate icon

	// Weapon-unlock state — player starts with M9 only; AK/M4 require world pickups.
	protected bool m_bHasM9;
	protected bool m_bHasAK;
	protected bool m_bHasM4;

	// Per-type stats table (index == DOOM_EnemyType cast to int)
	protected ref array<ref DOOM_EnemyStats> m_aEnemyStats;

	// Weapon state
	protected DOOM_WeaponType m_eWeapon;
	protected int m_iShells;	// SHOTGUN ammo pool

	// Per-ARGH-weapon ammo pools (M9 / AK / M4 are internal DOOM HUD weapons, not Reforger prefabs)
	protected int m_iM9Ammo;
	protected int m_iAKAmmo;
	protected int m_iM4Ammo;

	// ADS (Aim Down Sights) state — right-mouse TOGGLE via InputManager action listener
	protected bool m_bIsADS;

	// Weapon bob accumulator — driven by WASD movement, applied as Y offset on draw
	protected float m_fBobPhase;	// radians, wraps on Math.PI2

	// Hitscan spread constants (radians, half-angle of cone)
	protected static const float SPREAD_PISTOL_HIP  = 0.06;	// freedoom pistol — modest hip spread
	protected static const float SPREAD_SHOTGUN_HIP = 0.15;	// shotgun pellet spread (hip)
	protected static const float SPREAD_SHOTGUN_ADS = 0.08;	// tighter pellet cone when aiming
	protected static const float SPREAD_M9_HIP       = 0.10;	// M9 hip: wide
	protected static const float SPREAD_M9_ADS       = 0.02;	// M9 ADS: tight single shot
	protected static const float SPREAD_AK_HIP       = 0.12;	// AK hip: spray-and-pray
	protected static const float SPREAD_AK_ADS       = 0.04;	// AK ADS: controlled burst
	protected static const float SPREAD_M4_HIP       = 0.12;	// M4 hip: same as AK
	protected static const float SPREAD_M4_ADS       = 0.03;	// M4 ADS: slightly tighter than AK

	// Bob amplitude constants
	protected static const float BOB_AMP_HIP  = 6.0;	// pixels at 1080p-equivalent canvas height
	protected static const float BOB_AMP_ADS  = 1.5;	// dampened: ~25% of hip
	protected static const float BOB_FREQ     = 7.5;	// radians/s — fast enough to feel like a walk

	protected ref array<ref SharedItemRef> m_aHudDigits;

	protected ref array<ref DOOM_Thing> m_aThings;
	protected ref array<ref DOOM_Enemy> m_aEnemies;

	// Per-frame visible-cell set: true = this map cell was seen by at least one DDA ray last frame.
	// Sized MAP_SIZE*MAP_SIZE. Cleared + rebuilt each frame in DrawFrame before the wall DDA pass.
	// DrawFlatBackground reads this to skip floor/ceiling strips for cells that were occluded.
	protected ref array<bool> m_aVisibleCells;
	protected int m_iFaceLook;
	protected int m_iDamageFaceLook;
	protected float m_fFaceLookTimer;
	protected int m_iDeathMessageIdx = -1;

	//------------------------------------------------------------------------------------------------
	protected void ShowMenuArt(bool visible)
	{
		if (m_wMenuLogo)
			m_wMenuLogo.SetVisible(visible);
		if (m_wMenuLogoShadow)
			m_wMenuLogoShadow.SetVisible(visible);

		if (visible)
			m_fPrevMenuTickTime = 0;
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateLauncherAnimation()
	{
		if (!m_wMenuLogo && !m_wMenuLogoShadow)
			return;

		WorkspaceWidget ws = GetGame().GetWorkspace();
		if (!ws)
			return;

		float cW, cH;
		ws.GetScreenSize(cW, cH);
		if (cW <= 0 || cH <= 0)
			return;

		float nowMs = GetGame().GetWorld().GetWorldTime();
		float dt = 0.016;
		if (m_fPrevMenuTickTime > 0)
		{
			dt = (nowMs - m_fPrevMenuTickTime) * 0.001;
			if (dt < 0.001) dt = 0.016;
			if (dt > 0.05) dt = 0.05;
		}
		m_fPrevMenuTickTime = nowMs;
		m_fMenuLogoAnimTime += dt;

		float logoSize = cH * 0.55;	// was 0.40 — bumped to make the logo a focal point
		if (logoSize < 380.0) logoSize = 380.0;
		if (logoSize > 760.0) logoSize = 760.0;

		float pulse = Math.Sin(m_fMenuLogoAnimTime * 1.65);
		float bob = Math.Sin(m_fMenuLogoAnimTime * 1.25) * 12.0;
		float drawSize = logoSize * (1.0 + pulse * 0.025);
		float logoX = cW * 0.5 - drawSize * 0.5;
		// Position logo higher (22% from top) so it sits ABOVE the vertically-centered button panel.
		float logoY = cH * 0.22 - drawSize * 0.5 + bob;
		if (logoY < cH * 0.04)
			logoY = cH * 0.04;

		// Drop shadow: larger offset + higher opacity for a more pronounced "lifted" feel.
		float shadowOffsetX = 16.0;
		float shadowOffsetY = 22.0;
		float shadowExtraSize = 12.0;	// shadow is slightly bigger than the logo (soft halo)

		if (m_wMenuLogoShadow)
		{
			m_wMenuLogoShadow.SetOpacity(0.75);
			FrameSlot.SetPos(m_wMenuLogoShadow,
				ws.DPIUnscale(logoX + shadowOffsetX - shadowExtraSize * 0.5),
				ws.DPIUnscale(logoY + shadowOffsetY - shadowExtraSize * 0.5));
			FrameSlot.SetSize(m_wMenuLogoShadow,
				ws.DPIUnscale(drawSize + shadowExtraSize),
				ws.DPIUnscale(drawSize + shadowExtraSize));
		}

		if (m_wMenuLogo)
		{
			m_wMenuLogo.SetOpacity(1.0);
			FrameSlot.SetPos(m_wMenuLogo, ws.DPIUnscale(logoX), ws.DPIUnscale(logoY));
			FrameSlot.SetSize(m_wMenuLogo, ws.DPIUnscale(drawSize), ws.DPIUnscale(drawSize));
		}

		// Push the button panel down. The layout's VerticalAlign 1 centers the vbox inside the
		// overlay; by shrinking the overlay from the top, the centered children land around 65% of
		// screen height instead of 50%, well clear of the logo above.
		if (m_wCenterOverlay)
		{
			float overlayTop = cH * 0.30;
			FrameSlot.SetPos(m_wCenterOverlay, 0, ws.DPIUnscale(overlayTop));
			FrameSlot.SetSize(m_wCenterOverlay, ws.DPIUnscale(cW), ws.DPIUnscale(cH - overlayTop));
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void StartDoomMusic()
	{
		if (!m_bDoomAudioEnabled)
			return;
		if (m_bDoomMusicStarted)
			return;

		m_hDoomMusic = AudioSystem.PlaySound(DOOM_MENU_MUSIC_WAV);
		m_bDoomMusicStarted = true;
		GetGame().GetCallqueue().Remove(RestartDoomMusic);
		GetGame().GetCallqueue().CallLater(RestartDoomMusic, DOOM_MENU_MUSIC_LOOP_MS, false);
	}

	//------------------------------------------------------------------------------------------------
	protected void RestartDoomMusic()
	{
		if (!m_bDoomAudioEnabled)
			return;
		if (!m_bDoomMusicStarted)
			return;

		if (m_hDoomMusic != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hDoomMusic, true, 0.05);
			m_hDoomMusic = AudioHandle.Invalid;
		}

		m_hDoomMusic = AudioSystem.PlaySound(DOOM_MENU_MUSIC_WAV);
		GetGame().GetCallqueue().Remove(RestartDoomMusic);
		GetGame().GetCallqueue().CallLater(RestartDoomMusic, DOOM_MENU_MUSIC_LOOP_MS, false);
	}

	//------------------------------------------------------------------------------------------------
	protected void StopDoomMusic()
	{
		GetGame().GetCallqueue().Remove(RestartDoomMusic);

		if (m_hDoomMusic != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hDoomMusic, true, 0.25);
			m_hDoomMusic = AudioHandle.Invalid;
		}
		m_bDoomMusicStarted = false;
	}

	//------------------------------------------------------------------------------------------------
	protected AudioHandle PlayDoomOneShot(string eventName)
	{
		if (!m_bDoomAudioEnabled)
			return AudioHandle.Invalid;
		if (eventName.IsEmpty())
			return AudioHandle.Invalid;

		vector mat[4];
		Math3D.MatrixIdentity4(mat);
		return AudioSystem.PlayEvent(DOOM_AUDIO_PROJECT_RESOURCE, eventName, mat);
	}

	//------------------------------------------------------------------------------------------------
	protected float GetDoomAudioTime()
	{
		return GetGame().GetWorld().GetWorldTime() * 0.001;
	}

	//------------------------------------------------------------------------------------------------
	protected void ClipDoomPainSoundsForGun()
	{
		if (m_hEnemyPainSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hEnemyPainSound, false, 0.02);
			m_hEnemyPainSound = AudioHandle.Invalid;
		}

		if (m_hEnemyDeathSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hEnemyDeathSound, false, 0.04);
			m_hEnemyDeathSound = AudioHandle.Invalid;
		}

		if (m_hPlayerPainSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hPlayerPainSound, false, 0.02);
			m_hPlayerPainSound = AudioHandle.Invalid;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void StopDoomTransientSounds()
	{
		if (m_hEnemyPainSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hEnemyPainSound, false, 0.02);
			m_hEnemyPainSound = AudioHandle.Invalid;
		}

		if (m_hEnemyDeathSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hEnemyDeathSound, false, 0.04);
			m_hEnemyDeathSound = AudioHandle.Invalid;
		}

		if (m_hPlayerPainSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hPlayerPainSound, false, 0.02);
			m_hPlayerPainSound = AudioHandle.Invalid;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void PlayWeaponFireSound()
	{
		ClipDoomPainSoundsForGun();

		if (m_eWeapon == DOOM_WeaponType.AK)
		{
			PlayDoomOneShot(DOOM_EVENT_GUN_AK);
			return;
		}

		if (m_eWeapon == DOOM_WeaponType.SHOTGUN)
		{
			if (m_bDoomAudioEnabled)
				AudioSystem.PlaySound(SHOTGUN_FIRE_SOUND);
			return;
		}

		if (m_eWeapon == DOOM_WeaponType.M4)
		{
			PlayDoomOneShot(DOOM_EVENT_GUN_M4);
			return;
		}

		PlayDoomOneShot(DOOM_EVENT_GUN_M9);
	}

	//------------------------------------------------------------------------------------------------
	// Deferred pump/cock sound, fired shortly after a shotgun blast via the call queue.
	protected void PlayShotgunPumpSound()
	{
		if (m_bDoomAudioEnabled)
			AudioSystem.PlaySound(SHOTGUN_PUMP_SOUND);
	}

	//------------------------------------------------------------------------------------------------
	protected void PlayPickupSound(DOOM_ThingType pickupType)
	{
		if (pickupType == DOOM_ThingType.PICKUP_HEALTH)
		{
			PlayDoomOneShot(DOOM_EVENT_PICKUP_HEALTH);
			return;
		}

		if (pickupType == DOOM_ThingType.PICKUP_ARMOR)
		{
			PlayDoomOneShot(DOOM_EVENT_PICKUP_ARMOR);
			return;
		}

		int idx = Math.RandomInt(0, 4);
		if (idx == 0)
			PlayDoomOneShot(DOOM_EVENT_PICKUP_ITEM1);
		else if (idx == 1)
			PlayDoomOneShot(DOOM_EVENT_PICKUP_ITEM2);
		else if (idx == 2)
			PlayDoomOneShot(DOOM_EVENT_PICKUP_ITEM3);
		else
			PlayDoomOneShot(DOOM_EVENT_PICKUP_ITEM4);
	}

	//------------------------------------------------------------------------------------------------
	protected void PlayEnemyHitSound()
	{
		float now = GetDoomAudioTime();
		if (now < m_fNextEnemyPainSoundTime)
			return;

		m_fNextEnemyPainSoundTime = now + DOOM_ENEMY_PAIN_SOUND_COOLDOWN;
		if (m_hEnemyPainSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hEnemyPainSound, false, 0.02);
			m_hEnemyPainSound = AudioHandle.Invalid;
		}

		int idx = Math.RandomInt(0, 4);
		string eventName = DOOM_EVENT_ENEMY_HIT3;
		if (idx == 0)
			eventName = DOOM_EVENT_ENEMY_HIT0;
		else if (idx == 1)
			eventName = DOOM_EVENT_ENEMY_HIT1;
		else if (idx == 2)
			eventName = DOOM_EVENT_ENEMY_HIT2;

		m_hEnemyPainSound = PlayDoomOneShot(eventName);
	}

	//------------------------------------------------------------------------------------------------
	protected void PlayEnemyDeathSound()
	{
		float now = GetDoomAudioTime();
		if (now < m_fNextEnemyDeathSoundTime)
			return;

		m_fNextEnemyDeathSoundTime = now + DOOM_ENEMY_DEATH_SOUND_COOLDOWN;
		if (m_hEnemyPainSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hEnemyPainSound, false, 0.02);
			m_hEnemyPainSound = AudioHandle.Invalid;
		}

		if (m_hEnemyDeathSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hEnemyDeathSound, false, 0.04);
			m_hEnemyDeathSound = AudioHandle.Invalid;
		}

		int idx = Math.RandomInt(0, 5);
		string eventName = DOOM_EVENT_ENEMY_DEATH4;
		if (idx == 0)
			eventName = DOOM_EVENT_ENEMY_DEATH0;
		else if (idx == 1)
			eventName = DOOM_EVENT_ENEMY_DEATH1;
		else if (idx == 2)
			eventName = DOOM_EVENT_ENEMY_DEATH2;
		else if (idx == 3)
			eventName = DOOM_EVENT_ENEMY_DEATH3;

		m_hEnemyDeathSound = PlayDoomOneShot(eventName);
	}

	//------------------------------------------------------------------------------------------------
	protected void PlayPlayerHitSound()
	{
		float now = GetDoomAudioTime();
		if (now < m_fNextPlayerPainSoundTime)
			return;

		m_fNextPlayerPainSoundTime = now + DOOM_PLAYER_PAIN_SOUND_COOLDOWN;
		if (m_hPlayerPainSound != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSoundFadeOut(m_hPlayerPainSound, false, 0.02);
			m_hPlayerPainSound = AudioHandle.Invalid;
		}

		int idx = Math.RandomInt(0, 4);
		string eventName = DOOM_EVENT_PLAYER_HIT3;
		if (idx == 0)
			eventName = DOOM_EVENT_PLAYER_HIT0;
		else if (idx == 1)
			eventName = DOOM_EVENT_PLAYER_HIT1;
		else if (idx == 2)
			eventName = DOOM_EVENT_PLAYER_HIT2;

		m_hPlayerPainSound = PlayDoomOneShot(eventName);
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuOpen()
	{
		m_Root = GetRootWidget();
		if (!m_Root)
			return;

		m_Handlers = new array<ref ScriptedWidgetEventHandler>();
		ApplyDoomFontRecursive(m_Root);

		Widget playButton = m_Root.FindAnyWidget(WIDGET_PLAY_BUTTON);
		Widget quitButton = m_Root.FindAnyWidget(WIDGET_QUIT_BUTTON);
		Widget creditsButton = m_Root.FindAnyWidget(WIDGET_CREDITS_BUTTON);
		BindButton(playButton, "play");
		BindButton(quitButton, "quit");
		BindButton(creditsButton, "credits");

		if (playButton)
		{
			WorkspaceWidget workspace = GetGame().GetWorkspace();
			if (workspace)
				workspace.SetFocusedWidget(playButton, true);
		}

		Widget canvasWidget = m_Root.FindAnyWidget(WIDGET_CANVAS);
		if (canvasWidget)
		{
			m_wCanvas = CanvasWidget.Cast(canvasWidget);
			if (!m_wCanvas)
				Print("[DOOM] DoomCanvas cast failed", LogLevel.WARNING);
		}
		else
		{
			Print("[DOOM] DoomCanvas widget not found", LogLevel.WARNING);
		}

		m_wCenterOverlay = m_Root.FindAnyWidget(WIDGET_CENTER_OVERLAY);
		m_wMenuLogo = m_Root.FindAnyWidget(WIDGET_MENU_LOGO);
		m_wMenuLogoShadow = m_Root.FindAnyWidget(WIDGET_MENU_LOGO_SHADOW);
		m_wBackground   = m_Root.FindAnyWidget(WIDGET_BACKGROUND);
		m_wTitleText    = m_Root.FindAnyWidget(WIDGET_TITLE_TEXT);
		m_wSubtitleText = m_Root.FindAnyWidget(WIDGET_SUBTITLE_TEXT);
		m_wHeroImage    = m_Root.FindAnyWidget(WIDGET_HERO_IMG);

		// The layout's `Visible 0` attribute is unrecognised by the parser (`Unknown
		// keyword/data 'Visible'` warnings in engine log) — so TitleText/SubtitleText/
		// DoomGuyHero come up visible. Force them off. Background+MenuLogo come up
		// without their image (also a parser quirk for some assets) — force-load via API.
		if (m_wTitleText)    m_wTitleText.SetVisible(false);
		if (m_wSubtitleText) m_wSubtitleText.SetVisible(false);
		if (m_wHeroImage)    m_wHeroImage.SetVisible(false);
		if (m_wBackground)
		{
			ImageWidget bgImg = ImageWidget.Cast(m_wBackground);
			if (bgImg)
				bgImg.LoadImageTexture(0, BG_IMAGE_PATH);
			m_wBackground.SetVisible(true);
		}
		if (m_wMenuLogo)
		{
			ImageWidget logoImg = ImageWidget.Cast(m_wMenuLogo);
			if (logoImg)
				logoImg.LoadImageTexture(0, MENU_LOGO_IMAGE_PATH);
		}
		if (m_wMenuLogoShadow)
		{
			ImageWidget shadowImg = ImageWidget.Cast(m_wMenuLogoShadow);
			if (shadowImg)
				shadowImg.LoadImageTexture(0, MENU_LOGO_IMAGE_PATH);
		}

		m_wHudScoreText = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_SCORE_TEXT));
		m_wHudKillsText = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_KILLS_TEXT));
		m_wHudDeathText = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_DEATH_TEXT));
		m_wHudFpsText     = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_FPS_TEXT));
		ApplyDoomFont(m_wHudFpsText);
		m_wHudConsoleText = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_CONSOLE_TEXT));
		m_wHudConsoleBg   = m_Root.FindAnyWidget(WIDGET_HUD_CONSOLE_BG);
		m_wHudConsoleEdit = EditBoxWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_CONSOLE_EDIT));
		// Layout no longer carries Visible/PlaceholderText/Text — set them here.
		if (m_wHudConsoleBg)   m_wHudConsoleBg.SetVisible(false);
		if (m_wHudConsoleText) m_wHudConsoleText.SetVisible(false);
		if (m_wHudConsoleEdit)
		{
			m_wHudConsoleEdit.SetVisible(false);
			m_wHudConsoleEdit.SetPlaceholderText("enter cheat...");
		}
		m_wCreditsLine  = m_Root.FindAnyWidget(WIDGET_CREDITS_LINE);
		ApplyDoomFont(m_wHudScoreText);
		ApplyDoomFont(m_wHudKillsText);
		ApplyDoomFont(m_wHudDeathText);
		ApplyDoomFont(m_wHudConsoleText);

		// arghstbar stat readout widgets
		m_wHudAmmoText   = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_AMMO_TEXT));
		m_wHudHealthText = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_HEALTH_TEXT));
		m_wHudFragsText  = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_FRAGS_TEXT));
		m_wHudArmorText  = RichTextWidget.Cast(m_Root.FindAnyWidget(WIDGET_HUD_ARMOR_TEXT));
		ApplyDoomFont(m_wHudAmmoText);
		ApplyDoomFont(m_wHudHealthText);
		ApplyDoomFont(m_wHudFragsText);
		ApplyDoomFont(m_wHudArmorText);

		// Drop shadow on all HUD text readouts (script-only; no layout change).
		ApplyHudTextShadow(m_wHudScoreText);
		ApplyHudTextShadow(m_wHudKillsText);
		ApplyHudTextShadow(m_wHudDeathText);
		ApplyHudTextShadow(m_wHudFpsText);
		ApplyHudTextShadow(m_wHudConsoleText);
		ApplyHudTextShadow(m_wHudAmmoText);
		ApplyHudTextShadow(m_wHudHealthText);
		ApplyHudTextShadow(m_wHudFragsText);
		ApplyHudTextShadow(m_wHudArmorText);
		if (m_wHudAmmoText)   m_wHudAmmoText.SetVisible(false);
		if (m_wHudHealthText) m_wHudHealthText.SetVisible(false);
		if (m_wHudFragsText)  m_wHudFragsText.SetVisible(false);
		if (m_wHudArmorText)  m_wHudArmorText.SetVisible(false);

		SetHudTextVisible(false);
		CaptureInput(true);

		m_InputManager = GetGame().GetInputManager();
		if (m_InputManager)
		{
			m_InputManager.AddActionListener(UIConstants.MENU_ACTION_BACK, EActionTrigger.DOWN, OnBackAction);
			m_InputManager.AddActionListener("MouseLeft",     EActionTrigger.DOWN, OnFirePressed);
			m_InputManager.AddActionListener("MouseRight",    EActionTrigger.DOWN, OnADSPressed);
			m_InputManager.AddActionListener(INPUT_MENU_TAB_RIGHT, EActionTrigger.DOWN, OnUsePressed);
			m_InputManager.AddActionListener(INPUT_MOUSE_X_REL, EActionTrigger.VALUE, OnMouseXRelValue);
			m_InputManager.AddActionListener(INPUT_MOUSE_X, EActionTrigger.VALUE, OnMouseXValue);
			m_InputManager.AddActionListener(INPUT_MENU_UP, EActionTrigger.DOWN, OnMenuUpPressed);
			m_InputManager.AddActionListener(INPUT_MENU_UP, EActionTrigger.UP, OnMenuUpReleased);
			m_InputManager.AddActionListener(INPUT_MENU_DOWN, EActionTrigger.DOWN, OnMenuDownPressed);
			m_InputManager.AddActionListener(INPUT_MENU_DOWN, EActionTrigger.UP, OnMenuDownReleased);
			m_InputManager.AddActionListener(INPUT_MENU_LEFT, EActionTrigger.DOWN, OnMenuLeftPressed);
			m_InputManager.AddActionListener(INPUT_MENU_LEFT, EActionTrigger.UP, OnMenuLeftReleased);
			m_InputManager.AddActionListener(INPUT_MENU_RIGHT, EActionTrigger.DOWN, OnMenuRightPressed);
			m_InputManager.AddActionListener(INPUT_MENU_RIGHT, EActionTrigger.UP, OnMenuRightReleased);
			m_InputManager.AddActionListener(INPUT_WEAPON_SLOT_1, EActionTrigger.DOWN, OnWeaponSlot1);
			m_InputManager.AddActionListener(INPUT_WEAPON_SLOT_2, EActionTrigger.DOWN, OnWeaponSlot2);
			m_InputManager.AddActionListener(INPUT_WEAPON_SLOT_3, EActionTrigger.DOWN, OnWeaponSlot3);
			m_InputManager.AddActionListener(INPUT_WEAPON_SLOT_4, EActionTrigger.DOWN, OnWeaponSlot4);
			#ifdef WORKBENCH
				m_InputManager.AddActionListener(UIConstants.MENU_ACTION_BACK_WB, EActionTrigger.DOWN, OnBackAction);
			#endif
		}

		BuildShadeTables();
		m_eState = DOOM_MenuState.LAUNCHER;
		ShowMenuArt(true);
		// Ensure menu chrome is visible on first open — the layout's Visible flags can be flaky
		// across world reloads (the canvas can end up overlaying with stale draw state).
		if (m_wCenterOverlay)
			m_wCenterOverlay.SetVisible(true);
		if (m_wCreditsLine)
			m_wCreditsLine.SetVisible(true);
		if (m_wCanvas)
		{
			ref array<ref CanvasWidgetCommand> emptyCmds = new array<ref CanvasWidgetCommand>();
			m_wCanvas.SetDrawCommands(emptyCmds);
		}
		StartDoomMusic();
		GetGame().GetCallqueue().CallLater(OnTick, 0, true);
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuFocusGained()
	{
		// Returning from a menu opened on top (e.g. the cracktro): resume menu music.
		// StartDoomMusic() is idempotent (guards on m_bDoomMusicStarted).
		StartDoomMusic();
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuClose()
	{
		GetGame().GetCallqueue().Remove(OnTick);
		StopDoomTransientSounds();
		StopDoomMusic();
		WidgetManager.SetCursor(0);

		if (m_wCanvas)
		{
			ref array<ref CanvasWidgetCommand> empty = new array<ref CanvasWidgetCommand>();
			m_wCanvas.SetDrawCommands(empty);
		}

		if (m_InputManager)
		{
			ActivateGameplayInputBindings(0);
			m_InputManager.RemoveActionListener(UIConstants.MENU_ACTION_BACK, EActionTrigger.DOWN, OnBackAction);
			m_InputManager.RemoveActionListener("MouseLeft",     EActionTrigger.DOWN, OnFirePressed);
			m_InputManager.RemoveActionListener("MouseRight",    EActionTrigger.DOWN, OnADSPressed);
			m_InputManager.RemoveActionListener(INPUT_MENU_TAB_RIGHT, EActionTrigger.DOWN, OnUsePressed);
			m_InputManager.RemoveActionListener(INPUT_MOUSE_X_REL, EActionTrigger.VALUE, OnMouseXRelValue);
			m_InputManager.RemoveActionListener(INPUT_MOUSE_X, EActionTrigger.VALUE, OnMouseXValue);
			m_InputManager.RemoveActionListener(INPUT_MENU_UP, EActionTrigger.DOWN, OnMenuUpPressed);
			m_InputManager.RemoveActionListener(INPUT_MENU_UP, EActionTrigger.UP, OnMenuUpReleased);
			m_InputManager.RemoveActionListener(INPUT_MENU_DOWN, EActionTrigger.DOWN, OnMenuDownPressed);
			m_InputManager.RemoveActionListener(INPUT_MENU_DOWN, EActionTrigger.UP, OnMenuDownReleased);
			m_InputManager.RemoveActionListener(INPUT_MENU_LEFT, EActionTrigger.DOWN, OnMenuLeftPressed);
			m_InputManager.RemoveActionListener(INPUT_MENU_LEFT, EActionTrigger.UP, OnMenuLeftReleased);
			m_InputManager.RemoveActionListener(INPUT_MENU_RIGHT, EActionTrigger.DOWN, OnMenuRightPressed);
			m_InputManager.RemoveActionListener(INPUT_MENU_RIGHT, EActionTrigger.UP, OnMenuRightReleased);
			m_InputManager.RemoveActionListener(INPUT_WEAPON_SLOT_1, EActionTrigger.DOWN, OnWeaponSlot1);
			m_InputManager.RemoveActionListener(INPUT_WEAPON_SLOT_2, EActionTrigger.DOWN, OnWeaponSlot2);
			m_InputManager.RemoveActionListener(INPUT_WEAPON_SLOT_3, EActionTrigger.DOWN, OnWeaponSlot3);
			m_InputManager.RemoveActionListener(INPUT_WEAPON_SLOT_4, EActionTrigger.DOWN, OnWeaponSlot4);
			#ifdef WORKBENCH
				m_InputManager.RemoveActionListener(UIConstants.MENU_ACTION_BACK_WB, EActionTrigger.DOWN, OnBackAction);
			#endif
		}

		CaptureInput(false);
		ResetHeldMovementInput();

		m_wCanvas = null;
		m_wCenterOverlay = null;
		m_wMenuLogo = null;
		m_wMenuLogoShadow = null;
		m_fMenuLogoAnimTime = 0;
		m_fPrevMenuTickTime = 0;
		m_wHudFpsText = null;
		m_fFpsSmoothed = 0;
		m_fFrameMsSmoothed = 0;
		m_wHudConsoleText = null;
		m_wHudConsoleBg = null;
		m_wHudConsoleEdit = null;
		m_bConsoleEditWasInWriteMode = false;
		m_wBackground = null;
		m_wTitleText = null;
		m_wSubtitleText = null;
		m_wHeroImage = null;
		m_wHudScoreText = null;
		m_wHudKillsText = null;
		m_wHudDeathText = null;
		m_wHudAmmoText = null;
		m_wHudHealthText = null;
		m_wHudFragsText = null;
		m_wHudArmorText = null;
		m_wCreditsLine = null;
		m_aDrawCommands = null;
		m_aShadeEW = null;
		m_aShadNS = null;
		m_aWallTextures = null;
		// m_aHudDigits, m_aHudFaceCenter/Left/Right/Kill/Evil no longer allocated (arghstbar path)
		m_aHudDigits = null;
		m_aHudFaceCenter = null;
		m_aHudFaceLeft = null;
		m_aHudFaceRight = null;
		m_aHudFaceKill = null;
		m_aHudFaceEvil = null;
		m_aZBuffer = null;
		m_aMap = null;
		m_aFloorMap = null;
		m_aFenceH = null;
		m_aFenceV = null;
		m_aDoorCells = null;
		m_aDoorOpening = null;
		m_aDoorOpen = null;
		m_aThings = null;
		m_aEnemies = null;
		m_aEnemyStats = null;
		m_aEnemyWalk = null;
		m_aEnemyWalkAlt = null;
		m_aEnemyAttack = null;
		m_aEnemyPain = null;
		m_aEnemyDeath = null;
			m_aFloorTextures = null;
			m_pSkyTexture = null;
			m_pMountainHorizonTexture = null;
			m_pShotgunIdleTexture = null;
		m_pShotgunFireTexture = null;
		m_pShotgunPumpTexture = null;
		m_pShotgunAdsIdleTexture = null;
		m_pShotgunAdsFireTexture = null;
		m_pShotgunAdsPumpTexture = null;
		m_pShotgunMuzzleTexture = null;
		m_pM9HipIdleTexture = null;
		m_pM9HipFireTexture = null;
		m_pM9AdsIdleTexture = null;
		m_pM9AdsFireTexture = null;
		m_pM9MuzzleTexture = null;
		m_pAKIdleTexture = null;
		m_pAKFireHipTexture = null;
		m_pAKAdsIdleTexture = null;
		m_pAKAdsFireTexture = null;
		m_pAKMuzzleTexture = null;
		m_pM4IdleTexture = null;
		m_pM4HipFireTexture = null;
		m_pM4AdsIdleTexture = null;
		m_pM4AdsFireTexture = null;
		m_pM4MuzzleTexture = null;
		m_pM9AmmoBoxTexture = null;
		m_pAKAmmoBoxTexture = null;
		m_pM4AmmoBoxTexture = null;
		m_pAKGunDropTexture = null;
		m_pM4GunDropTexture = null;
		m_pHealthItemTexture = null;
		m_pArmorItemTexture = null;
		m_bIsADS = false;
		m_fBobPhase = 0;
		m_Handlers = null;
		m_InputManager = null;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnBackAction()
	{
		if (m_eState == DOOM_MenuState.PLAYING)
		{
			EnterLauncherState();
			return;
		}

		Close();
	}

	//------------------------------------------------------------------------------------------------
	protected void ResetHeldMovementInput()
	{
		m_fMenuUpInputHeld = 0;
		m_fMenuDownInputHeld = 0;
		m_fMenuLeftInputHeld = 0;
		m_fMenuRightInputHeld = 0;
	}

	//------------------------------------------------------------------------------------------------
	void OnFirePressed()
	{
		if (m_eState != DOOM_MenuState.PLAYING)
			return;

		TryFireWeapon();
	}

	//------------------------------------------------------------------------------------------------
	// Right-mouse TOGGLE: each press flips ADS on/off.
	// Only active for ARGH weapons (M9, AK, M4, SHOTGUN); PISTOL ignores it.
	void OnADSPressed()
	{
		if (m_eState != DOOM_MenuState.PLAYING)
			return;
		if (IsPlayerDead())
			return;

		if (m_eWeapon == DOOM_WeaponType.M9 || m_eWeapon == DOOM_WeaponType.AK || m_eWeapon == DOOM_WeaponType.M4 || m_eWeapon == DOOM_WeaponType.SHOTGUN)
			m_bIsADS = !m_bIsADS;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuUpPressed()
	{
		m_fMenuUpInputHeld = 1.0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuUpReleased()
	{
		m_fMenuUpInputHeld = 0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuDownPressed()
	{
		m_fMenuDownInputHeld = 1.0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuDownReleased()
	{
		m_fMenuDownInputHeld = 0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuLeftPressed()
	{
		m_fMenuLeftInputHeld = 1.0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuLeftReleased()
	{
		m_fMenuLeftInputHeld = 0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuRightPressed()
	{
		m_fMenuRightInputHeld = 1.0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMenuRightReleased()
	{
		m_fMenuRightInputHeld = 0;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnUsePressed()
	{
		if (m_eState != DOOM_MenuState.PLAYING)
			return;
		if (m_bConsoleOpen || IsPlayerDead())
			return;

		TryUseDoor();
	}

	//------------------------------------------------------------------------------------------------
	protected void OnWeaponSlot1()
	{
		SelectWeaponSlot(1);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnWeaponSlot2()
	{
		SelectWeaponSlot(2);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnWeaponSlot3()
	{
		SelectWeaponSlot(3);
	}

	//------------------------------------------------------------------------------------------------
	protected void OnWeaponSlot4()
	{
		SelectWeaponSlot(4);
	}

	//------------------------------------------------------------------------------------------------
	protected void SelectWeaponSlot(int slot)
	{
		if (m_eState != DOOM_MenuState.PLAYING)
			return;
		if (m_bConsoleOpen || IsPlayerDead())
			return;

		if (slot == 1)
		{
			if (m_bHasM9 && m_eWeapon != DOOM_WeaponType.M9)
			{
				m_eWeapon = DOOM_WeaponType.M9;
				m_bIsADS = false;
			}
			return;
		}

		if (slot == 2)
		{
			if (m_eWeapon != DOOM_WeaponType.SHOTGUN)
			{
				m_eWeapon = DOOM_WeaponType.SHOTGUN;
				m_bIsADS = false;
			}
			return;
		}

		if (slot == 3)
		{
			if (m_bHasAK && m_eWeapon != DOOM_WeaponType.AK)
			{
				m_eWeapon = DOOM_WeaponType.AK;
				m_bIsADS = false;
			}
			return;
		}

		if (slot == 4)
		{
			if (m_bHasM4 && m_eWeapon != DOOM_WeaponType.M4)
			{
				m_eWeapon = DOOM_WeaponType.M4;
				m_bIsADS = false;
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMouseXRelValue(float value = 0.0, EActionTrigger reason = 0, string actionName = string.Empty)
	{
		if (m_eState != DOOM_MenuState.PLAYING)
			return;
		if (m_bConsoleOpen)
			return;

		if (Math.AbsFloat(value) > 0.001)
			m_bMouseRelActive = true;
		m_fMouseTurnAccum += value;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnMouseXValue(float value = 0.0, EActionTrigger reason = 0, string actionName = string.Empty)
	{
		if (m_eState != DOOM_MenuState.PLAYING)
		{
			m_bMouseAbsPrimed = false;
			return;
		}
		if (m_bConsoleOpen)
			return;
		if (m_bMouseRelActive)
			return;

		if (!m_bMouseAbsPrimed)
		{
			m_fMouseAbsLastX = value;
			m_bMouseAbsPrimed = true;
			return;
		}
		if (m_bIgnoreNextMouseAbs)
		{
			m_fMouseAbsLastX = value;
			m_bIgnoreNextMouseAbs = false;
			return;
		}

		float delta = value - m_fMouseAbsLastX;
		m_fMouseAbsLastX = value;
		if (Math.AbsFloat(delta) > 0.001)
			m_fMouseTurnAccum += delta;
	}

	//------------------------------------------------------------------------------------------------
	protected void EnterLauncherState()
	{
		m_eState = DOOM_MenuState.LAUNCHER;
		ActivateGameplayInputBindings(0);
		ResetHeldMovementInput();
		ResetMouseTurnInput();
		WidgetManager.SetCursor(0);

		if (m_wCenterOverlay)
			m_wCenterOverlay.SetVisible(true);
		if (m_wCreditsLine)
			m_wCreditsLine.SetVisible(true);
		ShowMenuArt(true);
		SetHudTextVisible(false);

		if (m_wCanvas)
		{
			ref array<ref CanvasWidgetCommand> empty = new array<ref CanvasWidgetCommand>();
			m_wCanvas.SetDrawCommands(empty);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void EnterPlayingState()
	{
		if (!m_wCanvas)
		{
			Print("[DOOM] Cannot enter PLAYING - no canvas widget", LogLevel.WARNING);
			return;
		}

		m_wCanvas.GetScreenSize(m_fCanvasW, m_fCanvasH);
		if (m_fCanvasW <= 0 || m_fCanvasH <= 0)
		{
			GetGame().GetCallqueue().CallLater(EnterPlayingState, 16, false);
			return;
		}

		m_eState = DOOM_MenuState.PLAYING;
		ResetHeldMovementInput();
		LoadWallTextures();
		LoadFlatTextures();
		LoadSpriteTextures();
		LoadGraphicTextures();
		BuildLevel();

		WorkspaceWidget workspace = GetGame().GetWorkspace();
		if (workspace)
		{
			float screenW, screenH;
			workspace.GetScreenSize(screenW, screenH);
			m_iScreenCenterX = (int)(screenW * 0.5);
			m_iScreenCenterY = (int)(screenH * 0.5);
		}
		else
		{
			m_iScreenCenterX = 960;
			m_iScreenCenterY = 540;
		}

		WidgetManager.SetCursor(12);
		ActivateGameplayInputBindings(int.MAX);
		ResetMouseTurnInput();
		CenterMouseCursor();

		if (m_wCenterOverlay)
			m_wCenterOverlay.SetVisible(false);
		if (m_wCreditsLine)
			m_wCreditsLine.SetVisible(false);
		ShowMenuArt(false);
		SetHudTextVisible(true);

		m_fPrevTickTime = GetGame().GetWorld().GetWorldTime();
		m_fDt = 0.016;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnTick()
	{
		KeepCapturedCharacterStill();

		if (m_eState == DOOM_MenuState.LAUNCHER)
		{
			// Menu music plays while the launcher is shown, but yields to the cracktro's
			// track while the credits demo is open on top (polled — robust vs focus events).
			if (DOOM_CracktroMenu.s_bActive)
				StopDoomMusic();
			else
				StartDoomMusic();
			UpdateLauncherAnimation();
			return;
		}

		if (m_eState != DOOM_MenuState.PLAYING)
			return;

		if (!m_wCanvas)
			return;

		float nowMs = GetGame().GetWorld().GetWorldTime();
		float dtRaw = (nowMs - m_fPrevTickTime) * 0.001;
		m_fPrevTickTime = nowMs;
		if (dtRaw < 0.001) dtRaw = 0.016;
		if (dtRaw > 0.1) dtRaw = 0.1;
		m_fDt = dtRaw;

		m_wCanvas.GetScreenSize(m_fCanvasW, m_fCanvasH);
		if (m_fCanvasW <= 0 || m_fCanvasH <= 0)
			return;

		UpdateMovement();
		// UpdateMovement() polls UpdateConsole() first. If the console is open, freeze the world:
		// skip all simulation + raycast so the last frame stays on screen and the grey console box
		// + buffer text sit on top of a paused game.
		if (m_bConsoleOpen)
			return;
		UpdateDoors();
		UpdatePickups();
		UpdateEnemies();
		UpdateWeaponTimers();
		DrawFrame();
	}

	// ──────────────────────────────────────────────────────────────────────────────────────────────
	// JSON Level Loader
	// Reads $profile:DOOM/doom_island_tile_plan.json written by the tile plan editor.
	// Returns true if the level was fully loaded and applied; false on any failure (missing file,
	// bad mapSize, parse error) so BuildLevel() can fall back to its hardcoded body.
	// ──────────────────────────────────────────────────────────────────────────────────────────────

	protected static const string JSON_LEVEL_PATH = "$profile:DOOM/doom_island_tile_plan.json";
	protected static const string JSON_LEVEL_PATH_COMPAT = "$profile:/DOOM/doom_island_tile_plan.json";
	protected static const string JSON_LEVEL_PROFILE_DIR = "$profile:DOOM";
	protected static const string JSON_LEVEL_PATH_PACKED_DEFAULT = "{A13F4B0E5D8C9201}Docs/doom_island_tile_plan_default.json";

	// Map editor string tile IDs → internal int constants.
	protected int FloorIdFromString(string id)
	{
		if (id == "grass")            return FLOOR_GRASS;
		if (id == "concrete")         return FLOOR_CONCRETE;
		if (id == "dirt")             return FLOOR_DIRT;
		if (id == "water")            return FLOOR_WATER;
		if (id == "floor_psky")       return FLOOR_PSKY;
		if (id == "grass2")           return FLOOR_GRASS2;
		if (id == "dirt2")            return FLOOR_DIRT2;
		if (id == "concrete_garage")  return FLOOR_GARAGE_CONCRETE;
		if (id == "garage_concrete")  return FLOOR_GARAGE_CONCRETE;
		if (id == "carpet_building")  return FLOOR_CARPET_BUILDING;
		if (id == "floor_carpet")     return FLOOR_CARPET_BUILDING;
		if (id == "tile_round")       return FLOOR_TILE_ROUND;
		if (id == "tiles")            return FLOOR_TILES;
		if (id == "floor_tiles")      return FLOOR_TILES;
		return FLOOR_GRASS; // unknown → grass, keeps map valid
	}

	protected int WallIdFromString(string id)
	{
		if (id == "wall_border")       return TEX_BORDER;
		if (id == "wall_border_alpha") return TEX_BORDER_ALPHA;
		if (id == "wall_building")     return TEX_BASE;
		if (id == "wall_camo")         return TEX_STONE;
		if (id == "wall_cover")        return TEX_BASE;
		if (id == "wall_concrete")     return TEX_CONCRETE_WALL;
		if (id == "wall_wood")         return TEX_WOODEN_WALL;
		if (id == "wall_fence")        return TEX_WIRED_FENCE;
		if (id == "wall_armapbr")      return TEX_ARMAPBR_WALL;
		if (id == "wall_garage_outside") return TEX_GARAGE_OUTSIDE;
		if (id == "wall_garage_inside") return TEX_GARAGE_INSIDE;
		if (id == "wall_barn_mixed")   return TEX_BARN_MIXED;
		if (id == "wall_house_inside") return TEX_HOUSE_INSIDE;
		if (id == "wall_house_wallpaper") return TEX_HOUSE_WALLPAPER;
		if (id == "wall_house_photo")  return TEX_HOUSE_PHOTO_WALL;
		if (id == "wall_mil_ext")      return TEX_MIL_CONCRETE_EXT;
		if (id == "wall_mil_panel")    return TEX_MIL_CONCRETE_PANEL;
		if (id == "wall_mil_inside")   return TEX_MIL_GREEN_INSIDE;
		if (id == "wall_mil_wall2_inside") return TEX_MIL_WALL2_INSIDE;
		if (id == "wall_mil_wall2_outside") return TEX_MIL_WALL2_OUTSIDE;
		if (id == "wall_mil_window_inside") return TEX_MIL_WINDOW_INSIDE;
		return 0; // empty / wall_none
	}

	//------------------------------------------------------------------------------------------------
	protected int ClampJsonMapDimension(int value)
	{
		if (value < 8)
			return 8;
		if (value > 256)
			return 256;
		return value;
	}

	//------------------------------------------------------------------------------------------------
	protected int MapCellCount()
	{
		return m_iMapWidth * m_iMapHeight;
	}

	//------------------------------------------------------------------------------------------------
	protected int MapIndex(int x, int y)
	{
		return y * m_iMapWidth + x;
	}

	//------------------------------------------------------------------------------------------------
	protected int FenceHIndex(int x, int yBoundary)
	{
		return yBoundary * m_iMapWidth + x;
	}

	//------------------------------------------------------------------------------------------------
	protected int FenceVIndex(int xBoundary, int y)
	{
		return y * (m_iMapWidth + 1) + xBoundary;
	}

	//------------------------------------------------------------------------------------------------
	protected void InitMapArrays(int width, int height)
	{
		m_iMapWidth = ClampJsonMapDimension(width);
		m_iMapHeight = ClampJsonMapDimension(height);

		m_aMap = new array<int>();
		m_aFloorMap = new array<int>();
		m_aFenceH = new array<int>();
		m_aFenceV = new array<int>();
		m_aDoorCells = new array<int>();
		m_aDoorOpening = new array<int>();
		m_aDoorOpen = new array<float>();

		int cells = MapCellCount();
		for (int i = 0; i < cells; i++)
		{
			m_aMap.Insert(0);
			m_aFloorMap.Insert(FLOOR_GRASS);
			m_aDoorCells.Insert(0);
			m_aDoorOpening.Insert(0);
			m_aDoorOpen.Insert(0.0);
		}

		for (int fh = 0; fh < (m_iMapHeight + 1) * m_iMapWidth; fh++)
			m_aFenceH.Insert(0);
		for (int fv = 0; fv < m_iMapHeight * (m_iMapWidth + 1); fv++)
			m_aFenceV.Insert(0);
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsJsonFenceCell(array<int> walls, int x, int y)
	{
		if (!walls)
			return false;
		if (x < 0 || x >= m_iMapWidth || y < 0 || y >= m_iMapHeight)
			return false;

		return walls.Get(MapIndex(x, y)) == TEX_WIRED_FENCE;
	}

	//------------------------------------------------------------------------------------------------
	protected void AddFenceFromJsonMarker(array<int> walls, int x, int y)
	{
		bool left = IsJsonFenceCell(walls, x - 1, y);
		bool right = IsJsonFenceCell(walls, x + 1, y);
		bool up = IsJsonFenceCell(walls, x, y - 1);
		bool down = IsJsonFenceCell(walls, x, y + 1);

		bool horizontal = left || right;
		bool vertical = up || down;

		if (horizontal)
			SetFenceEdgeH(x, y);
		if (vertical)
			SetFenceEdgeV(x, y);
		if (!horizontal && !vertical)
			SetFenceEdgeH(x, y);
	}

	//------------------------------------------------------------------------------------------------
	protected int CountJsonRows(array<ref array<string>> layer)
	{
		if (!layer)
			return 0;
		return layer.Count();
	}

	//------------------------------------------------------------------------------------------------
	protected string GetJsonStringCell(array<ref array<string>> layer, int x, int y)
	{
		if (!layer)
			return "";
		if (y < 0 || y >= layer.Count())
			return "";

		ref array<string> row = layer.Get(y);
		if (!row)
			return "";
		if (x < 0 || x >= row.Count())
			return "";

		return row.Get(x);
	}

	//------------------------------------------------------------------------------------------------
	protected int MarkerCodeFromString(string val)
	{
		if (val == "door")             return 1;
		if (val == "spawn_ru")         return 2;
		if (val == "spawn_blu")        return 3;
		if (val == "spawn_zombie")     return 4;
		if (val == "spawn_goat")       return 4; // old maps: goat marker now becomes zombie
		if (val == "pickup")           return 5;
		if (val == "spawn_player")     return 6;
		if (val == "ammo_9mm")         return 7;
		if (val == "ammo_762")         return 8;
		if (val == "ammo_556")         return 9;
		if (val == "gun_ak")           return 10;
		if (val == "gun_m4")           return 11;
		if (val == "health")           return 12;
		if (val == "armor")            return 13;
		return 0;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsJsonFenceValue(string val)
	{
		if (val == "wall_fence")
			return true;
		if (val == "1")
			return true;
		if (val == "true")
			return true;
		return false;
	}

	protected bool LoadLevelFromJson(string path)
	{
		Print("[DOOM] Trying JSON level path: " + path, LogLevel.DEBUG);

		if (!FileIO.FileExists(path))
		{
			Print("[DOOM] JSON level not found at: " + path, LogLevel.DEBUG);
			return false;
		}

		JsonLoadContext loadContext = new JsonLoadContext();
		if (!loadContext.LoadFromFile(path))
		{
			Print("[DOOM] JSON level rejected, parser could not load file: " + path, LogLevel.WARNING);
			return false;
		}

		DOOM_TilePlanJson tilePlan = new DOOM_TilePlanJson();
		tilePlan.floors = new array<ref array<string>>();
		tilePlan.walls = new array<ref array<string>>();
		tilePlan.markers = new array<ref array<string>>();
		tilePlan.fenceH = new array<ref array<string>>();
		tilePlan.fenceV = new array<ref array<string>>();
		loadContext.ReadValue("version", tilePlan.version);
		loadContext.ReadValue("mapSize", tilePlan.mapSize);
		loadContext.ReadValue("mapWidth", tilePlan.mapWidth);
		loadContext.ReadValue("mapHeight", tilePlan.mapHeight);
		loadContext.ReadValue("floors", tilePlan.floors);
		loadContext.ReadValue("walls", tilePlan.walls);
		loadContext.ReadValue("markers", tilePlan.markers);
		loadContext.ReadValue("fenceH", tilePlan.fenceH);
		loadContext.ReadValue("fenceV", tilePlan.fenceV);

		int mapSize = tilePlan.mapSize;
		int mapWidth = tilePlan.mapWidth;
		int mapHeight = tilePlan.mapHeight;
		int version = tilePlan.version;
		if (mapWidth <= 0)
			mapWidth = mapSize;
		if (mapHeight <= 0)
			mapHeight = mapSize;
		if (mapWidth <= 0 || mapHeight <= 0)
		{
			Print("[DOOM] JSON level rejected, invalid dimensions in " + path + " mapSize=" + mapSize.ToString() + " width=" + tilePlan.mapWidth.ToString() + " height=" + tilePlan.mapHeight.ToString(), LogLevel.WARNING);
			return false;
		}

		int requestedWidth = mapWidth;
		int requestedHeight = mapHeight;
		mapWidth = ClampJsonMapDimension(mapWidth);
		mapHeight = ClampJsonMapDimension(mapHeight);
		if (mapWidth != requestedWidth || mapHeight != requestedHeight)
		{
			Print("[DOOM] JSON level dimensions clamped from " + requestedWidth.ToString() + "x" + requestedHeight.ToString()
				+ " to " + mapWidth.ToString() + "x" + mapHeight.ToString(), LogLevel.WARNING);
		}

		if (!tilePlan.floors || tilePlan.floors.Count() == 0)
		{
			Print("[DOOM] JSON level rejected, floors array is missing or empty: " + path, LogLevel.WARNING);
			return false;
		}
		if (!tilePlan.walls || tilePlan.walls.Count() == 0)
		{
			Print("[DOOM] JSON level rejected, walls array is missing or empty: " + path, LogLevel.WARNING);
			return false;
		}

		InitMapArrays(mapWidth, mapHeight);

		// Temp storage for the three layers
		array<int> jsonFloors = new array<int>();
		array<int> jsonWalls  = new array<int>();
		array<int> jsonMarkers = new array<int>(); // stores packed marker type (0=none, 1=door, 2=ru, 3=blu, 4=zombie, 5=pickup, 6=spawn_player)
		array<int> jsonFenceH = new array<int>();
		array<int> jsonFenceV = new array<int>();

		int expectedCells = MapCellCount();
		for (int fi = 0; fi < expectedCells; fi++)
		{
			jsonFloors.Insert(FLOOR_GRASS);
			jsonWalls.Insert(0);
			jsonMarkers.Insert(0);
		}
		for (int fhi = 0; fhi < (m_iMapHeight + 1) * m_iMapWidth; fhi++)
			jsonFenceH.Insert(0);
		for (int fvi = 0; fvi < m_iMapHeight * (m_iMapWidth + 1); fvi++)
			jsonFenceV.Insert(0);

		int floorRows = CountJsonRows(tilePlan.floors);
		int wallRows = CountJsonRows(tilePlan.walls);
		int markerRows = CountJsonRows(tilePlan.markers);
		int fenceHRows = CountJsonRows(tilePlan.fenceH);
		int fenceVRows = CountJsonRows(tilePlan.fenceV);

		if (floorRows < m_iMapHeight)
			Print("[DOOM] JSON level warning, floors rows " + floorRows.ToString() + " < map height " + m_iMapHeight.ToString() + ": " + path, LogLevel.WARNING);
		if (wallRows < m_iMapHeight)
			Print("[DOOM] JSON level warning, walls rows " + wallRows.ToString() + " < map height " + m_iMapHeight.ToString() + ": " + path, LogLevel.WARNING);
		if (markerRows == 0)
			Print("[DOOM] JSON level has no marker rows, player/enemy/thing markers will use defaults: " + path, LogLevel.DEBUG);
		if (fenceHRows == 0 && fenceVRows == 0)
			Print("[DOOM] JSON level has no fenceH/fenceV arrays, recovering legacy wall_fence cells from walls: " + path, LogLevel.DEBUG);

		for (int py = 0; py < m_iMapHeight; py++)
		{
			for (int px = 0; px < m_iMapWidth; px++)
			{
				int idx = MapIndex(px, py);
				jsonFloors.Set(idx, FloorIdFromString(GetJsonStringCell(tilePlan.floors, px, py)));
				jsonWalls.Set(idx, WallIdFromString(GetJsonStringCell(tilePlan.walls, px, py)));
				jsonMarkers.Set(idx, MarkerCodeFromString(GetJsonStringCell(tilePlan.markers, px, py)));
			}
		}

		for (int hy = 0; hy < m_iMapHeight + 1; hy++)
		{
			for (int hx = 0; hx < m_iMapWidth; hx++)
			{
				if (IsJsonFenceValue(GetJsonStringCell(tilePlan.fenceH, hx, hy)))
					jsonFenceH.Set(FenceHIndex(hx, hy), 1);
			}
		}

		for (int vy = 0; vy < m_iMapHeight; vy++)
		{
			for (int vx = 0; vx < m_iMapWidth + 1; vx++)
			{
				if (IsJsonFenceValue(GetJsonStringCell(tilePlan.fenceV, vx, vy)))
					jsonFenceV.Set(FenceVIndex(vx, vy), 1);
			}
		}

		// ── Apply to live map arrays ──
		// Arrays were already initialised before this call inside BuildLevel.
		for (int ci = 0; ci < expectedCells; ci++)
		{
			m_aFloorMap.Set(ci, jsonFloors.Get(ci));

			int wallVal = jsonWalls.Get(ci);
			if (wallVal > 0 && wallVal != TEX_WIRED_FENCE)
				m_aMap.Set(ci, wallVal);
			// walls = 0 means open cell; fences are boundary edges, not occupied cells.
		}

		for (int fci = 0; fci < expectedCells; fci++)
		{
			if (jsonWalls.Get(fci) == TEX_WIRED_FENCE)
			{
				int fx = IntRemainder(fci, m_iMapWidth);
				int fy = fci / m_iMapWidth;
				AddFenceFromJsonMarker(jsonWalls, fx, fy);
			}
		}
		for (int efh = 0; efh < (m_iMapHeight + 1) * m_iMapWidth; efh++)
		{
			if (jsonFenceH.Get(efh) != 0)
				m_aFenceH.Set(efh, 1);
		}
		for (int efv = 0; efv < m_iMapHeight * (m_iMapWidth + 1); efv++)
		{
			if (jsonFenceV.Get(efv) != 0)
				m_aFenceV.Set(efv, 1);
		}

		// Apply door markers
		int doorCount = 0;
		for (int di = 0; di < expectedCells; di++)
		{
			if (jsonMarkers.Get(di) == 1) // door
			{
				int dx = IntRemainder(di, m_iMapWidth);
				int dy = di / m_iMapWidth;
				if (IsValidDoorMarkerCell(dx, dy))
				{
					SetDoorCell(dx, dy);
					doorCount++;
				}
			}
		}

		// ── Build enemy stats table (same as hardcoded — stats don't come from JSON) ──
		m_aEnemyStats = new array<ref DOOM_EnemyStats>();
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 30, 1.0,  8.0, 1.2,  6, 0xFFFFFFFF)); // FNG
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 50, 0.4, 12.0, 1.6, 14, 0xFF8090FF)); // HEADGLITCHER
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 60, 1.4,  9.0, 0.9, 10, 0xFFFFA060)); // TAC_FLOPPA
		m_aEnemyStats.Insert(new DOOM_EnemyStats(110, 1.7,  0.9, 0.6, 18, 0xFFA07050)); // CAPYBARA
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 70, 1.0, 14.0, 1.1, 10, 0xFFFFFFFF)); // SERGEI
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 80, 1.0, 14.0, 1.1, 10, 0xFFFFFFFF)); // BLUFOR_SOLDIER
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 80, 1.10, 1.05, 0.85, 12, 0xFFFFFFFF)); // ZOMBIE

		// ── Spawn enemies and things from marker layer ──
		m_aEnemies = new array<ref DOOM_Enemy>();
		m_aThings  = new array<ref DOOM_Thing>();

		bool foundSpawn = false;

		for (int mi = 0; mi < expectedCells; mi++)
		{
			int code = jsonMarkers.Get(mi);
			if (code == 0 || code == 1) // 0=none, 1=door handled above
				continue;

			float ex = IntRemainder(mi, m_iMapWidth) + 0.5;
			float ey = (mi / m_iMapWidth) + 0.5;

			if (code == 6) // spawn_player
			{
				m_fPlayerX = ex;
				m_fPlayerY = ey;
				foundSpawn = true;
				continue;
			}

			if (code == 2) // spawn_ru → SERGEI
			{
				DOOM_Enemy e = new DOOM_Enemy(ex, ey, DOOM_EnemyType.SERGEI);
				DOOM_EnemyStats s = m_aEnemyStats.Get((int)DOOM_EnemyType.SERGEI);
				if (s) { e.m_iHealth = s.m_iMaxHealth; e.m_fAttackCooldown = s.m_fAttackCooldownMax; }
				m_aEnemies.Insert(e);
			}
			else if (code == 3) // spawn_blu → BLUFOR_SOLDIER
			{
				DOOM_Enemy e = new DOOM_Enemy(ex, ey, DOOM_EnemyType.BLUFOR_SOLDIER);
				DOOM_EnemyStats s = m_aEnemyStats.Get((int)DOOM_EnemyType.BLUFOR_SOLDIER);
				if (s) { e.m_iHealth = s.m_iMaxHealth; e.m_fAttackCooldown = s.m_fAttackCooldownMax; }
				m_aEnemies.Insert(e);
			}
			else if (code == 4) // spawn_zombie / legacy spawn_goat -> ZOMBIE
			{
				DOOM_Enemy e = new DOOM_Enemy(ex, ey, DOOM_EnemyType.ZOMBIE);
				DOOM_EnemyStats s = m_aEnemyStats.Get((int)DOOM_EnemyType.ZOMBIE);
				if (s) { e.m_iHealth = s.m_iMaxHealth; e.m_fAttackCooldown = s.m_fAttackCooldownMax; }
				m_aEnemies.Insert(e);
			}
			else if (code == 5) // pickup - generic editor marker, kept to custom health/armor only
			{
				// Old maps still contain generic "pickup" markers. Keep them useful without
				// spawning the legacy Freedoom ammo clip or barrel art.
				int pickupType;
				int parity = IntRemainder(IntRemainder(mi, m_iMapWidth) + mi / m_iMapWidth, 2);
				if (parity == 0)      pickupType = DOOM_ThingType.PICKUP_HEALTH;
				else                  pickupType = DOOM_ThingType.PICKUP_ARMOR;
				m_aThings.Insert(new DOOM_Thing(ex, ey, pickupType));
			}
			else if (code == 7)	// ammo_9mm
				m_aThings.Insert(new DOOM_Thing(ex, ey, DOOM_ThingType.PICKUP_M9_AMMO));
			else if (code == 8)	// ammo_762
				m_aThings.Insert(new DOOM_Thing(ex, ey, DOOM_ThingType.PICKUP_AK_AMMO));
			else if (code == 9)	// ammo_556
				m_aThings.Insert(new DOOM_Thing(ex, ey, DOOM_ThingType.PICKUP_M4_AMMO));
			else if (code == 10)	// gun_ak
				m_aThings.Insert(new DOOM_Thing(ex, ey, DOOM_ThingType.PICKUP_AK_GUN));
			else if (code == 11)	// gun_m4
				m_aThings.Insert(new DOOM_Thing(ex, ey, DOOM_ThingType.PICKUP_M4_GUN));
			else if (code == 12)	// health
				m_aThings.Insert(new DOOM_Thing(ex, ey, DOOM_ThingType.PICKUP_HEALTH));
			else if (code == 13)	// armor
				m_aThings.Insert(new DOOM_Thing(ex, ey, DOOM_ThingType.PICKUP_ARMOR));
		}

		// ── Player start: use spawn_player marker if found; fall back to (10.5, 37.5) ──
		if (!foundSpawn)
		{
			m_fPlayerX = Math.Min(m_iMapWidth - 1, 10) + 0.5;
			m_fPlayerY = Math.Min(m_iMapHeight - 1, 37) + 0.5;
		}
		m_fPlayerAngle = 0.0;
		m_iPlayerHealth = 100;
		m_iAmmo = 24;
		m_iShells = 8;
		m_iM9Ammo = 30;
		m_iAKAmmo = 0;	// AK locked until picked up
		m_iM4Ammo = 0;	// M4 locked until picked up
		m_bHasM9  = true;
		m_bHasAK  = false;
		m_bHasM4  = false;
		m_iArmor = 0;
		m_iKeys = 0;
		m_iKills = 0;
		m_iScore = 0;
		m_bUseWasDown = false;
		m_bGodMode = false;
		m_bConsoleOpen = false;
		m_sConsoleBuffer = "";
		if (!m_mConsoleKeyDown)
			m_mConsoleKeyDown = new map<int, bool>();
		m_bIsADS = false;
		m_fBobPhase = 0;
		m_eWeapon = DOOM_WeaponType.M9;
		m_fFireCooldown = 0;
		m_fWeaponFlash = 0;
		m_fDamageFlash = 0;
		m_iFaceLook = 0;
		m_iDamageFaceLook = 0;
		m_fFaceLookTimer = 0;
		m_iDeathMessageIdx = -1;

		SanitizeDisallowedConcreteBuildingWalls();
		SanitizeInteriorDetailPanels();

		string versionText = "";
		if (version >= 0)
			versionText = " (v" + version.ToString() + ")";

		Print("[DOOM] Loaded level from JSON path " + path + ": " + m_iMapWidth.ToString() + "x" + m_iMapHeight.ToString()
			+ ", rows floors/walls/markers/fenceH/fenceV="
			+ floorRows.ToString() + "/" + wallRows.ToString() + "/" + markerRows.ToString() + "/" + fenceHRows.ToString() + "/" + fenceVRows.ToString()
			+ ", " + m_aEnemies.Count().ToString() + " enemies"
			+ ", " + m_aThings.Count().ToString() + " things"
			+ ", " + doorCount.ToString() + " doors"
			+ ", spawn=(" + m_fPlayerX.ToString() + "," + m_fPlayerY.ToString() + ")"
			+ versionText);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected bool SeedDefaultLevelToProfile()
	{
		if (FileIO.FileExists(JSON_LEVEL_PATH) || FileIO.FileExists(JSON_LEVEL_PATH_COMPAT))
			return true;
		if (!FileIO.FileExists(JSON_LEVEL_PATH_PACKED_DEFAULT))
		{
			Print("[DOOM] Cannot seed profile map, shipped default JSON is missing: " + JSON_LEVEL_PATH_PACKED_DEFAULT, LogLevel.WARNING);
			return false;
		}

		FileIO.MakeDirectory(JSON_LEVEL_PROFILE_DIR);
		if (!FileIO.CopyFile(JSON_LEVEL_PATH_PACKED_DEFAULT, JSON_LEVEL_PATH))
		{
			Print("[DOOM] Failed to seed profile map from shipped default: " + JSON_LEVEL_PATH_PACKED_DEFAULT + " -> " + JSON_LEVEL_PATH, LogLevel.WARNING);
			return false;
		}

		Print("[DOOM] Seeded profile map from shipped default: " + JSON_LEVEL_PATH, LogLevel.NORMAL);
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void BuildLevel()
	{
		InitMapArrays(MAP_SIZE, MAP_SIZE);

		// ── JSON loader order ──
		// 1) Player/editor profile override.
		// 2) Profile override with older slash spelling.
		// 3) Seed the shipped Workshop default into the player's profile, then load it.
		// 4) Direct shipped Workshop fallback if profile copy fails.
		// 5) Fresh 128x128 generated island if no JSON can be loaded.
		if (LoadLevelFromJson(JSON_LEVEL_PATH))
			return;
		if (LoadLevelFromJson(JSON_LEVEL_PATH_COMPAT))
			return;
		if (SeedDefaultLevelToProfile() && LoadLevelFromJson(JSON_LEVEL_PATH))
			return;
		if (LoadLevelFromJson(JSON_LEVEL_PATH_PACKED_DEFAULT))
			return;

		if (BuildGeneratedRandomLevel(GENERATED_MAP_SIZE))
			return;

		Print("[DOOM] Using emergency hardcoded level (profile JSON and generator failed)", LogLevel.DEBUG);
		InitMapArrays(MAP_SIZE, MAP_SIZE);

		// ── Island ring layout (paint outermost first, innermost last) ──
		// Ring order: mountain wall → p-sky floor → water (4 deep) → dirt shore (1) → grass interior.
		// Coordinate convention confirmed: x = east axis (0=West edge, 63=East edge),
		//                                  y = south axis (0=North edge, 63=South edge).

		// 1. Grass everywhere — default interior floor, overwritten by rings below.
		SetFloorRect(0, 0, MAP_SIZE - 1, MAP_SIZE - 1, FLOOR_GRASS);

		// 2. Mountain walls — outermost perimeter ring (all four edges at y=0,63 and x=0,63).
		BuildDistantMountainWalls();

		// 3. P-sky floor ring — 1 cell inside the mountain wall on all sides (y=1,62, x=1,62).
		SetFloorRect(1, 1, 62, 1,  FLOOR_PSKY);   // North p-sky row
		SetFloorRect(1, 62, 62, 62, FLOOR_PSKY);  // South p-sky row
		SetFloorRect(1, 1, 1, 62,  FLOOR_PSKY);   // West p-sky column
		SetFloorRect(62, 1, 62, 62, FLOOR_PSKY);  // East p-sky column

		// 4. Water ring — 4 cells deep just inside p-sky (y=2..5, y=58..61, x=2..5, x=58..61).
		SetFloorRect(2, 2,  61, 5,  FLOOR_WATER); // North water band
		SetFloorRect(2, 58, 61, 61, FLOOR_WATER); // South water band
		SetFloorRect(2, 2,  5,  61, FLOOR_WATER); // West water band
		SetFloorRect(58, 2, 61, 61, FLOOR_WATER); // East water band

		// 5. Dirt shore ring — 1 cell just inside the water on all sides (y=6, y=57, x=6, x=57).
		SetFloorRect(6, 6,  57, 6,  FLOOR_DIRT);  // North dirt shore row
		SetFloorRect(6, 57, 57, 57, FLOOR_DIRT);  // South dirt shore row
		SetFloorRect(6, 6,  6,  57, FLOOR_DIRT);  // West dirt shore column
		SetFloorRect(57, 6, 57, 57, FLOOR_DIRT);  // East dirt shore column

		// 6. Alpha tree walls — North edge (y=6 row) and West edge (x=6 column) ONLY.
		//    South and East shores are open (no wall — dirt → water, player sees water beyond).
		SetWallLineH(7, 56, 6,  TEX_BORDER_ALPHA); // North shore tree wall
		SetWallLineV(6, 7,  56, TEX_BORDER_ALPHA); // West shore tree wall

		// 7. Grass interior — x=7..56, y=7..56 (50x50 usable cells, re-assert after shore paint).
		SetFloorRect(7, 7, 56, 56, FLOOR_GRASS);

		// ── Road / path dirt strips across the grass interior ──
		SetFloorRect(9, 30, 46, 31, FLOOR_DIRT2);
		SetFloorRect(7, 39, 56, 41, FLOOR_DIRT2);
		SetFloorRect(44, 14, 46, 41, FLOOR_DIRT2);
		SetFloorRect(29, 8, 32, 30, FLOOR_DIRT2);
		SetFloorRect(16, 48, 19, 56, FLOOR_DIRT2);

		// ── Demo structures: exterior shells use outside textures; room dividers use interior textures. ──
		// Garage / barn: large west-side vehicle bay with concrete floor and grimy inner divider.
		SetFloorRect(7, 17, 23, 30, FLOOR_DIRT2);
		SetWallRect(8, 18, 22, 29, TEX_GARAGE_OUTSIDE);
		SetDoorCell(15, 29);
		SetFloorRect(9, 19, 21, 28, FLOOR_GARAGE_CONCRETE);
		SetWallLineH(10, 20, 23, TEX_GARAGE_INSIDE);
		SetMapCell(15, 23, 0);
		SetWallLineV(18, 24, 28, TEX_BARN_MIXED);
		SetMapCell(18, 26, 0);

		// House: light exterior, carpet, wallpaper room split, and photo/window walls for close-up detail.
		SetFloorRect(36, 13, 53, 29, FLOOR_DIRT);
		SetWallRect(37, 14, 52, 28, TEX_BASE);
		SetDoorCell(44, 28);
		SetFloorRect(38, 15, 51, 27, FLOOR_CARPET_BUILDING);
		SetWallLineH(39, 50, 20, TEX_HOUSE_WALLPAPER);
		SetMapCell(44, 20, 0);
		SetWallLineV(45, 21, 26, TEX_HOUSE_INSIDE);
		SetMapCell(45, 24, 0);
		SetMapCell(50, 17, TEX_HOUSE_PHOTO_WALL);
		SetMapCell(39, 17, TEX_HOUSE_PHOTO_WALL);

		// Military HQ: concrete outside, green interior walls, tiled rooms, and a small window-wall office.
		SetFloorRect(32, 33, 55, 53, FLOOR_DIRT2);
		SetWallRect(33, 34, 54, 52, TEX_MIL_WALL2_OUTSIDE);
		SetDoorCell(43, 34);
		SetFloorRect(34, 35, 53, 51, FLOOR_TILES);
		SetWallLineH(35, 52, 42, TEX_MIL_GREEN_INSIDE);
		SetMapCell(43, 42, 0);
		SetWallLineV(46, 43, 51, TEX_MIL_WALL2_INSIDE);
		SetMapCell(46, 47, 0);
		SetWallLineH(47, 52, 47, TEX_MIL_GREEN_INSIDE);
		SetMapCell(48, 47, TEX_MIL_WINDOW_INSIDE);
		SetMapCell(52, 47, TEX_MIL_WINDOW_INSIDE);
		SetMapCell(50, 47, 0);

		// Barracks / storage: smaller military building with checker floor and different inside/outside wall faces.
		SetFloorRect(10, 42, 28, 55, FLOOR_DIRT);
		SetWallRect(11, 43, 27, 54, TEX_MIL_WALL2_OUTSIDE);
		SetDoorCell(18, 43);
		SetFloorRect(12, 44, 26, 53, FLOOR_TILE_ROUND);
		SetWallLineV(19, 45, 53, TEX_MIL_WALL2_INSIDE);
		SetMapCell(19, 49, 0);
		SetWallLineH(20, 26, 49, TEX_MIL_GREEN_INSIDE);
		SetMapCell(23, 49, 0);

		// Fenced vehicle yard and open concrete pad. Fence is deliberately not used as indoor wall.
		SetFloorRect(24, 8, 36, 16, FLOOR_GARAGE_CONCRETE);
		SetFenceLineH(24, 36, 8);
		SetFenceLineH(24, 29, 16);
		SetFenceLineH(31, 36, 16);
		SetFenceLineV(24, 8, 16);
		SetFenceLineV(36, 8, 16);

		// ── Small field walls and cover pieces ──
		// Kept inside x=7..56, y=7..56 to avoid placing walls in the shore or water rings.
		SetWallLineH(7, 14, 12, TEX_LIGHT);
		SetWallLineV(7, 12, 18, TEX_LIGHT);
		SetWallLineH(48, 56, 35, TEX_STONE);
		SetWallLineV(56, 28, 35, TEX_STONE);
		SetWallLineH(27, 34, 53, TEX_BASE);
		SetWallLineV(34, 48, 53, TEX_BASE);
		SanitizeDisallowedConcreteBuildingWalls();
		SanitizeInteriorDetailPanels();

		m_aThings = new array<ref DOOM_Thing>();
		m_aThings.Insert(new DOOM_Thing(11.5, 32.5, DOOM_ThingType.PICKUP_AMMO));
		m_aThings.Insert(new DOOM_Thing(16.5, 22.5, DOOM_ThingType.PICKUP_HEALTH));
		m_aThings.Insert(new DOOM_Thing(28.5, 21.5, DOOM_ThingType.PICKUP_AMMO));
		m_aThings.Insert(new DOOM_Thing(45.5, 22.5, DOOM_ThingType.PICKUP_BLUE_KEY));
		m_aThings.Insert(new DOOM_Thing(42.5, 37.5, DOOM_ThingType.PICKUP_RED_KEY));
		m_aThings.Insert(new DOOM_Thing(18.5, 47.5, DOOM_ThingType.PICKUP_YELLOW_KEY));
		m_aThings.Insert(new DOOM_Thing(35.5, 13.5, DOOM_ThingType.DECOR_BARREL));
		m_aThings.Insert(new DOOM_Thing(38.5, 13.5, DOOM_ThingType.DECOR_BARREL));
		m_aThings.Insert(new DOOM_Thing(52.5, 39.5, DOOM_ThingType.DECOR_BARREL));
		m_aThings.Insert(new DOOM_Thing(22.5, 40.5, DOOM_ThingType.PICKUP_HEALTH));

		// Build per-type stats table (index == DOOM_EnemyType cast to int)
		// DOOM_EnemyStats(hp, speed, attackRange, attackCooldownMax, damage, colorTint)
		m_aEnemyStats = new array<ref DOOM_EnemyStats>();
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 30, 1.0,  8.0, 1.2,  6, 0xFFFFFFFF)); // FNG          — legacy fallback, inactive
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 50, 0.4, 12.0, 1.6, 14, 0xFF8090FF)); // HEADGLITCHER — legacy fallback, inactive
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 60, 1.4,  9.0, 0.9, 10, 0xFFFFA060)); // TAC_FLOPPA   — legacy fallback, inactive
		m_aEnemyStats.Insert(new DOOM_EnemyStats(110, 1.7,  0.9, 0.6, 18, 0xFFA07050)); // CAPYBARA      — legacy fallback, inactive
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 70, 1.0, 14.0, 1.1, 10, 0xFFFFFFFF)); // SERGEI        — RUFOR soldier sprite
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 80, 1.0, 14.0, 1.1, 10, 0xFFFFFFFF)); // BLUFOR slot   — BLUFOR soldier sprite
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 80, 1.10, 1.05, 0.85, 12, 0xFFFFFFFF)); // ZOMBIE        — melee zombie

		// Active island roster: RUFOR, BLUFOR, zombies. Weird legacy enemies are not spawned.
		m_aEnemies = new array<ref DOOM_Enemy>();
		m_aEnemies.Insert(new DOOM_Enemy(13.5, 22.5, DOOM_EnemyType.SERGEI));
		m_aEnemies.Insert(new DOOM_Enemy(28.5, 22.5, DOOM_EnemyType.SERGEI));
		m_aEnemies.Insert(new DOOM_Enemy(30.5, 12.5, DOOM_EnemyType.SERGEI));
		m_aEnemies.Insert(new DOOM_Enemy(52.5, 39.5, DOOM_EnemyType.SERGEI));
		m_aEnemies.Insert(new DOOM_Enemy(35.5, 38.5, DOOM_EnemyType.BLUFOR_SOLDIER));
		m_aEnemies.Insert(new DOOM_Enemy(45.5, 22.5, DOOM_EnemyType.BLUFOR_SOLDIER));
		m_aEnemies.Insert(new DOOM_Enemy(18.5, 47.5, DOOM_EnemyType.BLUFOR_SOLDIER));
		m_aEnemies.Insert(new DOOM_Enemy(9.5, 39.5, DOOM_EnemyType.ZOMBIE));
		m_aEnemies.Insert(new DOOM_Enemy(24.5, 39.5, DOOM_EnemyType.ZOMBIE));
		m_aEnemies.Insert(new DOOM_Enemy(48.5, 12.5, DOOM_EnemyType.ZOMBIE));
		m_aEnemies.Insert(new DOOM_Enemy(30.5, 55.5, DOOM_EnemyType.ZOMBIE));

		// Apply stats to each enemy from the table
		for (int ei = 0; ei < m_aEnemies.Count(); ei++)
		{
			DOOM_Enemy e = m_aEnemies.Get(ei);
			if (!e) continue;
			int typeIdx = (int)e.m_iType;
			if (typeIdx >= 0 && typeIdx < m_aEnemyStats.Count())
			{
				DOOM_EnemyStats s = m_aEnemyStats.Get(typeIdx);
				e.m_iHealth         = s.m_iMaxHealth;
				e.m_fAttackCooldown = s.m_fAttackCooldownMax;
			}
		}

		m_fPlayerX = 10.5;
		m_fPlayerY = 37.5;
		m_fPlayerAngle = 0.0;
		m_iPlayerHealth = 100;
		m_iAmmo = 24;
		m_iShells = 8;
		m_iM9Ammo = 30;
		m_iAKAmmo = 0;	// AK locked until picked up
		m_iM4Ammo = 0;	// M4 locked until picked up
		m_bHasM9  = true;
		m_bHasAK  = false;
		m_bHasM4  = false;
		m_iArmor = 0;
		m_iKeys = 0;
		m_iKills = 0;
		m_iScore = 0;
		m_bUseWasDown = false;
		m_bGodMode = false;
		m_bConsoleOpen = false;
		m_sConsoleBuffer = "";
		if (!m_mConsoleKeyDown)
			m_mConsoleKeyDown = new map<int, bool>();
		m_bIsADS = false;
		m_fBobPhase = 0;
		m_eWeapon = DOOM_WeaponType.M9;
		m_fFireCooldown = 0;
		m_fWeaponFlash = 0;
		m_fDamageFlash = 0;
		m_iFaceLook = 0;
		m_iDamageFaceLook = 0;
		m_fFaceLookTimer = 0;
		m_iDeathMessageIdx = -1;
	}

	//------------------------------------------------------------------------------------------------
	// Death banner roster — random pick per death, locked until next respawn.
	// Threaded with community lore: horriblegoat, Darc, Zellik, Bacon, Sentry, RHS, Josharh.
	protected string GetDeathMessage(int idx)
	{
		switch (idx)
		{
			case 0:  return "HORRIBLEGOAT BANNED YOU. LOL";
			case 1:  return "DARC RATED YOUR MISSION 1/10";
			case 2:  return "ZELLIK WHISPERED: TOLD YOU SO";
			case 3:  return "BACON SAID READ THE WIKI";
			case 4:  return "SENTRY DEPLOYED TIBERIAN ON YOUR GRAVE";
			case 5:  return "RHS SEES ALL. RHS KNOWS ALL.";
			case 6:  return "JOSHARH SHIPPED THIS BUG. SORRY.";
			case 7:  return "ARGH LOGISTICS NEVER ARRIVED";
			case 8:  return "ADMIN HORRIBLEGOAT: KD 0.00";
			case 9:  return "DARCMISSION FAILED - SEE BRIEFING";
		}
		return "HORRIBLEGOAT BANNED YOU. LOL";
	}

	protected static const int DEATH_MESSAGE_COUNT = 10;

	//------------------------------------------------------------------------------------------------
	protected bool IsNoRepeatInteriorDetailPanel(int wallId)
	{
		if (wallId == TEX_HOUSE_PHOTO_WALL)
			return true;
		if (wallId == TEX_MIL_WINDOW_INSIDE)
			return true;
		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected int GetFallbackInteriorWallForDetailPanel(int wallId)
	{
		if (wallId == TEX_HOUSE_PHOTO_WALL)
			return TEX_HOUSE_INSIDE;
		if (wallId == TEX_MIL_WINDOW_INSIDE)
			return TEX_MIL_GREEN_INSIDE;
		return wallId;
	}

	//------------------------------------------------------------------------------------------------
	protected void SanitizeInteriorDetailPanels()
	{
		if (!m_aMap)
			return;

		for (int y = 0; y < m_iMapHeight; y++)
		{
			for (int x = 0; x < m_iMapWidth; x++)
			{
				int index = MapIndex(x, y);
				int wallId = m_aMap.Get(index);
				if (!IsNoRepeatInteriorDetailPanel(wallId))
					continue;

				bool repeats = false;
				if (x > 0 && m_aMap.Get(MapIndex(x - 1, y)) == wallId)
					repeats = true;
				if (y > 0 && m_aMap.Get(MapIndex(x, y - 1)) == wallId)
					repeats = true;

				if (repeats)
					m_aMap.Set(index, GetFallbackInteriorWallForDetailPanel(wallId));
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsDisallowedConcreteBuildingWall(int wallId)
	{
		if (wallId == TEX_CONCRETE_WALL)
			return true;
		if (wallId == TEX_MIL_CONCRETE_EXT)
			return true;
		if (wallId == TEX_MIL_CONCRETE_PANEL)
			return true;
		if (wallId == TEX_ARMAPBR_WALL)
			return true;
		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected void SanitizeDisallowedConcreteBuildingWalls()
	{
		if (!m_aMap)
			return;

		for (int i = 0; i < m_aMap.Count(); i++)
		{
			if (IsDisallowedConcreteBuildingWall(m_aMap.Get(i)))
				m_aMap.Set(i, TEX_MIL_WALL2_OUTSIDE);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsDoorSupportWall(int wallId)
	{
		if (wallId <= 0)
			return false;
		if (wallId == TEX_WIRED_FENCE)
			return false;
		if (wallId == TEX_BORDER || wallId == TEX_BORDER_ALPHA || wallId == TEX_MOUNTAIN)
			return false;
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected bool HasFenceTouchingCell(int x, int y)
	{
		if (HasFenceEdgeH(x, y))
			return true;
		if (HasFenceEdgeH(x, y + 1))
			return true;
		if (HasFenceEdgeV(x, y))
			return true;
		if (HasFenceEdgeV(x + 1, y))
			return true;
		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsValidDoorMarkerCell(int x, int y)
	{
		if (x <= 0 || x >= m_iMapWidth - 1 || y <= 0 || y >= m_iMapHeight - 1)
			return false;
		if (HasFenceTouchingCell(x, y))
			return false;
		if (MapCellByIndex(x, y) == TEX_WIRED_FENCE)
			return false;

		bool horizontalWall = IsDoorSupportWall(MapCellByIndex(x - 1, y)) && IsDoorSupportWall(MapCellByIndex(x + 1, y));
		bool verticalWall = IsDoorSupportWall(MapCellByIndex(x, y - 1)) && IsDoorSupportWall(MapCellByIndex(x, y + 1));
		return horizontalWall || verticalWall;
	}

	//------------------------------------------------------------------------------------------------
	protected void SetMapCell(int x, int y, int value)
	{
		if (x < 0 || x >= m_iMapWidth || y < 0 || y >= m_iMapHeight)
			return;

		m_aMap.Set(MapIndex(x, y), value);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetFloorCell(int x, int y, int value)
	{
		if (x < 0 || x >= m_iMapWidth || y < 0 || y >= m_iMapHeight || !m_aFloorMap)
			return;

		m_aFloorMap.Set(MapIndex(x, y), value);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetFloorRect(int x0, int y0, int x1, int y1, int value)
	{
		for (int y = y0; y <= y1; y++)
		{
			for (int x = x0; x <= x1; x++)
				SetFloorCell(x, y, value);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void SetDoorCell(int x, int y)
	{
		if (x < 0 || x >= m_iMapWidth || y < 0 || y >= m_iMapHeight)
			return;

		int index = MapIndex(x, y);
		m_aMap.Set(index, TEX_DOOR);
		m_aDoorCells.Set(index, 1);
		m_aDoorOpening.Set(index, 0);
		m_aDoorOpen.Set(index, 0.0);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetFenceEdgeH(int x, int yBoundary)
	{
		if (!m_aFenceH)
			return;
		if (x < 0 || x >= m_iMapWidth || yBoundary < 0 || yBoundary > m_iMapHeight)
			return;

		m_aFenceH.Set(FenceHIndex(x, yBoundary), 1);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetFenceEdgeV(int xBoundary, int y)
	{
		if (!m_aFenceV)
			return;
		if (xBoundary < 0 || xBoundary > m_iMapWidth || y < 0 || y >= m_iMapHeight)
			return;

		m_aFenceV.Set(FenceVIndex(xBoundary, y), 1);
	}

	//------------------------------------------------------------------------------------------------
	protected bool HasFenceEdgeH(int x, int yBoundary)
	{
		if (!m_aFenceH)
			return false;
		if (x < 0 || x >= m_iMapWidth || yBoundary < 0 || yBoundary > m_iMapHeight)
			return false;

		return m_aFenceH.Get(FenceHIndex(x, yBoundary)) != 0;
	}

	//------------------------------------------------------------------------------------------------
	protected bool HasFenceEdgeV(int xBoundary, int y)
	{
		if (!m_aFenceV)
			return false;
		if (xBoundary < 0 || xBoundary > m_iMapWidth || y < 0 || y >= m_iMapHeight)
			return false;

		return m_aFenceV.Get(FenceVIndex(xBoundary, y)) != 0;
	}

	//------------------------------------------------------------------------------------------------
	protected void SetWallLineH(int x0, int x1, int y, int value)
	{
		for (int x = x0; x <= x1; x++)
			SetMapCell(x, y, value);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetFenceLineH(int x0, int x1, int yBoundary)
	{
		for (int x = x0; x <= x1; x++)
			SetFenceEdgeH(x, yBoundary);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetWallLineV(int x, int y0, int y1, int value)
	{
		for (int y = y0; y <= y1; y++)
			SetMapCell(x, y, value);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetFenceLineV(int xBoundary, int y0, int y1)
	{
		for (int y = y0; y <= y1; y++)
			SetFenceEdgeV(xBoundary, y);
	}

	//------------------------------------------------------------------------------------------------
	protected void SetWallRect(int x0, int y0, int x1, int y1, int value)
	{
		SetWallLineH(x0, x1, y0, value);
		SetWallLineH(x0, x1, y1, value);
		SetWallLineV(x0, y0, y1, value);
		SetWallLineV(x1, y0, y1, value);
	}

	//------------------------------------------------------------------------------------------------
	protected void BuildBorderTreeWalls()
	{
		// Deliberately leaves open shoreline gaps where the view should fall through to water and sky.
		SetWallLineH(6, 21, 2, TEX_BORDER_ALPHA);
		SetWallLineH(38, 55, 2, TEX_BORDER_ALPHA);
		SetWallLineH(4, 15, MAP_SIZE - 3, TEX_BORDER_ALPHA);
		SetWallLineH(34, 50, MAP_SIZE - 3, TEX_BORDER_ALPHA);
		SetWallLineV(2, 7, 22, TEX_BORDER_ALPHA);
		SetWallLineV(2, 35, 48, TEX_BORDER_ALPHA);
		SetWallLineV(MAP_SIZE - 3, 14, 29, TEX_BORDER_ALPHA);
		SetWallLineV(MAP_SIZE - 3, 43, 56, TEX_BORDER_ALPHA);
	}

	//------------------------------------------------------------------------------------------------
	protected void BuildDistantMountainWalls()
	{
		// Mountains sit at the far edge behind water tiles. Water blocks movement; mountains provide
		// distant horizon geometry, with sky visible through any alpha in the mountain texture.
		SetWallLineH(0, MAP_SIZE - 1, 0, TEX_MOUNTAIN);
		SetWallLineH(0, MAP_SIZE - 1, MAP_SIZE - 1, TEX_MOUNTAIN);
		SetWallLineV(0, 0, MAP_SIZE - 1, TEX_MOUNTAIN);
		SetWallLineV(MAP_SIZE - 1, 0, MAP_SIZE - 1, TEX_MOUNTAIN);
	}

	//------------------------------------------------------------------------------------------------
	//------------------------------------------------------------------------------------------------
	// Hidden cheat console — backtick (`) opens/closes; type a command + Enter to execute.
	// Recognised commands (whitespace-insensitive, lowercase):
	//   god_mode=1 / god_mode=0    — toggle invincibility
	protected bool ConsolePollKey(KeyCode k)
	{
		int code = (int)k;
		bool nowDown = Debug.KeyState(k);
		bool wasDown = false;
		if (m_mConsoleKeyDown && m_mConsoleKeyDown.Contains(code))
			wasDown = m_mConsoleKeyDown.Get(code);
		if (m_mConsoleKeyDown)
			m_mConsoleKeyDown.Set(code, nowDown);
		return nowDown && !wasDown;
	}

	//------------------------------------------------------------------------------------------------
	protected void ExecuteConsoleCommand(string raw)
	{
		// Normalise: lowercase + strip whitespace
		string lower = raw;
		lower.ToLower();
		string norm = "";
		for (int i = 0; i < lower.Length(); i++)
		{
			string c = lower.Get(i);
			if (c != " " && c != "\t")
				norm = norm + c;
		}

		if (norm == "god_mode=1" || norm == "god_mode=on" || norm == "godmode=1")
		{
			m_bGodMode = true;
			Print("[DOOM] god_mode ENABLED", LogLevel.NORMAL);
		}
		else if (norm == "god_mode=0" || norm == "god_mode=off" || norm == "godmode=0")
		{
			m_bGodMode = false;
			Print("[DOOM] god_mode DISABLED", LogLevel.NORMAL);
		}
	}

	//------------------------------------------------------------------------------------------------
	// Console flow:
	//  - press ` / F2 / Insert: popup opens, EditBoxWidget enters write mode
	//  - user types in the native edit box
	//  - press Enter (write mode ends): read buffer, execute, close popup
	//  - press Escape (also ends write mode): close popup, no execute
	protected void UpdateConsole()
	{
		bool toggle = false;
		if (ConsolePollKey(KeyCode.KC_GRAVE))  toggle = true;
		if (ConsolePollKey(KeyCode.KC_F2))     toggle = true;
		if (ConsolePollKey(KeyCode.KC_INSERT)) toggle = true;
		if (toggle)
		{
			m_bConsoleOpen = !m_bConsoleOpen;
			if (m_bConsoleOpen)
			{
				// Open: clear buffer, focus the edit box
				if (m_wHudConsoleEdit)
				{
					m_wHudConsoleEdit.SetText("");
					m_wHudConsoleEdit.ActivateWriteMode();
				}
				m_bConsoleEditWasInWriteMode = true;
			}
		}

		if (!m_bConsoleOpen)
		{
			if (m_wHudConsoleText) m_wHudConsoleText.SetVisible(false);
			if (m_wHudConsoleBg)   m_wHudConsoleBg.SetVisible(false);
			if (m_wHudConsoleEdit) m_wHudConsoleEdit.SetVisible(false);
			return;
		}

		// Detect "user finished typing" — write mode goes from true → false (Enter, Escape, or click out).
		if (m_wHudConsoleEdit)
		{
			bool nowWriting = m_wHudConsoleEdit.IsInWriteMode();
			if (m_bConsoleEditWasInWriteMode && !nowWriting)
			{
				string entered = m_wHudConsoleEdit.GetText();
				ExecuteConsoleCommand(entered);
				m_bConsoleOpen = false;
				m_bConsoleEditWasInWriteMode = false;
				m_wHudConsoleEdit.SetText("");
				m_wHudConsoleEdit.SetVisible(false);
				if (m_wHudConsoleText) m_wHudConsoleText.SetVisible(false);
				if (m_wHudConsoleBg)   m_wHudConsoleBg.SetVisible(false);
				return;
			}
			m_bConsoleEditWasInWriteMode = nowWriting;
		}

		// Layout: bg + label above + edit box below, all centered.
		WorkspaceWidget ws = GetGame().GetWorkspace();
		if (!ws || !m_wCanvas)
			return;

		float cW, cH;
		m_wCanvas.GetScreenSize(cW, cH);

		float boxW = cW * 0.55;
		float boxH = cH * 0.18;
		float boxX = cW * 0.5 - boxW * 0.5;
		float boxY = cH * 0.38;
		float font = cH * 0.030;
		if (font < 18.0) font = 18.0;
		if (font > 38.0) font = 38.0;
		float pad = cH * 0.020;
		float labelH = font * 1.6;
		float editH = font * 1.8;

		if (m_wHudConsoleBg)
		{
			m_wHudConsoleBg.SetVisible(true);
			FrameSlot.SetPos(m_wHudConsoleBg, ws.DPIUnscale(boxX), ws.DPIUnscale(boxY));
			FrameSlot.SetSize(m_wHudConsoleBg, ws.DPIUnscale(boxW), ws.DPIUnscale(boxH));
		}
		if (m_wHudConsoleText)
		{
			m_wHudConsoleText.SetVisible(true);
			m_wHudConsoleText.SetText("ENTER CHEAT — press ENTER to submit, ESC to cancel");
			m_wHudConsoleText.SetExactFontSize((int)font);
			FrameSlot.SetPos(m_wHudConsoleText, ws.DPIUnscale(boxX + pad), ws.DPIUnscale(boxY + pad));
			FrameSlot.SetSize(m_wHudConsoleText, ws.DPIUnscale(boxW - pad * 2), ws.DPIUnscale(labelH));
		}
		if (m_wHudConsoleEdit)
		{
			m_wHudConsoleEdit.SetVisible(true);
			FrameSlot.SetPos(m_wHudConsoleEdit, ws.DPIUnscale(boxX + pad), ws.DPIUnscale(boxY + pad + labelH));
			FrameSlot.SetSize(m_wHudConsoleEdit, ws.DPIUnscale(boxW - pad * 2), ws.DPIUnscale(editH));
		}
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsPlayerDead()
	{
		return m_iPlayerHealth <= 0;
	}

	//------------------------------------------------------------------------------------------------
	protected float ClampAxis(float value)
	{
		if (value > 1.0)
			return 1.0;
		if (value < -1.0)
			return -1.0;

		return value;
	}

	//------------------------------------------------------------------------------------------------
	protected float ReadForwardInput()
	{
		float value = 0;
		if (m_InputManager)
			value = ClampAxis(m_InputManager.GetActionValue(INPUT_FORWARD));

		if (Math.AbsFloat(value) > 0.01)
			return value;

		value = ClampAxis(m_fMenuUpInputHeld - m_fMenuDownInputHeld);
		if (Math.AbsFloat(value) > 0.01)
			return value;

		if (m_InputManager)
			value = ClampAxis(m_InputManager.GetActionValue(INPUT_MENU_UP) - m_InputManager.GetActionValue(INPUT_MENU_DOWN));

		if (Math.AbsFloat(value) > 0.01)
			return value;

		if (Debug.KeyState(KeyCode.KC_W) || Debug.KeyState(KeyCode.KC_UP))
			value = 1.0;
		if (Debug.KeyState(KeyCode.KC_S) || Debug.KeyState(KeyCode.KC_DOWN))
			value = -1.0;

		return value;
	}

	//------------------------------------------------------------------------------------------------
	protected float ReadStrafeInput()
	{
		float value = 0;
		if (m_InputManager)
			value = ClampAxis(m_InputManager.GetActionValue(INPUT_RIGHT));

		if (Math.AbsFloat(value) > 0.01)
			return value;

		value = ClampAxis(m_fMenuRightInputHeld - m_fMenuLeftInputHeld);
		if (Math.AbsFloat(value) > 0.01)
			return value;

		if (m_InputManager)
			value = ClampAxis(m_InputManager.GetActionValue(INPUT_MENU_RIGHT) - m_InputManager.GetActionValue(INPUT_MENU_LEFT));

		if (Math.AbsFloat(value) > 0.01)
			return value;

		if (Debug.KeyState(KeyCode.KC_D) || Debug.KeyState(KeyCode.KC_RIGHT))
			value = 1.0;
		if (Debug.KeyState(KeyCode.KC_A) || Debug.KeyState(KeyCode.KC_LEFT))
			value = -1.0;

		return value;
	}

	//------------------------------------------------------------------------------------------------
	protected float ReadTurnInput()
	{
		float value = ConsumeMouseTurnInput();
		if (Math.AbsFloat(value) > 0.001)
			return value;

		value = 0;
		if (m_InputManager)
		{
			value = m_InputManager.GetActionValue(INPUT_TURN_RIGHT);
			if (Math.AbsFloat(value) <= 0.001)
				value = m_InputManager.GetActionValue(INPUT_MOUSE_X_REL);
		}

		if (Math.AbsFloat(value) > 0.001)
			return value;

		value = ReadCursorTurnInput();
		if (Math.AbsFloat(value) > 0.001)
			return value;

		return (float)Debug.GetMouseState(MouseState.X);
	}

	//------------------------------------------------------------------------------------------------
	protected float ConsumeMouseTurnInput()
	{
		float value = m_fMouseTurnAccum;
		m_fMouseTurnAccum = 0;
		return value;
	}

	//------------------------------------------------------------------------------------------------
	protected float ReadCursorTurnInput()
	{
		int mouseX, mouseY;
		WidgetManager.GetMousePos(mouseX, mouseY);

		return mouseX - m_iScreenCenterX;
	}

	//------------------------------------------------------------------------------------------------
	protected void ResetMouseTurnInput()
	{
		m_fMouseTurnAccum = 0;
		m_fMouseAbsLastX = m_iScreenCenterX;
		m_bMouseAbsPrimed = true;
		m_bIgnoreNextMouseAbs = false;
		m_bMouseRelActive = false;
	}

	//------------------------------------------------------------------------------------------------
	protected void ActivateGameplayInputBindings(int duration)
	{
		if (!m_InputManager)
			return;

		m_InputManager.ActivateContext(INPUT_CONTEXT_DEBUG_MOUSE, duration : duration);
		m_InputManager.ActivateAction(UIConstants.MENU_ACTION_BACK, duration : duration);
		#ifdef WORKBENCH
			m_InputManager.ActivateAction(UIConstants.MENU_ACTION_BACK_WB, duration : duration);
		#endif
		m_InputManager.ActivateAction(INPUT_MENU_UP, duration : duration);
		m_InputManager.ActivateAction(INPUT_MENU_DOWN, duration : duration);
		m_InputManager.ActivateAction(INPUT_MENU_LEFT, duration : duration);
		m_InputManager.ActivateAction(INPUT_MENU_RIGHT, duration : duration);
		m_InputManager.ActivateAction(INPUT_MENU_TAB_RIGHT, duration : duration);
		m_InputManager.ActivateAction(INPUT_WEAPON_SLOT_1, duration : duration);
		m_InputManager.ActivateAction(INPUT_WEAPON_SLOT_2, duration : duration);
		m_InputManager.ActivateAction(INPUT_WEAPON_SLOT_3, duration : duration);
		m_InputManager.ActivateAction(INPUT_WEAPON_SLOT_4, duration : duration);
		m_InputManager.ActivateAction(INPUT_MOUSE_X_REL, duration : duration);
		m_InputManager.ActivateAction(INPUT_MOUSE_X, duration : duration);
		m_InputManager.ActivateAction("MouseLeft", duration : duration);
		m_InputManager.ActivateAction("MouseRight", duration : duration);
	}

	//------------------------------------------------------------------------------------------------
	protected void CenterMouseCursor()
	{
		if (!m_InputManager)
			return;

		MouseDeviceHandler mouseHandler = m_InputManager.GetMouseDeviceHandler();
		if (mouseHandler)
		{
			m_bIgnoreNextMouseAbs = true;
			mouseHandler.SetCursorPosition(m_iScreenCenterX, m_iScreenCenterY);
			m_fMouseAbsLastX = m_iScreenCenterX;
			m_bMouseAbsPrimed = true;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateMovement()
	{
		UpdateConsole();
		// While the cheat console is open, swallow all movement / weapon / use input so the player
		// can type freely (W/A/S/D/E etc. become text, not actions).
		if (m_bConsoleOpen)
			return;
		if (IsPlayerDead())
		{
			m_bUseWasDown = false;
			m_bIsADS = false;
			m_fBobPhase = 0;
			m_fWeaponFlash = 0;
			return;
		}

		float fwdInput = ReadForwardInput();
		float strInput = ReadStrafeInput();
		float mouseXRel = ReadTurnInput();
		CenterMouseCursor();

		if (mouseXRel > -2.0 && mouseXRel < 2.0)
			mouseXRel = 0;

		if (strInput < -0.1 || mouseXRel < -6.0)
		{
			m_iFaceLook = -1;
			m_fFaceLookTimer = 0.35;
		}
		else if (strInput > 0.1 || mouseXRel > 6.0)
		{
			m_iFaceLook = 1;
			m_fFaceLookTimer = 0.35;
		}
		else if (m_fFaceLookTimer <= 0)
		{
			m_iFaceLook = 0;
		}

		m_fPlayerAngle += mouseXRel * TURN_SENSITIVITY;
		float twoPi = Math.PI2;
		while (m_fPlayerAngle < 0)
			m_fPlayerAngle += twoPi;
		while (m_fPlayerAngle >= twoPi)
			m_fPlayerAngle -= twoPi;

		float cosA = Math.Cos(m_fPlayerAngle);
		float sinA = Math.Sin(m_fPlayerAngle);
		float cosS = Math.Cos(m_fPlayerAngle + Math.PI * 0.5);
		float sinS = Math.Sin(m_fPlayerAngle + Math.PI * 0.5);

		float dx = (fwdInput * cosA * MOVE_SPEED + strInput * cosS * STRAFE_SPEED) * m_fDt;
		float dy = (fwdInput * sinA * MOVE_SPEED + strInput * sinS * STRAFE_SPEED) * m_fDt;

		float nx = m_fPlayerX + dx;
		float ny = m_fPlayerY;
		if (!IsSolid(nx, ny) && !MovementCrossesFence(m_fPlayerX, m_fPlayerY, nx, ny))
			m_fPlayerX = nx;

		nx = m_fPlayerX;
		ny = m_fPlayerY + dy;
		if (!IsSolid(nx, ny) && !MovementCrossesFence(m_fPlayerX, m_fPlayerY, nx, ny))
			m_fPlayerY = ny;

		bool useDown = false;
		if (m_InputManager && Math.AbsFloat(m_InputManager.GetActionValue(INPUT_MENU_TAB_RIGHT)) > 0.1)
			useDown = true;
		if (Debug.KeyState(KeyCode.KC_E))
			useDown = true;
		if (useDown && !m_bUseWasDown)
			TryUseDoor();
		m_bUseWasDown = useDown;

		// Weapon switching: 1=M9 (default pistol), 2=shotgun, 3=AK, 4=M4
		// AK/M4 are locked until the player picks up the corresponding world drop.
		// Freedoom PISTOL is hidden — no key binding. Enum kept for backward compatibility.
		// Switching clears ADS so the new weapon starts from hip.
		if (Debug.KeyState(KeyCode.KC_1)) SelectWeaponSlot(1);
		if (Debug.KeyState(KeyCode.KC_2)) SelectWeaponSlot(2);
		if (Debug.KeyState(KeyCode.KC_3)) SelectWeaponSlot(3);
		if (Debug.KeyState(KeyCode.KC_4)) SelectWeaponSlot(4);

		// ── Weapon bob accumulator ──
		// Advance phase only while any WASD key is held (player is moving).
		bool moving = (Math.AbsFloat(fwdInput) > 0.1 || Math.AbsFloat(strInput) > 0.1);
		if (moving)
		{
			m_fBobPhase += BOB_FREQ * m_fDt;
			if (m_fBobPhase >= Math.PI2)
				m_fBobPhase -= Math.PI2;
		}
		else
		{
			// Decay phase back toward 0 so the bob returns to rest smoothly rather than stopping mid-cycle.
			float decaySpeed = BOB_FREQ * 2.0;
			if (m_fBobPhase > 0.05)
				m_fBobPhase = m_fBobPhase - decaySpeed * m_fDt;
			if (m_fBobPhase < 0)
				m_fBobPhase = 0;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateWeaponTimers()
	{
		if (m_fFireCooldown > 0)
			m_fFireCooldown -= m_fDt;
		if (m_fWeaponFlash > 0)
			m_fWeaponFlash -= m_fDt;
		if (m_fDamageFlash > 0)
			m_fDamageFlash -= m_fDt;
		if (m_fFaceLookTimer > 0)
			m_fFaceLookTimer -= m_fDt;
	}

	//------------------------------------------------------------------------------------------------
	protected void TryFireWeapon()
	{
		if (m_fFireCooldown > 0 || m_iPlayerHealth <= 0)
			return;

		if (m_eWeapon == DOOM_WeaponType.SHOTGUN)
		{
			if (m_iShells <= 0)
				return;

			m_iShells--;
			m_fFireCooldown = 0.7;
			m_fWeaponFlash = 0.28;
			PlayWeaponFireSound();
			// Pump/cock sound follows the blast, synced with the pump animation frame.
			GetGame().GetCallqueue().CallLater(PlayShotgunPumpSound, 250, false);

			// 7 pellets; ADS tightens the cone like the other ARGH weapons
			float halfCone = SPREAD_SHOTGUN_HIP;
			if (m_bIsADS) halfCone = SPREAD_SHOTGUN_ADS;
			for (int pellet = 0; pellet < 7; pellet++)
			{
				float spread = Math.RandomFloat(-1.0, 1.0) * halfCone;
				FireSingleRay(m_fPlayerAngle + spread, 8);
			}
		}
		else if (m_eWeapon == DOOM_WeaponType.PISTOL)
		{
			if (m_iAmmo <= 0)
				return;

			m_iAmmo--;
			m_fFireCooldown = 0.32;
			m_fWeaponFlash = 0.24;
			PlayWeaponFireSound();

			float spread = Math.RandomFloat(-1.0, 1.0) * SPREAD_PISTOL_HIP;
			FireSingleRay(m_fPlayerAngle + spread, 18);
		}
		else if (m_eWeapon == DOOM_WeaponType.M9)
		{
			if (m_iM9Ammo <= 0)
				return;

			m_iM9Ammo--;
			m_fFireCooldown = 0.30;
			m_fWeaponFlash = 0.20;
			PlayWeaponFireSound();

			float halfCone = SPREAD_M9_HIP;
			if (m_bIsADS) halfCone = SPREAD_M9_ADS;
			float spread = Math.RandomFloat(-1.0, 1.0) * halfCone;
			FireSingleRay(m_fPlayerAngle + spread, 20);
		}
		else if (m_eWeapon == DOOM_WeaponType.AK)
		{
			if (m_iAKAmmo <= 0)
				return;

			m_iAKAmmo--;
			m_fFireCooldown = 0.12;		// fast semi-auto rate
			m_fWeaponFlash = 0.16;
			PlayWeaponFireSound();

			float halfCone = SPREAD_AK_HIP;
			if (m_bIsADS) halfCone = SPREAD_AK_ADS;
			float spread = Math.RandomFloat(-1.0, 1.0) * halfCone;
			FireSingleRay(m_fPlayerAngle + spread, 14);
		}
		else if (m_eWeapon == DOOM_WeaponType.M4)
		{
			if (m_iM4Ammo <= 0)
				return;

			m_iM4Ammo--;
			m_fFireCooldown = 0.10;		// slightly faster than AK
			m_fWeaponFlash = 0.14;
			PlayWeaponFireSound();

			float halfCone = SPREAD_M4_HIP;
			if (m_bIsADS) halfCone = SPREAD_M4_ADS;
			float spread = Math.RandomFloat(-1.0, 1.0) * halfCone;
			FireSingleRay(m_fPlayerAngle + spread, 16);
		}
	}

	//------------------------------------------------------------------------------------------------
	// Cast one ray in the given direction and deal damage to the closest in-view enemy.
	protected void FireSingleRay(float angle, int damage)
	{
		float dirX = Math.Cos(angle);
		float dirY = Math.Sin(angle);
		int   bestIndex = -1;
		float bestDist  = 9999.0;

		for (int i = 0; i < m_aEnemies.Count(); i++)
		{
			DOOM_Enemy enemy = m_aEnemies.Get(i);
			if (!enemy || !enemy.m_bAlive)
				continue;

			float dx     = enemy.m_fX - m_fPlayerX;
			float dy     = enemy.m_fY - m_fPlayerY;
			float distSq = dx * dx + dy * dy;
			if (distSq < 0.01)
				continue;

			float dist = Math.Sqrt(distSq);
			float dot  = (dx / dist) * dirX + (dy / dist) * dirY;
			if (dot < 0.982)
				continue;

			if (dist >= bestDist)
				continue;

			if (!HasLineOfSight(m_fPlayerX, m_fPlayerY, enemy.m_fX, enemy.m_fY))
				continue;

			bestDist  = dist;
			bestIndex = i;
		}

		if (bestIndex >= 0)
		{
			DOOM_Enemy hitEnemy = m_aEnemies.Get(bestIndex);
			hitEnemy.m_iHealth -= damage;
			hitEnemy.m_fPainTimer = 0.18;
			m_iScore += 10;
			if (hitEnemy.m_iHealth <= 0)
			{
				hitEnemy.m_bAlive = false;
				hitEnemy.m_fDeathTimer = 1.0;
				m_iKills++;
				m_iScore += 100;
				PlayEnemyDeathSound();
			}
			else
			{
				PlayEnemyHitSound();
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void TryUseDoor()
	{
		float dirX = Math.Cos(m_fPlayerAngle);
		float dirY = Math.Sin(m_fPlayerAngle);

		for (int step = 1; step <= 3; step++)
		{
			int cellX = (int)(m_fPlayerX + dirX * (0.45 * step));
			int cellY = (int)(m_fPlayerY + dirY * (0.45 * step));
			if (cellX < 0 || cellX >= m_iMapWidth || cellY < 0 || cellY >= m_iMapHeight)
				continue;

			int index = MapIndex(cellX, cellY);
			if (m_aDoorCells.Get(index) == 1)
			{
				m_aDoorOpening.Set(index, 1);
				return;
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateDoors()
	{
		for (int i = 0; i < m_aDoorOpen.Count(); i++)
		{
			if (m_aDoorCells.Get(i) != 1 || m_aDoorOpening.Get(i) != 1)
				continue;

			float value = m_aDoorOpen.Get(i) + m_fDt * 1.25;
			if (value > 1.0)
				value = 1.0;
			m_aDoorOpen.Set(i, value);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdatePickups()
	{
		if (IsPlayerDead())
			return;

		for (int i = 0; i < m_aThings.Count(); i++)
		{
			DOOM_Thing thing = m_aThings.Get(i);
			if (!thing || !thing.m_bActive)
				continue;

			if (thing.m_iType == DOOM_ThingType.DECOR_BARREL)
				continue;

			float dx = thing.m_fX - m_fPlayerX;
			float dy = thing.m_fY - m_fPlayerY;
			if (dx * dx + dy * dy > 0.45)
				continue;

			if (thing.m_iType == DOOM_ThingType.PICKUP_HEALTH)
			{
				m_iPlayerHealth += 25;
				if (m_iPlayerHealth > 100)
					m_iPlayerHealth = 100;
				m_iScore += 5;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_AMMO)
			{
				m_iAmmo += 10;
				m_iScore += 5;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_BLUE_KEY)
			{
				m_iKeys = m_iKeys | 1;
				m_iScore += 25;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_RED_KEY)
			{
				m_iKeys = m_iKeys | 2;
				m_iScore += 25;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_YELLOW_KEY)
			{
				m_iKeys = m_iKeys | 4;
				m_iScore += 25;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_M9_AMMO)
			{
				m_iM9Ammo += 30;
				m_iScore += 5;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_AK_AMMO)
			{
				m_iAKAmmo += 30;
				m_iScore += 5;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_M4_AMMO)
			{
				m_iM4Ammo += 30;
				m_iScore += 5;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_AK_GUN)
			{
				m_bHasAK = true;
				m_iAKAmmo += 30;	// gun pickup includes a starter mag
				m_iScore += 25;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_M4_GUN)
			{
				m_bHasM4 = true;
				m_iM4Ammo += 30;	// gun pickup includes a starter mag
				m_iScore += 25;
			}
			else if (thing.m_iType == DOOM_ThingType.PICKUP_ARMOR)
			{
				m_iArmor += 25;
				if (m_iArmor > 100)
					m_iArmor = 100;
				m_iScore += 10;
			}

			PlayPickupSound(thing.m_iType);
			thing.m_bActive = false;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateEnemies()
	{
		if (m_iPlayerHealth <= 0)
			return;

		for (int i = 0; i < m_aEnemies.Count(); i++)
		{
			DOOM_Enemy enemy = m_aEnemies.Get(i);
			if (!enemy)
				continue;

			if (enemy.m_fPainTimer > 0)
				enemy.m_fPainTimer -= m_fDt;
			if (enemy.m_fAttackCooldown > 0)
				enemy.m_fAttackCooldown -= m_fDt;
			if (!enemy.m_bAlive)
			{
				if (enemy.m_fDeathTimer > 0)
					enemy.m_fDeathTimer -= m_fDt;
				continue;
			}

			// Fetch per-type stats
			int typeIdx = (int)enemy.m_iType;
			DOOM_EnemyStats stats = null;
			if (m_aEnemyStats && typeIdx >= 0 && typeIdx < m_aEnemyStats.Count())
				stats = m_aEnemyStats.Get(typeIdx);

			float speed       = 1.0;
			float attackRange = 6.5;
			float attackCd    = 1.25;
			int   damage      = 6;
			if (stats)
			{
				speed       = stats.m_fSpeed;
				attackRange = stats.m_fAttackRange;
				attackCd    = stats.m_fAttackCooldownMax;
				damage      = stats.m_iDamage;
			}

			float dx = m_fPlayerX - enemy.m_fX;
			float dy = m_fPlayerY - enemy.m_fY;
			float distSq = dx * dx + dy * dy;
			float dist = Math.Sqrt(distSq);
			bool canSee = HasLineOfSight(enemy.m_fX, enemy.m_fY, m_fPlayerX, m_fPlayerY);

			// Zombies keep pressing close instead of holding a ranged standoff.
			float minChargeDist = 1.15;
			if (enemy.m_iType == DOOM_EnemyType.ZOMBIE)
				minChargeDist = 0.6;

			if (canSee && dist > minChargeDist)
			{
				float step = m_fDt * speed;
				float nx = enemy.m_fX + (dx / dist) * step;
				float ny = enemy.m_fY + (dy / dist) * step;
				if (!IsCellBlocked((int)nx, (int)enemy.m_fY) && !MovementCrossesFence(enemy.m_fX, enemy.m_fY, nx, enemy.m_fY))
					enemy.m_fX = nx;
				if (!IsCellBlocked((int)enemy.m_fX, (int)ny) && !MovementCrossesFence(enemy.m_fX, enemy.m_fY, enemy.m_fX, ny))
					enemy.m_fY = ny;
			}

			if (canSee && dist < attackRange && enemy.m_fAttackCooldown <= 0)
			{
				if (!m_bGodMode)
				{
					m_iPlayerHealth -= damage;
					if (m_iPlayerHealth < 0)
						m_iPlayerHealth = 0;
					PlayPlayerHitSound();
				}
				m_fDamageFlash = 0.48;
				m_iDamageFaceLook = m_iFaceLook;
				enemy.m_fAttackCooldown = attackCd;
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected bool HasLineOfSight(float x0, float y0, float x1, float y1)
	{
		float dx = x1 - x0;
		float dy = y1 - y0;
		float distSq = dx * dx + dy * dy;
		if (distSq < 0.01)
			return true;

		float dist = Math.Sqrt(distSq);
		float stepX = dx / dist * 0.18;
		float stepY = dy / dist * 0.18;
		int steps = (int)(dist / 0.18);

		float x = x0;
		float y = y0;
		for (int i = 0; i < steps; i++)
		{
			x += stepX;
			y += stepY;
			if (Math.AbsFloat(x - x1) < 0.35 && Math.AbsFloat(y - y1) < 0.35)
				return true;
			if (IsCellSolid((int)x, (int)y))
				return false;
		}

		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsSolid(float px, float py)
	{
		float r = COLLISION_RADIUS;
		if (IsCellBlocked((int)(px - r), (int)(py - r))) return true;
		if (IsCellBlocked((int)(px + r), (int)(py - r))) return true;
		if (IsCellBlocked((int)(px - r), (int)(py + r))) return true;
		if (IsCellBlocked((int)(px + r), (int)(py + r))) return true;
		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool HasFenceEdgeVForBody(int xBoundary, float y)
	{
		float r = COLLISION_RADIUS;
		if (HasFenceEdgeV(xBoundary, (int)(y - r))) return true;
		if (HasFenceEdgeV(xBoundary, (int)y)) return true;
		if (HasFenceEdgeV(xBoundary, (int)(y + r))) return true;
		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool HasFenceEdgeHForBody(float x, int yBoundary)
	{
		float r = COLLISION_RADIUS;
		if (HasFenceEdgeH((int)(x - r), yBoundary)) return true;
		if (HasFenceEdgeH((int)x, yBoundary)) return true;
		if (HasFenceEdgeH((int)(x + r), yBoundary)) return true;
		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool MovementCrossesFence(float oldX, float oldY, float newX, float newY)
	{
		float r = COLLISION_RADIUS;
		if (newX > oldX)
		{
			int boundaryX = (int)Math.Floor(oldX + r) + 1;
			int endX = (int)Math.Floor(newX + r);
			while (boundaryX <= endX)
			{
				if (HasFenceEdgeVForBody(boundaryX, oldY))
					return true;
				boundaryX++;
			}
		}
		else if (newX < oldX)
		{
			int boundaryXNeg = (int)Math.Floor(oldX - r);
			int endXNeg = (int)Math.Floor(newX - r);
			while (boundaryXNeg > endXNeg)
			{
				if (HasFenceEdgeVForBody(boundaryXNeg, oldY))
					return true;
				boundaryXNeg--;
			}
		}

		if (newY > oldY)
		{
			int boundaryY = (int)Math.Floor(oldY + r) + 1;
			int endY = (int)Math.Floor(newY + r);
			while (boundaryY <= endY)
			{
				if (HasFenceEdgeHForBody(oldX, boundaryY))
					return true;
				boundaryY++;
			}
		}
		else if (newY < oldY)
		{
			int boundaryYNeg = (int)Math.Floor(oldY - r);
			int endYNeg = (int)Math.Floor(newY - r);
			while (boundaryYNeg > endYNeg)
			{
				if (HasFenceEdgeHForBody(oldX, boundaryYNeg))
					return true;
				boundaryYNeg--;
			}
		}

		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected int MapCell(float wx, float wy)
	{
		return MapCellByIndex((int)wx, (int)wy);
	}

	//------------------------------------------------------------------------------------------------
	protected int MapCellByIndex(int ix, int iy)
	{
		if (ix < 0 || ix >= m_iMapWidth || iy < 0 || iy >= m_iMapHeight)
			return 0;

		int index = MapIndex(ix, iy);
		int value = m_aMap.Get(index);
		if (value == 0)
			return 0;

		if (m_aDoorCells.Get(index) == 1 && m_aDoorOpen.Get(index) >= 0.85)
			return 0;

		return value;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsCellSolid(int ix, int iy)
	{
		return MapCellByIndex(ix, iy) != 0;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsCellBlocked(int ix, int iy)
	{
		if (ix < 0 || ix >= m_iMapWidth || iy < 0 || iy >= m_iMapHeight)
			return true;

		if (MapCellByIndex(ix, iy) != 0)
			return true;

		if (m_aFloorMap && m_aFloorMap.Get(MapIndex(ix, iy)) == FLOOR_WATER)
			return true;

		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsTransparentFenceWall(int texID)
	{
		return texID == TEX_WIRED_FENCE;
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawRayWallColumn(float colLeft, float colWidth, float cH, float halfH, float rayDirX, float rayDirY, float perpDist, int side, int texID)
	{
		if (texID == TEX_MOUNTAIN)
			return;

		float wallHeight = cH * WALL_SCALE * GetWallHeightScale(texID) / perpDist;
		if (wallHeight > cH)
			wallHeight = cH;

		float wallTop = halfH - wallHeight * 0.5;
		float wallBottom = wallTop + wallHeight;
		if (IsTerrainBorderWall(texID))
		{
			float borderHeight = wallHeight * BORDER_WALL_HEIGHT_SCALE;
			if (borderHeight > cH * 1.25)
				borderHeight = cH * 1.25;

			float baseSink = wallHeight * BORDER_WALL_BASE_SINK_WALL_FACTOR;
			float maxBaseSink = cH * BORDER_WALL_BASE_SINK_SCREEN;
			if (baseSink > maxBaseSink)
				baseSink = maxBaseSink;

			wallBottom = halfH + wallHeight * 0.5 + baseSink;
			wallTop = wallBottom - borderHeight;
		}

		int shadeIdx = (int)(perpDist / MAX_RAY_DIST * (NUM_SHADES - 1));
		if (shadeIdx < 0) shadeIdx = 0;
		if (shadeIdx >= NUM_SHADES) shadeIdx = NUM_SHADES - 1;

		int shadeTint;
		if (side == 0)
			shadeTint = m_aShadeEW.Get(shadeIdx);
		else
			shadeTint = m_aShadNS.Get(shadeIdx);

		float wallHitU;
		if (side == 0)
		{
			float hitY = m_fPlayerY + perpDist * rayDirY;
			wallHitU = hitY - Math.Floor(hitY);
		}
		else
		{
			float hitX = m_fPlayerX + perpDist * rayDirX;
			wallHitU = hitX - Math.Floor(hitX);
		}

		if (IsTerrainBorderWall(texID))
			PushTerrainBorderContactFill(colLeft, wallBottom, colWidth + 1.0, cH);

		PushWallColumn(colLeft, wallTop, colWidth + 1.0, wallBottom - wallTop, shadeTint, wallHitU, texID);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawFrame()
	{
		if (!m_aDrawCommands)
			m_aDrawCommands = new array<ref CanvasWidgetCommand>();
		else
			m_aDrawCommands.Clear();
		if (!m_aZBuffer)
		{
			m_aZBuffer = new array<float>();
			m_aZBuffer.Resize(NUM_COLUMNS);
		}
		for (int i = 0; i < NUM_COLUMNS; i++)
			m_aZBuffer.Set(i, MAX_RAY_DIST);

		float cW = m_fCanvasW;
		float cH = m_fCanvasH;
		float halfH = cH * 0.5;

		float colWidth = cW / NUM_COLUMNS;

		// Compute indoor flag once per frame — drives resolution scaling throughout.
		bool frameIndoors = IsPlayerIndoors();

		// FOV-cone visibility culling DISABLED — caused visual regressions.
		// m_aVisibleCells stays uninitialised; IsCellVisible short-circuits to true below.

		DrawFlatBackground(cW, cH, halfH, frameIndoors);

		int wallSkipModulo = 0; // disabled — visible vertical stripes when active

		for (int col = 0; col < NUM_COLUMNS; col++)
		{
			float colLeft = col * colWidth;
			float rayAngle = m_fPlayerAngle + ((col / (float)NUM_COLUMNS) - 0.5) * FOV;
			float rayDirX = Math.Cos(rayAngle);
			float rayDirY = Math.Sin(rayAngle);

			int mapX = (int)m_fPlayerX;
			int mapY = (int)m_fPlayerY;

			float deltaDistX;
			float deltaDistY;
			if (Math.AbsFloat(rayDirX) < 0.0001)
				deltaDistX = 1e30;
			else
				deltaDistX = Math.AbsFloat(1.0 / rayDirX);
			if (Math.AbsFloat(rayDirY) < 0.0001)
				deltaDistY = 1e30;
			else
				deltaDistY = Math.AbsFloat(1.0 / rayDirY);

			int stepX;
			int stepY;
			float sideDistX;
			float sideDistY;

			if (rayDirX < 0)
			{
				stepX = -1;
				sideDistX = (m_fPlayerX - mapX) * deltaDistX;
			}
			else
			{
				stepX = 1;
				sideDistX = (mapX + 1.0 - m_fPlayerX) * deltaDistX;
			}

			if (rayDirY < 0)
			{
				stepY = -1;
				sideDistY = (m_fPlayerY - mapY) * deltaDistY;
			}
			else
			{
				stepY = 1;
				sideDistY = (mapY + 1.0 - m_fPlayerY) * deltaDistY;
			}

			bool hit = false;
			int side = 0;
			int hitTexID = 0;
			float fenceDist0 = 0.0;
			float fenceDist1 = 0.0;
			float fenceDist2 = 0.0;
			int fenceSide0 = 0;
			int fenceSide1 = 0;
			int fenceSide2 = 0;
			int fenceCount = 0;
			for (int step = 0; step < MAX_DDA_STEPS; step++)
			{
				if (sideDistX < sideDistY)
				{
					sideDistX += deltaDistX;
					mapX += stepX;
					side = 0;
				}
				else
				{
					sideDistY += deltaDistY;
					mapY += stepY;
					side = 1;
				}

				bool crossedFence = false;
				if (side == 0)
				{
					int fenceBoundaryX = mapX;
					if (stepX < 0)
						fenceBoundaryX = mapX + 1;
					if (HasFenceEdgeV(fenceBoundaryX, mapY))
						crossedFence = true;
				}
				else
				{
					int fenceBoundaryY = mapY;
					if (stepY < 0)
						fenceBoundaryY = mapY + 1;
					if (HasFenceEdgeH(mapX, fenceBoundaryY))
						crossedFence = true;
				}

				if (crossedFence)
				{
					float edgeFenceDist;
					if (side == 0)
						edgeFenceDist = sideDistX - deltaDistX;
					else
						edgeFenceDist = sideDistY - deltaDistY;

					if (edgeFenceDist > 0.01 && fenceCount < FENCE_MAX_RAY_HITS)
					{
						if (fenceCount == 0)
						{
							fenceDist0 = edgeFenceDist;
							fenceSide0 = side;
						}
						else if (fenceCount == 1)
						{
							fenceDist1 = edgeFenceDist;
							fenceSide1 = side;
						}
						else
						{
							fenceDist2 = edgeFenceDist;
							fenceSide2 = side;
						}
						fenceCount++;
					}
				}

				int cellTexID = MapCellByIndex(mapX, mapY);
				if (cellTexID != 0)
				{
					if (IsTransparentFenceWall(cellTexID))
					{
						float fenceDist;
						if (side == 0)
							fenceDist = sideDistX - deltaDistX;
						else
							fenceDist = sideDistY - deltaDistY;

						if (fenceDist > 0.01 && fenceCount < FENCE_MAX_RAY_HITS)
						{
							if (fenceCount == 0)
							{
								fenceDist0 = fenceDist;
								fenceSide0 = side;
							}
							else if (fenceCount == 1)
							{
								fenceDist1 = fenceDist;
								fenceSide1 = side;
							}
							else
							{
								fenceDist2 = fenceDist;
								fenceSide2 = side;
							}
							fenceCount++;
						}

						continue;
					}

					// Cone marking handles visibility; DDA marks removed.
					hit = true;
					hitTexID = cellTexID;
					break;
				}
			}

			if (hit)
			{
				float perpDist;
				if (side == 0)
					perpDist = sideDistX - deltaDistX;
				else
					perpDist = sideDistY - deltaDistY;

				if (perpDist < 0.01)
					perpDist = 0.01;
				if (perpDist > MAX_RAY_DIST)
					perpDist = MAX_RAY_DIST;

				m_aZBuffer.Set(col, perpDist);
				DrawRayWallColumn(colLeft, colWidth, cH, halfH, rayDirX, rayDirY, perpDist, side, hitTexID);
			}

			// Indoors: skip pushing draw geometry on every 4th column (zbuffer already written above).
			// The widened colWidth (+1 overlap) ensures neighboring columns cover the gap.
			if (wallSkipModulo > 0 && IntRemainder(col, wallSkipModulo) == 0)
				continue;

			if (fenceCount > 2)
				DrawRayWallColumn(colLeft, colWidth, cH, halfH, rayDirX, rayDirY, fenceDist2, fenceSide2, TEX_WIRED_FENCE);
			if (fenceCount > 1)
				DrawRayWallColumn(colLeft, colWidth, cH, halfH, rayDirX, rayDirY, fenceDist1, fenceSide1, TEX_WIRED_FENCE);
			if (fenceCount > 0)
				DrawRayWallColumn(colLeft, colWidth, cH, halfH, rayDirX, rayDirY, fenceDist0, fenceSide0, TEX_WIRED_FENCE);
		}

		DrawBillboards(cW, cH);
		DrawWeaponAndHud(cW, cH);

		if (m_fDamageFlash > 0)
			PushRect(0, 0, cW, cH, 0x55FF0000);

		m_wCanvas.SetDrawCommands(m_aDrawCommands);
	}

	//------------------------------------------------------------------------------------------------
	// Returns true if (cx, cy) falls inside the FOV cone marked this frame.
	// Out-of-bounds cells are conservatively treated as visible to avoid gaps at map edges.
	protected bool IsCellVisible(int cx, int cy)
	{
		// FOV-cone culling disabled — always visible.
		return true;
	}

	// Diagnostic toggle — set true to re-enable sky debug tracer rect and per-frame prints.
	protected static const bool DEBUG_SKY = false;
	// Set true to print the cell sampled by the mid band (band 48) and upper-mid band (band 24)
	// once per ~60 frames, confirming water and p-sky are being sampled.
	protected static const bool DEBUG_FLOOR = false;
	protected int m_iFloorDbgCounter;

	//------------------------------------------------------------------------------------------------
	protected void DrawFlatBackground(float cW, float cH, float halfH, bool indoors)
	{
		float lookX = Math.Cos(m_fPlayerAngle);
		float lookY = Math.Sin(m_fPlayerAngle);
		float bandH = halfH / FLAT_BANDS;

		// --- SKY ---
		// Diagnostic Test A: full-stretch baseline UVs (0,0)-(1,1) to isolate whether
		// the bug is UV-math or texture-load.  Scroll math re-enabled below once baseline confirmed.
		// noBlend=true: sky is fully opaque; skips PMA blend that can produce black on opaque EDDS.

		// Per-frame diagnostic print (every frame; only active when DEBUG_SKY=true).
		if (DEBUG_SKY)
			Print("[DOOM][SKY-A] tex=" + m_pSkyTexture + " valid=" + (m_pSkyTexture && m_pSkyTexture.IsValid()) + " halfH=" + halfH + " cW=" + cW);

		// Magenta tracer rect — drawn BEFORE sky image so it shows through if sky is missing.
		// If magenta is invisible the band region itself is wrong (wrong y, off-screen, etc.).
		// If magenta shows but no sky, the texture or UV is the culprit.
		if (DEBUG_SKY)
			PushRect(0, 0, cW, halfH, 0xFFFF00FF);

		if (m_pSkyTexture && m_pSkyTexture.IsValid())
		{
			float skySpan = (FOV / Math.PI2) * SKY_PANORAMA_TILE_X;
			float skyU = (m_fPlayerAngle / Math.PI2) * SKY_PANORAMA_TILE_X;
			DrawWrappedPanorama(m_pSkyTexture, 0, 0, cW, halfH + 1.0, skyU, skySpan);
		}
		else
		{
			PushRect(0, 0, cW, halfH + 1.0, 0xFF1A1A2E);
		}
		DrawMountainHorizon(cW, cH, halfH);

		// --- FLOOR ---
		// Band 0 = top of floor strip (horizon, furthest distance).
		// Band FLAT_BANDS-1 = bottom of screen (nearest ground).
		//
		// Hyperbolic (1/y) projection: sampleDist = cameraConst / (i + 1)
		//   cameraConst = FLAT_BANDS * MIN_FLOOR_DIST
		//   i=0 (horizon): sampleDist = cameraConst → clamped to MAX_FLOOR_DIST
		//   i=FLAT_BANDS-1 (near): sampleDist = MIN_FLOOR_DIST
		// This matches true perspective, distributing bands proportionally across distances.
		// Water ring (dist ~20-24 from spawn) lands at bands i=3..5; p-sky (dist ~25) at i=2..3.
		//
			// Textured near/mid floor strips use world-position UVs. Far ocean/haze stays flat so
			// distant island edges do not drag high-detail grass/dirt into the horizon.

		// MIN_FLOOR_DIST=1.5, MAX_FLOOR_DIST=40.0, FLOOR_CAM_CONST = FLAT_BANDS * 1.5 = 144.0
		// MAX_FLOOR_DIST bumped to 40 so more bands draw and the sky doesn't gap at the horizon.
		// (Enforce does not allow static local vars — constants are inlined here)
		float floorCamConst = FLAT_BANDS * 1.5; // = 96.0 with FLAT_BANDS=64
		float maxFloorDist  = 40.0;

		// Indoor resolution scaling: halve band count and strip count when the player is inside a building.
		// Outdoors quality is fully preserved. Indoor floor/ceiling is acceptably coarser.
		// indoors flag is passed from DrawFrame (computed once per frame).
		int activeBands  = FLAT_BANDS;
		int activeStrips = FLOOR_STRIPS;
		float activeBandH = halfH / activeBands;

		// Keep floor strips on the same angular grid as wall columns.  This makes floor tile edges
		// converge toward border walls and corners instead of drifting on a separate coarse grid.
		int floorNumStrips = activeStrips;	// independent of wall NUM_COLUMNS — floor doesn't need pixel-precision strips
		ref array<float> floorRayDirX = new array<float>();
		ref array<float> floorRayDirY = new array<float>();
		ref array<float> floorWallClipDist = new array<float>();
		ref array<float> floorWallClipBottom = new array<float>();
		for (int floorRayIdx = 0; floorRayIdx < floorNumStrips; floorRayIdx++)
		{
			float floorRayT = floorRayIdx / (float)floorNumStrips;
			float floorRayAngle = m_fPlayerAngle + (floorRayT - 0.5) * FOV;
			float floorDirX = Math.Cos(floorRayAngle);
			float floorDirY = Math.Sin(floorRayAngle);
			float floorClipDist = MAX_RAY_DIST;
			float floorClipBottom = cH + 1.0;
			if (indoors)
			{
				floorClipDist = CastFloorWallClipDistance(floorDirX, floorDirY);
				floorClipBottom = GetProjectedWallBottomForFloorClip(floorDirX, floorDirY, floorClipDist, cH, halfH);
			}
			floorRayDirX.Insert(floorDirX);
			floorRayDirY.Insert(floorDirY);
			floorWallClipDist.Insert(floorClipDist);
			floorWallClipBottom.Insert(floorClipBottom);
		}

		m_iFloorDbgCounter++;
		bool doFloorDbg = DEBUG_FLOOR && (m_iFloorDbgCounter >= 60);
		if (doFloorDbg)
			m_iFloorDbgCounter = 0;

		for (int i = 0; i < activeBands; i++)
		{
			float yFloor = halfH + i * activeBandH;

			// Hyperbolic: large distance at i=0, small at i=FLAT_BANDS-1.
			float sampleDist = floorCamConst / (float)(i + 1);
			bool forceHorizonBand = false;
			if (sampleDist > maxFloorDist)
			{
				// Clamped floor bands stay horizon haze.
				sampleDist = maxFloorDist;
				forceHorizonBand = true;
			}

				// Depth haze weight: only applied beyond 50% of MAX_FLOOR_DIST.
				// hazeT=0 at half-distance, hazeT=1 at full distance → quadratic ramp.
				float hazeT = (sampleDist - maxFloorDist * 0.5) / (maxFloorDist * 0.5);
				if (hazeT < 0) hazeT = 0;
				float hazeWeight = hazeT * hazeT * 0.7;

				// Per-column strip loop using the same FOV as the wall raycaster.
				for (int colIdx = 0; colIdx < floorNumStrips; colIdx++)
				{
					float sampleWorldDist = sampleDist;
					float wallClipDist = floorWallClipDist.Get(colIdx);
					float wallClipBottom = floorWallClipBottom.Get(colIdx);
					float floorBandMidY = yFloor + activeBandH * 0.5;
					if (floorBandMidY >= wallClipBottom && sampleWorldDist > wallClipDist - FLOOR_WALL_CLIP_EPSILON)
				{
					sampleWorldDist = wallClipDist - FLOOR_WALL_CLIP_EPSILON;
					if (sampleWorldDist < 0.05)
						sampleWorldDist = 0.05;
				}

				float worldX = m_fPlayerX + floorRayDirX.Get(colIdx) * sampleWorldDist;
				float worldY = m_fPlayerY + floorRayDirY.Get(colIdx) * sampleWorldDist;
					int cellX = (int)worldX;
					int cellY = (int)worldY;

					float stripX = (colIdx * cW) / (float)floorNumStrips;
					float stripW = cW / (float)floorNumStrips;

					// Ceiling sampling independent from floor: when the band sits above the wall top
					// on screen, its natural sampleDist would land beyond the wall — failing the
					// indoor check and showing sky. Clamp ceiling depth to wallClipDist so we sample
					// the (indoor) cell JUST IN FRONT of the wall, mirroring the floor clamp below.
					float wallClipTop = cH - wallClipBottom;
					float ceilingBandMidY = halfH - (i + 0.5) * activeBandH;
					float ceilingSampleDist = sampleDist;
					bool ceilingAboveWallTop = (ceilingBandMidY < wallClipTop);
					if (ceilingAboveWallTop && ceilingSampleDist > wallClipDist - FLOOR_WALL_CLIP_EPSILON)
					{
						ceilingSampleDist = wallClipDist - FLOOR_WALL_CLIP_EPSILON;
						if (ceilingSampleDist < 0.05)
							ceilingSampleDist = 0.05;
					}
					float ceilingWorldX = m_fPlayerX + floorRayDirX.Get(colIdx) * ceilingSampleDist;
					float ceilingWorldY = m_fPlayerY + floorRayDirY.Get(colIdx) * ceilingSampleDist;
					int ceilingCellX = (int)ceilingWorldX;
					int ceilingCellY = (int)ceilingWorldY;

					if (indoors && sampleDist <= CEILING_MAX_DIST && (ceilingSampleDist < wallClipDist - FLOOR_WALL_CLIP_EPSILON || ceilingAboveWallTop) && IsIndoorCeilingCell(ceilingCellX, ceilingCellY) && IsCellVisible(ceilingCellX, ceilingCellY))
					{
						float yCeil = halfH - (i + 1) * activeBandH;
						int ceilingTint = LerpColor(0xFFD8D3C6, 0xFF8F9FA8, hazeWeight * 0.55);
						ref SharedItemRef ceilingTexture = m_pCeilingTexture;
					if (!ceilingTexture || !ceilingTexture.IsValid())
						ceilingTexture = GetFloorTextureById(FLOOR_CONCRETE);
					if (ceilingTexture && ceilingTexture.IsValid() && sampleDist <= FLOOR_TEXTURE_MAX_DIST)
						PushFloorTextureStrip(ceilingTexture, stripX, yCeil, stripW + 2.0, activeBandH + 2.0, ceilingWorldX, ceilingWorldY, ceilingTint);
					else
						PushRect(stripX, yCeil, stripW + 2.0, activeBandH + 2.0, ceilingTint);
				}

				if (forceHorizonBand)
				{
					PushRect(stripX, yFloor, stripW + 2.0, activeBandH + 2.0, FLOOR_COLOR_HORIZON_HAZE);
					continue;
				}

				// Visibility cull: skip floor strips for cells no DDA ray reached this frame.
				// Horizon-haze bands (forceHorizonBand) already returned above; far-ocean
				// strips at large distances are always outdoors and rays reach them — IsCellVisible
				// will return true for them. We skip only genuinely occluded indoor cells.
				if (!IsCellVisible(cellX, cellY))
					continue;

				int floorId = GetFloorIdAtCell(cellX, cellY);
				int baseColor = GetFloorColorById(floorId);
				bool forceFarOcean = false;
				if (sampleDist >= FLOOR_FAR_OCEAN_START)
				{
					float oceanLookaheadDist = sampleWorldDist + FLOOR_FAR_OCEAN_LOOKAHEAD;
					if (oceanLookaheadDist > maxFloorDist)
						oceanLookaheadDist = maxFloorDist;

					if (oceanLookaheadDist > sampleWorldDist && RayFloorReachesWater(floorRayDirX.Get(colIdx), floorRayDirY.Get(colIdx), sampleWorldDist, oceanLookaheadDist, wallClipDist))
					{
						baseColor = FLOOR_COLOR_WATER_FAR;
						forceFarOcean = true;
					}
				}
				int finalColor = LerpColor(baseColor, FLOOR_COLOR_HORIZON_HAZE, hazeWeight);

				if (!forceFarOcean && sampleDist <= FLOOR_TEXTURE_MAX_DIST)
				{
					ref SharedItemRef floorTexture = GetFloorTextureById(floorId);
					if (floorTexture && floorTexture.IsValid())
					{
						int textureTint = LerpColor(0xFFFFFFFF, FLOOR_COLOR_HORIZON_HAZE, hazeWeight);
						PushFloorTextureStrip(floorTexture, stripX, yFloor, stripW + 2.0, activeBandH + 2.0, worldX, worldY, textureTint);
					}
					else
					{
						PushRect(stripX, yFloor, stripW + 2.0, activeBandH + 2.0, finalColor);
					}
				}
				else
				{
					PushRect(stripX, yFloor, stripW + 2.0, activeBandH + 2.0, finalColor);
				}
			}

			// Debug: sample centre strip at mid-band (i=48) to confirm look direction.
			if (doFloorDbg && i == 48)
			{
				int dbgColIdx = floorNumStrips / 2;
				float dbgSampleDist = sampleDist;
				float dbgWallClipDist = floorWallClipDist.Get(dbgColIdx);
				float dbgWallClipBottom = floorWallClipBottom.Get(dbgColIdx);
				float dbgFloorBandMidY = yFloor + bandH * 0.5;
				if (dbgFloorBandMidY >= dbgWallClipBottom && dbgSampleDist > dbgWallClipDist - FLOOR_WALL_CLIP_EPSILON)
				{
					dbgSampleDist = dbgWallClipDist - FLOOR_WALL_CLIP_EPSILON;
					if (dbgSampleDist < 0.05)
						dbgSampleDist = 0.05;
				}
				float dbgWorldX = m_fPlayerX + floorRayDirX.Get(dbgColIdx) * dbgSampleDist;
				float dbgWorldY = m_fPlayerY + floorRayDirY.Get(dbgColIdx) * dbgSampleDist;
				int dbgCellX = (int)dbgWorldX;
				int dbgCellY = (int)dbgWorldY;
				int dbgFloorId = -1;
				if (m_aFloorMap && dbgCellX >= 0 && dbgCellX < m_iMapWidth && dbgCellY >= 0 && dbgCellY < m_iMapHeight)
					dbgFloorId = m_aFloorMap.Get(MapIndex(dbgCellX, dbgCellY));
				Print("[DOOM][FLOOR-DBG] band=" + i.ToString() + " dist=" + sampleDist.ToString()
					+ " centreStrip=" + dbgColIdx.ToString() + " cell=(" + dbgCellX.ToString() + "," + dbgCellY.ToString() + ")"
					+ " floorId=" + dbgFloorId.ToString());
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected float GetProjectedWallBottomForFloorClip(float rayDirX, float rayDirY, float wallDist, float cH, float halfH)
	{
		if (wallDist >= MAX_RAY_DIST)
			return cH + 1.0;

		int wallCellX = (int)(m_fPlayerX + rayDirX * (wallDist + FLOOR_WALL_CLIP_EPSILON));
		int wallCellY = (int)(m_fPlayerY + rayDirY * (wallDist + FLOOR_WALL_CLIP_EPSILON));
		int texID = MapCellByIndex(wallCellX, wallCellY);

		float wallHeight = cH * WALL_SCALE * GetWallHeightScale(texID) / wallDist;
		if (wallHeight > cH)
			wallHeight = cH;

		float wallBottom = halfH + wallHeight * 0.5;
		if (IsTerrainBorderWall(texID))
		{
			float baseSink = wallHeight * BORDER_WALL_BASE_SINK_WALL_FACTOR;
			float maxBaseSink = cH * BORDER_WALL_BASE_SINK_SCREEN;
			if (baseSink > maxBaseSink)
				baseSink = maxBaseSink;

			wallBottom = wallBottom + baseSink;
		}

		return wallBottom;
	}

	//------------------------------------------------------------------------------------------------
	protected float CastFloorWallClipDistance(float rayDirX, float rayDirY)
	{
		int mapX = (int)m_fPlayerX;
		int mapY = (int)m_fPlayerY;

		float deltaDistX;
		float deltaDistY;
		if (Math.AbsFloat(rayDirX) < 0.0001)
			deltaDistX = 1e30;
		else
			deltaDistX = Math.AbsFloat(1.0 / rayDirX);
		if (Math.AbsFloat(rayDirY) < 0.0001)
			deltaDistY = 1e30;
		else
			deltaDistY = Math.AbsFloat(1.0 / rayDirY);

		int stepX;
		int stepY;
		float sideDistX;
		float sideDistY;

		if (rayDirX < 0)
		{
			stepX = -1;
			sideDistX = (m_fPlayerX - mapX) * deltaDistX;
		}
		else
		{
			stepX = 1;
			sideDistX = (mapX + 1.0 - m_fPlayerX) * deltaDistX;
		}

		if (rayDirY < 0)
		{
			stepY = -1;
			sideDistY = (m_fPlayerY - mapY) * deltaDistY;
		}
		else
		{
			stepY = 1;
			sideDistY = (mapY + 1.0 - m_fPlayerY) * deltaDistY;
		}

		int side = 0;
		bool hit = false;
		for (int step = 0; step < MAX_DDA_STEPS; step++)
		{
			if (sideDistX < sideDistY)
			{
				sideDistX += deltaDistX;
				mapX += stepX;
				side = 0;
			}
			else
			{
				sideDistY += deltaDistY;
				mapY += stepY;
				side = 1;
			}

			int cell = MapCellByIndex(mapX, mapY);
			if (cell != 0 && cell != TEX_MOUNTAIN)
			{
				hit = true;
				break;
			}
		}

		if (!hit)
			return MAX_RAY_DIST;

		float perpDist;
		if (side == 0)
			perpDist = sideDistX - deltaDistX;
		else
			perpDist = sideDistY - deltaDistY;

		if (perpDist < 0.01)
			perpDist = 0.01;
		if (perpDist > MAX_RAY_DIST)
			perpDist = MAX_RAY_DIST;
		return perpDist;
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawMountainHorizon(float cW, float cH, float halfH)
	{
		if (!m_pMountainHorizonTexture || !m_pMountainHorizonTexture.IsValid())
			return;

		float mountainH = cH * HORIZON_MOUNTAIN_HEIGHT_SCREEN;
		if (mountainH < 24.0)
			mountainH = 24.0;

		float overlap = cH * HORIZON_MOUNTAIN_OVERLAP_SCREEN;
		float mountainY = halfH - mountainH + overlap;
		if (mountainY < 0)
			mountainY = 0;

		float mountainSpan = (FOV / Math.PI2) * MOUNTAIN_PANORAMA_TILE_X;
		float mountainU = (m_fPlayerAngle / Math.PI2) * MOUNTAIN_PANORAMA_TILE_X;
		DrawWrappedMountainPanorama(m_pMountainHorizonTexture, 0, mountainY, cW, mountainH, mountainU, mountainSpan);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawWrappedMountainPanorama(SharedItemRef texture, float x, float y, float w, float h, float uStart, float uSpan)
	{
		if (!texture || !texture.IsValid())
			return;

		while (uStart < 0)
			uStart += 1.0;
		while (uStart >= 1.0)
			uStart -= 1.0;

		float remainingU = uSpan;
		float drawX = x;
		while (remainingU > 0.0001)
		{
			float uEnd = uStart + remainingU;
			float segmentU = remainingU;
			if (uEnd > 1.0)
				segmentU = 1.0 - uStart;

			float segmentW = w * (segmentU / uSpan);
			PushImage(texture, Vector(drawX, y, 0), Vector(segmentW + 1.0, h, 0), 0xFFFFFFFF, Vector(uStart, MOUNTAIN_UV_TOP, 0), Vector(uStart + segmentU, MOUNTAIN_UV_BOTTOM, 0));

			drawX = drawX + segmentW;
			remainingU = remainingU - segmentU;
			uStart = 0.0;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawWrappedPanorama(SharedItemRef texture, float x, float y, float w, float h, float uStart, float uSpan)
	{
		if (!texture || !texture.IsValid())
			return;

		while (uStart < 0)
			uStart += 1.0;
		while (uStart >= 1.0)
			uStart -= 1.0;

		float remainingU = uSpan;
		float drawX = x;
		while (remainingU > 0.0001)
		{
			float uEnd = uStart + remainingU;
			float segmentU = remainingU;
			if (uEnd > 1.0)
				segmentU = 1.0 - uStart;

			float segmentW = w * (segmentU / uSpan);
			PushImage(texture, Vector(drawX, y, 0), Vector(segmentW + 1.0, h, 0), 0xFFFFFFFF, Vector(uStart, 0.0, 0), Vector(uStart + segmentU, 1.0, 0), true);

			drawX = drawX + segmentW;
			remainingU = remainingU - segmentU;
			uStart = 0.0;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected bool RayFloorReachesWater(float rayDirX, float rayDirY, float startDist, float endDist, float wallClipDist)
	{
		float maxDist = endDist;
		if (maxDist > wallClipDist - FLOOR_WALL_CLIP_EPSILON)
			maxDist = wallClipDist - FLOOR_WALL_CLIP_EPSILON;

		if (maxDist <= startDist)
			return false;

		float dist = startDist + 1.0;
		while (dist <= maxDist)
		{
			int cellX = (int)(m_fPlayerX + rayDirX * dist);
			int cellY = (int)(m_fPlayerY + rayDirY * dist);
			if (GetFloorIdAtCell(cellX, cellY) == FLOOR_WATER)
				return true;

			dist = dist + 1.0;
		}

		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetFloorTextureAtPlayer()
	{
		return GetFloorTextureAtCell((int)m_fPlayerX, (int)m_fPlayerY);
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetFloorTextureAtCell(int x, int y)
	{
		if (!m_aFloorMap || !m_aFloorTextures)
			return m_pFloorTexture;

		if (x < 0 || x >= m_iMapWidth || y < 0 || y >= m_iMapHeight)
			return m_pFloorTexture;

		int floorId = m_aFloorMap.Get(MapIndex(x, y));
		return GetFloorTextureById(floorId);
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetFloorTextureById(int floorId)
	{
		// FLOOR_PSKY bypasses the texture array and samples the sky texture directly
		// so the outer horizon ring is seamless with the sky band above the horizon line.
		if (floorId == FLOOR_PSKY)
			return m_pSkyTexture;

		if (floorId > 0 && floorId < m_aFloorTextures.Count())
		{
			ref SharedItemRef floorTexture = m_aFloorTextures.Get(floorId);
			if (floorTexture && floorTexture.IsValid())
				return floorTexture;
		}

		return m_pFloorTexture;
	}

	//------------------------------------------------------------------------------------------------
	protected void PushFloorTextureStrip(SharedItemRef texture, float x, float y, float w, float h, float worldX, float worldY, int tint)
	{
		if (!texture || !texture.IsValid())
			return;

		float u = worldX - Math.Floor(worldX);
		float v = worldY - Math.Floor(worldY);
		float span = FLOOR_TEXTURE_UV_SPAN;

		if (u > 1.0 - span)
			u = 1.0 - span;
		if (v > 1.0 - span)
			v = 1.0 - span;
		if (u < 0)
			u = 0;
		if (v < 0)
			v = 0;

		PushImage(texture, Vector(x, y, 0), Vector(w, h, 0), tint, Vector(u, v, 0), Vector(u + span, v + span, 0), true);
	}

	//------------------------------------------------------------------------------------------------
	// Linear interpolate between two ARGB colours. t=0 → colorA, t=1 → colorB.
	protected int LerpColor(int colorA, int colorB, float t)
	{
		if (t <= 0) return colorA;
		if (t >= 1) return colorB;
		int aA = (colorA >> 24) & 0xFF;
		int rA = (colorA >> 16) & 0xFF;
		int gA = (colorA >>  8) & 0xFF;
		int bA =  colorA        & 0xFF;
		int aB = (colorB >> 24) & 0xFF;
		int rB = (colorB >> 16) & 0xFF;
		int gB = (colorB >>  8) & 0xFF;
		int bB =  colorB        & 0xFF;
		int oA = aA + (int)((aB - aA) * t);
		int oR = rA + (int)((rB - rA) * t);
		int oG = gA + (int)((gB - gA) * t);
		int oB = bA + (int)((bB - bA) * t);
		return (oA << 24) | (oR << 16) | (oG << 8) | oB;
	}

	//------------------------------------------------------------------------------------------------
	protected int GetFloorIdAtCell(int x, int y)
	{
		if (!m_aFloorMap || x < 0 || x >= m_iMapWidth || y < 0 || y >= m_iMapHeight)
			return FLOOR_WATER;

		return m_aFloorMap.Get(MapIndex(x, y));
	}

	//------------------------------------------------------------------------------------------------
	protected int GetFloorColorAtCell(int x, int y)
	{
		return GetFloorColorById(GetFloorIdAtCell(x, y));
	}

	//------------------------------------------------------------------------------------------------
	protected int GetFloorColorById(int floorId)
	{
		if (floorId == FLOOR_GRASS)    return FLOOR_COLOR_GRASS;
		if (floorId == FLOOR_CONCRETE) return FLOOR_COLOR_CONCRETE;
		if (floorId == FLOOR_DIRT)     return FLOOR_COLOR_DIRT;
		if (floorId == FLOOR_WATER)    return FLOOR_COLOR_WATER;
		if (floorId == FLOOR_GRASS2)   return FLOOR_COLOR_GRASS;
		if (floorId == FLOOR_DIRT2)    return FLOOR_COLOR_DIRT;
		if (floorId == FLOOR_GARAGE_CONCRETE) return FLOOR_COLOR_CONCRETE;
		if (floorId == FLOOR_CARPET_BUILDING) return 0xFF8E7363;
		if (floorId == FLOOR_TILE_ROUND) return 0xFFB9B5AA;
		if (floorId == FLOOR_TILES)    return 0xFFC0BCB2;
		// FLOOR_PSKY and unknown -> distant water/sky seam colour.
		return FLOOR_COLOR_HORIZON_HAZE;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsIndoorFloorId(int floorId)
	{
		if (floorId == FLOOR_CONCRETE)
			return true;
		if (floorId == FLOOR_GARAGE_CONCRETE)
			return true;
		if (floorId == FLOOR_CARPET_BUILDING)
			return true;
		if (floorId == FLOOR_TILE_ROUND)
			return true;
		if (floorId == FLOOR_TILES)
			return true;

		return false;
	}

	//------------------------------------------------------------------------------------------------
	// Returns true when the player's own cell qualifies as indoor (same 2-boundary rule as ceiling).
	// Used to drive resolution scaling: full quality outdoors, reduced indoors.
	protected bool IsPlayerIndoors()
	{
		int px = (int)m_fPlayerX;
		int py = (int)m_fPlayerY;
		return IsIndoorCeilingCell(px, py);
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsIndoorCeilingCell(int x, int y)
	{
		if (!m_aFloorMap || !m_aMap)
			return false;
		if (!IsIndoorFloorId(GetFloorIdAtCell(x, y)))
			return false;

		int boundaries = 0;
		if (HasBuildingBoundaryInDirection(x, y,  1,  0)) boundaries++;
		if (HasBuildingBoundaryInDirection(x, y, -1,  0)) boundaries++;
		if (HasBuildingBoundaryInDirection(x, y,  0,  1)) boundaries++;
		if (HasBuildingBoundaryInDirection(x, y,  0, -1)) boundaries++;

		// 2+ instead of 3+ — covers doorways, corners, and concrete cells adjacent to open
		// courtyards. Map cells that are genuinely outdoor (concrete pad with sky on 3+ sides)
		// still return 0 or 1 and stay correctly uncovered.
		return boundaries >= 2;
	}

	//------------------------------------------------------------------------------------------------
	protected bool HasBuildingBoundaryInDirection(int x, int y, int dx, int dy)
	{
		for (int step = 1; step <= 14; step++)
		{
			int sx = x + dx * step;
			int sy = y + dy * step;
			if (sx < 0 || sx >= m_iMapWidth || sy < 0 || sy >= m_iMapHeight)
				return false;

			int wallId = m_aMap.Get(MapIndex(sx, sy));
			if (IsBuildingWallForCeiling(wallId))
				return true;
			if (wallId != 0)
				return false;
			if (!IsIndoorFloorId(GetFloorIdAtCell(sx, sy)))
				return false;
		}

		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsBuildingWallForCeiling(int wallId)
	{
		if (wallId <= 0)
			return false;
		if (wallId == TEX_BORDER || wallId == TEX_BORDER_ALPHA || wallId == TEX_MOUNTAIN)
			return false;
		if (wallId == TEX_WIRED_FENCE)
			return false;
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected float GetWallHeightScale(int wallId)
	{
		if (wallId == TEX_WIRED_FENCE)
			return FENCE_WALL_HEIGHT_SCALE;

		if (IsBuildingWallForCeiling(wallId))
			return BUILDING_WALL_HEIGHT_SCALE;

		return 1.0;
	}

	//------------------------------------------------------------------------------------------------
	protected int PackGray(int value)
	{
		if (value < 0) value = 0;
		if (value > 255) value = 255;
		return 0xFF000000 | (value << 16) | (value << 8) | value;
	}

	//------------------------------------------------------------------------------------------------
	protected int IntRemainder(int value, int divisor)
	{
		if (divisor == 0)
			return 0;

		return value - (value / divisor) * divisor;
	}

	//------------------------------------------------------------------------------------------------
	protected int RandomGeneratedInt(int minInclusive, int maxExclusive)
	{
		if (maxExclusive <= minInclusive)
			return minInclusive;
		return Math.RandomInt(minInclusive, maxExclusive);
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsGeneratedOpenCell(int x, int y)
	{
		if (x < 12 || x >= m_iMapWidth - 12 || y < 12 || y >= m_iMapHeight - 12)
			return false;
		if (MapCellByIndex(x, y) != 0)
			return false;

		int floorId = GetFloorIdAtCell(x, y);
		if (floorId == FLOOR_WATER || floorId == FLOOR_PSKY)
			return false;
		if (HasFenceTouchingCell(x, y))
			return false;
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void ClearGeneratedArea(int cx, int cy, int radius)
	{
		for (int y = cy - radius; y <= cy + radius; y++)
		{
			for (int x = cx - radius; x <= cx + radius; x++)
			{
				SetMapCell(x, y, 0);
				SetFloorCell(x, y, FLOOR_GRASS2);
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected bool CanPlaceGeneratedRect(int x0, int y0, int x1, int y1)
	{
		if (x0 < 12 || y0 < 12 || x1 >= m_iMapWidth - 12 || y1 >= m_iMapHeight - 12)
			return false;
		if (GeneratedRectTouchesPlayerStart(x0, y0, x1, y1, 7))
			return false;

		for (int y = y0 - 2; y <= y1 + 2; y++)
		{
			for (int x = x0 - 2; x <= x1 + 2; x++)
			{
				if (x < 0 || x >= m_iMapWidth || y < 0 || y >= m_iMapHeight)
					return false;
				if (MapCellByIndex(x, y) != 0)
					return false;
				int floorId = GetFloorIdAtCell(x, y);
				if (floorId == FLOOR_WATER || floorId == FLOOR_PSKY)
					return false;
			}
		}

		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected bool GeneratedRectTouchesPlayerStart(int x0, int y0, int x1, int y1, int pad)
	{
		int px = (int)m_fPlayerX;
		int py = (int)m_fPlayerY;
		if (x1 < px - pad)
			return false;
		if (x0 > px + pad)
			return false;
		if (y1 < py - pad)
			return false;
		if (y0 > py + pad)
			return false;
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void PlaceGeneratedBuilding(int x0, int y0, int w, int h, int style)
	{
		int x1 = x0 + w - 1;
		int y1 = y0 + h - 1;

		int wallOuter = TEX_GARAGE_OUTSIDE;
		int wallInner = TEX_GARAGE_INSIDE;
		int wallInnerAlt = TEX_BARN_MIXED;
		int floorInside = FLOOR_GARAGE_CONCRETE;
		int floorOutside = FLOOR_DIRT2;
		int detailWall = TEX_BARN_MIXED;

		if (style == 1)
		{
			wallOuter = TEX_BASE;
			wallInner = TEX_HOUSE_INSIDE;
			wallInnerAlt = TEX_HOUSE_WALLPAPER;
			floorInside = FLOOR_CARPET_BUILDING;
			floorOutside = FLOOR_DIRT;
			detailWall = TEX_HOUSE_PHOTO_WALL;
		}
		else if (style == 2)
		{
			wallOuter = TEX_MIL_WALL2_OUTSIDE;
			wallInner = TEX_MIL_GREEN_INSIDE;
			wallInnerAlt = TEX_MIL_WALL2_INSIDE;
			floorInside = FLOOR_TILES;
			floorOutside = FLOOR_DIRT2;
			detailWall = TEX_MIL_WINDOW_INSIDE;
		}

		SetFloorRect(x0 - 1, y0 - 1, x1 + 1, y1 + 1, floorOutside);
		SetWallRect(x0, y0, x1, y1, wallOuter);
		SetFloorRect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, floorInside);

		int doorSide = RandomGeneratedInt(0, 4);
		if (doorSide == 0)
			SetDoorCell(x0 + w / 2, y0);
		else if (doorSide == 1)
			SetDoorCell(x0 + w / 2, y1);
		else if (doorSide == 2)
			SetDoorCell(x0, y0 + h / 2);
		else
			SetDoorCell(x1, y0 + h / 2);

		if (w >= 8)
		{
			int splitX = x0 + w / 2;
			SetWallLineV(splitX, y0 + 2, y1 - 2, wallInner);
			SetMapCell(splitX, y0 + h / 2, 0);
		}

		if (h >= 8)
		{
			int splitY = y0 + h / 2;
			SetWallLineH(x0 + 2, x1 - 2, splitY, wallInnerAlt);
			SetMapCell(x0 + w / 2, splitY, 0);
		}

		if (w >= 7 && h >= 7)
		{
			SetMapCell(x1 - 2, y0 + 2, detailWall);
			if (style == 2)
				SetMapCell(x1 - 3, y1 - 2, detailWall);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void InitGeneratedEnemyStats()
	{
		m_aEnemyStats = new array<ref DOOM_EnemyStats>();
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 30, 1.0,  8.0, 1.2,  6, 0xFFFFFFFF));
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 50, 0.4, 12.0, 1.6, 14, 0xFF8090FF));
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 60, 1.4,  9.0, 0.9, 10, 0xFFFFA060));
		m_aEnemyStats.Insert(new DOOM_EnemyStats(110, 1.7,  0.9, 0.6, 18, 0xFFA07050));
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 70, 1.0, 14.0, 1.1, 10, 0xFFFFFFFF));
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 80, 1.0, 14.0, 1.1, 10, 0xFFFFFFFF));
		m_aEnemyStats.Insert(new DOOM_EnemyStats( 80, 1.10, 1.05, 0.85, 12, 0xFFFFFFFF));
	}

	//------------------------------------------------------------------------------------------------
	protected void AddGeneratedEnemy(float x, float y, DOOM_EnemyType enemyType)
	{
		DOOM_Enemy enemy = new DOOM_Enemy(x, y, enemyType);
		int typeIdx = (int)enemyType;
		if (m_aEnemyStats && typeIdx >= 0 && typeIdx < m_aEnemyStats.Count())
		{
			DOOM_EnemyStats stats = m_aEnemyStats.Get(typeIdx);
			if (stats)
			{
				enemy.m_iHealth = stats.m_iMaxHealth;
				enemy.m_fAttackCooldown = stats.m_fAttackCooldownMax;
			}
		}
		m_aEnemies.Insert(enemy);
	}

	//------------------------------------------------------------------------------------------------
	protected int FindGeneratedOpenCell(float minPlayerDistSq)
	{
		for (int attempt = 0; attempt < 120; attempt++)
		{
			int x = RandomGeneratedInt(12, m_iMapWidth - 12);
			int y = RandomGeneratedInt(12, m_iMapHeight - 12);
			if (!IsGeneratedOpenCell(x, y))
				continue;

			float dx = (x + 0.5) - m_fPlayerX;
			float dy = (y + 0.5) - m_fPlayerY;
			if (dx * dx + dy * dy < minPlayerDistSq)
				continue;

			return MapIndex(x, y);
		}

		return -1;
	}

	//------------------------------------------------------------------------------------------------
	protected void AddGeneratedThing(int thingType, float minPlayerDistSq)
	{
		int idx = FindGeneratedOpenCell(minPlayerDistSq);
		if (idx < 0)
			return;
		int x = IntRemainder(idx, m_iMapWidth);
		int y = idx / m_iMapWidth;
		m_aThings.Insert(new DOOM_Thing(x + 0.5, y + 0.5, thingType));
	}

	//------------------------------------------------------------------------------------------------
	protected void AddGeneratedEnemyRandom(DOOM_EnemyType enemyType, float minPlayerDistSq)
	{
		int idx = FindGeneratedOpenCell(minPlayerDistSq);
		if (idx < 0)
			return;
		int x = IntRemainder(idx, m_iMapWidth);
		int y = idx / m_iMapWidth;
		AddGeneratedEnemy(x + 0.5, y + 0.5, enemyType);
	}

	//------------------------------------------------------------------------------------------------
	protected void ResetGeneratedPlayerState()
	{
		m_fPlayerAngle = 0.0;
		m_iPlayerHealth = 100;
		m_iAmmo = 24;
		m_iShells = 8;
		m_iM9Ammo = 30;
		m_iAKAmmo = 0;
		m_iM4Ammo = 0;
		m_bHasM9 = true;
		m_bHasAK = false;
		m_bHasM4 = false;
		m_iArmor = 0;
		m_iKeys = 0;
		m_iKills = 0;
		m_iScore = 0;
		m_bUseWasDown = false;
		m_bGodMode = false;
		m_bConsoleOpen = false;
		m_sConsoleBuffer = "";
		if (!m_mConsoleKeyDown)
			m_mConsoleKeyDown = new map<int, bool>();
		m_bIsADS = false;
		m_fBobPhase = 0;
		m_eWeapon = DOOM_WeaponType.M9;
		m_fFireCooldown = 0;
		m_fWeaponFlash = 0;
		m_fDamageFlash = 0;
		m_iFaceLook = 0;
		m_iDamageFaceLook = 0;
		m_fFaceLookTimer = 0;
		m_iDeathMessageIdx = -1;
	}

	//------------------------------------------------------------------------------------------------
	protected bool BuildGeneratedRandomLevel(int size)
	{
		InitMapArrays(size, size);

		int max = m_iMapWidth - 1;
		int interiorMin = 12;
		int interiorMax = max - 12;

		SetFloorRect(0, 0, max, max, FLOOR_GRASS2);

		SetWallLineH(0, max, 0, TEX_MOUNTAIN);
		SetWallLineH(0, max, max, TEX_MOUNTAIN);
		SetWallLineV(0, 0, max, TEX_MOUNTAIN);
		SetWallLineV(max, 0, max, TEX_MOUNTAIN);

		SetFloorRect(1, 1, max - 1, 1, FLOOR_PSKY);
		SetFloorRect(1, max - 1, max - 1, max - 1, FLOOR_PSKY);
		SetFloorRect(1, 1, 1, max - 1, FLOOR_PSKY);
		SetFloorRect(max - 1, 1, max - 1, max - 1, FLOOR_PSKY);

		SetFloorRect(2, 2, max - 2, 7, FLOOR_WATER);
		SetFloorRect(2, max - 7, max - 2, max - 2, FLOOR_WATER);
		SetFloorRect(2, 2, 7, max - 2, FLOOR_WATER);
		SetFloorRect(max - 7, 2, max - 2, max - 2, FLOOR_WATER);

		SetFloorRect(8, 8, max - 8, 10, FLOOR_DIRT);
		SetFloorRect(8, max - 10, max - 8, max - 8, FLOOR_DIRT);
		SetFloorRect(8, 8, 10, max - 8, FLOOR_DIRT);
		SetFloorRect(max - 10, 8, max - 8, max - 8, FLOOR_DIRT);

		SetWallLineH(12, max - 12, 10, TEX_BORDER_ALPHA);
		SetWallLineV(10, 12, max - 12, TEX_BORDER_ALPHA);

		for (int road = 0; road < 3; road++)
		{
			int ry = RandomGeneratedInt(interiorMin + 5, interiorMax - 5);
			SetFloorRect(interiorMin, ry, interiorMax, ry + 1, FLOOR_DIRT2);
		}
		for (int roadV = 0; roadV < 3; roadV++)
		{
			int rx = RandomGeneratedInt(interiorMin + 5, interiorMax - 5);
			SetFloorRect(rx, interiorMin, rx + 1, interiorMax, FLOOR_DIRT2);
		}

		m_fPlayerX = m_iMapWidth * 0.5 + 0.5;
		m_fPlayerY = m_iMapHeight * 0.5 + 0.5;
		ClearGeneratedArea((int)m_fPlayerX, (int)m_fPlayerY, 4);

		int placed = 0;
		for (int attempt = 0; attempt < 90 && placed < 16; attempt++)
		{
			int w = RandomGeneratedInt(7, 15);
			int h = RandomGeneratedInt(7, 14);
			int x0 = RandomGeneratedInt(interiorMin, interiorMax - w);
			int y0 = RandomGeneratedInt(interiorMin, interiorMax - h);
			if (!CanPlaceGeneratedRect(x0, y0, x0 + w - 1, y0 + h - 1))
				continue;

			int style = RandomGeneratedInt(0, 3);
			PlaceGeneratedBuilding(x0, y0, w, h, style);
			placed++;
		}

		for (int yard = 0; yard < 5; yard++)
		{
			int x = RandomGeneratedInt(interiorMin, interiorMax - 10);
			int y = RandomGeneratedInt(interiorMin, interiorMax - 8);
			int w = RandomGeneratedInt(8, 15);
			int h = RandomGeneratedInt(6, 12);
			if (GeneratedRectTouchesPlayerStart(x, y, x + w, y + h, 7))
				continue;

			SetFloorRect(x, y, x + w, y + h, FLOOR_GARAGE_CONCRETE);
			SetFenceLineH(x, x + w, y);
			SetFenceLineH(x, x + w, y + h);
			SetFenceLineV(x, y, y + h);
			SetFenceLineV(x + w, y, y + h);
		}

		SanitizeDisallowedConcreteBuildingWalls();
		SanitizeInteriorDetailPanels();

		InitGeneratedEnemyStats();
		m_aEnemies = new array<ref DOOM_Enemy>();
		m_aThings = new array<ref DOOM_Thing>();

		m_aThings.Insert(new DOOM_Thing(m_fPlayerX + 2.0, m_fPlayerY, DOOM_ThingType.PICKUP_HEALTH));
		m_aThings.Insert(new DOOM_Thing(m_fPlayerX - 2.0, m_fPlayerY, DOOM_ThingType.PICKUP_M9_AMMO));
		m_aThings.Insert(new DOOM_Thing(m_fPlayerX, m_fPlayerY + 2.0, DOOM_ThingType.PICKUP_ARMOR));

		for (int th = 0; th < 14; th++)
			AddGeneratedThing(DOOM_ThingType.PICKUP_HEALTH, 80.0);
		for (int ta = 0; ta < 10; ta++)
			AddGeneratedThing(DOOM_ThingType.PICKUP_ARMOR, 80.0);
		for (int tm9 = 0; tm9 < 12; tm9++)
			AddGeneratedThing(DOOM_ThingType.PICKUP_M9_AMMO, 80.0);
		for (int tak = 0; tak < 8; tak++)
			AddGeneratedThing(DOOM_ThingType.PICKUP_AK_AMMO, 100.0);
		for (int tm4 = 0; tm4 < 8; tm4++)
			AddGeneratedThing(DOOM_ThingType.PICKUP_M4_AMMO, 100.0);
		AddGeneratedThing(DOOM_ThingType.PICKUP_AK_GUN, 180.0);
		AddGeneratedThing(DOOM_ThingType.PICKUP_M4_GUN, 220.0);

		for (int er = 0; er < 12; er++)
			AddGeneratedEnemyRandom(DOOM_EnemyType.SERGEI, 220.0);
		for (int eb = 0; eb < 8; eb++)
			AddGeneratedEnemyRandom(DOOM_EnemyType.BLUFOR_SOLDIER, 240.0);
		for (int ez = 0; ez < 14; ez++)
			AddGeneratedEnemyRandom(DOOM_EnemyType.ZOMBIE, 120.0);

		ResetGeneratedPlayerState();

		Print("[DOOM] Generated random fallback level: " + m_iMapWidth.ToString() + "x" + m_iMapHeight.ToString()
			+ ", buildings=" + placed.ToString()
			+ ", enemies=" + m_aEnemies.Count().ToString()
			+ ", things=" + m_aThings.Count().ToString());
		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawBillboards(float cW, float cH)
	{
		ref array<int> drawnThings = new array<int>();
		ref array<int> drawnEnemies = new array<int>();

		for (int i = 0; i < m_aThings.Count(); i++)
			drawnThings.Insert(0);
		for (int j = 0; j < m_aEnemies.Count(); j++)
			drawnEnemies.Insert(0);

		// Sprite pre-cull DISABLED — reverted along with FOV-cone culling.
		int total = m_aThings.Count() + m_aEnemies.Count();
		for (int pass = 0; pass < total; pass++)
		{
			int bestKind = -1;
			int bestIndex = -1;
			float bestDistSq = -1.0;

			for (int ti = 0; ti < m_aThings.Count(); ti++)
			{
				if (drawnThings.Get(ti) == 1)
					continue;
				DOOM_Thing thing = m_aThings.Get(ti);
				if (!thing || !thing.m_bActive)
					continue;
				float dx = thing.m_fX - m_fPlayerX;
				float dy = thing.m_fY - m_fPlayerY;
				float distSq = dx * dx + dy * dy;
				if (distSq > bestDistSq)
				{
					bestKind = 0;
					bestIndex = ti;
					bestDistSq = distSq;
				}
			}

			for (int ei = 0; ei < m_aEnemies.Count(); ei++)
			{
				if (drawnEnemies.Get(ei) == 1)
					continue;
				DOOM_Enemy enemy = m_aEnemies.Get(ei);
				if (!enemy)
					continue;
				if (!enemy.m_bAlive && enemy.m_fDeathTimer <= 0)
					continue;
				float dx = enemy.m_fX - m_fPlayerX;
				float dy = enemy.m_fY - m_fPlayerY;
				float distSq = dx * dx + dy * dy;
				if (distSq > bestDistSq)
				{
					bestKind = 1;
					bestIndex = ei;
					bestDistSq = distSq;
				}
			}

			if (bestKind < 0)
				break;

			if (bestKind == 0)
			{
				drawnThings.Set(bestIndex, 1);
				DOOM_Thing thing = m_aThings.Get(bestIndex);
				DrawSpriteAt(GetThingTexture(thing), thing.m_fX, thing.m_fY, GetThingSpriteScale(thing), cW, cH, 0xFFFFFFFF, 1.0, GetThingSpriteYAnchor(thing));
			}
			else
			{
				drawnEnemies.Set(bestIndex, 1);
				DOOM_Enemy enemy = m_aEnemies.Get(bestIndex);
				int tint = GetEnemyColorTint(enemy);
				float aspect = GetEnemySpriteAspect(enemy);
				float enemyScale = GetEnemySpriteScale(enemy);
				float enemyYAnchor = GetEnemySpriteYAnchor(enemy);
				DrawSpriteAt(GetEnemyTexture(enemy), enemy.m_fX, enemy.m_fY, enemyScale, cW, cH, tint, aspect, enemyYAnchor);
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetThingTexture(DOOM_Thing thing)
	{
		if (!thing)
			return null;

		if (thing.m_iType == DOOM_ThingType.PICKUP_HEALTH)
		{
			if (m_pHealthItemTexture && m_pHealthItemTexture.IsValid())
				return m_pHealthItemTexture;	// prefer arghguns health icon
			return m_pStimTexture;	// fall back to freedoom stim
		}
		if (thing.m_iType == DOOM_ThingType.PICKUP_ARMOR && m_pArmorItemTexture && m_pArmorItemTexture.IsValid())
			return m_pArmorItemTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_AMMO)
			return m_pClipTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_BLUE_KEY)
			return m_pBlueKeyTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_RED_KEY)
			return m_pRedKeyTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_YELLOW_KEY)
			return m_pYellowKeyTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_M9_AMMO && m_pM9AmmoBoxTexture && m_pM9AmmoBoxTexture.IsValid())
			return m_pM9AmmoBoxTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_AK_AMMO && m_pAKAmmoBoxTexture && m_pAKAmmoBoxTexture.IsValid())
			return m_pAKAmmoBoxTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_M4_AMMO && m_pM4AmmoBoxTexture && m_pM4AmmoBoxTexture.IsValid())
			return m_pM4AmmoBoxTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_AK_GUN && m_pAKGunDropTexture && m_pAKGunDropTexture.IsValid())
			return m_pAKGunDropTexture;
		if (thing.m_iType == DOOM_ThingType.PICKUP_M4_GUN && m_pM4GunDropTexture && m_pM4GunDropTexture.IsValid())
			return m_pM4GunDropTexture;
		// Fall back to generic ammo/health sprites if new icon textures aren't loaded yet
		if (thing.m_iType == DOOM_ThingType.PICKUP_M9_AMMO ||
			thing.m_iType == DOOM_ThingType.PICKUP_AK_AMMO ||
			thing.m_iType == DOOM_ThingType.PICKUP_M4_AMMO)
			return m_pClipTexture;

		return m_pBarrelTexture;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsAmmoThing(DOOM_Thing thing)
	{
		if (!thing)
			return false;

		if (thing.m_iType == DOOM_ThingType.PICKUP_AMMO)
			return true;
		if (thing.m_iType == DOOM_ThingType.PICKUP_M9_AMMO)
			return true;
		if (thing.m_iType == DOOM_ThingType.PICKUP_AK_AMMO)
			return true;
		if (thing.m_iType == DOOM_ThingType.PICKUP_M4_AMMO)
			return true;

		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsGunPickupThing(DOOM_Thing thing)
	{
		if (!thing)
			return false;

		if (thing.m_iType == DOOM_ThingType.PICKUP_AK_GUN)
			return true;
		if (thing.m_iType == DOOM_ThingType.PICKUP_M4_GUN)
			return true;

		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected float GetThingSpriteScale(DOOM_Thing thing)
	{
		if (IsAmmoThing(thing))
			return 0.34;

		if (thing && thing.m_iType == DOOM_ThingType.PICKUP_ARMOR)
			return 0.42;
		if (thing && thing.m_iType == DOOM_ThingType.PICKUP_HEALTH)
			return 0.42;
		if (IsGunPickupThing(thing))
			return 0.46;

		return 0.55;
	}

	//------------------------------------------------------------------------------------------------
	protected float GetThingSpriteYAnchor(DOOM_Thing thing)
	{
		if (IsAmmoThing(thing))
			return 0.24;

		if (IsGunPickupThing(thing))
			return 0.30;

		if (thing && thing.m_iType == DOOM_ThingType.PICKUP_ARMOR)
			return 0.34;
		if (thing && thing.m_iType == DOOM_ThingType.PICKUP_HEALTH)
			return 0.34;

		return 0.38;
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetEnemyTexture(DOOM_Enemy enemy)
	{
		if (!enemy)
			return null;

		int idx = (int)enemy.m_iType;

		// Use per-type sprite arrays if available
		if (m_aEnemyWalk && idx >= 0 && idx < m_aEnemyWalk.Count())
		{
			if (!enemy.m_bAlive)
			{
				if (m_aEnemyDeath && idx < m_aEnemyDeath.Count())
				{
					ref SharedItemRef d = m_aEnemyDeath.Get(idx);
					if (d && d.IsValid())
						return d;
				}
				return m_pEnemyDeathTexture;
			}
			if (enemy.m_fPainTimer > 0)
			{
				if (m_aEnemyPain && idx < m_aEnemyPain.Count())
				{
					ref SharedItemRef p = m_aEnemyPain.Get(idx);
					if (p && p.IsValid())
						return p;
				}
				return m_pEnemyPainTexture;
			}

			// Fetch type-specific cooldown max for attack-flash threshold
			float cdMax = 1.0;
			if (m_aEnemyStats && idx < m_aEnemyStats.Count())
			{
				DOOM_EnemyStats s = m_aEnemyStats.Get(idx);
				if (s)
					cdMax = s.m_fAttackCooldownMax;
			}
			if (enemy.m_fAttackCooldown > cdMax * 0.76)
			{
				if (m_aEnemyAttack && idx < m_aEnemyAttack.Count())
				{
					ref SharedItemRef a = m_aEnemyAttack.Get(idx);
					if (a && a.IsValid())
						return a;
				}
				return m_pEnemyAttackTexture;
			}

			if (enemy.m_iType == DOOM_EnemyType.ZOMBIE && m_aEnemyWalkAlt && idx < m_aEnemyWalkAlt.Count())
			{
				int phase = (int)(GetDoomAudioTime() * 4.0 + enemy.m_fX + enemy.m_fY);
				if (IntRemainder(phase, 2) != 0)
				{
					ref SharedItemRef alt = m_aEnemyWalkAlt.Get(idx);
					if (alt && alt.IsValid())
						return alt;
				}
			}

			ref SharedItemRef w = m_aEnemyWalk.Get(idx);
			if (w && w.IsValid())
				return w;
		}

		// Legacy fallback (FNG / unknown)
		if (!enemy.m_bAlive)
			return m_pEnemyDeathTexture;
		if (enemy.m_fPainTimer > 0)
			return m_pEnemyPainTexture;
		if (enemy.m_fAttackCooldown > 0.95)
			return m_pEnemyAttackTexture;
		return m_pEnemyWalkTexture;
	}

	//------------------------------------------------------------------------------------------------
	protected int GetEnemyColorTint(DOOM_Enemy enemy)
	{
		if (!enemy || !m_aEnemyStats)
			return 0xFFFFFFFF;
		int idx = (int)enemy.m_iType;
		if (idx < 0 || idx >= m_aEnemyStats.Count())
			return 0xFFFFFFFF;
		DOOM_EnemyStats s = m_aEnemyStats.Get(idx);
		if (!s)
			return 0xFFFFFFFF;
		// Distance darkening is applied separately in DrawSpriteAt; the tint here only applies hue.
		// We blend the stored tint with the distance brightness by applying it as a base color.
		// Return the ARGB tint; DrawSpriteAt will modulate it with DistanceTint.
		return s.m_iColorTint;
	}

	//------------------------------------------------------------------------------------------------
	protected float GetEnemySpriteAspect(DOOM_Enemy enemy)
	{
		if (!enemy)
			return 1.0;

		if (enemy.m_iType == DOOM_EnemyType.SERGEI || enemy.m_iType == DOOM_EnemyType.BLUFOR_SOLDIER)
		{
			if (!enemy.m_bAlive)
				return 1.81;
			if (enemy.m_fPainTimer > 0)
				return 0.69;

			float cdMax = 1.0;
			int idx = (int)enemy.m_iType;
			if (m_aEnemyStats && idx >= 0 && idx < m_aEnemyStats.Count())
			{
				DOOM_EnemyStats stats = m_aEnemyStats.Get(idx);
				if (stats)
					cdMax = stats.m_fAttackCooldownMax;
			}
			if (enemy.m_fAttackCooldown > cdMax * 0.76)
				return 0.62;

			return 0.62;
		}

		if (enemy.m_iType == DOOM_EnemyType.ZOMBIE)
		{
			if (!enemy.m_bAlive)
				return 2.31;
			if (enemy.m_fPainTimer > 0)
				return 0.51;

			float cdMax = 1.0;
			int idx = (int)enemy.m_iType;
			if (m_aEnemyStats && idx >= 0 && idx < m_aEnemyStats.Count())
			{
				DOOM_EnemyStats stats = m_aEnemyStats.Get(idx);
				if (stats)
					cdMax = stats.m_fAttackCooldownMax;
			}
			if (enemy.m_fAttackCooldown > cdMax * 0.76)
				return 1.37;

			return 0.61;
		}

		if (!enemy.m_bAlive)
			return 1.35;

		return 1.0;
	}

	//------------------------------------------------------------------------------------------------
	protected float GetEnemySpriteScale(DOOM_Enemy enemy)
	{
		if (!enemy)
			return 0.95;

		if (enemy.m_iType == DOOM_EnemyType.SERGEI || enemy.m_iType == DOOM_EnemyType.BLUFOR_SOLDIER)
		{
			if (!enemy.m_bAlive)
				return 0.42;
			return 1.08;
		}
		if (enemy.m_iType == DOOM_EnemyType.ZOMBIE)
		{
			if (!enemy.m_bAlive)
				return 0.34;
			if (enemy.m_fPainTimer > 0)
				return 0.46;
			return 0.88;
		}
		if (!enemy.m_bAlive)
			return 0.50;

		return 0.95;
	}

	//------------------------------------------------------------------------------------------------
	protected float GetEnemySpriteYAnchor(DOOM_Enemy enemy)
	{
		if (!enemy)
			return 0.45;

		if (enemy.m_bAlive)
			return 0.45;

		// Death sprites are lying/wide frames, so their sprite height is much shorter than the
		// standing enemy frame. Lower the billboard anchor so the corpse base stays near the old feet.
		if (enemy.m_iType == DOOM_EnemyType.SERGEI || enemy.m_iType == DOOM_EnemyType.BLUFOR_SOLDIER)
			return -0.55;
		if (enemy.m_iType == DOOM_EnemyType.ZOMBIE)
			return -0.35;

		return -0.05;
	}

	//------------------------------------------------------------------------------------------------
	// colorTint: ARGB hue multiply (0xFFFFFFFF = neutral). Blended with distance shade per channel.
	protected void DrawSpriteAt(SharedItemRef texture, float worldX, float worldY, float scale, float cW, float cH, int colorTint = 0xFFFFFFFF, float aspect = 1.0, float yAnchor = 0.45)
	{
		if (!texture || !texture.IsValid())
			return;

		float relX = worldX - m_fPlayerX;
		float relY = worldY - m_fPlayerY;
		float dirX = Math.Cos(m_fPlayerAngle);
		float dirY = Math.Sin(m_fPlayerAngle);
		float planeScale = 0.57735; // tan(60-degree FOV / 2)
		float planeX = -dirY * planeScale;
		float planeY = dirX * planeScale;
		float det = planeX * dirY - dirX * planeY;
		if (Math.AbsFloat(det) < 0.0001)
			return;

		float invDet = 1.0 / det;
		float transformX = invDet * (dirY * relX - dirX * relY);
		float transformY = invDet * (-planeY * relX + planeX * relY);
		if (transformY <= 0.12)
			return;

		float screenX = cW * 0.5 * (1.0 + transformX / transformY);

		float spriteH = Math.AbsFloat(cH / transformY) * scale;
		float spriteW = spriteH * aspect;
		if (spriteH < 4)
			return;

		float x = screenX - spriteW * 0.5;
		float y = cH * 0.5 - spriteH * yAnchor;

		// Cheap early-out: if every zbuffer column covering this sprite is closer than the sprite,
		// skip the whole thing. IsBillboardHiddenByWalls returns true only when ALL columns occlude.
		if (IsBillboardHiddenByWalls(x, spriteW, transformY, cW))
			return;

		// Blend distance shade with per-type hue tint.
		// shade gives a gray brightness 0xFF..0x30. Multiply tint channels by shade/255.
		int shade = DistanceTint(transformY);
		int finalColor;
		if (colorTint == 0xFFFFFFFF)
		{
			finalColor = shade;
		}
		else
		{
			int sA = (shade >> 24) & 0xFF;
			int sR = (shade >> 16) & 0xFF;
			int sG = (shade >>  8) & 0xFF;
			int sB =  shade        & 0xFF;
			int tR = (colorTint >> 16) & 0xFF;
			int tG = (colorTint >>  8) & 0xFF;
			int tB =  colorTint        & 0xFF;
			int fR = (sR * tR) / 255;
			int fG = (sG * tG) / 255;
			int fB = (sB * tB) / 255;
			finalColor = (sA << 24) | (fR << 16) | (fG << 8) | fB;
		}

		// Per-column strip rendering: depth-test each zbuffer column against the sprite's distance.
		// Strips where a wall is closer than the sprite are skipped, producing correct partial
		// occlusion at wall edges and inside buildings (fixes wall-corner popping, item popping,
		// and the "floating" appearance when only the lower columns are wall-occluded).
		float colWidth = cW / NUM_COLUMNS;
		float zEpsilon = 0.12;

		// Clamp zbuffer column range to those that overlap the sprite's screen rect.
		int startCol = (int)(x / cW * NUM_COLUMNS);
		int endCol   = (int)((x + spriteW) / cW * NUM_COLUMNS);
		if (startCol < 0)           startCol = 0;
		if (endCol >= NUM_COLUMNS)  endCol   = NUM_COLUMNS - 1;

		// Walk columns, merging consecutive visible columns into contiguous runs to minimize draw calls.
		int runStart = -1;
		for (int col = startCol; col <= endCol + 1; col++)
		{
			bool visible = (col <= endCol) && m_aZBuffer && (m_aZBuffer.Get(col) + zEpsilon >= transformY);

			if (visible && runStart < 0)
			{
				// Begin a new run.
				runStart = col;
			}
			else if (!visible && runStart >= 0)
			{
				// Flush the run [runStart, col-1].
				float runScreenX0 = runStart * colWidth;
				float runScreenX1 = col * colWidth;

				// Clamp run to sprite edges.
				if (runScreenX0 < x)            runScreenX0 = x;
				if (runScreenX1 > x + spriteW)  runScreenX1 = x + spriteW;

				float runW = runScreenX1 - runScreenX0;
				if (runW > 0)
				{
					float uStart = (runScreenX0 - x) / spriteW;
					float uEnd   = (runScreenX1 - x) / spriteW;
					PushImage(texture, Vector(runScreenX0, y, 0), Vector(runW, spriteH, 0), finalColor, Vector(uStart, 0.0, 0), Vector(uEnd, 1.0, 0));
				}
				runStart = -1;
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsBillboardHiddenByWalls(float x, float spriteW, float dist, float cW)
	{
		if (!m_aZBuffer || cW <= 0 || spriteW <= 0)
			return false;

		float x0 = x;
		float x1 = x + spriteW;
		if (x1 < 0 || x0 > cW)
			return true;

		int startCol = (int)(x0 / cW * NUM_COLUMNS);
		int endCol = (int)(x1 / cW * NUM_COLUMNS);
		if (startCol < 0)
			startCol = 0;
		if (endCol >= NUM_COLUMNS)
			endCol = NUM_COLUMNS - 1;

		float zEpsilon = 0.12;
		for (int col = startCol; col <= endCol; col++)
		{
			if (m_aZBuffer.Get(col) + zEpsilon >= dist)
				return false;
		}

		return true;
	}

	//------------------------------------------------------------------------------------------------
	protected int DistanceTint(float dist)
	{
		int value = (int)(235.0 - dist * 10.0);
		if (value < 48) value = 48;
		if (value > 255) value = 255;
		return 0xFF000000 | (value << 16) | (value << 8) | value;
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawWeaponAndHud(float cW, float cH)
	{
		float hudH = cW * 0.085;
		if (hudH < 104.0)
			hudH = 104.0;
		if (hudH > cH * 0.18)
			hudH = cH * 0.18;
		float hudY = cH - hudH;
		bool playerDead = IsPlayerDead();

		if (!playerDead)
		{
			ref SharedItemRef weaponTex = GetWeaponIdleTexture();
			if (m_fWeaponFlash > 0)
				weaponTex = GetWeaponFireFrame();

			float weaponH = cH * 0.34;
			// arghguns sprites are higher-res / larger framing — give them more screen real estate.
			if (m_eWeapon == DOOM_WeaponType.M9)
			{
				weaponH = cH * 0.60;
				if (m_bIsADS) weaponH = cH * 0.48;	// M9 ADS framed closer, needs less screen
			}
			else if (m_eWeapon == DOOM_WeaponType.AK || m_eWeapon == DOOM_WeaponType.M4 || m_eWeapon == DOOM_WeaponType.SHOTGUN)
			{
				weaponH = cH * 0.60;
			}
			float weaponW = weaponH * 1.12;
			float weaponX = cW * 0.5 - weaponW * 0.5;
			// 0.84 = 84% of sprite above HUD line, 16% hidden behind HUD. Lower anchor = sprite drawn
			// lower on screen. M9 ADS uses 0.90 so the barrel sits at roughly the same screen height
			// as the M9 hip-fire barrel (sprite is smaller, so a slightly higher anchor matches Y).
			float weaponYAnchor = 0.84;
			if (m_eWeapon == DOOM_WeaponType.M9 && m_bIsADS)
				weaponYAnchor = 0.90;
			float weaponY = cH - hudH - weaponH * weaponYAnchor;

			// Apply weapon bob — amplitude scales with canvas height so it's resolution-independent.
			// ADS uses dampened amplitude (~25% of hip).
			float bobAmp = BOB_AMP_HIP;
			if (m_bIsADS) bobAmp = BOB_AMP_ADS;
			// Scale to actual canvas so 6 units lands at roughly the right pixel count at all resolutions.
			float bobScale = cH / 1080.0;
			weaponY = weaponY + Math.Sin(m_fBobPhase) * bobAmp * bobScale;

			// Draw muzzle flash BEFORE the weapon so the gun renders on top of it
			// (flash appears to peek out from behind the barrel).
			ref SharedItemRef activeMuzzle = m_pWeaponMuzzleTexture;
			if (m_eWeapon == DOOM_WeaponType.SHOTGUN)
				activeMuzzle = m_pShotgunMuzzleTexture;
			else if (m_eWeapon == DOOM_WeaponType.M9)
				activeMuzzle = m_pM9MuzzleTexture;
			else if (m_eWeapon == DOOM_WeaponType.AK)
				activeMuzzle = m_pAKMuzzleTexture;
			else if (m_eWeapon == DOOM_WeaponType.M4)
				activeMuzzle = m_pM4MuzzleTexture;
			if (m_fWeaponFlash > 0.02 && activeMuzzle && activeMuzzle.IsValid())
			{
				// Per-weapon barrel-exit anchor (normalized inside the weapon sprite box).
				// 0,0 = sprite top-left; 1,1 = sprite bottom-right. Tune to match each gun's barrel tip.
				// Freedoom pistol/shotgun: barrel near sprite top, left of center.
				float muzAnchorXRatio = 0.42;
				float muzAnchorYRatio = 0.02;
				float flashSizeRatio = 0.34;

				if (m_eWeapon == DOOM_WeaponType.M9)
				{
					// M9 hip-fire sprite: gun tilted slightly right, barrel exits upper-right area.
					muzAnchorXRatio = 0.45;
					muzAnchorYRatio = 0.40;	// nudged further down so flash sits right on the barrel tip
					if (m_bIsADS)
					{
						// ADS sprite: gun centered, barrel exits dead-center top.
						muzAnchorXRatio = 0.50;	// pulled left to align with the actual barrel
						muzAnchorYRatio = 0.22;
					}
					flashSizeRatio = 0.26;
				}
				else if (m_eWeapon == DOOM_WeaponType.AK)
				{
					// AK held diagonal — barrel exits FAR upper-right of the sprite.
					muzAnchorXRatio = 0.45;	// was 0.72 — pulled left to sit on the barrel tip
					muzAnchorYRatio = 0.32;
					if (m_bIsADS)
					{
						// ADS: barrel nose centered; flash sits at the nose, slightly left of front sight.
						muzAnchorXRatio = 0.50;
						muzAnchorYRatio = 0.36;
					}
					flashSizeRatio = 0.30;
				}
				else if (m_eWeapon == DOOM_WeaponType.M4)
				{
					// M4 idle/hip sprite has the barrel going upper-LEFT of the sprite center.
					muzAnchorXRatio = 0.39;
					muzAnchorYRatio = 0.35;	// nudged down from 0.18 so flash sits on the barrel
					if (m_bIsADS)
					{
						muzAnchorXRatio = 0.50;	// was 0.55 — pulled left to align with barrel
						muzAnchorYRatio = 0.34;
					}
					flashSizeRatio = 0.30;
				}
				else if (m_eWeapon == DOOM_WeaponType.SHOTGUN)
				{
					// Pump shotgun: barrel exits the upper-centre of the sprite.
					muzAnchorXRatio = 0.385;	// hip: nudged left onto the barrel tip
					muzAnchorYRatio = 0.24;
					if (m_bIsADS)
					{
						muzAnchorXRatio = 0.50;
						muzAnchorYRatio = 0.32;	// ADS: brought down onto the barrel nose
					}
					flashSizeRatio = 0.32;
				}

				float flashSize = weaponH * flashSizeRatio;
				float muzzleAnchorX = weaponX + weaponW * muzAnchorXRatio;
				float muzzleAnchorY = weaponY + weaponH * muzAnchorYRatio;
				float flashX = muzzleAnchorX - flashSize * 0.5;
				float flashY = muzzleAnchorY - flashSize * 0.5;
				PushImage(activeMuzzle, Vector(flashX, flashY, 0), Vector(flashSize, flashSize, 0), 0xFFFFFFFF, Vector(0.0, 0.0, 0), Vector(1.0, 1.0, 0));
			}

			if (weaponTex && weaponTex.IsValid())
				PushImage(weaponTex, Vector(weaponX, weaponY, 0), Vector(weaponW, weaponH, 0), 0xFFFFFFFF, Vector(0.0, 0.0, 0), Vector(1.0, 1.0, 0));
		}

		// Draw arghstbar background (or dark-brown fallback).
		if (m_pHudBarTexture && m_pHudBarTexture.IsValid())
			PushImage(m_pHudBarTexture, Vector(0, hudY, 0), Vector(cW, hudH, 0), 0xFFFFFFFF, Vector(0.0, 0.0, 0), Vector(1.0, 1.0, 0));
		else
			PushRect(0, hudY, cW, hudH, 0xFF2A2420);

		float hudScaleX = cW / 320.0;
		float hudScaleY = hudH / 32.0;

		// Face slot centered on HUD_DOOM_X_FACE: draw the GOAT face sprite.
		// Falls back to a health-reactive color block if HUD_FACE_USE_COLOR_BLOCK
		// is set, or if the goat face texture failed to load.
		float faceSlotW = 28.0 * hudScaleX;
		float faceSlotH = hudH * 0.80;
		float faceSlotX = HUD_DOOM_X_FACE * hudScaleX - faceSlotW * 0.5;
		float faceSlotY = hudY + hudH * 0.10;

		ref SharedItemRef faceTex = null;
		if (!HUD_FACE_USE_COLOR_BLOCK)
			faceTex = GetHudFaceTexture();

		if (faceTex && faceTex.IsValid())
		{
			PushImage(faceTex, Vector(faceSlotX, faceSlotY, 0), Vector(faceSlotW, faceSlotH, 0), 0xFFFFFFFF, Vector(0.0, 0.0, 0), Vector(1.0, 1.0, 0));
		}
		else
		{
			// Pick color based on health band and damage/weapon flash.
			int faceColor;
			if (m_iPlayerHealth <= 0)
				faceColor = 0xFF3A0000;	// dead — dark red
			else if (m_iPlayerHealth >= 67)
				faceColor = 0xFF1A8C1A;	// healthy — green
			else if (m_iPlayerHealth >= 34)
				faceColor = 0xFFB07010;	// amber — hurt
			else
				faceColor = 0xFF8C1A1A;	// low — red

			// Flash brighten on damage or weapon fire.
			if (m_fDamageFlash > 0)
				faceColor = 0xFFCC2222;
			else if (m_fWeaponFlash > 0 && m_iPlayerHealth > 0)
				faceColor = 0xFF22CC22;

			PushRect(faceSlotX, faceSlotY, faceSlotW, faceSlotH, faceColor);
		}

		DrawKeyMarkers(hudY, hudH, hudScaleX, hudScaleY);
		UpdateHudTextWidgets(cW, cH, hudY, hudH, hudScaleX, hudScaleY);
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetWeaponIdleTexture()
	{
		if (m_eWeapon == DOOM_WeaponType.SHOTGUN)
		{
			if (m_bIsADS && m_pShotgunAdsIdleTexture && m_pShotgunAdsIdleTexture.IsValid())
				return m_pShotgunAdsIdleTexture;
			if (m_pShotgunIdleTexture && m_pShotgunIdleTexture.IsValid())
				return m_pShotgunIdleTexture;
		}

		if (m_eWeapon == DOOM_WeaponType.M9)
		{
			if (m_bIsADS && m_pM9AdsIdleTexture && m_pM9AdsIdleTexture.IsValid())
				return m_pM9AdsIdleTexture;
			if (m_pM9HipIdleTexture && m_pM9HipIdleTexture.IsValid())
				return m_pM9HipIdleTexture;
		}

		if (m_eWeapon == DOOM_WeaponType.AK)
		{
			if (m_bIsADS && m_pAKAdsIdleTexture && m_pAKAdsIdleTexture.IsValid())
				return m_pAKAdsIdleTexture;
			if (m_pAKIdleTexture && m_pAKIdleTexture.IsValid())
				return m_pAKIdleTexture;
		}

		if (m_eWeapon == DOOM_WeaponType.M4)
		{
			if (m_bIsADS && m_pM4AdsIdleTexture && m_pM4AdsIdleTexture.IsValid())
				return m_pM4AdsIdleTexture;
			if (m_pM4IdleTexture && m_pM4IdleTexture.IsValid())
				return m_pM4IdleTexture;
		}

		return m_pWeaponIdleTexture;
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetWeaponFireFrame()
	{
		if (m_eWeapon == DOOM_WeaponType.SHOTGUN)
		{
			// Fire frame while the muzzle flash is hot, then the pump/cock frame as it fades.
			if (m_bIsADS)
			{
				if (m_fWeaponFlash > 0.14)
				{
					if (m_pShotgunAdsFireTexture && m_pShotgunAdsFireTexture.IsValid())
						return m_pShotgunAdsFireTexture;
				}
				else if (m_pShotgunAdsPumpTexture && m_pShotgunAdsPumpTexture.IsValid())
					return m_pShotgunAdsPumpTexture;
				if (m_pShotgunAdsIdleTexture && m_pShotgunAdsIdleTexture.IsValid())
					return m_pShotgunAdsIdleTexture;
			}
			else
			{
				if (m_fWeaponFlash > 0.14)
				{
					if (m_pShotgunFireTexture && m_pShotgunFireTexture.IsValid())
						return m_pShotgunFireTexture;
				}
				else if (m_pShotgunPumpTexture && m_pShotgunPumpTexture.IsValid())
					return m_pShotgunPumpTexture;
				if (m_pShotgunIdleTexture && m_pShotgunIdleTexture.IsValid())
					return m_pShotgunIdleTexture;
			}
			return m_pWeaponIdleTexture;
		}

		if (m_eWeapon == DOOM_WeaponType.M9)
		{
			// M9: dedicated hip-fire and ADS-fire frames.
			if (m_bIsADS)
			{
				if (m_pM9AdsFireTexture && m_pM9AdsFireTexture.IsValid())
					return m_pM9AdsFireTexture;
				if (m_pM9AdsIdleTexture && m_pM9AdsIdleTexture.IsValid())
					return m_pM9AdsIdleTexture;
			}
			else
			{
				if (m_pM9HipFireTexture && m_pM9HipFireTexture.IsValid())
					return m_pM9HipFireTexture;
				if (m_pM9HipIdleTexture && m_pM9HipIdleTexture.IsValid())
					return m_pM9HipIdleTexture;
			}
			return m_pWeaponIdleTexture;
		}

		if (m_eWeapon == DOOM_WeaponType.AK)
		{
			// AK: single hip-fire frame and single ADS-fire frame.
			if (m_bIsADS)
			{
				if (m_pAKAdsFireTexture && m_pAKAdsFireTexture.IsValid())
					return m_pAKAdsFireTexture;
				if (m_pAKAdsIdleTexture && m_pAKAdsIdleTexture.IsValid())
					return m_pAKAdsIdleTexture;
			}
			else
			{
				if (m_pAKFireHipTexture && m_pAKFireHipTexture.IsValid())
					return m_pAKFireHipTexture;
				if (m_pAKIdleTexture && m_pAKIdleTexture.IsValid())
					return m_pAKIdleTexture;
			}
			return m_pWeaponIdleTexture;
		}

		if (m_eWeapon == DOOM_WeaponType.M4)
		{
			// M4: no separate hip fire PNG — reuse idle. ADS has a dedicated fire frame.
			if (m_bIsADS)
			{
				if (m_pM4AdsFireTexture && m_pM4AdsFireTexture.IsValid())
					return m_pM4AdsFireTexture;
				if (m_pM4AdsIdleTexture && m_pM4AdsIdleTexture.IsValid())
					return m_pM4AdsIdleTexture;
			}
			else
			{
				if (m_pM4HipFireTexture && m_pM4HipFireTexture.IsValid())
					return m_pM4HipFireTexture;
				if (m_pM4IdleTexture && m_pM4IdleTexture.IsValid())
					return m_pM4IdleTexture;
			}
			return m_pWeaponIdleTexture;
		}

		// Pistol: existing 4-frame sequence
		if (m_fWeaponFlash > 0.18 && m_pWeaponFire4Texture && m_pWeaponFire4Texture.IsValid())
			return m_pWeaponFire4Texture;
		if (m_fWeaponFlash > 0.12 && m_pWeaponFire3Texture && m_pWeaponFire3Texture.IsValid())
			return m_pWeaponFire3Texture;
		if (m_fWeaponFlash > 0.06 && m_pWeaponFire2Texture && m_pWeaponFire2Texture.IsValid())
			return m_pWeaponFire2Texture;
		if (m_pWeaponFireTexture && m_pWeaponFireTexture.IsValid())
			return m_pWeaponFireTexture;
		return m_pWeaponIdleTexture;
	}

	//------------------------------------------------------------------------------------------------
	protected int GetHudFaceHealthBand()
	{
		if (m_iPlayerHealth >= 80)
			return 0;
		if (m_iPlayerHealth >= 60)
			return 1;
		if (m_iPlayerHealth >= 40)
			return 2;
		if (m_iPlayerHealth >= 20)
			return 3;
		return 4;
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef GetHudFaceTexture()
	{
		if (m_iPlayerHealth <= 0)
			return m_pHudFaceDeadTexture;

		int band = GetHudFaceHealthBand();

		if (m_fDamageFlash > 0)
		{
			ref array<ref SharedItemRef> damageFaces = null;
			if (m_iDamageFaceLook < 0)
				damageFaces = m_aHudFaceLeft;
			else if (m_iDamageFaceLook > 0)
				damageFaces = m_aHudFaceRight;

			if (damageFaces && band >= 0 && band < damageFaces.Count())
			{
				ref SharedItemRef damageFace = damageFaces.Get(band);
				if (damageFace && damageFace.IsValid())
					return damageFace;
			}

			if (m_pHudFaceOuchTexture && m_pHudFaceOuchTexture.IsValid())
				return m_pHudFaceOuchTexture;
		}

		if (m_fWeaponFlash > 0 && m_aHudFaceKill && band >= 0 && band < m_aHudFaceKill.Count())
		{
			ref SharedItemRef killFace = m_aHudFaceKill.Get(band);
			if (killFace && killFace.IsValid())
				return killFace;
		}

		if (m_iArmor >= 200 && m_pHudFaceGodTexture && m_pHudFaceGodTexture.IsValid())
			return m_pHudFaceGodTexture;

		if (m_iArmor >= 100 && m_aHudFaceEvil && band >= 0 && band < m_aHudFaceEvil.Count())
		{
			ref SharedItemRef evilFace = m_aHudFaceEvil.Get(band);
			if (evilFace && evilFace.IsValid())
				return evilFace;
		}

		if (m_fDamageFlash > 0 && m_pHudFaceOuchTexture && m_pHudFaceOuchTexture.IsValid())
			return m_pHudFaceOuchTexture;

		ref array<ref SharedItemRef> faces = m_aHudFaceCenter;
		if (m_iFaceLook < 0)
			faces = m_aHudFaceLeft;
		else if (m_iFaceLook > 0)
			faces = m_aHudFaceRight;

		if (faces && band >= 0 && band < faces.Count())
		{
			ref SharedItemRef faceTex = faces.Get(band);
			if (faceTex && faceTex.IsValid())
				return faceTex;
		}

		if (m_aHudFaceCenter && band >= 0 && band < m_aHudFaceCenter.Count())
			return m_aHudFaceCenter.Get(band);

		return null;
	}

	//------------------------------------------------------------------------------------------------
	// doomXRight is the RIGHT edge of the digit area in DOOM-space (matches ST_AMMOX/ST_HEALTHX etc).
	// Digits are drawn right-to-left from that anchor, just like the original DOOM status bar.
	protected void DrawHudNumber(int value, int minDigits, float doomXRight, float doomY, float hudY, float hudScaleX, float hudScaleY, bool drawPercent)
	{
		if (!m_aHudDigits || m_aHudDigits.Count() < 10)
			return;

		if (value < 0)
			value = 0;
		if (value > 999)
			value = 999;

		int hundreds = value / 100;
		int tens = IntRemainder(value / 10, 10);
		int ones = IntRemainder(value, 10);

		// DOOM STTNUM digit patch is 14 wide x 16 tall. Use hudScaleY for both so digits stay square.
		float doomDigitW = 14.0;
		float doomDigitH = 16.0;
		float digitW = doomDigitW * hudScaleY;
		float digitH = doomDigitH * hudScaleY;
		float yPx = hudY + doomY * hudScaleY;

		// doomXRight marks the LEFT edge of the % sign when present (matches original DOOM:
		// percent.x = ST_HEALTHX, drawn AT n->x). Digits step LEFT from doomXRight.
		// For non-percent numbers, doomXRight is the RIGHT edge of the ones digit.
		float cursorX = doomXRight * hudScaleX;

		if (drawPercent && m_pHudPercentTexture && m_pHudPercentTexture.IsValid())
		{
			// % occupies (cursorX) to (cursorX + digitW). Digits start one width to the LEFT.
			PushImage(m_pHudPercentTexture, Vector(cursorX, yPx, 0), Vector(digitW, digitH, 0), 0xFFFFFFFF, Vector(0.0, 0.0, 0), Vector(1.0, 1.0, 0));
		}

		cursorX -= digitW;
		DrawHudDigit(ones, cursorX, yPx, digitW, digitH);

		if (minDigits >= 2 || value >= 10)
		{
			cursorX -= digitW;
			DrawHudDigit(tens, cursorX, yPx, digitW, digitH);
		}

		if (minDigits >= 3 || value >= 100)
		{
			cursorX -= digitW;
			DrawHudDigit(hundreds, cursorX, yPx, digitW, digitH);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawHudDigit(int digit, float x, float y, float w, float h)
	{
		if (digit < 0 || digit > 9 || !m_aHudDigits || digit >= m_aHudDigits.Count())
			return;

		ref SharedItemRef digitTex = m_aHudDigits.Get(digit);
		if (!digitTex || !digitTex.IsValid())
			return;

		PushImage(digitTex, Vector(x, y, 0), Vector(w, h, 0), 0xFFFFFFFF, Vector(0.0, 0.0, 0), Vector(1.0, 1.0, 0));
	}

	//------------------------------------------------------------------------------------------------
	// DrawKeyMarkers: overlay colored rects onto the baked key-light positions
	// on arghstbar. Three lights are stacked vertically in the art at x≈83.5% bar width.
	// In DOOM-space (320 wide): HUD_DOOM_X_KEYS = 267.0.
	// Lights are stacked top→bottom (orange→green→blue in the art).
	// Rect size: 5 DOOM-units wide × 3.5 DOOM-units tall, matching the light glyphs.
	// Vertical spacing: each light center is roughly 19% of hudH apart.
	protected void DrawKeyMarkers(float hudY, float hudH, float hudScaleX, float hudScaleY)
	{
		// Baked key-light positions in arghstbar pixel space:
		//   Orange: y≈282-330 → center y_frac ≈ (306-224) / (485-224) = 0.314
		//   Green:  y≈356-376 → center y_frac ≈ (366-224) / (485-224) = 0.544
		//   Blue:   y≈428-446 → center y_frac ≈ (437-224) / (485-224) = 0.816
		// These fractions * hudH give the pixel offset from hudY.
		float lightW = 5.0 * hudScaleX;
		float lightH = 3.5 * hudScaleY;
		float lightX = HUD_DOOM_X_KEYS * hudScaleX - lightW * 0.5;

		float orangeY = hudY + hudH * 0.314 - lightH * 0.5;
		float greenY  = hudY + hudH * 0.544 - lightH * 0.5;
		float blueY   = hudY + hudH * 0.816 - lightH * 0.5;

		// Yellow key → orange light, Red key → red/green light, Blue key → blue light.
		// DOOM key bits: bit0=blue, bit1=yellow, bit2=red.
		if ((m_iKeys & 2) != 0)
			PushRect(lightX, orangeY, lightW, lightH, 0xFFFFCC00);	// yellow key → orange light
		if ((m_iKeys & 4) != 0)
			PushRect(lightX, greenY, lightW, lightH, 0xFF20FF20);	// red key → green light (art color)
		if ((m_iKeys & 1) != 0)
			PushRect(lightX, blueY, lightW, lightH, 0xFF2060FF);	// blue key → blue light
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateHudTextWidgets(float cW, float cH, float hudY, float hudH, float hudScaleX, float hudScaleY)
	{
		// FrameSlot.SetPos/SetSize need DPI-UNSCALED coords (see SCR_MapMarkersUI.c).
		// GetScreenSize() returns scaled pixels, so convert every value through DPIUnscale.
		WorkspaceWidget ws = GetGame().GetWorkspace();
		if (!ws)
			return;

		// SCORE / KILLS stack at the top-left of the play area, above the raycaster view.
		// Sized off canvas height so they scale across resolutions.
		float overlayFont = cH * 0.038;
		if (overlayFont < 16.0) overlayFont = 16.0;
		if (overlayFont > 30.0) overlayFont = 30.0;

		float overlayX = cW * 0.018;
		float overlayY = cH * 0.020;
		float overlayW = cW * 0.30;
		float overlayRowH = overlayFont * 1.45;

		if (m_wHudScoreText)
		{
			m_wHudScoreText.SetVisible(true);
			m_wHudScoreText.SetText("SCORE " + m_iScore.ToString());
			m_wHudScoreText.SetExactFontSize((int)overlayFont);
			FrameSlot.SetPos(m_wHudScoreText, ws.DPIUnscale(overlayX), ws.DPIUnscale(overlayY));
			FrameSlot.SetSize(m_wHudScoreText, ws.DPIUnscale(overlayW), ws.DPIUnscale(overlayRowH));
		}

		if (m_wHudKillsText)
		{
			m_wHudKillsText.SetVisible(true);
			m_wHudKillsText.SetText("KILLS " + m_iKills.ToString() + "/" + m_aEnemies.Count().ToString());
			m_wHudKillsText.SetExactFontSize((int)overlayFont);
			FrameSlot.SetPos(m_wHudKillsText, ws.DPIUnscale(overlayX), ws.DPIUnscale(overlayY + overlayRowH));
			FrameSlot.SetSize(m_wHudKillsText, ws.DPIUnscale(overlayW), ws.DPIUnscale(overlayRowH));
		}

		// FPS counter — top-right. Exponential smoothing so the number doesn't jitter every frame.
		if (m_wHudFpsText)
		{
			float instFps = 0;
			float instMs  = 0;
			if (m_fDt > 0.0001)
			{
				instFps = 1.0 / m_fDt;
				instMs  = m_fDt * 1000.0;
			}
			if (m_fFpsSmoothed <= 0)
				m_fFpsSmoothed = instFps;
			else
				m_fFpsSmoothed = m_fFpsSmoothed * 0.92 + instFps * 0.08;
			if (m_fFrameMsSmoothed <= 0)
				m_fFrameMsSmoothed = instMs;
			else
				m_fFrameMsSmoothed = m_fFrameMsSmoothed * 0.92 + instMs * 0.08;

			int fpsInt = (int)(m_fFpsSmoothed + 0.5);
			int msTenths = (int)(m_fFrameMsSmoothed * 10.0 + 0.5);
			string fpsLine = "FPS " + fpsInt.ToString() + "  " + (msTenths / 10).ToString() + "." + IntRemainder(msTenths, 10).ToString() + "ms";

			m_wHudFpsText.SetVisible(true);
			m_wHudFpsText.SetText(fpsLine);
			m_wHudFpsText.SetExactFontSize((int)overlayFont);
			float fpsW = cW * 0.24;
			float fpsX = cW - fpsW - cW * 0.018;
			FrameSlot.SetPos(m_wHudFpsText, ws.DPIUnscale(fpsX), ws.DPIUnscale(overlayY));
			FrameSlot.SetSize(m_wHudFpsText, ws.DPIUnscale(fpsW), ws.DPIUnscale(overlayRowH));
		}

		if (m_wHudDeathText)
		{
			bool showDeath = m_iPlayerHealth <= 0;
			m_wHudDeathText.SetVisible(showDeath);
			if (showDeath)
			{
				// Pick a random death message ONCE on the alive→dead edge; lock it in
				// for the rest of the death screen so it doesn't churn every frame.
				if (m_iDeathMessageIdx < 0)
					m_iDeathMessageIdx = Math.RandomInt(0, DEATH_MESSAGE_COUNT);

				string deathMessage = GetDeathMessage(m_iDeathMessageIdx);
				float deathW = cW * 0.92;
				float deathH = cH * 0.10;
				float deathFont = cH * 0.040;
				if (deathFont < 14.0) deathFont = 14.0;
				if (deathFont > 34.0) deathFont = 34.0;
				int deathLen = deathMessage.Length();
				if (deathLen > 0)
				{
					float fitFont = deathW / ((float)deathLen * 0.72);
					if (deathFont > fitFont)
						deathFont = fitFont;
				}
				if (deathFont < 12.0) deathFont = 12.0;

				m_wHudDeathText.SetText(deathMessage);
				m_wHudDeathText.SetExactFontSize((int)deathFont);
				FrameSlot.SetPos(m_wHudDeathText, ws.DPIUnscale(cW * 0.5 - deathW * 0.5), ws.DPIUnscale(cH * 0.40));
				FrameSlot.SetSize(m_wHudDeathText, ws.DPIUnscale(deathW), ws.DPIUnscale(deathH));
			}
		}

		// arghstbar stat readouts — doom.fnt RichTextWidgets positioned over bar slots.
		// Slot centers are in DOOM-space (320 wide), converted to canvas pixels.
		// Widget is centered on the slot: pos.x = slotCenterPx - widgetW * 0.5.
		float barFontSize = hudH * 0.55;
		if (barFontSize < 18.0) barFontSize = 18.0;
		if (barFontSize > 50.0) barFontSize = 50.0;
		int barFontSizeInt = (int)barFontSize;

		// Widget width is shared: wide enough for 3 digits + "%" (max "999%").
		float statW = cW * 0.075;
		if (statW < 60.0) statW = 60.0;
		float statH = barFontSize * 1.4;

		// Vertical center of the stat readouts: raised toward the top of the slot.
		float statY = hudY + hudH * 0.10;

		// Current weapon ammo.
		int barDisplayAmmo = m_iAmmo;
		if (m_eWeapon == DOOM_WeaponType.SHOTGUN)
			barDisplayAmmo = m_iShells;
		else if (m_eWeapon == DOOM_WeaponType.M9)
			barDisplayAmmo = m_iM9Ammo;
		else if (m_eWeapon == DOOM_WeaponType.AK)
			barDisplayAmmo = m_iAKAmmo;
		else if (m_eWeapon == DOOM_WeaponType.M4)
			barDisplayAmmo = m_iM4Ammo;

		if (m_wHudAmmoText)
		{
			m_wHudAmmoText.SetVisible(true);
			m_wHudAmmoText.SetText(barDisplayAmmo.ToString());
			m_wHudAmmoText.SetExactFontSize(barFontSizeInt);
			float cx = HUD_DOOM_X_AMMO * hudScaleX;
			FrameSlot.SetPos(m_wHudAmmoText, ws.DPIUnscale(cx - statW * 0.5), ws.DPIUnscale(statY));
			FrameSlot.SetSize(m_wHudAmmoText, ws.DPIUnscale(statW), ws.DPIUnscale(statH));
		}

		if (m_wHudHealthText)
		{
			m_wHudHealthText.SetVisible(true);
			int hp = m_iPlayerHealth;
			if (hp < 0) hp = 0;
			m_wHudHealthText.SetText(hp.ToString() + "%");
			m_wHudHealthText.SetExactFontSize(barFontSizeInt);
			// Health color: green → amber → red by band.
			if (hp >= 67)
				m_wHudHealthText.SetColor(new Color(0.2, 1.0, 0.2, 1.0));
			else if (hp >= 34)
				m_wHudHealthText.SetColor(new Color(1.0, 0.65, 0.1, 1.0));
			else
				m_wHudHealthText.SetColor(new Color(1.0, 0.2, 0.2, 1.0));
			float cx = HUD_DOOM_X_HEALTH * hudScaleX;
			float healthW = statW * 1.4;   // wider so the trailing "%" isn't cramped/clipped
			FrameSlot.SetPos(m_wHudHealthText, ws.DPIUnscale(cx - healthW * 0.5), ws.DPIUnscale(statY));
			FrameSlot.SetSize(m_wHudHealthText, ws.DPIUnscale(healthW), ws.DPIUnscale(statH));
		}

		if (m_wHudFragsText)
		{
			m_wHudFragsText.SetVisible(true);
			m_wHudFragsText.SetText(m_iKills.ToString());
			m_wHudFragsText.SetExactFontSize(barFontSizeInt);
			float cx = HUD_DOOM_X_FRAGS * hudScaleX;
			FrameSlot.SetPos(m_wHudFragsText, ws.DPIUnscale(cx - statW * 0.5), ws.DPIUnscale(statY));
			FrameSlot.SetSize(m_wHudFragsText, ws.DPIUnscale(statW), ws.DPIUnscale(statH));
		}

		if (m_wHudArmorText)
		{
			m_wHudArmorText.SetVisible(true);
			int ar = m_iArmor;
			if (ar < 0) ar = 0;
			m_wHudArmorText.SetText(ar.ToString() + "%");
			m_wHudArmorText.SetExactFontSize(barFontSizeInt);
			// Armor color: cyan-ish when present, grey when zero.
			if (ar > 0)
				m_wHudArmorText.SetColor(new Color(0.5, 0.8, 1.0, 1.0));
			else
				m_wHudArmorText.SetColor(new Color(0.55, 0.55, 0.55, 1.0));
			float cx = HUD_DOOM_X_ARMOR * hudScaleX;
			float armorW = statW * 1.4;   // match health: enough room for "100%"
			FrameSlot.SetPos(m_wHudArmorText, ws.DPIUnscale(cx - armorW * 0.5), ws.DPIUnscale(statY));
			FrameSlot.SetSize(m_wHudArmorText, ws.DPIUnscale(armorW), ws.DPIUnscale(statH));
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void SetHudTextVisible(bool visible)
	{
		if (m_wHudScoreText)
			m_wHudScoreText.SetVisible(visible);
		if (m_wHudKillsText)
			m_wHudKillsText.SetVisible(visible);
		if (m_wHudDeathText)
			m_wHudDeathText.SetVisible(false);
		if (m_wHudAmmoText)
			m_wHudAmmoText.SetVisible(visible);
		if (m_wHudHealthText)
			m_wHudHealthText.SetVisible(visible);
		if (m_wHudFragsText)
			m_wHudFragsText.SetVisible(visible);
		if (m_wHudArmorText)
			m_wHudArmorText.SetVisible(visible);
	}

	//------------------------------------------------------------------------------------------------
	protected void ApplyDoomFont(RichTextWidget textWidget)
	{
		if (!textWidget)
			return;

		ResourceName fontResource = DOOM_FONT_RESOURCE;
		textWidget.SetForceFont(true);
		textWidget.SetFont(fontResource);
	}

	//------------------------------------------------------------------------------------------------
	// Drop shadow for HUD readouts. Params: size, ARGB (black), opacity, offsetX, offsetY.
	protected void ApplyHudTextShadow(RichTextWidget textWidget)
	{
		if (!textWidget)
			return;

		textWidget.SetShadow(2, 0xFF000000, 1.0, 2.0, 2.0);
	}

	//------------------------------------------------------------------------------------------------
	protected void ApplyDoomFontRecursive(Widget widget)
	{
		if (!widget)
			return;

		RichTextWidget textWidget = RichTextWidget.Cast(widget);
		if (textWidget)
			ApplyDoomFont(textWidget);

		Widget child = widget.GetChildren();
		while (child)
		{
			Widget nextSibling = child.GetSibling();
			ApplyDoomFontRecursive(child);
			child = nextSibling;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void PushText(string text, float x, float y, float size, int color)
	{
		TextDrawCommand txt = new TextDrawCommand();
		txt.m_iColor = color;
		txt.m_Position = Vector(x, y, 0);
		txt.m_sText = text;
		txt.m_fSize = size;
		m_aDrawCommands.Insert(txt);
	}

	//------------------------------------------------------------------------------------------------
	protected void PushRect(float x, float y, float w, float h, int color)
	{
		PolygonDrawCommand poly = new PolygonDrawCommand();
		poly.m_iColor = color;
		poly.m_Vertices = new array<float>();
		poly.m_Vertices.Insert(x);     poly.m_Vertices.Insert(y);
		poly.m_Vertices.Insert(x + w); poly.m_Vertices.Insert(y);
		poly.m_Vertices.Insert(x + w); poly.m_Vertices.Insert(y + h);
		poly.m_Vertices.Insert(x);     poly.m_Vertices.Insert(y + h);
		m_aDrawCommands.Insert(poly);
	}

	//------------------------------------------------------------------------------------------------
	// noBlend=true skips WidgetFlags.BLEND — use for fully-opaque images such as the sky
	// to rule out PMA/blend-mode mismatch when the source texture has no alpha channel.
	protected void PushImage(SharedItemRef texture, vector pos, vector size, int color, vector uvMin, vector uvMax, bool noBlend = false)
	{
		if (!texture || !texture.IsValid())
			return;

		ImageDrawCommand img = new ImageDrawCommand();
		img.m_pTexture = texture;
		img.m_iColor = color;
		img.m_iFlags = WidgetFlags.STRETCH;
		if (!noBlend)
			img.m_iFlags = img.m_iFlags | WidgetFlags.BLEND;
		img.m_Position = pos;
		img.m_Size = size;
		img.m_fUV[0] = uvMin[0];
		img.m_fUV[1] = uvMin[1];
		img.m_fUV[2] = uvMax[0];
		img.m_fUV[3] = uvMax[1];
		m_aDrawCommands.Insert(img);
	}

	//------------------------------------------------------------------------------------------------
	protected void BuildShadeTables()
	{
		m_aShadeEW = new array<int>();
		m_aShadNS = new array<int>();

		for (int i = 0; i < NUM_SHADES; i++)
		{
			float t = (float)i / (float)(NUM_SHADES - 1);
			int ewVal = (int)(220.0 - t * 185.0);
			if (ewVal < 35) ewVal = 35;
			if (ewVal > 220) ewVal = 220;

			int nsVal = (int)(ewVal * 0.72);
			if (nsVal < 26) nsVal = 26;

			m_aShadeEW.Insert(0xFF000000 | (ewVal << 16) | (ewVal << 8) | ewVal);
			m_aShadNS.Insert(0xFF000000 | (nsVal << 16) | (nsVal << 8) | nsVal);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void LoadWallTextures()
	{
		if (m_aWallTextures && m_aWallTextures.Count() > TEX_MIL_WINDOW_INSIDE)
			return;

		m_aWallTextures = new array<ref SharedItemRef>();
		m_aWallTextures.Insert(null);
		m_aWallTextures.Insert(LoadArghTexture(ARGH_CAMO_WALL_PATH, "ARGH camo wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_BUILDING_WALL_PATH, "ARGH building wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_ARMAPBR_WALL_PATH, "ARGH concrete wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_BUILDING_DOOR_PATH, "ARGH building door"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_WOODEN_WALL_PATH, "ARGH wooden wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_ARMAPBR_WALL_PATH, "ARGH PBR wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_ARMAPBR_WALL_PATH, "ARGH support wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_ARMAPBR_WALL_PATH, "ARGH light wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_BORDER_WALL_PATH, "ARGH border wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_MOUNTAIN_PATH, "ARGH distant mountain"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_BORDER_ALPHA_PATH, "ARGH alpha border wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_ARMAPBR_WALL_PATH, "ARGH concrete wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_WOODEN_WALL_PATH, "ARGH wooden wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_WIRED_FENCE_PATH, "ARGH wire fence"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH2_ARMAPBR_WALL_PATH, "ARGH PBR wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_GARAGE_OUTSIDE_PATH, "ARGH garage outside wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_GARAGE_INSIDE_PATH, "ARGH garage inside wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_BARN_MIXED_PATH, "ARGH barn mixed wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_HOUSE_INSIDE_PATH, "ARGH house inside wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_HOUSE_WALLPAPER_PATH, "ARGH house wallpaper wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_HOUSE_PHOTO_WALL_PATH, "ARGH house photo wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_MIL_CONCRETE_EXT_PATH, "ARGH military exterior concrete"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_MIL_CONCRETE_EXT_PATH, "ARGH military concrete panel"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_MIL_GREEN_INSIDE_PATH, "ARGH military green inside wall"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_MIL_WALL2_INSIDE_PATH, "ARGH military wall 2 inside"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_MIL_WALL2_OUTSIDE_PATH, "ARGH military wall 2 outside"));
		m_aWallTextures.Insert(LoadArghTexture(ARGH_MIL_WINDOW_INSIDE_PATH, "ARGH military window inside"));
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef LoadArghTexture(string fullPath, string label)
	{
		if (!m_wCanvas || fullPath.IsEmpty())
			return null;

		ref SharedItemRef texture = m_wCanvas.LoadTexture(fullPath);
		if (!texture || !texture.IsValid())
			Print("[DOOM] " + label + " failed to load: " + fullPath, LogLevel.WARNING);
		return texture;
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef LoadFreedoomWallTexture(string textureName)
	{
		if (!m_wCanvas)
			return null;

		ResourceName path = DOOM_FreedoomWallTextures.Get(textureName);
		if (path.IsEmpty())
		{
			Print("[DOOM] Wall texture not found: " + textureName, LogLevel.WARNING);
			return null;
		}

		ref SharedItemRef texture = m_wCanvas.LoadTexture(path);
		if (!texture || !texture.IsValid())
			Print("[DOOM] Wall texture failed to load: " + textureName, LogLevel.WARNING);
		return texture;
	}

	//------------------------------------------------------------------------------------------------
	protected void LoadFlatTextures()
	{
		if (m_pFloorTexture && m_pFloorTexture.IsValid() && m_pSkyTexture && m_pSkyTexture.IsValid() && m_pMountainHorizonTexture && m_pMountainHorizonTexture.IsValid() && m_aFloorTextures && m_aFloorTextures.Count() > FLOOR_TILES)
			return;

			ref SharedItemRef grass = LoadArghTexture(ARGH2_GRASS_PATH, "ARGH grass 2 flat");
			m_pFloorTexture = grass;
			m_aFloorTextures = new array<ref SharedItemRef>();
			m_aFloorTextures.Insert(null);
			m_aFloorTextures.Insert(grass);
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_GARAGE_FLOOR_PATH, "ARGH garage concrete flat"));
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_DIRT_PATH, "ARGH dirt 2 flat"));
			m_aFloorTextures.Insert(LoadArghTexture(ARGH_WATER_PATH, "ARGH water flat"));
			m_aFloorTextures.Insert(null);
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_GRASS_PATH, "ARGH grass 2 flat"));
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_DIRT_PATH, "ARGH dirt 2 flat"));
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_GARAGE_FLOOR_PATH, "ARGH garage concrete flat"));
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_CARPET_FLOOR_PATH, "ARGH carpet building flat"));
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_TILE_ROUND_FLOOR_PATH, "ARGH round tile flat"));
			m_aFloorTextures.Insert(LoadArghTexture(ARGH2_TILES_FLOOR_PATH, "ARGH tile flat"));
			m_pSkyTexture = LoadArghTexture(ARGH_SKY_PATH, "ARGH sky");
			Print("[DOOM][SKY-LOAD] m_pSkyTexture set, valid=" + (m_pSkyTexture && m_pSkyTexture.IsValid()) + " path=" + ARGH_SKY_PATH);
			m_pCeilingTexture = m_aFloorTextures.Get(FLOOR_TILES);
			m_pMountainHorizonTexture = LoadArghTexture(ARGH_MOUNTAIN_PATH, "ARGH mountain horizon");
		}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef LoadFreedoomFlatTexture(string textureName)
	{
		if (!m_wCanvas)
			return null;

		ResourceName path = DOOM_FreedoomFlatTextures.Get(textureName);
		if (path.IsEmpty())
		{
			Print("[DOOM] Flat texture not found: " + textureName, LogLevel.WARNING);
			return null;
		}

		ref SharedItemRef texture = m_wCanvas.LoadTexture(path);
		if (!texture || !texture.IsValid())
			Print("[DOOM] Flat texture failed to load: " + textureName, LogLevel.WARNING);
		return texture;
	}

	//------------------------------------------------------------------------------------------------
	protected void LoadSpriteTextures()
	{
		if (m_pWeaponIdleTexture && m_pWeaponIdleTexture.IsValid())
			return;

		// Pickup sprites
		m_pStimTexture       = LoadFreedoomSpriteTexture("stima0");
		m_pClipTexture       = LoadFreedoomSpriteTexture("clipa0");
		m_pBlueKeyTexture    = LoadFreedoomSpriteTexture("bkeya0");
		m_pRedKeyTexture     = LoadFreedoomSpriteTexture("rkeya0");
		m_pYellowKeyTexture  = LoadFreedoomSpriteTexture("ykeya0");
		m_pBarrelTexture     = LoadFreedoomSpriteTexture("bar1a0");

		// Legacy single-type fallback (FNG / trooper)
		m_pEnemyWalkTexture   = LoadFreedoomSpriteTexture("trooa1");
		m_pEnemyAttackTexture = LoadFreedoomSpriteTexture("trooe1");
		m_pEnemyPainTexture   = LoadFreedoomSpriteTexture("trooh1");
		m_pEnemyDeathTexture  = LoadFreedoomSpriteTexture("troon0");

		// Per-type sprite arrays. Index == DOOM_EnemyType cast to int.
		// Weird legacy slots remain only as fallbacks; active island spawns are RUFOR, BLUFOR, zombies.
		m_aEnemyWalk = new array<ref SharedItemRef>();
		m_aEnemyWalk.Insert(LoadFreedoomSpriteTexture("trooa1")); // FNG
		m_aEnemyWalk.Insert(LoadFreedoomSpriteTexture("sposa1")); // HEADGLITCHER
		m_aEnemyWalk.Insert(LoadFreedoomSpriteTexture("possa1")); // TAC_FLOPPA
		m_aEnemyWalk.Insert(LoadFreedoomSpriteTexture("sarga1")); // CAPYBARA
		m_aEnemyWalk.Insert(LoadArghEnemyTexture(REDFOR_WALK_PATH)); // SERGEI / RUFOR soldier
		m_aEnemyWalk.Insert(LoadArghEnemyTexture(BLUFOR_WALK_PATH));  // BLUFOR soldier slot
		m_aEnemyWalk.Insert(LoadArghEnemyTexture(ZOMBIE_WALK1_PATH)); // Zombie walk frame 1

		m_aEnemyWalkAlt = new array<ref SharedItemRef>();
		m_aEnemyWalkAlt.Insert(null); // FNG
		m_aEnemyWalkAlt.Insert(null); // HEADGLITCHER
		m_aEnemyWalkAlt.Insert(null); // TAC_FLOPPA
		m_aEnemyWalkAlt.Insert(null); // CAPYBARA
		m_aEnemyWalkAlt.Insert(null); // SERGEI
		m_aEnemyWalkAlt.Insert(null); // BLUFOR
		m_aEnemyWalkAlt.Insert(LoadArghEnemyTexture(ZOMBIE_WALK2_PATH)); // Zombie walk frame 2

		m_aEnemyAttack = new array<ref SharedItemRef>();
		m_aEnemyAttack.Insert(LoadFreedoomSpriteTexture("trooe1")); // FNG
		m_aEnemyAttack.Insert(LoadFreedoomSpriteTexture("spose1")); // HEADGLITCHER
		m_aEnemyAttack.Insert(LoadFreedoomSpriteTexture("posse1")); // TAC_FLOPPA
		m_aEnemyAttack.Insert(LoadFreedoomSpriteTexture("sarge1")); // CAPYBARA
		m_aEnemyAttack.Insert(LoadArghEnemyTexture(REDFOR_SHOOT_PATH)); // SERGEI / RUFOR soldier
		m_aEnemyAttack.Insert(LoadArghEnemyTexture(BLUFOR_SHOOT_PATH)); // BLUFOR soldier slot
		m_aEnemyAttack.Insert(LoadArghEnemyTexture(ZOMBIE_ATTACK_PATH)); // Zombie attack

		m_aEnemyPain = new array<ref SharedItemRef>();
		m_aEnemyPain.Insert(LoadFreedoomSpriteTexture("trooh1")); // FNG
		m_aEnemyPain.Insert(LoadFreedoomSpriteTexture("sposf1")); // HEADGLITCHER (sposf = pain in spos seq)
		m_aEnemyPain.Insert(LoadFreedoomSpriteTexture("possf1")); // TAC_FLOPPA
		m_aEnemyPain.Insert(LoadFreedoomSpriteTexture("sargh1")); // CAPYBARA
		m_aEnemyPain.Insert(LoadArghEnemyTexture(REDFOR_PAIN_PATH)); // SERGEI / RUFOR soldier
		m_aEnemyPain.Insert(LoadArghEnemyTexture(BLUFOR_PAIN_PATH)); // BLUFOR soldier slot
		m_aEnemyPain.Insert(LoadArghEnemyTexture(ZOMBIE_CRAWL_PATH)); // Zombie crawl/pain

		m_aEnemyDeath = new array<ref SharedItemRef>();
		m_aEnemyDeath.Insert(LoadFreedoomSpriteTexture("troon0")); // FNG
		m_aEnemyDeath.Insert(LoadFreedoomSpriteTexture("sposm0")); // HEADGLITCHER
		m_aEnemyDeath.Insert(LoadFreedoomSpriteTexture("possm0")); // TAC_FLOPPA
		m_aEnemyDeath.Insert(LoadFreedoomSpriteTexture("sargm0")); // CAPYBARA
		m_aEnemyDeath.Insert(LoadArghEnemyTexture(REDFOR_DEATH_PATH)); // SERGEI / RUFOR soldier
		m_aEnemyDeath.Insert(LoadArghEnemyTexture(BLUFOR_DEATH_PATH)); // BLUFOR soldier slot
		m_aEnemyDeath.Insert(LoadArghEnemyTexture(ZOMBIE_DEATH_PATH)); // Zombie corpse

		// Pistol sprites
		m_pWeaponIdleTexture  = LoadFreedoomSpriteTexture("pisga0");
		m_pWeaponFireTexture  = LoadFreedoomSpriteTexture("pisgb0");
		m_pWeaponFire2Texture = LoadFreedoomSpriteTexture("pisgc0");
		m_pWeaponFire3Texture = LoadFreedoomSpriteTexture("pisgd0");
		m_pWeaponFire4Texture = LoadFreedoomSpriteTexture("pisge0");
		m_pWeaponMuzzleTexture = LoadFreedoomSpriteTexture("pisfa0");

		// Shotgun sprites — arghguns pump-action (hip + ADS), replaces the Freedoom shotgun.
		m_pShotgunIdleTexture    = LoadArghGunTexture("SHOTGUN_HIP_IDLE");
		m_pShotgunFireTexture    = LoadArghGunTexture("SHOTGUN_HIP_FIRE");
		m_pShotgunPumpTexture    = LoadArghGunTexture("SHOTGUN_HIP_PUMP");
		m_pShotgunAdsIdleTexture = LoadArghGunTexture("SHOTGUN_ADS_IDLE");
		m_pShotgunAdsFireTexture = LoadArghGunTexture("SHOTGUN_ADS_FIRE");
		m_pShotgunAdsPumpTexture = LoadArghGunTexture("SHOTGUN_ADS_PUMP");
		m_pShotgunMuzzleTexture  = LoadArghGunTexture("SHOTGUN_MUZZLE");

		// ── ARGH gun sprites (M9 / AK / M4) loaded from DOOM_ArghGunsTextures lookup ──
		// Any key that doesn't yet have a built EDDS returns "" → LoadArghGunTexture returns null.
		// Missing textures fall back gracefully: idle reused as fire frame, etc.

		// M9
		m_pM9HipIdleTexture = LoadArghGunTexture("M9_HIP_IDLE");
		m_pM9HipFireTexture = LoadArghGunTexture("M9_HIP_FIRE");
		m_pM9AdsIdleTexture = LoadArghGunTexture("M9_ADS_IDLE");
		m_pM9AdsFireTexture = LoadArghGunTexture("M9_ADS_FIRE");
		m_pM9MuzzleTexture  = LoadArghGunTexture("M9_MUZZLE");		// shares M4 muzzle GUID

		// AK
		m_pAKIdleTexture     = LoadArghGunTexture("AK_IDLE");
		m_pAKFireHipTexture  = LoadArghGunTexture("AK_FIRE_HIP");
		m_pAKAdsIdleTexture  = LoadArghGunTexture("AK_ADS_IDLE");
		m_pAKAdsFireTexture  = LoadArghGunTexture("AK_ADS_FIRE");
		m_pAKMuzzleTexture   = LoadArghGunTexture("AK_MUZZLE");

		// M4
		m_pM4IdleTexture    = LoadArghGunTexture("M4_IDLE");
		m_pM4HipFireTexture = LoadArghGunTexture("M4_HIP_FIRE");
		m_pM4AdsIdleTexture = LoadArghGunTexture("M4_ADS_IDLE");
		m_pM4AdsFireTexture = LoadArghGunTexture("M4_ADS_FIRE");
		m_pM4MuzzleTexture  = LoadArghGunTexture("M4_MUZZLE");

		// World pickups (ammo boxes + gun drops)
		m_pM9AmmoBoxTexture = LoadArghGunTexture("M9_AMMO_BOX");
		m_pAKAmmoBoxTexture = LoadArghGunTexture("AK_AMMO_BOX");
		m_pM4AmmoBoxTexture = LoadArghGunTexture("M4_AMMO_BOX");
		m_pAKGunDropTexture = LoadArghGunTexture("AK_GUN_DROP");
		m_pM4GunDropTexture = LoadArghGunTexture("M4_GUN_DROP");
		m_pHealthItemTexture = LoadArghGunTexture("HEALTH_ITEM");
		m_pArmorItemTexture  = LoadArghGunTexture("ARMOR_ITEM");
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef LoadFreedoomSpriteTexture(string textureName)
	{
		if (!m_wCanvas)
			return null;

		ResourceName path = DOOM_FreedoomSpriteTextures.Get(textureName);
		if (path.IsEmpty())
		{
			Print("[DOOM] Sprite texture not found: " + textureName, LogLevel.WARNING);
			return null;
		}

		ref SharedItemRef texture = m_wCanvas.LoadTexture(path);
		if (!texture || !texture.IsValid())
			Print("[DOOM] Sprite texture failed to load: " + textureName, LogLevel.WARNING);
		return texture;
	}

	//------------------------------------------------------------------------------------------------
	// Loads an ARGH-custom sprite by full resource path.
	// Returns null if path still has placeholder GUID — caller falls back to legacy zombie sprite.
	protected ref SharedItemRef LoadArghEnemyTexture(string fullPath)
	{
		if (!m_wCanvas || fullPath.IsEmpty())
			return null;
		// Skip placeholder paths so we don't spam warnings before user fills in GUIDs
		if (fullPath.IndexOf("{0000000000000000}") == 0)
			return null;
		return LoadArghTexture(fullPath, "ARGH enemy texture");
	}

	//------------------------------------------------------------------------------------------------
	// Loads an ARGH gun sprite by lookup key (from DOOM_ArghGunsTextures).
	// Returns null and prints a DEBUG message if the EDDS hasn't been imported yet.
	// Callers fall back gracefully (idle reused as fire frame, etc.).
	protected ref SharedItemRef LoadArghGunTexture(string key)
	{
		if (!m_wCanvas || key.IsEmpty())
			return null;

		ResourceName path = DOOM_ArghGunsTextures.Get(key);
		if (path.IsEmpty())
		{
			Print("[DOOM] ArghGun texture key not found in lookup: " + key, LogLevel.DEBUG);
			return null;
		}
		// Skip if GUID is zeroed (placeholder before import)
		if (path.IndexOf("{0000000000000000}") == 0)
			return null;

		ref SharedItemRef texture = m_wCanvas.LoadTexture(path);
		if (!texture || !texture.IsValid())
			Print("[DOOM] ArghGun texture not yet imported (needs Workbench import): " + key + " | " + path, LogLevel.DEBUG);
		return texture;
	}

	//------------------------------------------------------------------------------------------------
	protected void LoadGraphicTextures()
	{
		// arghstbar path: load the bar background, plus the GOAT HUD face sprites.
		// Numbers are rendered via RichTextWidget + doom.fnt (see DrawWeaponAndHud).
		if (!m_wCanvas)
			return;

		if (!m_pHudBarTexture || !m_pHudBarTexture.IsValid())
		{
			m_pHudBarTexture = m_wCanvas.LoadTexture(ARGH_STBAR_PATH);
			if (!m_pHudBarTexture || !m_pHudBarTexture.IsValid())
				Print("[DOOM] arghstbar texture failed to load: " + ARGH_STBAR_PATH, LogLevel.WARNING);
		}

		if (!m_aHudFaceCenter)
			LoadHudFaceTextures();
	}

	//------------------------------------------------------------------------------------------------
	// Populate the GOAT HUD face arrays (5 health bands each: 0=healthy .. 4=critical).
	protected void LoadHudFaceTextures()
	{
		m_aHudFaceCenter = new array<ref SharedItemRef>();
		m_aHudFaceLeft   = new array<ref SharedItemRef>();
		m_aHudFaceRight  = new array<ref SharedItemRef>();
		m_aHudFaceKill   = new array<ref SharedItemRef>();
		m_aHudFaceEvil   = new array<ref SharedItemRef>();

		for (int b = 0; b < 5; b++)
		{
			string bs = b.ToString();
			m_aHudFaceCenter.Insert(LoadHudFaceTexture("stfst" + bs + "0"));
			m_aHudFaceLeft.Insert(LoadHudFaceTexture("stftl" + bs + "0"));
			m_aHudFaceRight.Insert(LoadHudFaceTexture("stftr" + bs + "0"));
			m_aHudFaceKill.Insert(LoadHudFaceTexture("stfkill" + bs));
			m_aHudFaceEvil.Insert(LoadHudFaceTexture("stfevl" + bs));
		}

		m_pHudFaceDeadTexture = LoadHudFaceTexture("stfdead0");
		m_pHudFaceOuchTexture = LoadHudFaceTexture("stfouch0");
		m_pHudFaceGodTexture  = LoadHudFaceTexture("stfgod0");
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef LoadFreedoomGraphicTexture(string textureName)
	{
		if (!m_wCanvas)
			return null;

		ResourceName path = DOOM_FreedoomGraphicTextures.Get(textureName);
		if (path.IsEmpty())
		{
			Print("[DOOM] Graphic texture not found: " + textureName, LogLevel.WARNING);
			return null;
		}

		ref SharedItemRef texture = m_wCanvas.LoadTexture(path);
		if (!texture || !texture.IsValid())
			Print("[DOOM] Graphic texture failed to load: " + textureName, LogLevel.WARNING);
		return texture;
	}

	//------------------------------------------------------------------------------------------------
	protected ref SharedItemRef LoadHudFaceTexture(string textureName)
	{
		if (!m_wCanvas)
			return null;

		ResourceName path = DOOM_GoatHudFaceTextures.Get(textureName);
		if (path.IsEmpty())
			path = DOOM_FreedoomGraphicTextures.Get(textureName);

		if (path.IsEmpty())
		{
			Print("[DOOM] HUD face texture not found: " + textureName, LogLevel.WARNING);
			return null;
		}

		ref SharedItemRef texture = m_wCanvas.LoadTexture(path);
		if (!texture || !texture.IsValid())
			Print("[DOOM] HUD face texture failed to load: " + textureName, LogLevel.WARNING);
		return texture;
	}

	//------------------------------------------------------------------------------------------------
	protected void PushWallColumn(float x, float y, float w, float h, int shadeTint, float wallHitU, int texID)
	{
		ref SharedItemRef tex = null;
		if (m_aWallTextures && texID > 0 && texID < m_aWallTextures.Count())
			tex = m_aWallTextures.Get(texID);

		if (tex && tex.IsValid())
			PushImage(tex, Vector(x, y, 0), Vector(w, h, 0), shadeTint, Vector(wallHitU, 0.0, 0), Vector(wallHitU + WALL_COL_U_WIDTH, 1.0, 0));
		else
			PushRect(x, y, w, h, shadeTint);
	}

	//------------------------------------------------------------------------------------------------
	protected void PushTerrainBorderContactFill(float x, float wallBottom, float w, float cH)
	{
		float fillH = cH * BORDER_WALL_CONTACT_FILL_SCREEN;
		if (fillH < 4.0)
			fillH = 4.0;

		float fillY = wallBottom - fillH * 0.5;
		if (fillY < 0)
			fillY = 0;

		float bottom = fillY + fillH;
		if (bottom > cH)
			fillH = cH - fillY;

		if (fillH <= 0)
			return;

		PushRect(x, fillY, w, fillH, BORDER_WALL_CONTACT_FILL_COLOR);
	}

	//------------------------------------------------------------------------------------------------
	protected bool IsTerrainBorderWall(int texID)
	{
		if (texID == TEX_BORDER)
			return true;

		if (texID == TEX_BORDER_ALPHA)
			return true;

		return false;
	}

	//------------------------------------------------------------------------------------------------
	void HandleAction(string action)
	{
		if (action == "play")
		{
			// Ignore play action if already in PLAYING state — prevents the focused play button
			// from re-triggering on Enter and resetting the running level.
			if (m_eState == DOOM_MenuState.PLAYING)
				return;
			EnterPlayingState();
			return;
		}

		if (action == "quit")
		{
			Close();
			return;
		}

		if (action == "credits")
		{
			// Hand audio to the cracktro (it plays its own track). Launcher music resumes
			// via OnMenuFocusGained when the demo closes and focus returns here.
			StopDoomMusic();
			GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.DOOM_CracktroMenu);
			return;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void BindButton(Widget button, string action)
	{
		if (!button)
			return;

		DOOM_LauncherButtonHandler handler = new DOOM_LauncherButtonHandler();
		handler.Init(this, action);
		button.AddHandler(handler);
		m_Handlers.Insert(handler);
	}

	//------------------------------------------------------------------------------------------------
	protected void CaptureInput(bool capture)
	{
		if (!capture)
			m_bHasCapturedCharacterOrigin = false;

		PlayerController localPC = GetGame().GetPlayerController();
		if (!localPC)
			return;

		IEntity controlled = localPC.GetControlledEntity();
		if (!controlled)
			return;

		if (capture)
		{
			m_vCapturedCharacterOrigin = controlled.GetOrigin();
			m_bHasCapturedCharacterOrigin = true;
		}

		ChimeraCharacter character = ChimeraCharacter.Cast(controlled);
		if (!character)
			return;

		CharacterControllerComponent charController = CharacterControllerComponent.Cast(character.FindComponent(CharacterControllerComponent));
		if (!charController)
			return;

		charController.SetDisableMovementControls(capture);
		charController.SetDisableViewControls(capture);
		charController.SetDisableWeaponControls(capture);
	}

	//------------------------------------------------------------------------------------------------
	protected void KeepCapturedCharacterStill()
	{
		if (!m_bHasCapturedCharacterOrigin)
			return;

		PlayerController localPC = GetGame().GetPlayerController();
		if (!localPC)
			return;

		IEntity controlled = localPC.GetControlledEntity();
		if (!controlled)
			return;

		vector current = controlled.GetOrigin();
		float dx = current[0] - m_vCapturedCharacterOrigin[0];
		float dz = current[2] - m_vCapturedCharacterOrigin[2];
		if ((dx * dx + dz * dz) <= 0.0001)
			return;

		controlled.SetOrigin(m_vCapturedCharacterOrigin);
	}
}
