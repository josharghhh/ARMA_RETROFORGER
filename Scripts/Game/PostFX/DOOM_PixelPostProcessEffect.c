// =============================================================================
// DOOM_PixelPostProcessEffect — retro pixel-art style post-process stack.
//
// Stacks two stock Enfusion post-process effect slots on the main camera:
//   • Colors    (priority 3) — palette tint + contrast crush via DOOM_PixelColors.emat
//   • FilmGrain (priority 11) — coarse noise via DOOM_PixelGrain.emat
//
// True UV-quantization pixelization is not reachable from the modder API
// (no custom HLSL surface). This stack approximates the "PS1 / Game Boy
// retro grade" look — washed-out greenish palette with visible film grain.
//
// Activate from the debug console:
//   DOOM_PixelPostProcessEffect.Toggle();
//   DOOM_PixelPostProcessEffect.Enable();
//   DOOM_PixelPostProcessEffect.Disable();
//
// Priorities 3/11 chosen to avoid the stock-occupied slots (5 desaturation,
// 7 stamina blur, 8 depth-of-field, 9 damage blur).
// =============================================================================

class DOOM_PixelPostProcessEffect
{
	// The Colors material .emat is wired to track this static via Refs:
	//   Enabled  ←  DOOM_PixelPostProcessEffect.s_bEnabled
	// Flipping this bool turns the color grade on/off without re-binding.
	static bool s_bEnabled = false;

	protected static const int COLORS_PRIORITY = 3;
	protected static const int GRAIN_PRIORITY  = 11;

	protected static const string COLORS_EMAT = "{B70A5B6066660001}Materials/PostFX/DOOM_PixelColors.emat";
	protected static const string GRAIN_EMAT  = "{B70A5B6066660002}Materials/PostFX/DOOM_PixelGrain.emat";

	// -----------------------------------------------------------------------
	static bool IsEnabled()
	{
		return s_bEnabled;
	}

	// -----------------------------------------------------------------------
	static void Enable()
	{
		BaseWorld world = GetWorld();
		if (!world)
		{
			Print("[DOOM_Pixel] Enable: world is null — skip", LogLevel.WARNING);
			return;
		}

		for (int i = 0; i < 4; i++)
		{
			world.SetCameraPostProcessEffect(i, COLORS_PRIORITY, PostProcessEffectType.Colors,    COLORS_EMAT);
			world.SetCameraPostProcessEffect(i, GRAIN_PRIORITY,  PostProcessEffectType.FilmGrain, GRAIN_EMAT);
		}

		s_bEnabled = true;
		Print("[DOOM_Pixel] Enabled (Colors + FilmGrain). camIds=0-3", LogLevel.NORMAL);
	}

	// -----------------------------------------------------------------------
	static void Disable()
	{
		BaseWorld world = GetWorld();
		if (!world)
		{
			Print("[DOOM_Pixel] Disable: world is null — skip", LogLevel.WARNING);
			return;
		}

		// Setting an empty material path clears the slot on all camera IDs.
		for (int i = 0; i < 4; i++)
		{
			world.SetCameraPostProcessEffect(i, COLORS_PRIORITY, PostProcessEffectType.Colors,    string.Empty);
			world.SetCameraPostProcessEffect(i, GRAIN_PRIORITY,  PostProcessEffectType.FilmGrain, string.Empty);
		}

		s_bEnabled = false;
		Print("[DOOM_Pixel] Disabled. camIds=0-3", LogLevel.NORMAL);
	}

	// -----------------------------------------------------------------------
	static void Toggle()
	{
		if (s_bEnabled)
			Disable();
		else
			Enable();
	}

	// -----------------------------------------------------------------------
	protected static BaseWorld GetWorld()
	{
		if (!GetGame())
			return null;
		return GetGame().GetWorld();
	}
}
