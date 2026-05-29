// DOOM_FreedoomGraphicTextures.c
// Generated from UI/Textures/DOOM/freedoom/freedoom_graphics_resources.csv.
// Maps Freedoom graphics names to imported .edds resources.

class DOOM_FreedoomGraphicTextures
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
	static bool Contains(string resourceName)
	{
		return !Get(resourceName).IsEmpty();
	}

	//------------------------------------------------------------------------------------------------
	static int Count()
	{
		EnsureInitialized();
		return s_mResourcesByName.Count();
	}

	//------------------------------------------------------------------------------------------------
	protected static void EnsureInitialized()
	{
		if (s_mResourcesByName)
			return;

		s_mResourcesByName = new map<string, ResourceName>();
		Add("ammnum0", "{5C7907307733175C}UI/Textures/DOOM/freedoom/graphics/ammnum0.edds");
		Add("ammnum1", "{A87140A87AEE7F28}UI/Textures/DOOM/freedoom/graphics/ammnum1.edds");
		Add("ammnum2", "{F69969EBC563F127}UI/Textures/DOOM/freedoom/graphics/ammnum2.edds");
		Add("ammnum3", "{02912E73C8BE9953}UI/Textures/DOOM/freedoom/graphics/ammnum3.edds");
		Add("ammnum4", "{4B493B6CBA78ED39}UI/Textures/DOOM/freedoom/graphics/ammnum4.edds");
		Add("ammnum5", "{BF417CF4B7A5854D}UI/Textures/DOOM/freedoom/graphics/ammnum5.edds");
		Add("ammnum6", "{E1A955B708280B42}UI/Textures/DOOM/freedoom/graphics/ammnum6.edds");
		Add("ammnum7", "{15A1122F05F56336}UI/Textures/DOOM/freedoom/graphics/ammnum7.edds");
		Add("ammnum8", "{72197F89EDA4E396}UI/Textures/DOOM/freedoom/graphics/ammnum8.edds");
		Add("ammnum9", "{86113811E0798BE2}UI/Textures/DOOM/freedoom/graphics/ammnum9.edds");
		Add("bossback", "{E42F5F8B9703AF21}UI/Textures/DOOM/freedoom/graphics/bossback.edds");
		Add("brdr_b", "{9D59820807EA3DB0}UI/Textures/DOOM/freedoom/graphics/brdr_b.edds");
		Add("brdr_bl", "{7F436EC9F897C5DB}UI/Textures/DOOM/freedoom/graphics/brdr_bl.edds");
		Add("brdr_br", "{B033B5842834C49B}UI/Textures/DOOM/freedoom/graphics/brdr_br.edds");
		Add("brdr_l", "{0EE9A836E266D564}UI/Textures/DOOM/freedoom/graphics/brdr_l.edds");
		Add("brdr_r", "{C199737B32C5D424}UI/Textures/DOOM/freedoom/graphics/brdr_r.edds");
		Add("brdr_t", "{7C4921FC4DDEC83A}UI/Textures/DOOM/freedoom/graphics/brdr_t.edds");
		Add("brdr_tl", "{CD956D42D3152774}UI/Textures/DOOM/freedoom/graphics/brdr_tl.edds");
		Add("brdr_tr", "{02E5B60F03B62634}UI/Textures/DOOM/freedoom/graphics/brdr_tr.edds");
		Add("credit", "{1C7987B4A52B276D}UI/Textures/DOOM/freedoom/graphics/credit.edds");
		Add("cwilv00", "{0C4FF4379574564A}UI/Textures/DOOM/freedoom/graphics/cwilv00.edds");
		Add("cwilv01", "{F847B3AF98A93E3E}UI/Textures/DOOM/freedoom/graphics/cwilv01.edds");
		Add("cwilv02", "{A6AF9AEC2724B031}UI/Textures/DOOM/freedoom/graphics/cwilv02.edds");
		Add("cwilv03", "{52A7DD742AF9D845}UI/Textures/DOOM/freedoom/graphics/cwilv03.edds");
		Add("cwilv04", "{1B7FC86B583FAC2F}UI/Textures/DOOM/freedoom/graphics/cwilv04.edds");
		Add("cwilv05", "{EF778FF355E2C45B}UI/Textures/DOOM/freedoom/graphics/cwilv05.edds");
		Add("cwilv06", "{B19FA6B0EA6F4A54}UI/Textures/DOOM/freedoom/graphics/cwilv06.edds");
		Add("cwilv07", "{4597E128E7B22220}UI/Textures/DOOM/freedoom/graphics/cwilv07.edds");
		Add("cwilv08", "{222F8C8E0FE3A280}UI/Textures/DOOM/freedoom/graphics/cwilv08.edds");
		Add("cwilv09", "{D627CB16023ECAF4}UI/Textures/DOOM/freedoom/graphics/cwilv09.edds");
		Add("cwilv10", "{CB8364AA60221546}UI/Textures/DOOM/freedoom/graphics/cwilv10.edds");
		Add("cwilv11", "{3F8B23326DFF7D32}UI/Textures/DOOM/freedoom/graphics/cwilv11.edds");
		Add("cwilv12", "{61630A71D272F33D}UI/Textures/DOOM/freedoom/graphics/cwilv12.edds");
		Add("cwilv13", "{956B4DE9DFAF9B49}UI/Textures/DOOM/freedoom/graphics/cwilv13.edds");
		Add("cwilv14", "{DCB358F6AD69EF23}UI/Textures/DOOM/freedoom/graphics/cwilv14.edds");
		Add("cwilv15", "{28BB1F6EA0B48757}UI/Textures/DOOM/freedoom/graphics/cwilv15.edds");
		Add("cwilv16", "{7653362D1F390958}UI/Textures/DOOM/freedoom/graphics/cwilv16.edds");
		Add("cwilv17", "{825B71B512E4612C}UI/Textures/DOOM/freedoom/graphics/cwilv17.edds");
		Add("cwilv18", "{E5E31C13FAB5E18C}UI/Textures/DOOM/freedoom/graphics/cwilv18.edds");
		Add("cwilv19", "{11EB5B8BF76889F8}UI/Textures/DOOM/freedoom/graphics/cwilv19.edds");
		Add("cwilv20", "{C12634E7D632E6C1}UI/Textures/DOOM/freedoom/graphics/cwilv20.edds");
		Add("cwilv21", "{352E737FDBEF8EB5}UI/Textures/DOOM/freedoom/graphics/cwilv21.edds");
		Add("cwilv22", "{6BC65A3C646200BA}UI/Textures/DOOM/freedoom/graphics/cwilv22.edds");
		Add("cwilv23", "{9FCE1DA469BF68CE}UI/Textures/DOOM/freedoom/graphics/cwilv23.edds");
		Add("cwilv24", "{D61608BB1B791CA4}UI/Textures/DOOM/freedoom/graphics/cwilv24.edds");
		Add("cwilv25", "{221E4F2316A474D0}UI/Textures/DOOM/freedoom/graphics/cwilv25.edds");
		Add("cwilv26", "{7CF66660A929FADF}UI/Textures/DOOM/freedoom/graphics/cwilv26.edds");
		Add("cwilv27", "{88FE21F8A4F492AB}UI/Textures/DOOM/freedoom/graphics/cwilv27.edds");
		Add("cwilv28", "{EF464C5E4CA5120B}UI/Textures/DOOM/freedoom/graphics/cwilv28.edds");
		Add("cwilv29", "{1B4E0BC641787A7F}UI/Textures/DOOM/freedoom/graphics/cwilv29.edds");
		Add("cwilv30", "{06EAA47A2364A5CD}UI/Textures/DOOM/freedoom/graphics/cwilv30.edds");
		Add("cwilv31", "{F2E2E3E22EB9CDB9}UI/Textures/DOOM/freedoom/graphics/cwilv31.edds");
		Add("help", "{A058603B757081BD}UI/Textures/DOOM/freedoom/graphics/help.edds");
		Add("interpic", "{77680CE90066DCF7}UI/Textures/DOOM/freedoom/graphics/interpic.edds");
		Add("m_about", "{79CABD897ADBE035}UI/Textures/DOOM/freedoom/graphics/m_about.edds");
		Add("m_accel", "{E7BF9CEE54CEA13A}UI/Textures/DOOM/freedoom/graphics/m_accel.edds");
		Add("m_auto", "{CEA7FAEDD0943360}UI/Textures/DOOM/freedoom/graphics/m_auto.edds");
		Add("m_chat", "{5987380F982360C2}UI/Textures/DOOM/freedoom/graphics/m_chat.edds");
		Add("m_chatm", "{303DAF5EA50B6692}UI/Textures/DOOM/freedoom/graphics/m_chatm.edds");
		Add("m_compat", "{5C23A42D9B319361}UI/Textures/DOOM/freedoom/graphics/m_compat.edds");
		Add("m_crispy", "{175B70BDB8399380}UI/Textures/DOOM/freedoom/graphics/m_crispy.edds");
		Add("m_demos", "{AC12BEA0DB860637}UI/Textures/DOOM/freedoom/graphics/m_demos.edds");
		Add("m_detail", "{A3AAB90D3CD02CFA}UI/Textures/DOOM/freedoom/graphics/m_detail.edds");
		Add("m_disopt", "{8933B8D570024A4B}UI/Textures/DOOM/freedoom/graphics/m_disopt.edds");
		Add("m_disp", "{53C6129DF4502407}UI/Textures/DOOM/freedoom/graphics/m_disp.edds");
		Add("m_dmflag", "{2BF2C20ECBB6096E}UI/Textures/DOOM/freedoom/graphics/m_dmflag.edds");
		Add("m_doom", "{6809668812303156}UI/Textures/DOOM/freedoom/graphics/m_doom.edds");
		Add("m_endgam", "{3B8AA2E0B858BF0D}UI/Textures/DOOM/freedoom/graphics/m_endgam.edds");
		Add("m_enem", "{3C6E7ABB78610C7A}UI/Textures/DOOM/freedoom/graphics/m_enem.edds");
		Add("m_episod", "{EBD71EFF507506A0}UI/Textures/DOOM/freedoom/graphics/m_episod.edds");
		Add("m_etcopt", "{4D536F07C93BD768}UI/Textures/DOOM/freedoom/graphics/m_etcopt.edds");
		Add("m_feat", "{6B5402F4C6073D62}UI/Textures/DOOM/freedoom/graphics/m_feat.edds");
		Add("m_gdhigh", "{551F9EFA7AE01996}UI/Textures/DOOM/freedoom/graphics/m_gdhigh.edds");
		Add("m_gdlow", "{906A5E477EE26A2B}UI/Textures/DOOM/freedoom/graphics/m_gdlow.edds");
		Add("m_generl", "{56DCF1CF89D92265}UI/Textures/DOOM/freedoom/graphics/m_generl.edds");
		Add("m_gset", "{B9DD85441F14A88B}UI/Textures/DOOM/freedoom/graphics/m_gset.edds");
		Add("m_horsen", "{A3389B7A8A7E0CFD}UI/Textures/DOOM/freedoom/graphics/m_horsen.edds");
		Add("m_hud", "{3D01C9DFB7D7249D}UI/Textures/DOOM/freedoom/graphics/m_hud.edds");
		Add("m_hurt", "{DDFE27071D456839}UI/Textures/DOOM/freedoom/graphics/m_hurt.edds");
		Add("m_jkill", "{AA59F805DF2A0BB7}UI/Textures/DOOM/freedoom/graphics/m_jkill.edds");
		Add("m_joyset", "{A8A04387331B8409}UI/Textures/DOOM/freedoom/graphics/m_joyset.edds");
		Add("m_keybnd", "{52A3D892514B74E7}UI/Textures/DOOM/freedoom/graphics/m_keybnd.edds");
		Add("m_ldsv", "{E149A806C9E1A067}UI/Textures/DOOM/freedoom/graphics/m_ldsv.edds");
		Add("m_lgttl", "{4E1A9F21E7FD88DE}UI/Textures/DOOM/freedoom/graphics/m_lgttl.edds");
		Add("m_loadg", "{0B2815239D572948}UI/Textures/DOOM/freedoom/graphics/m_loadg.edds");
		Add("m_loksen", "{701F5020A0A5ED7E}UI/Textures/DOOM/freedoom/graphics/m_loksen.edds");
		Add("m_lscntr", "{EFF197F7F5C62874}UI/Textures/DOOM/freedoom/graphics/m_lscntr.edds");
		Add("m_lsleft", "{091C61C64A80AD9F}UI/Textures/DOOM/freedoom/graphics/m_lsleft.edds");
		Add("m_lsrght", "{5EB436432F106F7C}UI/Textures/DOOM/freedoom/graphics/m_lsrght.edds");
		Add("m_menus", "{06A6B8E5DC58A05A}UI/Textures/DOOM/freedoom/graphics/m_menus.edds");
		Add("m_mess", "{69C92E5CD7442648}UI/Textures/DOOM/freedoom/graphics/m_mess.edds");
		Add("m_messg", "{50EC63735BA87012}UI/Textures/DOOM/freedoom/graphics/m_messg.edds");
		Add("m_mouse", "{F917F0257364E716}UI/Textures/DOOM/freedoom/graphics/m_mouse.edds");
		Add("m_msens", "{1DE64C351A9D675C}UI/Textures/DOOM/freedoom/graphics/m_msens.edds");
		Add("m_msgoff", "{6F224A66A46E456B}UI/Textures/DOOM/freedoom/graphics/m_msgoff.edds");
		Add("m_msgon", "{97285214EA26760F}UI/Textures/DOOM/freedoom/graphics/m_msgon.edds");
		Add("m_multi", "{9AEC8FA5EB0A6E03}UI/Textures/DOOM/freedoom/graphics/m_multi.edds");
		Add("m_musvol", "{E4873263955E607D}UI/Textures/DOOM/freedoom/graphics/m_musvol.edds");
		Add("m_newg", "{F404C7703DB06DE6}UI/Textures/DOOM/freedoom/graphics/m_newg.edds");
		Add("m_ngame", "{05ECB54734AC2E1D}UI/Textures/DOOM/freedoom/graphics/m_ngame.edds");
		Add("m_nmare", "{A6059E9C916E36FB}UI/Textures/DOOM/freedoom/graphics/m_nmare.edds");
		Add("m_option", "{B0BCDB8AD70CB5D1}UI/Textures/DOOM/freedoom/graphics/m_option.edds");
		Add("m_optttl", "{4D23D153707E18A2}UI/Textures/DOOM/freedoom/graphics/m_optttl.edds");
		Add("m_pause", "{89F5CF1E6B08D4C5}UI/Textures/DOOM/freedoom/graphics/m_pause.edds");
		Add("m_player", "{AD29074CF3223835}UI/Textures/DOOM/freedoom/graphics/m_player.edds");
		Add("m_quitg", "{21A56A9C8BCD7177}UI/Textures/DOOM/freedoom/graphics/m_quitg.edds");
		Add("m_rdthis", "{F4CEACD17661DE13}UI/Textures/DOOM/freedoom/graphics/m_rdthis.edds");
		Add("m_rough", "{B670F8F73BFAC435}UI/Textures/DOOM/freedoom/graphics/m_rough.edds");
		Add("m_saveg", "{63E4C1801B6461CE}UI/Textures/DOOM/freedoom/graphics/m_saveg.edds");
		Add("m_scrnsz", "{2A2B7DD6D3C2875F}UI/Textures/DOOM/freedoom/graphics/m_scrnsz.edds");
		Add("m_serial", "{693DA5CDD2E57C5A}UI/Textures/DOOM/freedoom/graphics/m_serial.edds");
		Add("m_setup", "{1A2DF551DCA6CE59}UI/Textures/DOOM/freedoom/graphics/m_setup.edds");
		Add("m_sfxvol", "{3E1E562E0AB859F1}UI/Textures/DOOM/freedoom/graphics/m_sfxvol.edds");
		Add("m_sgttl", "{B39A57D59DA69F02}UI/Textures/DOOM/freedoom/graphics/m_sgttl.edds");
		Add("m_skill", "{D63972BAC94818E5}UI/Textures/DOOM/freedoom/graphics/m_skill.edds");
		Add("m_skull1", "{EE0E29356CB26B53}UI/Textures/DOOM/freedoom/graphics/m_skull1.edds");
		Add("m_skull2", "{B0E60076D33FE55C}UI/Textures/DOOM/freedoom/graphics/m_skull2.edds");
		Add("m_sound", "{445A4DB79B067C43}UI/Textures/DOOM/freedoom/graphics/m_sound.edds");
		Add("m_stat", "{60668C0A0BD8019D}UI/Textures/DOOM/freedoom/graphics/m_stat.edds");
		Add("m_status", "{7608F8BEB4BF011F}UI/Textures/DOOM/freedoom/graphics/m_status.edds");
		Add("m_svol", "{29A0F89455A6BF44}UI/Textures/DOOM/freedoom/graphics/m_svol.edds");
		Add("m_tcpip", "{0F3C8566DDAEFE21}UI/Textures/DOOM/freedoom/graphics/m_tcpip.edds");
		Add("m_therml", "{19A7698A763BD939}UI/Textures/DOOM/freedoom/graphics/m_therml.edds");
		Add("m_thermm", "{EDAF2E127BE6B14D}UI/Textures/DOOM/freedoom/graphics/m_thermm.edds");
		Add("m_thermo", "{474F40C9C9B65736}UI/Textures/DOOM/freedoom/graphics/m_thermo.edds");
		Add("m_thermr", "{D6D7B2C7A698D879}UI/Textures/DOOM/freedoom/graphics/m_thermr.edds");
		Add("m_ultra", "{CBD8EC0FA0DFC033}UI/Textures/DOOM/freedoom/graphics/m_ultra.edds");
		Add("m_versen", "{24712FFF649AFC49}UI/Textures/DOOM/freedoom/graphics/m_versen.edds");
		Add("m_video", "{57A1F8DB600A7214}UI/Textures/DOOM/freedoom/graphics/m_video.edds");
		Add("m_wad", "{96D4C014A6658F1E}UI/Textures/DOOM/freedoom/graphics/m_wad.edds");
		Add("m_wadopt", "{86C3C6AE16814DBE}UI/Textures/DOOM/freedoom/graphics/m_wadopt.edds");
		Add("m_weap", "{26CDC111553196D1}UI/Textures/DOOM/freedoom/graphics/m_weap.edds");
		Add("starms", "{098BF32FCFCF28BC}UI/Textures/DOOM/freedoom/graphics/starms.edds");
		Add("stbar", "{E87CD7F146BCD02C}UI/Textures/DOOM/freedoom/graphics/stbar.edds");
		Add("stcdrom", "{243D08DB58D7D497}UI/Textures/DOOM/freedoom/graphics/stcdrom.edds");
		Add("stcfn033", "{8F6A6A2080DD1422}UI/Textures/DOOM/freedoom/graphics/stcfn033.edds");
		Add("stcfn034", "{C6B27F3FF21B6048}UI/Textures/DOOM/freedoom/graphics/stcfn034.edds");
		Add("stcfn035", "{32BA38A7FFC6083C}UI/Textures/DOOM/freedoom/graphics/stcfn035.edds");
		Add("stcfn036", "{6C5211E4404B8633}UI/Textures/DOOM/freedoom/graphics/stcfn036.edds");
		Add("stcfn037", "{985A567C4D96EE47}UI/Textures/DOOM/freedoom/graphics/stcfn037.edds");
		Add("stcfn038", "{FFE23BDAA5C76EE7}UI/Textures/DOOM/freedoom/graphics/stcfn038.edds");
		Add("stcfn039", "{0BEA7C42A81A0693}UI/Textures/DOOM/freedoom/graphics/stcfn039.edds");
		Add("stcfn040", "{03047365A6273E2F}UI/Textures/DOOM/freedoom/graphics/stcfn040.edds");
		Add("stcfn041", "{F70C34FDABFA565B}UI/Textures/DOOM/freedoom/graphics/stcfn041.edds");
		Add("stcfn042", "{A9E41DBE1477D854}UI/Textures/DOOM/freedoom/graphics/stcfn042.edds");
		Add("stcfn043", "{5DEC5A2619AAB020}UI/Textures/DOOM/freedoom/graphics/stcfn043.edds");
		Add("stcfn044", "{14344F396B6CC44A}UI/Textures/DOOM/freedoom/graphics/stcfn044.edds");
		Add("stcfn045", "{E03C08A166B1AC3E}UI/Textures/DOOM/freedoom/graphics/stcfn045.edds");
		Add("stcfn046", "{BED421E2D93C2231}UI/Textures/DOOM/freedoom/graphics/stcfn046.edds");
		Add("stcfn047", "{4ADC667AD4E14A45}UI/Textures/DOOM/freedoom/graphics/stcfn047.edds");
		Add("stcfn048", "{2D640BDC3CB0CAE5}UI/Textures/DOOM/freedoom/graphics/stcfn048.edds");
		Add("stcfn049", "{D96C4C44316DA291}UI/Textures/DOOM/freedoom/graphics/stcfn049.edds");
		Add("stcfn050", "{C4C8E3F853717D23}UI/Textures/DOOM/freedoom/graphics/stcfn050.edds");
		Add("stcfn051", "{30C0A4605EAC1557}UI/Textures/DOOM/freedoom/graphics/stcfn051.edds");
		Add("stcfn052", "{6E288D23E1219B58}UI/Textures/DOOM/freedoom/graphics/stcfn052.edds");
		Add("stcfn053", "{9A20CABBECFCF32C}UI/Textures/DOOM/freedoom/graphics/stcfn053.edds");
		Add("stcfn054", "{D3F8DFA49E3A8746}UI/Textures/DOOM/freedoom/graphics/stcfn054.edds");
		Add("stcfn055", "{27F0983C93E7EF32}UI/Textures/DOOM/freedoom/graphics/stcfn055.edds");
		Add("stcfn056", "{7918B17F2C6A613D}UI/Textures/DOOM/freedoom/graphics/stcfn056.edds");
		Add("stcfn057", "{8D10F6E721B70949}UI/Textures/DOOM/freedoom/graphics/stcfn057.edds");
		Add("stcfn058", "{EAA89B41C9E689E9}UI/Textures/DOOM/freedoom/graphics/stcfn058.edds");
		Add("stcfn059", "{1EA0DCD9C43BE19D}UI/Textures/DOOM/freedoom/graphics/stcfn059.edds");
		Add("stcfn060", "{CE6DB3B5E5618EA4}UI/Textures/DOOM/freedoom/graphics/stcfn060.edds");
		Add("stcfn061", "{3A65F42DE8BCE6D0}UI/Textures/DOOM/freedoom/graphics/stcfn061.edds");
		Add("stcfn062", "{648DDD6E573168DF}UI/Textures/DOOM/freedoom/graphics/stcfn062.edds");
		Add("stcfn063", "{90859AF65AEC00AB}UI/Textures/DOOM/freedoom/graphics/stcfn063.edds");
		Add("stcfn064", "{D95D8FE9282A74C1}UI/Textures/DOOM/freedoom/graphics/stcfn064.edds");
		Add("stcfn065", "{2D55C87125F71CB5}UI/Textures/DOOM/freedoom/graphics/stcfn065.edds");
		Add("stcfn066", "{73BDE1329A7A92BA}UI/Textures/DOOM/freedoom/graphics/stcfn066.edds");
		Add("stcfn067", "{87B5A6AA97A7FACE}UI/Textures/DOOM/freedoom/graphics/stcfn067.edds");
		Add("stcfn068", "{E00DCB0C7FF67A6E}UI/Textures/DOOM/freedoom/graphics/stcfn068.edds");
		Add("stcfn069", "{14058C94722B121A}UI/Textures/DOOM/freedoom/graphics/stcfn069.edds");
		Add("stcfn070", "{09A123281037CDA8}UI/Textures/DOOM/freedoom/graphics/stcfn070.edds");
		Add("stcfn071", "{FDA964B01DEAA5DC}UI/Textures/DOOM/freedoom/graphics/stcfn071.edds");
		Add("stcfn072", "{A3414DF3A2672BD3}UI/Textures/DOOM/freedoom/graphics/stcfn072.edds");
		Add("stcfn073", "{57490A6BAFBA43A7}UI/Textures/DOOM/freedoom/graphics/stcfn073.edds");
		Add("stcfn074", "{1E911F74DD7C37CD}UI/Textures/DOOM/freedoom/graphics/stcfn074.edds");
		Add("stcfn075", "{EA9958ECD0A15FB9}UI/Textures/DOOM/freedoom/graphics/stcfn075.edds");
		Add("stcfn076", "{B47171AF6F2CD1B6}UI/Textures/DOOM/freedoom/graphics/stcfn076.edds");
		Add("stcfn077", "{4079363762F1B9C2}UI/Textures/DOOM/freedoom/graphics/stcfn077.edds");
		Add("stcfn078", "{27C15B918AA03962}UI/Textures/DOOM/freedoom/graphics/stcfn078.edds");
		Add("stcfn079", "{D3C91C09877D5116}UI/Textures/DOOM/freedoom/graphics/stcfn079.edds");
		Add("stcfn080", "{299132537E64F033}UI/Textures/DOOM/freedoom/graphics/stcfn080.edds");
		Add("stcfn081", "{DD9975CB73B99847}UI/Textures/DOOM/freedoom/graphics/stcfn081.edds");
		Add("stcfn082", "{83715C88CC341648}UI/Textures/DOOM/freedoom/graphics/stcfn082.edds");
		Add("stcfn083", "{77791B10C1E97E3C}UI/Textures/DOOM/freedoom/graphics/stcfn083.edds");
		Add("stcfn084", "{3EA10E0FB32F0A56}UI/Textures/DOOM/freedoom/graphics/stcfn084.edds");
		Add("stcfn085", "{CAA94997BEF26222}UI/Textures/DOOM/freedoom/graphics/stcfn085.edds");
		Add("stcfn086", "{944160D4017FEC2D}UI/Textures/DOOM/freedoom/graphics/stcfn086.edds");
		Add("stcfn087", "{6049274C0CA28459}UI/Textures/DOOM/freedoom/graphics/stcfn087.edds");
		Add("stcfn088", "{07F14AEAE4F304F9}UI/Textures/DOOM/freedoom/graphics/stcfn088.edds");
		Add("stcfn089", "{F3F90D72E92E6C8D}UI/Textures/DOOM/freedoom/graphics/stcfn089.edds");
		Add("stcfn090", "{EE5DA2CE8B32B33F}UI/Textures/DOOM/freedoom/graphics/stcfn090.edds");
		Add("stcfn091", "{1A55E55686EFDB4B}UI/Textures/DOOM/freedoom/graphics/stcfn091.edds");
		Add("stcfn092", "{44BDCC1539625544}UI/Textures/DOOM/freedoom/graphics/stcfn092.edds");
		Add("stcfn093", "{B0B58B8D34BF3D30}UI/Textures/DOOM/freedoom/graphics/stcfn093.edds");
		Add("stcfn094", "{F96D9E924679495A}UI/Textures/DOOM/freedoom/graphics/stcfn094.edds");
		Add("stcfn095", "{0D65D90A4BA4212E}UI/Textures/DOOM/freedoom/graphics/stcfn095.edds");
		Add("stcfn096", "{538DF049F429AF21}UI/Textures/DOOM/freedoom/graphics/stcfn096.edds");
		Add("stcfn121", "{8C0BAA3FF2BA5FDD}UI/Textures/DOOM/freedoom/graphics/stcfn121.edds");
		Add("stcfn123", "{26EBC4E440EAB9A6}UI/Textures/DOOM/freedoom/graphics/stcfn123.edds");
		Add("stcfn124", "{6F33D1FB322CCDCC}UI/Textures/DOOM/freedoom/graphics/stcfn124.edds");
		Add("stcfn125", "{9B3B96633FF1A5B8}UI/Textures/DOOM/freedoom/graphics/stcfn125.edds");
		Add("stdisk", "{06C746D4FFD32BAE}UI/Textures/DOOM/freedoom/graphics/stdisk.edds");
		Add("stfb0", "{3B8F3729299B0A88}UI/Textures/DOOM/freedoom/graphics/stfb0.edds");
		Add("stfb1", "{CF8770B1244662FC}UI/Textures/DOOM/freedoom/graphics/stfb1.edds");
		Add("stfb2", "{916F59F29BCBECF3}UI/Textures/DOOM/freedoom/graphics/stfb2.edds");
		Add("stfb3", "{65671E6A96168487}UI/Textures/DOOM/freedoom/graphics/stfb3.edds");
		Add("stfdead0", "{E5A59585B2B4130A}UI/Textures/DOOM/freedoom/graphics/stfdead0.edds");
		Add("stfevl0", "{0853D47FDBF91B78}UI/Textures/DOOM/freedoom/graphics/stfevl0.edds");
		Add("stfevl1", "{FC5B93E7D624730C}UI/Textures/DOOM/freedoom/graphics/stfevl1.edds");
		Add("stfevl2", "{A2B3BAA469A9FD03}UI/Textures/DOOM/freedoom/graphics/stfevl2.edds");
		Add("stfevl3", "{56BBFD3C64749577}UI/Textures/DOOM/freedoom/graphics/stfevl3.edds");
		Add("stfevl4", "{1F63E82316B2E11D}UI/Textures/DOOM/freedoom/graphics/stfevl4.edds");
		Add("stfgod0", "{023ADC2095A0DF89}UI/Textures/DOOM/freedoom/graphics/stfgod0.edds");
		Add("stfkill0", "{0E5B17A36DF545FD}UI/Textures/DOOM/freedoom/graphics/stfkill0.edds");
		Add("stfkill1", "{FA53503B60282D89}UI/Textures/DOOM/freedoom/graphics/stfkill1.edds");
		Add("stfkill2", "{A4BB7978DFA5A386}UI/Textures/DOOM/freedoom/graphics/stfkill2.edds");
		Add("stfkill3", "{50B33EE0D278CBF2}UI/Textures/DOOM/freedoom/graphics/stfkill3.edds");
		Add("stfkill4", "{196B2BFFA0BEBF98}UI/Textures/DOOM/freedoom/graphics/stfkill4.edds");
		Add("stfouch0", "{7226F30C5DE8FC2B}UI/Textures/DOOM/freedoom/graphics/stfouch0.edds");
		Add("stfouch1", "{862EB4945035945F}UI/Textures/DOOM/freedoom/graphics/stfouch1.edds");
		Add("stfouch2", "{D8C69DD7EFB81A50}UI/Textures/DOOM/freedoom/graphics/stfouch2.edds");
		Add("stfouch3", "{2CCEDA4FE2657224}UI/Textures/DOOM/freedoom/graphics/stfouch3.edds");
		Add("stfouch4", "{6516CF5090A3064E}UI/Textures/DOOM/freedoom/graphics/stfouch4.edds");
		Add("stfst00", "{0CFA16588BEFFF72}UI/Textures/DOOM/freedoom/graphics/stfst00.edds");
		Add("stfst01", "{F8F251C086329706}UI/Textures/DOOM/freedoom/graphics/stfst01.edds");
		Add("stfst02", "{A61A788339BF1909}UI/Textures/DOOM/freedoom/graphics/stfst02.edds");
		Add("stfst10", "{CB3686C57EB9BC7E}UI/Textures/DOOM/freedoom/graphics/stfst10.edds");
		Add("stfst11", "{3F3EC15D7364D40A}UI/Textures/DOOM/freedoom/graphics/stfst11.edds");
		Add("stfst12", "{61D6E81ECCE95A05}UI/Textures/DOOM/freedoom/graphics/stfst12.edds");
		Add("stfst20", "{C193D688C8A94FF9}UI/Textures/DOOM/freedoom/graphics/stfst20.edds");
		Add("stfst21", "{359B9110C574278D}UI/Textures/DOOM/freedoom/graphics/stfst21.edds");
		Add("stfst22", "{6B73B8537AF9A982}UI/Textures/DOOM/freedoom/graphics/stfst22.edds");
		Add("stfst30", "{065F46153DFF0CF5}UI/Textures/DOOM/freedoom/graphics/stfst30.edds");
		Add("stfst31", "{F257018D30226481}UI/Textures/DOOM/freedoom/graphics/stfst31.edds");
		Add("stfst32", "{ACBF28CE8FAFEA8E}UI/Textures/DOOM/freedoom/graphics/stfst32.edds");
		Add("stfst40", "{D4D97613A488A8F7}UI/Textures/DOOM/freedoom/graphics/stfst40.edds");
		Add("stfst41", "{20D1318BA955C083}UI/Textures/DOOM/freedoom/graphics/stfst41.edds");
		Add("stfst42", "{7E3918C816D84E8C}UI/Textures/DOOM/freedoom/graphics/stfst42.edds");
		Add("stftl00", "{884ACDFB41EA5CFC}UI/Textures/DOOM/freedoom/graphics/stftl00.edds");
		Add("stftl10", "{4F865D66B4BC1FF0}UI/Textures/DOOM/freedoom/graphics/stftl10.edds");
		Add("stftl20", "{45230D2B02ACEC77}UI/Textures/DOOM/freedoom/graphics/stftl20.edds");
		Add("stftl30", "{82EF9DB6F7FAAF7B}UI/Textures/DOOM/freedoom/graphics/stftl30.edds");
		Add("stftl40", "{5069ADB06E8D0B79}UI/Textures/DOOM/freedoom/graphics/stftl40.edds");
		Add("stftr00", "{326D39320DFD4BD3}UI/Textures/DOOM/freedoom/graphics/stftr00.edds");
		Add("stftr10", "{F5A1A9AFF8AB08DF}UI/Textures/DOOM/freedoom/graphics/stftr10.edds");
		Add("stftr20", "{FF04F9E24EBBFB58}UI/Textures/DOOM/freedoom/graphics/stftr20.edds");
		Add("stftr30", "{38C8697FBBEDB854}UI/Textures/DOOM/freedoom/graphics/stftr30.edds");
		Add("stftr40", "{EA4E5979229A1C56}UI/Textures/DOOM/freedoom/graphics/stftr40.edds");
		Add("stgnum0", "{A2F81C3BE33FDDCA}UI/Textures/DOOM/freedoom/graphics/stgnum0.edds");
		Add("stgnum1", "{56F05BA3EEE2B5BE}UI/Textures/DOOM/freedoom/graphics/stgnum1.edds");
		Add("stgnum2", "{081872E0516F3BB1}UI/Textures/DOOM/freedoom/graphics/stgnum2.edds");
		Add("stgnum3", "{FC1035785CB253C5}UI/Textures/DOOM/freedoom/graphics/stgnum3.edds");
		Add("stgnum4", "{B5C820672E7427AF}UI/Textures/DOOM/freedoom/graphics/stgnum4.edds");
		Add("stgnum5", "{41C067FF23A94FDB}UI/Textures/DOOM/freedoom/graphics/stgnum5.edds");
		Add("stgnum6", "{1F284EBC9C24C1D4}UI/Textures/DOOM/freedoom/graphics/stgnum6.edds");
		Add("stgnum7", "{EB20092491F9A9A0}UI/Textures/DOOM/freedoom/graphics/stgnum7.edds");
		Add("stgnum8", "{8C98648279A82900}UI/Textures/DOOM/freedoom/graphics/stgnum8.edds");
		Add("stgnum9", "{7890231A74754174}UI/Textures/DOOM/freedoom/graphics/stgnum9.edds");
		Add("stkeys0", "{CCA4C9BD043DE05F}UI/Textures/DOOM/freedoom/graphics/stkeys0.edds");
		Add("stkeys1", "{38AC8E2509E0882B}UI/Textures/DOOM/freedoom/graphics/stkeys1.edds");
		Add("stkeys2", "{6644A766B66D0624}UI/Textures/DOOM/freedoom/graphics/stkeys2.edds");
		Add("stkeys3", "{924CE0FEBBB06E50}UI/Textures/DOOM/freedoom/graphics/stkeys3.edds");
		Add("stkeys4", "{DB94F5E1C9761A3A}UI/Textures/DOOM/freedoom/graphics/stkeys4.edds");
		Add("stkeys5", "{2F9CB279C4AB724E}UI/Textures/DOOM/freedoom/graphics/stkeys5.edds");
		Add("stkeys6", "{71749B3A7B26FC41}UI/Textures/DOOM/freedoom/graphics/stkeys6.edds");
		Add("stkeys7", "{857CDCA276FB9435}UI/Textures/DOOM/freedoom/graphics/stkeys7.edds");
		Add("stkeys8", "{E2C4B1049EAA1495}UI/Textures/DOOM/freedoom/graphics/stkeys8.edds");
		Add("stpb0", "{34D0131534BD3252}UI/Textures/DOOM/freedoom/graphics/stpb0.edds");
		Add("stpb1", "{C0D8548D39605A26}UI/Textures/DOOM/freedoom/graphics/stpb1.edds");
		Add("stpb2", "{9E307DCE86EDD429}UI/Textures/DOOM/freedoom/graphics/stpb2.edds");
		Add("stpb3", "{6A383A568B30BC5D}UI/Textures/DOOM/freedoom/graphics/stpb3.edds");
		Add("sttminus", "{F854D914AEA5DDBA}UI/Textures/DOOM/freedoom/graphics/sttminus.edds");
		Add("sttnum0", "{1E48B1B2E8FCF599}UI/Textures/DOOM/freedoom/graphics/sttnum0.edds");
		Add("sttnum1", "{EA40F62AE5219DED}UI/Textures/DOOM/freedoom/graphics/sttnum1.edds");
		Add("sttnum2", "{B4A8DF695AAC13E2}UI/Textures/DOOM/freedoom/graphics/sttnum2.edds");
		Add("sttnum3", "{40A098F157717B96}UI/Textures/DOOM/freedoom/graphics/sttnum3.edds");
		Add("sttnum4", "{09788DEE25B70FFC}UI/Textures/DOOM/freedoom/graphics/sttnum4.edds");
		Add("sttnum5", "{FD70CA76286A6788}UI/Textures/DOOM/freedoom/graphics/sttnum5.edds");
		Add("sttnum6", "{A398E33597E7E987}UI/Textures/DOOM/freedoom/graphics/sttnum6.edds");
		Add("sttnum7", "{5790A4AD9A3A81F3}UI/Textures/DOOM/freedoom/graphics/sttnum7.edds");
		Add("sttnum8", "{3028C90B726B0153}UI/Textures/DOOM/freedoom/graphics/sttnum8.edds");
		Add("sttnum9", "{C4208E937FB66927}UI/Textures/DOOM/freedoom/graphics/sttnum9.edds");
		Add("sttprcnt", "{F36E27952993037C}UI/Textures/DOOM/freedoom/graphics/sttprcnt.edds");
		Add("stysnum0", "{3EDF79B542B130C8}UI/Textures/DOOM/freedoom/graphics/stysnum0.edds");
		Add("stysnum1", "{CAD73E2D4F6C58BC}UI/Textures/DOOM/freedoom/graphics/stysnum1.edds");
		Add("stysnum2", "{943F176EF0E1D6B3}UI/Textures/DOOM/freedoom/graphics/stysnum2.edds");
		Add("stysnum3", "{603750F6FD3CBEC7}UI/Textures/DOOM/freedoom/graphics/stysnum3.edds");
		Add("stysnum4", "{29EF45E98FFACAAD}UI/Textures/DOOM/freedoom/graphics/stysnum4.edds");
		Add("stysnum5", "{DDE702718227A2D9}UI/Textures/DOOM/freedoom/graphics/stysnum5.edds");
		Add("stysnum6", "{830F2B323DAA2CD6}UI/Textures/DOOM/freedoom/graphics/stysnum6.edds");
		Add("stysnum7", "{77076CAA307744A2}UI/Textures/DOOM/freedoom/graphics/stysnum7.edds");
		Add("stysnum8", "{10BF010CD826C402}UI/Textures/DOOM/freedoom/graphics/stysnum8.edds");
		Add("stysnum9", "{E4B74694D5FBAC76}UI/Textures/DOOM/freedoom/graphics/stysnum9.edds");
		Add("titlepic", "{D971CC08F3FB4068}UI/Textures/DOOM/freedoom/graphics/titlepic.edds");
		Add("wibp1", "{0376C64CDA18DF5E}UI/Textures/DOOM/freedoom/graphics/wibp1.edds");
		Add("wibp2", "{5D9EEF0F65955151}UI/Textures/DOOM/freedoom/graphics/wibp2.edds");
		Add("wibp3", "{A996A89768483925}UI/Textures/DOOM/freedoom/graphics/wibp3.edds");
		Add("wibp4", "{E04EBD881A8E4D4F}UI/Textures/DOOM/freedoom/graphics/wibp4.edds");
		Add("wicolon", "{5A8756B5F98421AD}UI/Textures/DOOM/freedoom/graphics/wicolon.edds");
		Add("wienter", "{19A413F6F2C75730}UI/Textures/DOOM/freedoom/graphics/wienter.edds");
		Add("wif", "{0BA744CB0F535672}UI/Textures/DOOM/freedoom/graphics/wif.edds");
		Add("wifrgs", "{CACDDA9DFC35789E}UI/Textures/DOOM/freedoom/graphics/wifrgs.edds");
		Add("wikilrs", "{E3C618C6D91DECED}UI/Textures/DOOM/freedoom/graphics/wikilrs.edds");
		Add("wiminus", "{6C3A163946909171}UI/Textures/DOOM/freedoom/graphics/wiminus.edds");
		Add("wimstar", "{DD77DB722AEEBB01}UI/Textures/DOOM/freedoom/graphics/wimstar.edds");
		Add("wimstt", "{61D158F12D41CE30}UI/Textures/DOOM/freedoom/graphics/wimstt.edds");
		Add("winum0", "{453590E99988F6F3}UI/Textures/DOOM/freedoom/graphics/winum0.edds");
		Add("winum1", "{B13DD77194559E87}UI/Textures/DOOM/freedoom/graphics/winum1.edds");
		Add("winum2", "{EFD5FE322BD81088}UI/Textures/DOOM/freedoom/graphics/winum2.edds");
		Add("winum3", "{1BDDB9AA260578FC}UI/Textures/DOOM/freedoom/graphics/winum3.edds");
		Add("winum4", "{5205ACB554C30C96}UI/Textures/DOOM/freedoom/graphics/winum4.edds");
		Add("winum5", "{A60DEB2D591E64E2}UI/Textures/DOOM/freedoom/graphics/winum5.edds");
		Add("winum6", "{F8E5C26EE693EAED}UI/Textures/DOOM/freedoom/graphics/winum6.edds");
		Add("winum7", "{0CED85F6EB4E8299}UI/Textures/DOOM/freedoom/graphics/winum7.edds");
		Add("winum8", "{6B55E850031F0239}UI/Textures/DOOM/freedoom/graphics/winum8.edds");
		Add("winum9", "{9F5DAFC80EC26A4D}UI/Textures/DOOM/freedoom/graphics/winum9.edds");
		Add("wiostf", "{9C1A40D67C9B34B3}UI/Textures/DOOM/freedoom/graphics/wiostf.edds");
		Add("wiosti", "{FBA22D7094CAB413}UI/Textures/DOOM/freedoom/graphics/wiosti.edds");
		Add("wiostk", "{514243AB269A5268}UI/Textures/DOOM/freedoom/graphics/wiostk.edds");
		Add("wiosts", "{23E2CA6189224F36}UI/Textures/DOOM/freedoom/graphics/wiosts.edds");
		Add("wip1", "{76ACA228A21F590B}UI/Textures/DOOM/freedoom/graphics/wip1.edds");
		Add("wip2", "{28448B6B1D92D704}UI/Textures/DOOM/freedoom/graphics/wip2.edds");
		Add("wip3", "{DC4CCCF3104FBF70}UI/Textures/DOOM/freedoom/graphics/wip3.edds");
		Add("wip4", "{9594D9EC6289CB1A}UI/Textures/DOOM/freedoom/graphics/wip4.edds");
		Add("wipar", "{412726F0A121E07E}UI/Textures/DOOM/freedoom/graphics/wipar.edds");
		Add("wipcnt", "{B343B4D47CA9E544}UI/Textures/DOOM/freedoom/graphics/wipcnt.edds");
		Add("wiscrt2", "{96F49E878CFE6891}UI/Textures/DOOM/freedoom/graphics/wiscrt2.edds");
		Add("wisucks", "{680E67034FF14811}UI/Textures/DOOM/freedoom/graphics/wisucks.edds");
		Add("witime", "{6F1BF12A64F28F1E}UI/Textures/DOOM/freedoom/graphics/witime.edds");
		Add("wivctms", "{9E260A7D1F734B50}UI/Textures/DOOM/freedoom/graphics/wivctms.edds");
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
