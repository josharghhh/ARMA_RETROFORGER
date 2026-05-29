// DOOM_ArghGunsTextures.c
// Resource lookup for arghguns weapon sprites (M9, AK, M4).
// GUIDs sourced from .edds.meta files after Workbench import.
// Pattern matches DOOM_FreedoomWallTextures.c — static map, lazy-init.
//
// WORKBENCH IMPORT STATUS (2026-05-21):
//   AK_ADS_IDLE   — imported (EDDS binary exists)
//   All others    — .edds.meta registered, EDDS binary NOT yet built.
//   User must open each PNG in Workbench > Asset Browser and trigger import.
//   Dims: all PNGs are 1254x1254 EXCEPT AK_ADS_IDLE (1024x1024).
//   1254 is NOT a multiple of 4 — rescale to 1256x1256 before import.
//   AK_ADS_IDLE at 1024x1024 is fine (power-of-2 and mult-of-4).
//   See bottom of file for full import checklist.

class DOOM_ArghGunsTextures
{
	protected static ref map<string, ResourceName> s_mTextures;

	//------------------------------------------------------------------------------------------------
	static ResourceName Get(string key)
	{
		EnsureInitialized();
		if (key.IsEmpty() || !s_mTextures.Contains(key))
			return "";
		return s_mTextures.Get(key);
	}

	//------------------------------------------------------------------------------------------------
	protected static void EnsureInitialized()
	{
		if (s_mTextures)
			return;

		s_mTextures = new map<string, ResourceName>();

		// ── AK (AKM / assault rifle) ──────────────────────────────────────────────────────────────
		// Hip-fire idle / fire frames
		s_mTextures.Insert("AK_IDLE",      "{A9254E3257D0F29C}UI/Textures/DOOM/arghguns/AK/AK_IDLE.edds");
		s_mTextures.Insert("AK_FIRE_HIP",  "{479F62096A626EC0}UI/Textures/DOOM/arghguns/AK/AK_FIRE_HIP.edds");
		// ADS idle / fire frames
		s_mTextures.Insert("AK_ADS_IDLE",  "{1CCABA8BB0348732}UI/Textures/DOOM/arghguns/AK/AK_ADS_IDLE.edds");
		s_mTextures.Insert("AK_ADS_FIRE",  "{4A3C3B36BE848178}UI/Textures/DOOM/arghguns/AK/AK_ADS_FIRE.edds");
		// Muzzle flash shared with M4
		s_mTextures.Insert("AK_MUZZLE",    "{B52F08E740C03CDE}UI/Textures/DOOM/arghguns/AK/argh_ar_muzzleflash.edds");

		// ── M4 (assault rifle) ────────────────────────────────────────────────────────────────────
		// Hip-fire: m4idle.edds is the only hip frame; no separate M4_FIRE_HIP exists → reuse idle
		s_mTextures.Insert("M4_IDLE",      "{1DEA08B56F1BEE05}UI/Textures/DOOM/arghguns/M4/m4idle.edds");
		s_mTextures.Insert("M4_HIP_FIRE",  "{541A2F022F26A793}UI/Textures/DOOM/arghguns/M4/M4_HIP_FIRE.edds");
		// ADS idle / fire
		s_mTextures.Insert("M4_ADS_IDLE",  "{05C2497E39E2AF6E}UI/Textures/DOOM/arghguns/M4/M4_ADS_IDLE.edds");
		s_mTextures.Insert("M4_ADS_FIRE",  "{5334C8C33752A924}UI/Textures/DOOM/arghguns/M4/M4_ADS_FIRE.edds");
		// Muzzle flash
		s_mTextures.Insert("M4_MUZZLE",    "{7FF0E1A687CD54A8}UI/Textures/DOOM/arghguns/M4/m4mzuzle.edds");

		// ── Shotgun (pump-action) ─────────────────────────────────────────────────────────────────
		s_mTextures.Insert("SHOTGUN_HIP_IDLE", "{897A6E3326510A8F}UI/Textures/DOOM/arghguns/shotgun/IDLE_HIP_SHOTGUN.edds");
		s_mTextures.Insert("SHOTGUN_HIP_FIRE", "{96172F728BEAE565}UI/Textures/DOOM/arghguns/shotgun/FIRE_HIP_SHOTGUN.edds");
		s_mTextures.Insert("SHOTGUN_HIP_PUMP", "{77E4F4A96661464C}UI/Textures/DOOM/arghguns/shotgun/IDLE_HIP_PUMP_SHOTGUN.edds");
		s_mTextures.Insert("SHOTGUN_ADS_IDLE", "{16F3373B19C1AC88}UI/Textures/DOOM/arghguns/shotgun/IDLE_ADS_SHOTGUN.edds");
		s_mTextures.Insert("SHOTGUN_ADS_FIRE", "{099E767AB47A4362}UI/Textures/DOOM/arghguns/shotgun/FIRE_ADS_SHOTGUN.edds");
		s_mTextures.Insert("SHOTGUN_ADS_PUMP", "{6647CE30E14A9081}UI/Textures/DOOM/arghguns/shotgun/ADS_PUMP_SHOTGUN.edds");
		s_mTextures.Insert("SHOTGUN_MUZZLE",   "{B52F08E740C03CDE}UI/Textures/DOOM/arghguns/AK/argh_ar_muzzleflash.edds"); // shared AR muzzle flash

		// ── M9 (pistol) ───────────────────────────────────────────────────────────────────────────
		s_mTextures.Insert("M9_HIP_IDLE",  "{D9D705675D28E243}UI/Textures/DOOM/arghguns/M9/M9_HIP_IDLE.edds");
		s_mTextures.Insert("M9_HIP_FIRE",  "{8F2184DA5398E409}UI/Textures/DOOM/arghguns/M9/M9_HIP_FIRE.edds");
		// ADS idle / fire
		s_mTextures.Insert("M9_ADS_IDLE",  "{DEF9E2A6455CECF4}UI/Textures/DOOM/arghguns/M9/M9_ADS_IDLE.edds");
		s_mTextures.Insert("M9_ADS_FIRE",  "{880F631B4BECEABE}UI/Textures/DOOM/arghguns/M9/M9_ADS_FIRE.edds");
		// M9 muzzle flash: m9muzzleflah.png added to M9/ folder — needs Workbench import to get GUID.
		// TODO: replace the m4mzuzle fallback GUID below with the real m9muzzleflah GUID after import.
		s_mTextures.Insert("M9_MUZZLE",    "{7FF0E1A687CD54A8}UI/Textures/DOOM/arghguns/M4/m4mzuzle.edds"); // TEMP: using M4 muzzle until m9muzzleflah.png is imported

		// ── World pickup icons (gun drops + ammo boxes) ───────────────────────────────────────────
		// Each ammo box grants +30 rounds for its respective weapon.
		// Player starts with M9 only; AK/M4 must be picked up before they can be selected.
		s_mTextures.Insert("M9_AMMO_BOX",  "{A7D6A16890276EC3}UI/Textures/DOOM/arghguns/M9/INGAME_AMMO_9mm.edds");
		s_mTextures.Insert("AK_AMMO_BOX",  "{AA52CC42DFED6736}UI/Textures/DOOM/arghguns/AK/INGAME_AMMO_762.edds");
		s_mTextures.Insert("M4_AMMO_BOX",  "{03CB3278950ED45B}UI/Textures/DOOM/arghguns/M4/INGAME_AMMO_556.edds");
		s_mTextures.Insert("AK_GUN_DROP",  "{1411238DF1EF7DE5}UI/Textures/DOOM/arghguns/AK/INGAME_DROP_GUN.edds");
		s_mTextures.Insert("M4_GUN_DROP",  "{7972BAA121EF1EF1}UI/Textures/DOOM/arghguns/M4/INGAME_GUN_PICKUP.edds");

		// ── Health / armor pickups (shared icons, not weapon-specific) ────────────────────────────
		s_mTextures.Insert("HEALTH_ITEM",  "{555B7E9230E0B34A}UI/Textures/DOOM/arghguns/items/healthitem.edds");
		s_mTextures.Insert("ARMOR_ITEM",   "{D275CF1E2B2C60EC}UI/Textures/DOOM/arghguns/items/armoritem.edds");
	}
}

// ─────────────────────────────────────────────────────────────────────────────
// WORKBENCH IMPORT CHECKLIST
// (User must drive Workbench — do not auto-import)
//
// Dimension rule: TextureUnspecified.conf requires DXT block-align (dims % 4 == 0).
// All 1254x1254 PNGs must be rescaled to 1256x1256 before import.
// AK_ADS_IDLE is already 1024x1024 — OK, already imported.
//
// PNGs needing rescale to 1256x1256 then import:
//   arghguns/AK/AK_IDLE.png            (1254x1254 → 1256x1256)
//   arghguns/AK/AK_FIRE_HIP.png        (1254x1254 → 1256x1256)
//   arghguns/AK/AK_FIRE_HIP2.png       (1254x1254 → 1256x1256)
//   arghguns/AK/AK_ADS_FIRE.png        (1254x1254 → 1256x1256)
//   arghguns/AK/AK_ADS_FIRE2.png       (1254x1254 → 1256x1256)
//   arghguns/AK/argh_ar_muzzleflash.png (1254x1254 → 1256x1256)
//   arghguns/M4/m4idle.png             (1254x1254 → 1256x1256)
//   arghguns/M4/M4_ADS_IDLE.png        (1254x1254 → 1256x1256)
//   arghguns/M4/M4_ADS_FIRE.png        (1254x1254 → 1256x1256)
//   arghguns/M4/m4mzuzle.png           (1254x1254 → 1256x1256)
//   arghguns/M9/M9_HIP_IDLE.png        (1254x1254 → 1256x1256)
//   arghguns/M9/M9_ADS_IDLE.png        (1254x1254 → 1256x1256)
//   arghguns/M9/M9_ADS_FIRE.png        (1254x1254 → 1256x1256)
//   arghguns/M9/m9muzzleflah.png       (1254x1254 → 1256x1256) ← NEW; no .edds.meta yet
//     After import: update M9_MUZZLE entry in EnsureInitialized() with the real GUID.
//
// PNGs already good (no rescale needed):
//   arghguns/AK/AK_ADS_IDLE.png        (1024x1024 — already imported)
//
// Rescale method: In any image editor (GIMP, Photoshop, ImageMagick etc.)
//   resize canvas to 1256x1256 with the sprite content anchored at its
//   original position (add 1px right / 1px bottom transparent padding).
//   Sprite content fits within 1254x1254 so no cropping occurs.
// ─────────────────────────────────────────────────────────────────────────────
