// DOOM_FreedoomFlatTextures.c
// Generated from UI/Textures/DOOM/freedoom/freedoom_flats_resources.csv.
// Maps Freedoom flats names to imported .edds resources.

class DOOM_FreedoomFlatTextures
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
		Add("aqf001", "{7BD23183A8ED0C7B}UI/Textures/DOOM/freedoom/flats/aqf001.edds");
		Add("aqf002", "{253A18C017608274}UI/Textures/DOOM/freedoom/flats/aqf002.edds");
		Add("aqf003", "{D1325F581ABDEA00}UI/Textures/DOOM/freedoom/flats/aqf003.edds");
		Add("aqf004", "{98EA4A47687B9E6A}UI/Textures/DOOM/freedoom/flats/aqf004.edds");
		Add("aqf005", "{6CE20DDF65A6F61E}UI/Textures/DOOM/freedoom/flats/aqf005.edds");
		Add("aqf006", "{320A249CDA2B7811}UI/Textures/DOOM/freedoom/flats/aqf006.edds");
		Add("aqf007", "{C6026304D7F61065}UI/Textures/DOOM/freedoom/flats/aqf007.edds");
		Add("aqf008", "{A1BA0EA23FA790C5}UI/Textures/DOOM/freedoom/flats/aqf008.edds");
		Add("aqf009", "{55B2493A327AF8B1}UI/Textures/DOOM/freedoom/flats/aqf009.edds");
		Add("aqf010", "{4816E68650662703}UI/Textures/DOOM/freedoom/flats/aqf010.edds");
		Add("aqf011", "{BC1EA11E5DBB4F77}UI/Textures/DOOM/freedoom/flats/aqf011.edds");
		Add("aqf012", "{E2F6885DE236C178}UI/Textures/DOOM/freedoom/flats/aqf012.edds");
		Add("aqf013", "{16FECFC5EFEBA90C}UI/Textures/DOOM/freedoom/flats/aqf013.edds");
		Add("aqf014", "{5F26DADA9D2DDD66}UI/Textures/DOOM/freedoom/flats/aqf014.edds");
		Add("aqf015", "{AB2E9D4290F0B512}UI/Textures/DOOM/freedoom/flats/aqf015.edds");
		Add("aqf016", "{F5C6B4012F7D3B1D}UI/Textures/DOOM/freedoom/flats/aqf016.edds");
		Add("aqf017", "{01CEF39922A05369}UI/Textures/DOOM/freedoom/flats/aqf017.edds");
		Add("aqf018", "{66769E3FCAF1D3C9}UI/Textures/DOOM/freedoom/flats/aqf018.edds");
		Add("aqf019", "{927ED9A7C72CBBBD}UI/Textures/DOOM/freedoom/flats/aqf019.edds");
		Add("aqf020", "{42B3B6CBE676D484}UI/Textures/DOOM/freedoom/flats/aqf020.edds");
		Add("aqf021", "{B6BBF153EBABBCF0}UI/Textures/DOOM/freedoom/flats/aqf021.edds");
		Add("aqf022", "{E853D810542632FF}UI/Textures/DOOM/freedoom/flats/aqf022.edds");
		Add("aqf023", "{1C5B9F8859FB5A8B}UI/Textures/DOOM/freedoom/flats/aqf023.edds");
		Add("aqf024", "{55838A972B3D2EE1}UI/Textures/DOOM/freedoom/flats/aqf024.edds");
		Add("aqf025", "{A18BCD0F26E04695}UI/Textures/DOOM/freedoom/flats/aqf025.edds");
		Add("aqf026", "{FF63E44C996DC89A}UI/Textures/DOOM/freedoom/flats/aqf026.edds");
		Add("aqf027", "{0B6BA3D494B0A0EE}UI/Textures/DOOM/freedoom/flats/aqf027.edds");
		Add("aqf028", "{6CD3CE727CE1204E}UI/Textures/DOOM/freedoom/flats/aqf028.edds");
		Add("aqf029", "{98DB89EA713C483A}UI/Textures/DOOM/freedoom/flats/aqf029.edds");
		Add("aqf030", "{857F265613209788}UI/Textures/DOOM/freedoom/flats/aqf030.edds");
		Add("aqf031", "{717761CE1EFDFFFC}UI/Textures/DOOM/freedoom/flats/aqf031.edds");
		Add("aqf032", "{2F9F488DA17071F3}UI/Textures/DOOM/freedoom/flats/aqf032.edds");
		Add("aqf033", "{DB970F15ACAD1987}UI/Textures/DOOM/freedoom/flats/aqf033.edds");
		Add("aqf034", "{924F1A0ADE6B6DED}UI/Textures/DOOM/freedoom/flats/aqf034.edds");
		Add("aqf035", "{66475D92D3B60599}UI/Textures/DOOM/freedoom/flats/aqf035.edds");
		Add("aqf036", "{38AF74D16C3B8B96}UI/Textures/DOOM/freedoom/flats/aqf036.edds");
		Add("aqf037", "{CCA7334961E6E3E2}UI/Textures/DOOM/freedoom/flats/aqf037.edds");
		Add("aqf038", "{AB1F5EEF89B76342}UI/Textures/DOOM/freedoom/flats/aqf038.edds");
		Add("aqf039", "{5F171977846A0B36}UI/Textures/DOOM/freedoom/flats/aqf039.edds");
		Add("aqf040", "{57F916508A57338A}UI/Textures/DOOM/freedoom/flats/aqf040.edds");
		Add("aqf041", "{A3F151C8878A5BFE}UI/Textures/DOOM/freedoom/flats/aqf041.edds");
		Add("aqf042", "{FD19788B3807D5F1}UI/Textures/DOOM/freedoom/flats/aqf042.edds");
		Add("aqf043", "{09113F1335DABD85}UI/Textures/DOOM/freedoom/flats/aqf043.edds");
		Add("aqf044", "{40C92A0C471CC9EF}UI/Textures/DOOM/freedoom/flats/aqf044.edds");
		Add("aqf045", "{B4C16D944AC1A19B}UI/Textures/DOOM/freedoom/flats/aqf045.edds");
		Add("aqf046", "{EA2944D7F54C2F94}UI/Textures/DOOM/freedoom/flats/aqf046.edds");
		Add("aqf047", "{1E21034FF89147E0}UI/Textures/DOOM/freedoom/flats/aqf047.edds");
		Add("aqf048", "{79996EE910C0C740}UI/Textures/DOOM/freedoom/flats/aqf048.edds");
		Add("aqf049", "{8D9129711D1DAF34}UI/Textures/DOOM/freedoom/flats/aqf049.edds");
		Add("aqf050", "{903586CD7F017086}UI/Textures/DOOM/freedoom/flats/aqf050.edds");
		Add("aqf051", "{643DC15572DC18F2}UI/Textures/DOOM/freedoom/flats/aqf051.edds");
		Add("aqf052", "{3AD5E816CD5196FD}UI/Textures/DOOM/freedoom/flats/aqf052.edds");
		Add("aqf053", "{CEDDAF8EC08CFE89}UI/Textures/DOOM/freedoom/flats/aqf053.edds");
		Add("aqf054", "{8705BA91B24A8AE3}UI/Textures/DOOM/freedoom/flats/aqf054.edds");
		Add("aqf055", "{730DFD09BF97E297}UI/Textures/DOOM/freedoom/flats/aqf055.edds");
		Add("aqf056", "{2DE5D44A001A6C98}UI/Textures/DOOM/freedoom/flats/aqf056.edds");
		Add("aqf057", "{D9ED93D20DC704EC}UI/Textures/DOOM/freedoom/flats/aqf057.edds");
		Add("aqf058", "{BE55FE74E596844C}UI/Textures/DOOM/freedoom/flats/aqf058.edds");
		Add("aqf059", "{4A5DB9ECE84BEC38}UI/Textures/DOOM/freedoom/flats/aqf059.edds");
		Add("aqf060", "{9A90D680C9118301}UI/Textures/DOOM/freedoom/flats/aqf060.edds");
		Add("aqf061", "{6E989118C4CCEB75}UI/Textures/DOOM/freedoom/flats/aqf061.edds");
		Add("aqf062", "{3070B85B7B41657A}UI/Textures/DOOM/freedoom/flats/aqf062.edds");
		Add("aqf063", "{C478FFC3769C0D0E}UI/Textures/DOOM/freedoom/flats/aqf063.edds");
		Add("aqf064", "{8DA0EADC045A7964}UI/Textures/DOOM/freedoom/flats/aqf064.edds");
		Add("aqf065", "{79A8AD4409871110}UI/Textures/DOOM/freedoom/flats/aqf065.edds");
		Add("aqf066", "{27408407B60A9F1F}UI/Textures/DOOM/freedoom/flats/aqf066.edds");
		Add("aqf067", "{D348C39FBBD7F76B}UI/Textures/DOOM/freedoom/flats/aqf067.edds");
		Add("aqf068", "{B4F0AE39538677CB}UI/Textures/DOOM/freedoom/flats/aqf068.edds");
		Add("aqf069", "{40F8E9A15E5B1FBF}UI/Textures/DOOM/freedoom/flats/aqf069.edds");
		Add("aqf070", "{5D5C461D3C47C00D}UI/Textures/DOOM/freedoom/flats/aqf070.edds");
		Add("aqf071", "{A9540185319AA879}UI/Textures/DOOM/freedoom/flats/aqf071.edds");
		Add("aqf072", "{F7BC28C68E172676}UI/Textures/DOOM/freedoom/flats/aqf072.edds");
		Add("aqf073", "{03B46F5E83CA4E02}UI/Textures/DOOM/freedoom/flats/aqf073.edds");
		Add("aqf074", "{4A6C7A41F10C3A68}UI/Textures/DOOM/freedoom/flats/aqf074.edds");
		Add("aqf075", "{BE643DD9FCD1521C}UI/Textures/DOOM/freedoom/flats/aqf075.edds");
		Add("aqf076", "{E08C149A435CDC13}UI/Textures/DOOM/freedoom/flats/aqf076.edds");
		Add("blood1", "{755503DC95A42663}UI/Textures/DOOM/freedoom/flats/blood1.edds");
		Add("blood2", "{2BBD2A9F2A29A86C}UI/Textures/DOOM/freedoom/flats/blood2.edds");
		Add("blood3", "{DFB56D0727F4C018}UI/Textures/DOOM/freedoom/flats/blood3.edds");
		Add("ceil1_1", "{690640A36644BD67}UI/Textures/DOOM/freedoom/flats/ceil1_1.edds");
		Add("ceil1_2", "{37EE69E0D9C93368}UI/Textures/DOOM/freedoom/flats/ceil1_2.edds");
		Add("ceil1_3", "{C3E62E78D4145B1C}UI/Textures/DOOM/freedoom/flats/ceil1_3.edds");
		Add("ceil3_1", "{B59C3C110C876077}UI/Textures/DOOM/freedoom/flats/ceil3_1.edds");
		Add("ceil3_2", "{EB741552B30AEE78}UI/Textures/DOOM/freedoom/flats/ceil3_2.edds");
		Add("ceil3_3", "{1F7C52CABED7860C}UI/Textures/DOOM/freedoom/flats/ceil3_3.edds");
		Add("ceil3_4", "{56A447D5CC11F266}UI/Textures/DOOM/freedoom/flats/ceil3_4.edds");
		Add("ceil3_5", "{A2AC004DC1CC9A12}UI/Textures/DOOM/freedoom/flats/ceil3_5.edds");
		Add("ceil3_6", "{FC44290E7E41141D}UI/Textures/DOOM/freedoom/flats/ceil3_6.edds");
		Add("ceil4_1", "{FC8F66752F48DF5C}UI/Textures/DOOM/freedoom/flats/ceil4_1.edds");
		Add("ceil4_2", "{A2674F3690C55153}UI/Textures/DOOM/freedoom/flats/ceil4_2.edds");
		Add("ceil4_3", "{566F08AE9D183927}UI/Textures/DOOM/freedoom/flats/ceil4_3.edds");
		Add("ceil5_1", "{92C2582C1A2931D4}UI/Textures/DOOM/freedoom/flats/ceil5_1.edds");
		Add("ceil5_2", "{CC2A716FA5A4BFDB}UI/Textures/DOOM/freedoom/flats/ceil5_2.edds");
		Add("ceil5_3", "{382236F7A879D7AF}UI/Textures/DOOM/freedoom/flats/ceil5_3.edds");
		Add("comp01", "{5B8D06D8BA58732C}UI/Textures/DOOM/freedoom/flats/comp01.edds");
		Add("cons1_1", "{8305FA73B64E1A95}UI/Textures/DOOM/freedoom/flats/cons1_1.edds");
		Add("cons1_5", "{9435C62F7B05E0F0}UI/Textures/DOOM/freedoom/flats/cons1_5.edds");
		Add("cons1_7", "{3ED5A8F4C955068B}UI/Textures/DOOM/freedoom/flats/cons1_7.edds");
		Add("cons1_9", "{AD6582CA2CD9EE5F}UI/Textures/DOOM/freedoom/flats/cons1_9.edds");
		Add("cratop1", "{9CA124D8FFA8B267}UI/Textures/DOOM/freedoom/flats/cratop1.edds");
		Add("cratop2", "{C2490D9B40253C68}UI/Textures/DOOM/freedoom/flats/cratop2.edds");
		Add("dem1_1", "{BF796BE876D1A991}UI/Textures/DOOM/freedoom/flats/dem1_1.edds");
		Add("dem1_2", "{E19142ABC95C279E}UI/Textures/DOOM/freedoom/flats/dem1_2.edds");
		Add("dem1_3", "{15990533C4814FEA}UI/Textures/DOOM/freedoom/flats/dem1_3.edds");
		Add("dem1_4", "{5C41102CB6473B80}UI/Textures/DOOM/freedoom/flats/dem1_4.edds");
		Add("dem1_5", "{A84957B4BB9A53F4}UI/Textures/DOOM/freedoom/flats/dem1_5.edds");
		Add("dem1_6", "{F6A17EF70417DDFB}UI/Textures/DOOM/freedoom/flats/dem1_6.edds");
		Add("dummy1", "{C0C94FA2B8CA59A2}UI/Textures/DOOM/freedoom/flats/dummy1.edds");
		Add("dummy2", "{9E2166E10747D7AD}UI/Textures/DOOM/freedoom/flats/dummy2.edds");
		Add("dummy3", "{6A2921790A9ABFD9}UI/Textures/DOOM/freedoom/flats/dummy3.edds");
		Add("f_sky1", "{B9E1C3E3E47EFBDF}UI/Textures/DOOM/freedoom/flats/f_sky1.edds");
		Add("fcgrate1", "{6310EB70D8EACE7B}UI/Textures/DOOM/freedoom/flats/fcgrate1.edds");
		Add("fcgrate2", "{3DF8C23367674074}UI/Textures/DOOM/freedoom/flats/fcgrate2.edds");
		Add("flat1", "{6103A6403037A4FC}UI/Textures/DOOM/freedoom/flats/flat1.edds");
		Add("flat10", "{956891B3644CC3B9}UI/Textures/DOOM/freedoom/flats/flat10.edds");
		Add("flat14", "{8258ADEFA90739DC}UI/Textures/DOOM/freedoom/flats/flat14.edds");
		Add("flat17", "{DCB084AC168AB7D3}UI/Textures/DOOM/freedoom/flats/flat17.edds");
		Add("flat18", "{BB08E90AFEDB3773}UI/Textures/DOOM/freedoom/flats/flat18.edds");
		Add("flat19", "{4F00AE92F3065F07}UI/Textures/DOOM/freedoom/flats/flat19.edds");
		Add("flat1_1", "{F3B6D4C93F6FA229}UI/Textures/DOOM/freedoom/flats/flat1_1.edds");
		Add("flat1_2", "{AD5EFD8A80E22C26}UI/Textures/DOOM/freedoom/flats/flat1_2.edds");
		Add("flat1_3", "{5956BA128D3F4452}UI/Textures/DOOM/freedoom/flats/flat1_3.edds");
		Add("flat2", "{3FEB8F038FBA2AF3}UI/Textures/DOOM/freedoom/flats/flat2.edds");
		Add("flat20", "{9FCDC1FED25C303E}UI/Textures/DOOM/freedoom/flats/flat20.edds");
		Add("flat22", "{352DAF25600CD645}UI/Textures/DOOM/freedoom/flats/flat22.edds");
		Add("flat23", "{C125E8BD6DD1BE31}UI/Textures/DOOM/freedoom/flats/flat23.edds");
		Add("flat3", "{CBE3C89B82674287}UI/Textures/DOOM/freedoom/flats/flat3.edds");
		Add("flat4", "{823BDD84F0A136ED}UI/Textures/DOOM/freedoom/flats/flat4.edds");
		Add("flat5", "{76339A1CFD7C5E99}UI/Textures/DOOM/freedoom/flats/flat5.edds");
		Add("flat5_1", "{0872CC4643022E9A}UI/Textures/DOOM/freedoom/flats/flat5_1.edds");
		Add("flat5_2", "{569AE505FC8FA095}UI/Textures/DOOM/freedoom/flats/flat5_2.edds");
		Add("flat5_3", "{A292A29DF152C8E1}UI/Textures/DOOM/freedoom/flats/flat5_3.edds");
		Add("flat5_4", "{EB4AB7828394BC8B}UI/Textures/DOOM/freedoom/flats/flat5_4.edds");
		Add("flat5_5", "{1F42F01A8E49D4FF}UI/Textures/DOOM/freedoom/flats/flat5_5.edds");
		Add("flat5_6", "{41AAD95931C45AF0}UI/Textures/DOOM/freedoom/flats/flat5_6.edds");
		Add("flat5_6b", "{8E3F202426048863}UI/Textures/DOOM/freedoom/flats/flat5_6b.edds");
		Add("flat5_6c", "{7A3767BC2BD9E017}UI/Textures/DOOM/freedoom/flats/flat5_6c.edds");
		Add("flat5_7", "{B5A29EC13C193284}UI/Textures/DOOM/freedoom/flats/flat5_7.edds");
		Add("flat5_8", "{D21AF367D448B224}UI/Textures/DOOM/freedoom/flats/flat5_8.edds");
		Add("flat8", "{BB6B9961A77D3842}UI/Textures/DOOM/freedoom/flats/flat8.edds");
		Add("flat9", "{4F63DEF9AAA05036}UI/Textures/DOOM/freedoom/flats/flat9.edds");
		Add("floor0_1", "{2BB05E8F532A33B2}UI/Textures/DOOM/freedoom/flats/floor0_1.edds");
		Add("floor0_2", "{755877CCECA7BDBD}UI/Textures/DOOM/freedoom/flats/floor0_2.edds");
		Add("floor0_3", "{81503054E17AD5C9}UI/Textures/DOOM/freedoom/flats/floor0_3.edds");
		Add("floor0_5", "{3C8062D39E61C9D7}UI/Textures/DOOM/freedoom/flats/floor0_5.edds");
		Add("floor0_6", "{62684B9021EC47D8}UI/Textures/DOOM/freedoom/flats/floor0_6.edds");
		Add("floor0_7", "{96600C082C312FAC}UI/Textures/DOOM/freedoom/flats/floor0_7.edds");
		Add("floor1_1", "{45FD60D6664BDD3A}UI/Textures/DOOM/freedoom/flats/floor1_1.edds");
		Add("floor1_6", "{0C2575C9148DA950}UI/Textures/DOOM/freedoom/flats/floor1_6.edds");
		Add("floor1_7", "{F82D32511950C124}UI/Textures/DOOM/freedoom/flats/floor1_7.edds");
		Add("floor3_3", "{338772BFBED8E651}UI/Textures/DOOM/freedoom/flats/floor3_3.edds");
		Add("floor4_1", "{D07446002F47BF01}UI/Textures/DOOM/freedoom/flats/floor4_1.edds");
		Add("floor4_5", "{C7447A5CE20C4564}UI/Textures/DOOM/freedoom/flats/floor4_5.edds");
		Add("floor4_6", "{99AC531F5D81CB6B}UI/Textures/DOOM/freedoom/flats/floor4_6.edds");
		Add("floor4_8", "{0A1C7921B80D23BF}UI/Textures/DOOM/freedoom/flats/floor4_8.edds");
		Add("floor5_1", "{BE3978591A265189}UI/Textures/DOOM/freedoom/flats/floor5_1.edds");
		Add("floor5_2", "{E0D1511AA5ABDF86}UI/Textures/DOOM/freedoom/flats/floor5_2.edds");
		Add("floor5_3", "{14D91682A876B7F2}UI/Textures/DOOM/freedoom/flats/floor5_3.edds");
		Add("floor5_4", "{5D01039DDAB0C398}UI/Textures/DOOM/freedoom/flats/floor5_4.edds");
		Add("floor6_1", "{0CEE3AB245846211}UI/Textures/DOOM/freedoom/flats/floor6_1.edds");
		Add("floor6_2", "{520613F1FA09EC1E}UI/Textures/DOOM/freedoom/flats/floor6_2.edds");
		Add("floor7_1", "{62A304EB70E58C99}UI/Textures/DOOM/freedoom/flats/floor7_1.edds");
		Add("floor7_2", "{3C4B2DA8CF680296}UI/Textures/DOOM/freedoom/flats/floor7_2.edds");
		Add("fwater1", "{04D826BDB4D9DC21}UI/Textures/DOOM/freedoom/flats/fwater1.edds");
		Add("fwater2", "{5A300FFE0B54522E}UI/Textures/DOOM/freedoom/flats/fwater2.edds");
		Add("fwater3", "{AE38486606893A5A}UI/Textures/DOOM/freedoom/flats/fwater3.edds");
		Add("fwater4", "{E7E05D79744F4E30}UI/Textures/DOOM/freedoom/flats/fwater4.edds");
		Add("gate1", "{7F5761B8299A4081}UI/Textures/DOOM/freedoom/flats/gate1.edds");
		Add("gate2", "{21BF48FB9617CE8E}UI/Textures/DOOM/freedoom/flats/gate2.edds");
		Add("gate3", "{D5B70F639BCAA6FA}UI/Textures/DOOM/freedoom/flats/gate3.edds");
		Add("gate4", "{9C6F1A7CE90CD290}UI/Textures/DOOM/freedoom/flats/gate4.edds");
		Add("grass1", "{288C6E4BD8E6561A}UI/Textures/DOOM/freedoom/flats/grass1.edds");
		Add("grass2", "{76644708676BD815}UI/Textures/DOOM/freedoom/flats/grass2.edds");
		Add("grnlite1", "{AC4B1A52F93055C5}UI/Textures/DOOM/freedoom/flats/grnlite1.edds");
		Add("grnrock", "{AA2E571E88914519}UI/Textures/DOOM/freedoom/flats/grnrock.edds");
		Add("lava1", "{453E1A3284CD9D59}UI/Textures/DOOM/freedoom/flats/lava1.edds");
		Add("lava2", "{1BD633713B401356}UI/Textures/DOOM/freedoom/flats/lava2.edds");
		Add("lava3", "{EFDE74E9369D7B22}UI/Textures/DOOM/freedoom/flats/lava3.edds");
		Add("lava4", "{A60661F6445B0F48}UI/Textures/DOOM/freedoom/flats/lava4.edds");
		Add("mflr8_1", "{668D21BCDB64EAC0}UI/Textures/DOOM/freedoom/flats/mflr8_1.edds");
		Add("mflr8_2", "{386508FF64E964CF}UI/Textures/DOOM/freedoom/flats/mflr8_2.edds");
		Add("mflr8_3", "{CC6D4F6769340CBB}UI/Textures/DOOM/freedoom/flats/mflr8_3.edds");
		Add("mflr8_4", "{85B55A781BF278D1}UI/Textures/DOOM/freedoom/flats/mflr8_4.edds");
		Add("nukage1", "{3C9E41FFE45A8861}UI/Textures/DOOM/freedoom/flats/nukage1.edds");
		Add("nukage2", "{627668BC5BD7066E}UI/Textures/DOOM/freedoom/flats/nukage2.edds");
		Add("nukage3", "{967E2F24560A6E1A}UI/Textures/DOOM/freedoom/flats/nukage3.edds");
		Add("rrock01", "{C27C589BDDB74EEF}UI/Textures/DOOM/freedoom/flats/rrock01.edds");
		Add("rrock02", "{9C9471D8623AC0E0}UI/Textures/DOOM/freedoom/flats/rrock02.edds");
		Add("rrock03", "{689C36406FE7A894}UI/Textures/DOOM/freedoom/flats/rrock03.edds");
		Add("rrock04", "{2144235F1D21DCFE}UI/Textures/DOOM/freedoom/flats/rrock04.edds");
		Add("rrock05", "{D54C64C710FCB48A}UI/Textures/DOOM/freedoom/flats/rrock05.edds");
		Add("rrock06", "{8BA44D84AF713A85}UI/Textures/DOOM/freedoom/flats/rrock06.edds");
		Add("rrock07", "{7FAC0A1CA2AC52F1}UI/Textures/DOOM/freedoom/flats/rrock07.edds");
		Add("rrock08", "{181467BA4AFDD251}UI/Textures/DOOM/freedoom/flats/rrock08.edds");
		Add("rrock09", "{EC1C20224720BA25}UI/Textures/DOOM/freedoom/flats/rrock09.edds");
		Add("rrock10", "{F1B88F9E253C6597}UI/Textures/DOOM/freedoom/flats/rrock10.edds");
		Add("rrock11", "{05B0C80628E10DE3}UI/Textures/DOOM/freedoom/flats/rrock11.edds");
		Add("rrock12", "{5B58E145976C83EC}UI/Textures/DOOM/freedoom/flats/rrock12.edds");
		Add("rrock13", "{AF50A6DD9AB1EB98}UI/Textures/DOOM/freedoom/flats/rrock13.edds");
		Add("rrock14", "{E688B3C2E8779FF2}UI/Textures/DOOM/freedoom/flats/rrock14.edds");
		Add("rrock15", "{1280F45AE5AAF786}UI/Textures/DOOM/freedoom/flats/rrock15.edds");
		Add("rrock16", "{4C68DD195A277989}UI/Textures/DOOM/freedoom/flats/rrock16.edds");
		Add("rrock17", "{B8609A8157FA11FD}UI/Textures/DOOM/freedoom/flats/rrock17.edds");
		Add("rrock18", "{DFD8F727BFAB915D}UI/Textures/DOOM/freedoom/flats/rrock18.edds");
		Add("rrock19", "{2BD0B0BFB276F929}UI/Textures/DOOM/freedoom/flats/rrock19.edds");
		Add("rrock20", "{FB1DDFD3932C9610}UI/Textures/DOOM/freedoom/flats/rrock20.edds");
		Add("sflr4_1", "{E5851C59ADE36AC3}UI/Textures/DOOM/freedoom/flats/sflr4_1.edds");
		Add("sflr4_4", "{06BD679D6D75F8D2}UI/Textures/DOOM/freedoom/flats/sflr4_4.edds");
		Add("sflr5_1", "{8BC822009882844B}UI/Textures/DOOM/freedoom/flats/sflr5_1.edds");
		Add("sflr5_4", "{68F059C45814165A}UI/Textures/DOOM/freedoom/flats/sflr5_4.edds");
		Add("sflr6_1", "{391F60EBC720B7D3}UI/Textures/DOOM/freedoom/flats/sflr6_1.edds");
		Add("sflr6_4", "{DA271B2F07B625C2}UI/Textures/DOOM/freedoom/flats/sflr6_4.edds");
		Add("sflr7_1", "{57525EB2F241595B}UI/Textures/DOOM/freedoom/flats/sflr7_1.edds");
		Add("sflr7_4", "{B46A257632D7CB4A}UI/Textures/DOOM/freedoom/flats/sflr7_4.edds");
		Add("slime01", "{3157C0913CD8A835}UI/Textures/DOOM/freedoom/flats/slime01.edds");
		Add("slime02", "{6FBFE9D28355263A}UI/Textures/DOOM/freedoom/flats/slime02.edds");
		Add("slime03", "{9BB7AE4A8E884E4E}UI/Textures/DOOM/freedoom/flats/slime03.edds");
		Add("slime04", "{D26FBB55FC4E3A24}UI/Textures/DOOM/freedoom/flats/slime04.edds");
		Add("slime05", "{2667FCCDF1935250}UI/Textures/DOOM/freedoom/flats/slime05.edds");
		Add("slime06", "{788FD58E4E1EDC5F}UI/Textures/DOOM/freedoom/flats/slime06.edds");
		Add("slime07", "{8C87921643C3B42B}UI/Textures/DOOM/freedoom/flats/slime07.edds");
		Add("slime08", "{EB3FFFB0AB92348B}UI/Textures/DOOM/freedoom/flats/slime08.edds");
		Add("slime09", "{1F37B828A64F5CFF}UI/Textures/DOOM/freedoom/flats/slime09.edds");
		Add("slime10", "{02931794C453834D}UI/Textures/DOOM/freedoom/flats/slime10.edds");
		Add("slime11", "{F69B500CC98EEB39}UI/Textures/DOOM/freedoom/flats/slime11.edds");
		Add("slime12", "{A873794F76036536}UI/Textures/DOOM/freedoom/flats/slime12.edds");
		Add("slime13", "{5C7B3ED77BDE0D42}UI/Textures/DOOM/freedoom/flats/slime13.edds");
		Add("slime14", "{15A32BC809187928}UI/Textures/DOOM/freedoom/flats/slime14.edds");
		Add("slime15", "{E1AB6C5004C5115C}UI/Textures/DOOM/freedoom/flats/slime15.edds");
		Add("slime16", "{BF434513BB489F53}UI/Textures/DOOM/freedoom/flats/slime16.edds");
		Add("step1", "{0F461307EB7F2DC7}UI/Textures/DOOM/freedoom/flats/step1.edds");
		Add("step2", "{51AE3A4454F2A3C8}UI/Textures/DOOM/freedoom/flats/step2.edds");
		Add("swater1", "{D8B6B49BA6186E65}UI/Textures/DOOM/freedoom/flats/swater1.edds");
		Add("swater2", "{865E9DD81995E06A}UI/Textures/DOOM/freedoom/flats/swater2.edds");
		Add("swater3", "{7256DA401448881E}UI/Textures/DOOM/freedoom/flats/swater3.edds");
		Add("swater4", "{3B8ECF5F668EFC74}UI/Textures/DOOM/freedoom/flats/swater4.edds");
		Add("tlite6_1", "{9D7AF1DA6E0AF4EB}UI/Textures/DOOM/freedoom/flats/tlite6_1.edds");
		Add("tlite6_4", "{7E428A1EAE9C66FA}UI/Textures/DOOM/freedoom/flats/tlite6_4.edds");
		Add("tlite6_5", "{8A4ACD86A3410E8E}UI/Textures/DOOM/freedoom/flats/tlite6_5.edds");
		Add("tlite6_6", "{D4A2E4C51CCC8081}UI/Textures/DOOM/freedoom/flats/tlite6_6.edds");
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
