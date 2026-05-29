// DOOM_UserAction.c
// User action placed on the DoomArcadeMonitor prefab.
// When the local player triggers it, opens the DOOM launcher menu.

class DOOM_UserAction : ScriptedUserAction
{
	//------------------------------------------------------------------------------------------------
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		if (!pUserEntity)
			return;

		// Only fire on the machine that owns the local player.
		PlayerController localPC = GetGame().GetPlayerController();
		if (!localPC)
			return;

		IEntity localChar = localPC.GetControlledEntity();
		if (localChar != pUserEntity)
			return;

		GetGame().GetMenuManager().OpenMenu(ChimeraMenuPreset.DOOM_LauncherMenu);
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBeShownScript(IEntity user)
	{
		// Hide the action if the menu is already open.
		MenuManager menuManager = GetGame().GetMenuManager();
		if (!menuManager)
			return true;

		MenuBase topMenu = menuManager.GetTopMenu();
		if (DOOM_LauncherMenu.Cast(topMenu))
			return false;

		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool CanBePerformedScript(IEntity user)
	{
		return true;
	}

	//------------------------------------------------------------------------------------------------
	override bool GetActionNameScript(out string outName)
	{
		outName = "Play DOOM";
		return true;
	}
}
