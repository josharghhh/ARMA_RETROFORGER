// =============================================================================
// DOOM_PixelFXActivator — placeable marker that auto-enables the pixel
// post-process effect 2 seconds after world load.
//
// Place ONE instance of the .et in your test world. On world load, after a
// short delay (so the player + main camera exist), it calls
// DOOM_PixelPostProcessEffect.Enable(). Delete the placed entity to turn
// the effect off persistently; remove the prefab or call Disable() at
// runtime to disable without re-saving the world.
// =============================================================================

[ComponentEditorProps(category: "DOOM_PostFX", description: "Auto-enables pixel post-process on world load")]
class DOOM_PixelFXActivatorClass : ScriptComponentClass
{
}

class DOOM_PixelFXActivator : ScriptComponent
{
	[Attribute(defvalue: "true", desc: "Enable pixel FX automatically on world load")]
	protected bool m_bAutoEnable;

	[Attribute(defvalue: "2000", desc: "Delay in ms before enabling (gives camera time to spawn)")]
	protected int m_iDelayMs;

	override void OnPostInit(IEntity owner)
	{
		Print("[DOOM_PixelFX] Activator init. autoEnable=" + m_bAutoEnable + " delay=" + m_iDelayMs + "ms", LogLevel.NORMAL);

		if (!m_bAutoEnable)
			return;

		if (!GetGame())
		{
			Print("[DOOM_PixelFX] GetGame() null at init — skip", LogLevel.WARNING);
			return;
		}

		// CallLater on global queue. Safe pattern — only crashes if the
		// delayed callback itself does something dangerous (it doesn't:
		// SetCameraPostProcessEffect is the same call SCR_DesaturationEffect
		// makes safely on every world load).
		GetGame().GetCallqueue().CallLater(DeferredEnable, m_iDelayMs, false);
	}

	void ~DOOM_PixelFXActivator()
	{
		if (GetGame())
			GetGame().GetCallqueue().Remove(DeferredEnable);
	}

	protected void DeferredEnable()
	{
		Print("[DOOM_PixelFX] Deferred enable firing now.", LogLevel.NORMAL);
		DOOM_PixelPostProcessEffect.Enable();
	}
}
