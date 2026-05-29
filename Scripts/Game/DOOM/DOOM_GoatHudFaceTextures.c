// DOOM_GoatHudFaceTextures.c
// Maps imported goat HUD face names to .edds resources.

class DOOM_GoatHudFaceTextures
{
	protected static ref map<string, ResourceName> s_mResourcesByName;

	//------------------------------------------------------------------------------------------------
	static ResourceName Get(string resourceName)
	{
		EnsureInitialized();
		if (resourceName.IsEmpty())
			return "";

		resourceName.ToLower();
		if (!s_mResourcesByName.Contains(resourceName))
			return "";

		return s_mResourcesByName.Get(resourceName);
	}

	//------------------------------------------------------------------------------------------------
	protected static void EnsureInitialized()
	{
		if (s_mResourcesByName)
			return;

		s_mResourcesByName = new map<string, ResourceName>();
		Add("goat_stfdead0", "{D16426C330601D01}UI/Textures/DOOM/goat/graphics/goat_stfdead0.edds");
		Add("stfdead0", "{D16426C330601D01}UI/Textures/DOOM/goat/graphics/goat_stfdead0.edds");
		Add("goat_stfevl0", "{033262222B9D74F4}UI/Textures/DOOM/goat/graphics/goat_stfevl0.edds");
		Add("stfevl0", "{033262222B9D74F4}UI/Textures/DOOM/goat/graphics/goat_stfevl0.edds");
		Add("goat_stfevl1", "{F73A25BA26401C80}UI/Textures/DOOM/goat/graphics/goat_stfevl1.edds");
		Add("stfevl1", "{F73A25BA26401C80}UI/Textures/DOOM/goat/graphics/goat_stfevl1.edds");
		Add("goat_stfevl2", "{A9D20CF999CD928F}UI/Textures/DOOM/goat/graphics/goat_stfevl2.edds");
		Add("stfevl2", "{A9D20CF999CD928F}UI/Textures/DOOM/goat/graphics/goat_stfevl2.edds");
		Add("goat_stfevl3", "{5DDA4B619410FAFB}UI/Textures/DOOM/goat/graphics/goat_stfevl3.edds");
		Add("stfevl3", "{5DDA4B619410FAFB}UI/Textures/DOOM/goat/graphics/goat_stfevl3.edds");
		Add("goat_stfevl4", "{14025E7EE6D68E91}UI/Textures/DOOM/goat/graphics/goat_stfevl4.edds");
		Add("stfevl4", "{14025E7EE6D68E91}UI/Textures/DOOM/goat/graphics/goat_stfevl4.edds");
		Add("goat_stfkill0", "{3A9AA4E5EF214BF6}UI/Textures/DOOM/goat/graphics/goat_stfkill0.edds");
		Add("stfkill0", "{3A9AA4E5EF214BF6}UI/Textures/DOOM/goat/graphics/goat_stfkill0.edds");
		Add("goat_stfkill1", "{CE92E37DE2FC2382}UI/Textures/DOOM/goat/graphics/goat_stfkill1.edds");
		Add("stfkill1", "{CE92E37DE2FC2382}UI/Textures/DOOM/goat/graphics/goat_stfkill1.edds");
		Add("goat_stfkill2", "{907ACA3E5D71AD8D}UI/Textures/DOOM/goat/graphics/goat_stfkill2.edds");
		Add("stfkill2", "{907ACA3E5D71AD8D}UI/Textures/DOOM/goat/graphics/goat_stfkill2.edds");
		Add("goat_stfkill3", "{64728DA650ACC5F9}UI/Textures/DOOM/goat/graphics/goat_stfkill3.edds");
		Add("stfkill3", "{64728DA650ACC5F9}UI/Textures/DOOM/goat/graphics/goat_stfkill3.edds");
		Add("goat_stfkill4", "{2DAA98B9226AB193}UI/Textures/DOOM/goat/graphics/goat_stfkill4.edds");
		Add("stfkill4", "{2DAA98B9226AB193}UI/Textures/DOOM/goat/graphics/goat_stfkill4.edds");
		Add("goat_stfgod0", "{095B6A7D65C4B005}UI/Textures/DOOM/goat/graphics/goat_stfgod0.edds");
		Add("stfgod0", "{095B6A7D65C4B005}UI/Textures/DOOM/goat/graphics/goat_stfgod0.edds");
		Add("goat_stfouch0", "{46E7404ADF3CF220}UI/Textures/DOOM/goat/graphics/goat_stfouch0.edds");
		Add("stfouch0", "{46E7404ADF3CF220}UI/Textures/DOOM/goat/graphics/goat_stfouch0.edds");
		Add("goat_stfst00", "{079BA0057B8B90FE}UI/Textures/DOOM/goat/graphics/goat_stfst00.edds");
		Add("stfst00", "{079BA0057B8B90FE}UI/Textures/DOOM/goat/graphics/goat_stfst00.edds");
		Add("goat_stfst10", "{C05730988EDDD3F2}UI/Textures/DOOM/goat/graphics/goat_stfst10.edds");
		Add("stfst10", "{C05730988EDDD3F2}UI/Textures/DOOM/goat/graphics/goat_stfst10.edds");
		Add("goat_stfst20", "{CAF260D538CD2075}UI/Textures/DOOM/goat/graphics/goat_stfst20.edds");
		Add("stfst20", "{CAF260D538CD2075}UI/Textures/DOOM/goat/graphics/goat_stfst20.edds");
		Add("goat_stfst30", "{0D3EF048CD9B6379}UI/Textures/DOOM/goat/graphics/goat_stfst30.edds");
		Add("stfst30", "{0D3EF048CD9B6379}UI/Textures/DOOM/goat/graphics/goat_stfst30.edds");
		Add("goat_stfst40", "{DFB8C04E54ECC77B}UI/Textures/DOOM/goat/graphics/goat_stfst40.edds");
		Add("stfst40", "{DFB8C04E54ECC77B}UI/Textures/DOOM/goat/graphics/goat_stfst40.edds");
		Add("goat_stftl00", "{832B7BA6B18E3370}UI/Textures/DOOM/goat/graphics/goat_stftl00.edds");
		Add("stftl00", "{832B7BA6B18E3370}UI/Textures/DOOM/goat/graphics/goat_stftl00.edds");
		Add("goat_stftl10", "{44E7EB3B44D8707C}UI/Textures/DOOM/goat/graphics/goat_stftl10.edds");
		Add("stftl10", "{44E7EB3B44D8707C}UI/Textures/DOOM/goat/graphics/goat_stftl10.edds");
		Add("goat_stftl20", "{4E42BB76F2C883FB}UI/Textures/DOOM/goat/graphics/goat_stftl20.edds");
		Add("stftl20", "{4E42BB76F2C883FB}UI/Textures/DOOM/goat/graphics/goat_stftl20.edds");
		Add("goat_stftl30", "{898E2BEB079EC0F7}UI/Textures/DOOM/goat/graphics/goat_stftl30.edds");
		Add("stftl30", "{898E2BEB079EC0F7}UI/Textures/DOOM/goat/graphics/goat_stftl30.edds");
		Add("goat_stftl40", "{5B081BED9EE964F5}UI/Textures/DOOM/goat/graphics/goat_stftl40.edds");
		Add("stftl40", "{5B081BED9EE964F5}UI/Textures/DOOM/goat/graphics/goat_stftl40.edds");
		Add("goat_stftr00", "{390C8F6FFD99245F}UI/Textures/DOOM/goat/graphics/goat_stftr00.edds");
		Add("stftr00", "{390C8F6FFD99245F}UI/Textures/DOOM/goat/graphics/goat_stftr00.edds");
		Add("goat_stftr10", "{FEC01FF208CF6753}UI/Textures/DOOM/goat/graphics/goat_stftr10.edds");
		Add("stftr10", "{FEC01FF208CF6753}UI/Textures/DOOM/goat/graphics/goat_stftr10.edds");
		Add("goat_stftr20", "{F4654FBFBEDF94D4}UI/Textures/DOOM/goat/graphics/goat_stftr20.edds");
		Add("stftr20", "{F4654FBFBEDF94D4}UI/Textures/DOOM/goat/graphics/goat_stftr20.edds");
		Add("goat_stftr30", "{33A9DF224B89D7D8}UI/Textures/DOOM/goat/graphics/goat_stftr30.edds");
		Add("stftr30", "{33A9DF224B89D7D8}UI/Textures/DOOM/goat/graphics/goat_stftr30.edds");
		Add("goat_stftr40", "{E12FEF24D2FE73DA}UI/Textures/DOOM/goat/graphics/goat_stftr40.edds");
		Add("stftr40", "{E12FEF24D2FE73DA}UI/Textures/DOOM/goat/graphics/goat_stftr40.edds");
	}

	//------------------------------------------------------------------------------------------------
	protected static void Add(string resourceName, ResourceName path)
	{
		if (resourceName.IsEmpty() || path.IsEmpty())
			return;

		resourceName.ToLower();
		s_mResourcesByName.Set(resourceName, path);
	}
}
