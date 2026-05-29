// DOOM_CracktroMenu.c
// ARMA RETRO FORGER — demoscene cracktro / crack-intro.
// A standalone menu (ChimeraMenuPreset.DOOM_CracktroMenu) that runs a ~110s real-time
// visual demo onto a full-screen CanvasWidget, then auto-closes back to the launcher.
// Reuses the same per-frame framebuffer pattern as DOOM_LauncherMenu (OnTick via CallLater,
// build m_aDrawCommands, m_wCanvas.SetDrawCommands). ESC / click / timeout exits.
//
// Effects are time-sequenced with cross-fade envelopes: copper bars, plasma, starfield,
// rotozoom logo, sine-scroller greetz, morphing vector shapes, tunnels, fractals, credits.

//------------------------------------------------------------------------------------------------
class DOOM_CracktroMenu : MenuBase
{
	// True while the cracktro/credits demo is the active menu. The launcher polls this each
	// frame to yield its menu music to the credits track and resume it when the demo closes.
	static bool s_bActive;

	protected Widget m_Root;
	protected CanvasWidget m_wCanvas;
	protected InputManager m_InputManager;
	protected ref array<ref CanvasWidgetCommand> m_aDrawCommands;
	protected ref SharedItemRef m_pLogo;
	protected RichTextWidget m_wCreditsRoll;

	protected float m_fCanvasW;
	protected float m_fCanvasH;
	protected float m_fT;            // elapsed demo seconds
	protected float m_fDt;
	protected float m_fPrevTickTime;
	protected bool  m_bExiting;

	protected float m_fScrollX;
	protected bool  m_bScrollInit;
	protected bool  m_bCreditsTextInit;

	protected ref array<float> m_aStarX;
	protected ref array<float> m_aStarY;
	protected ref array<float> m_aStarZ;

	protected ref array<float> m_aBobX;
	protected ref array<float> m_aBobY;
	protected ref array<float> m_aBobZ;
	protected ref array<float> m_aBobVX;
	protected ref array<float> m_aBobVY;
	protected ref array<float> m_aBobVZ;
	protected ref array<float> m_aBobTX;
	protected ref array<float> m_aBobTY;
	protected ref array<float> m_aBobTZ;
	protected ref array<float> m_aBobPhase;

	protected AudioHandle m_hMusic = AudioHandle.Invalid;

	// --- Tunables -------------------------------------------------------------------------------
	protected static const float CRACKTRO_DURATION = 98.0;   // intro + full credits roll
	protected static const float CREDITS_START = 26.0;       // when the credits roll begins scrolling
	protected static const float CREDITS_SCROLL = 0.05;      // fraction of screen-height scrolled per second
	protected static const int   STAR_COUNT  = 220;
	protected static const int   PLASMA_COLS = 48;
	protected static const int   PLASMA_ROWS = 27;
	protected static const int   FRACTAL_COLS = 80;
	protected static const int   FRACTAL_ROWS = 45;
	protected static const int   METABALL_COLS = 42;
	protected static const int   METABALL_ROWS = 24;
	protected static const int   MORPH_COLS = 8;
	protected static const int   MORPH_ROWS = 6;
	protected static const int   MORPH_POINTS = 48;
	protected static const int   BOB_COUNT = 620;
	protected static const int   ROTO_COLS = 72;
	protected static const int   ROTO_ROWS = 40;
	protected static const int   TUNNEL_TEX_COLS = 72;
	protected static const int   TUNNEL_TEX_ROWS = 40;
	protected static const float CRACKTRO_BPM = 128.0;

	protected static const int SHAPE_CUBE = 0;
	protected static const int SHAPE_SPHERE_LATTICE = 1;
	protected static const int SHAPE_CONE = 2;
	protected static const int SHAPE_PYRAMID = 3;
	protected static const int SHAPE_SUPERELLIPSOID = 4;
	protected static const int SHAPE_IMPOSSIBLE_CUBE = 5;
	protected static const int SHAPE_NESTED_POLYHEDRA = 6;
	protected static const int SHAPE_COUNT = 7;

	protected static const string LOGO_PATH      = "{B9F6D11956973A0B}UI/Textures/DOOM/arghmenu/menulogo.edds";
	protected static const string CRACKTRO_FONT  = "{C23938F7699AA735}Fonts/slug2.fnt";

	// Credits track (MenuMusic2), played directly via AudioSystem.PlaySound (no ACP event needed).
	// ~3 min, longer than CRACKTRO_DURATION, so it covers the whole credits roll without looping.
	// The launcher keeps its own menu track, so menu<->credits alternates music on navigation.
	protected static const string CRACKTRO_MUSIC_WAV = "{D14123B584F290A4}UI/Sounds/music/MenuMusic2.wav";

	protected static const string SCROLL_TEXT = "...ARGH...    AN ARGH PRODUCTION    ...    CODE BY JOSHARGH    ...    ZELIK STILL HATES AI    ...    SENTRY ARMED    ...    DARC APPROVES    ...    GREETINGS TO THE WHOLE SCENE        ";

	//------------------------------------------------------------------------------------------------
	override void OnMenuOpen()
	{
		m_Root = GetRootWidget();
		if (!m_Root)
			return;
		s_bActive = true;

		m_wCanvas = CanvasWidget.Cast(m_Root.FindAnyWidget("CracktroCanvas"));
		if (!m_wCanvas)
			Print("[CRACKTRO] CracktroCanvas not found", LogLevel.WARNING);
		else
			m_pLogo = m_wCanvas.LoadTexture(LOGO_PATH);

		RichTextWidget hint = RichTextWidget.Cast(m_Root.FindAnyWidget("SkipHint"));
		if (hint)
		{
			hint.SetForceFont(true);
			hint.SetFont(CRACKTRO_FONT);
		}

		m_wCreditsRoll = RichTextWidget.Cast(m_Root.FindAnyWidget("CreditsRoll"));
		if (m_wCreditsRoll)
		{
			m_wCreditsRoll.SetForceFont(true);
			m_wCreditsRoll.SetFont(CRACKTRO_FONT);
			m_wCreditsRoll.SetText(GetCreditsText());
			m_wCreditsRoll.SetVisible(false);
		}

		m_aDrawCommands = new array<ref CanvasWidgetCommand>();
		InitStars();
		InitBobParticles();
		m_fT = 0;
		m_fScrollX = 0;
		m_bScrollInit = false;
		m_bCreditsTextInit = false;
		m_bExiting = false;
		m_fPrevTickTime = GetGame().GetWorld().GetWorldTime();

		m_InputManager = GetGame().GetInputManager();
		if (m_InputManager)
		{
			m_InputManager.AddActionListener(UIConstants.MENU_ACTION_BACK, EActionTrigger.DOWN, OnSkip);
			m_InputManager.AddActionListener("MouseLeft", EActionTrigger.DOWN, OnSkip);
			#ifdef WORKBENCH
				m_InputManager.AddActionListener(UIConstants.MENU_ACTION_BACK_WB, EActionTrigger.DOWN, OnSkip);
			#endif
		}

		StartMusic();
		GetGame().GetCallqueue().CallLater(OnTick, 0, true);
	}

	//------------------------------------------------------------------------------------------------
	override void OnMenuClose()
	{
		s_bActive = false;
		GetGame().GetCallqueue().Remove(OnTick);
		StopMusic();
		ClearVisuals();

		if (m_InputManager)
		{
			m_InputManager.RemoveActionListener(UIConstants.MENU_ACTION_BACK, EActionTrigger.DOWN, OnSkip);
			m_InputManager.RemoveActionListener("MouseLeft", EActionTrigger.DOWN, OnSkip);
			#ifdef WORKBENCH
				m_InputManager.RemoveActionListener(UIConstants.MENU_ACTION_BACK_WB, EActionTrigger.DOWN, OnSkip);
			#endif
		}

		m_wCanvas = null;
		m_pLogo = null;
		m_wCreditsRoll = null;
		m_aDrawCommands = null;
	}

	//------------------------------------------------------------------------------------------------
	protected void OnSkip()
	{
		StopMusic();
		CloseDemo();
	}

	//------------------------------------------------------------------------------------------------
	protected void CloseDemo()
	{
		if (m_bExiting)
			return;
		m_bExiting = true;
		StopMusic();
		ClearVisuals();
		Close();
	}

	//------------------------------------------------------------------------------------------------
	protected void StartMusic()
	{
		StopMusic();
		m_hMusic = AudioSystem.PlaySound(CRACKTRO_MUSIC_WAV);
	}

	//------------------------------------------------------------------------------------------------
	protected void StopMusic()
	{
		if (m_hMusic != AudioHandle.Invalid)
		{
			AudioSystem.TerminateSound(m_hMusic);
			m_hMusic = AudioHandle.Invalid;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void ClearVisuals()
	{
		if (m_wCanvas)
		{
			ref array<ref CanvasWidgetCommand> empty = new array<ref CanvasWidgetCommand>();
			m_wCanvas.SetDrawCommands(empty);
		}

		if (m_wCreditsRoll)
		{
			m_wCreditsRoll.SetVisible(false);
			m_wCreditsRoll.SetOpacity(0.0);
			m_wCreditsRoll.SetText("");
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void InitStars()
	{
		m_aStarX = new array<float>();
		m_aStarY = new array<float>();
		m_aStarZ = new array<float>();
		for (int i = 0; i < STAR_COUNT; i++)
		{
			m_aStarX.Insert(Math.RandomFloat(-1.0, 1.0));
			m_aStarY.Insert(Math.RandomFloat(-1.0, 1.0));
			m_aStarZ.Insert(Math.RandomFloat(0.05, 1.0));
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void InitBobParticles()
	{
		m_aBobX = new array<float>();
		m_aBobY = new array<float>();
		m_aBobZ = new array<float>();
		m_aBobVX = new array<float>();
		m_aBobVY = new array<float>();
		m_aBobVZ = new array<float>();
		m_aBobTX = new array<float>();
		m_aBobTY = new array<float>();
		m_aBobTZ = new array<float>();
		m_aBobPhase = new array<float>();

		for (int i = 0; i < BOB_COUNT; i++)
		{
			float phase = SeedRand01(i, 3) * Math.PI2;
			float ring = 1.4 + SeedRand01(i, 4) * 1.6;
			float y = -2.2 + SeedRand01(i, 5) * 0.7;
			vector target = BuildBobLogoTarget(i);

			m_aBobX.Insert(Math.Cos(phase) * ring);
			m_aBobY.Insert(y);
			m_aBobZ.Insert(Math.Sin(phase) * ring);
			m_aBobVX.Insert((SeedRand01(i, 6) - 0.5) * 0.8);
			m_aBobVY.Insert(SeedRand01(i, 7) * 0.4);
			m_aBobVZ.Insert((SeedRand01(i, 8) - 0.5) * 0.8);
			m_aBobTX.Insert(target[0]);
			m_aBobTY.Insert(target[1]);
			m_aBobTZ.Insert(target[2]);
			m_aBobPhase.Insert(phase);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void OnTick()
	{
		if (m_bExiting || !m_wCanvas)
			return;

		float nowMs = GetGame().GetWorld().GetWorldTime();
		float dtRaw = (nowMs - m_fPrevTickTime) * 0.001;
		m_fPrevTickTime = nowMs;
		if (dtRaw < 0.001) dtRaw = 0.016;
		if (dtRaw > 0.1)   dtRaw = 0.1;
		m_fDt = dtRaw;
		m_fT += m_fDt;

		if (m_fT >= CRACKTRO_DURATION)
		{
			CloseDemo();
			return;
		}

		m_wCanvas.GetScreenSize(m_fCanvasW, m_fCanvasH);
		if (m_fCanvasW <= 0 || m_fCanvasH <= 0)
			return;

		if (!m_aDrawCommands)
			m_aDrawCommands = new array<ref CanvasWidgetCommand>();
		else
			m_aDrawCommands.Clear();

		DrawFrame();
		m_wCanvas.SetDrawCommands(m_aDrawCommands);
		UpdateCreditsRoll();
	}

	//============================================================================================
	// FRAME COMPOSITION
	//============================================================================================
	protected void DrawFrame()
	{
		float cW = m_fCanvasW;
		float cH = m_fCanvasH;

		// Opaque backdrop.
		PushRect(0, 0, cW, cH, 0xFF050010);

		float t = m_fT;
		float eCopper = Ramp(t,  0.0, 2.0, 20.0, 4.0);
		float eBobsIntro = Ramp(t, 20.0, 1.2, 34.0, 2.5);
		float eBobsOutro = Ramp(t, 78.0, 2.0, 97.0, 1.5);
		float eRoto   = Ramp(t, 34.0, 1.5, 56.0, 2.0);
		float eTexTunnel = Ramp(t, 52.0, 2.0, 78.0, 3.0);
		float eFeedback = Ramp(t, 20.0, 2.0, 32.0, 3.0);
		float eTunnel = Ramp(t, 52.0, 2.0, CRACKTRO_DURATION, 4.0);
		float ePlasma = Ramp(t, 20.0, 3.0, 34.0, 3.0);
		float eFractal = Ramp(t, 42.0, 2.0, 54.0, 2.0);
		float eStars  = Ramp(t, 20.0, 3.0, 82.0, 6.0);
		float eLogo   = Ramp(t,  0.5, 1.5, 20.0, 3.5);
		float eScroll = Ramp(t, 30.0, 3.0, CRACKTRO_DURATION, 4.0);
		float eMorph  = Ramp(t, 32.0, 3.0, 106.0, 5.0);
		float eBlobs  = Ramp(t, 40.0, 3.0, 58.0, 3.0);
		float eGrid   = Ramp(t, 54.0, 3.0, 84.0, 4.0);
		float eFinale = Ramp(t, 76.0, 2.0, CRACKTRO_DURATION, 2.0);
		float bobBgCut = 1.0 - eBobsIntro * 0.58;
		float creditsClear = SmoothStep((t - CREDITS_START) / 4.0);
		float eFeedbackDraw = eFeedback * bobBgCut;
		float ePlasmaDraw = ePlasma * bobBgCut;
		float eScrollDraw = eScroll * (1.0 - creditsClear * 0.92);

		if (eFeedbackDraw > 0.001) DrawMathFeedback(eFeedbackDraw);
		if (eRoto > 0.001) DrawRotoZoomer(eRoto);
		if (eFractal  > 0.001) DrawFractalZoom(eFractal);
		if (eCopper > 0.001) DrawCopperBars(eCopper);
		if (eStars  > 0.001) DrawStarfield(eStars);
		if (ePlasmaDraw > 0.001) DrawPlasma(ePlasmaDraw);
		if (eBobsIntro > 0.001) DrawBobFocusBackdrop(eBobsIntro);
		if (eBobsIntro > 0.001) DrawBobLogoParticles(eBobsIntro, t - 20.0);
		if (eBlobs  > 0.001) DrawMetaballBlobs(eBlobs);
		if (eTexTunnel > 0.001) DrawTextureTunnel(eTexTunnel);
		if (eTunnel > 0.001) DrawWireTunnel(eTunnel);
		if (eGrid   > 0.001) DrawNeonGrid(eGrid);
		if (eMorph  > 0.001) DrawMorphShape(eMorph);
		if (eLogo   > 0.001) DrawLogoZoomer(eLogo);
		if (eScrollDraw > 0.001) DrawScroller(eScrollDraw);
		if (eBobsOutro > 0.001) DrawBobFocusBackdrop(eBobsOutro * 0.46);
		if (eBobsOutro > 0.001) DrawBobLogoParticles(eBobsOutro * 0.86, t - 78.0);
		if (eFinale > 0.001) { DrawFinaleFlash(eFinale); DrawTitle(eFinale); }
		if (t >= CREDITS_START) DrawCreditsVignette();

		DrawScanlines();
	}

	//============================================================================================
	// EFFECTS
	//============================================================================================
	protected void DrawCopperBars(float intensity)
	{
		int bars = 16;
		float amp = m_fCanvasH * 0.20;
		float cy = m_fCanvasH * 0.5;
		float barH = m_fCanvasH / (bars * 1.4);
		for (int i = 0; i < bars; i++)
		{
			float phase = m_fT * 1.5 + i * 0.45;
			float y = cy + Math.Sin(phase) * amp - barH * 0.5;
			float hue = (i / (float)bars) + m_fT * 0.08;
			PushRect(0, y, m_fCanvasW, barH, HSV(hue, 0.9, 1.0, 0.85 * intensity));
		}
		DrawCopperCylinderTrace(intensity);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawCopperCylinderTrace(float intensity)
	{
		float cx = m_fCanvasW * 0.5;
		float cy = m_fCanvasH * 0.48 + Math.Sin(m_fT * 0.8) * m_fCanvasH * 0.035;
		float maxR = m_fCanvasH * 0.72;
		int rings = 14;
		int sides = 18;
		float zoom = m_fT * 0.70;
		zoom = zoom - Math.Floor(zoom);
		float prevX[18];
		float prevY[18];
		float curX[18];
		float curY[18];
		bool hasPrev = false;

		for (int r = 0; r < rings; r++)
		{
			float depth = (r + zoom) / (float)rings;
			float bend = depth * depth;
			float rx = m_fCanvasH * 0.12 + bend * maxR * 1.45;
			float ry = m_fCanvasH * 0.035 + bend * maxR * 0.34;
			float ringX = cx + Math.Sin(m_fT * 0.55 + depth * 4.2) * m_fCanvasW * 0.055 * bend;
			float ringY = cy + depth * m_fCanvasH * 0.18;
			float twist = m_fT * 0.95 + depth * 3.6;
			float alpha = (0.16 + depth * 0.52) * intensity;
			float width = m_fCanvasH * (0.0022 + depth * 0.0034);
			int ringCol = HSV(0.06 + depth * 0.10 + m_fT * 0.025, 0.88, 1.0, alpha);
			int spokeCol = HSV(0.12 + depth * 0.08, 0.75, 1.0, alpha * 0.72);

			for (int side = 0; side < sides; side++)
			{
				float a = twist + (side / (float)sides) * Math.PI2;
				curX[side] = ringX + Math.Cos(a) * rx;
				curY[side] = ringY + Math.Sin(a) * ry;
			}

			for (int sideDraw = 0; sideDraw < sides; sideDraw++)
			{
				int next = sideDraw + 1;
				if (next >= sides)
					next = 0;
				PushLine(curX[sideDraw], curY[sideDraw], curX[next], curY[next], width, ringCol);

				if (hasPrev)
				{
					int gate = sideDraw - (sideDraw / 3) * 3;
					if (gate == 0)
						PushLine(prevX[sideDraw], prevY[sideDraw], curX[sideDraw], curY[sideDraw], width * 0.72, spokeCol);
				}
			}

			for (int copy = 0; copy < sides; copy++)
			{
				prevX[copy] = curX[copy];
				prevY[copy] = curY[copy];
			}
			hasPrev = true;
		}
	}

	//------------------------------------------------------------------------------------------------
	// Wireframe tunnel: an endless grid corridor whose cross-section morphs round/square/triangle.
	protected void DrawWireTunnel(float intensity)
	{
		float vanX = m_fCanvasW * 0.50;
		float vanY = m_fCanvasH * 0.43;
		float maxR = m_fCanvasW;
		if (m_fCanvasH > maxR) maxR = m_fCanvasH;

		int rings = 22;
		int sides = 16;
		float zoom = m_fT * 0.95;
		zoom = zoom - Math.Floor(zoom);
		float prevX[16];
		float prevY[16];
		float curX[16];
		float curY[16];
		bool hasPrev = false;

		float modeCycle = m_fT * 0.16;
		int modeA = (int)Math.Floor(modeCycle);
		modeA = modeA - (modeA / 4) * 4;
		int modeB = modeA + 1;
		if (modeB >= 4)
			modeB = 0;
		float modeBlend = modeCycle - Math.Floor(modeCycle);
		modeBlend = SmoothStep(modeBlend);

		for (int i = 0; i < rings; i++)
		{
			float depth = (i + zoom) / (float)rings;
			float curve = depth * depth * depth;
			float cx = vanX + Math.Sin(m_fT * 0.34 + depth * 3.0) * m_fCanvasW * 0.025 * curve;
			float cy = vanY + Math.Cos(m_fT * 0.28 + depth * 2.6) * m_fCanvasH * 0.018 * curve;
			float radius = m_fCanvasH * 0.030 + curve * maxR * 0.78;
			float twist = m_fT * 0.40 + depth * 1.65;
			float alpha = (0.26 + depth * 0.58) * intensity;
			float width = m_fCanvasH * (0.0028 + depth * 0.0042);
			int ringCol = HSV(0.50 + modeA * 0.07 + depth * 0.08 + m_fT * 0.018, 0.30, 1.0, alpha);
			int spokeCol = HSV(0.52 + depth * 0.06 + m_fT * 0.014, 0.25, 1.0, alpha * 0.88);

			for (int side = 0; side < sides; side++)
			{
				float a = twist + (side / (float)sides) * Math.PI2;
				float dirX = Math.Cos(a);
				float dirY = Math.Sin(a);
				float rA = TunnelShapeRadius(a, modeA);
				float rB = TunnelShapeRadius(a, modeB);
				float shapeR = rA + (rB - rA) * modeBlend;
				curX[side] = cx + dirX * radius * shapeR;
				curY[side] = cy + dirY * radius * shapeR * 0.70;
			}

			for (int sideDraw = 0; sideDraw < sides; sideDraw++)
			{
				int next = sideDraw + 1;
				if (next >= sides)
					next = 0;
				PushLine(curX[sideDraw], curY[sideDraw], curX[next], curY[next], width, ringCol);

				if (hasPrev)
				{
					int sideGate = sideDraw - (sideDraw / 4) * 4;
					if (sideGate == 0 || sideGate == 2)
						PushLine(prevX[sideDraw], prevY[sideDraw], curX[sideDraw], curY[sideDraw], width * 0.78, spokeCol);
				}
			}

			for (int copy = 0; copy < sides; copy++)
			{
				prevX[copy] = curX[copy];
				prevY[copy] = curY[copy];
			}
			hasPrev = true;
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawMathFeedback(float intensity)
	{
		int cols = 25;
		int rows = 19;
		float cellW = m_fCanvasW / cols;
		float cellH = m_fCanvasH / rows;
		int phase = (int)(m_fT * 18.0);

		for (int y = 0; y < rows; y++)
		{
			for (int x = 0; x < cols; x++)
			{
				int idx = x + y * cols + phase;
				int bits = Reverse5(idx);
				float sx = (bits - 16) * 0.18 + Math.Sin(m_fT * 1.9 + y * 0.7) * 6.0;
				float sy = (Reverse5(idx + y * 3) - 16) * 0.14 + Math.Sin(m_fT * 1.3 + x * 0.55) * 5.0;
				float wave = Math.Sin((x - y) * 0.45 + m_fT * 4.0);
				float a = (0.06 + 0.10 * (0.5 + wave * 0.5)) * intensity;
				int col = HSV((bits / 32.0) + m_fT * 0.08, 0.8, 1.0, a);

				float px = x * cellW + sx;
				float py = y * cellH + sy;
				PushRect(px, py, cellW * 0.82, cellH * 0.72, col);
				int feedbackGate = (idx + y) - ((idx + y) / 8) * 8;
				if (feedbackGate == 0)
					PushLine(px, py + cellH * 0.5, px + cellW, py - cellH * 0.15, m_fCanvasH * 0.0015, HSV(m_fT * 0.2 + x * 0.03, 0.9, 1.0, intensity * 0.32));
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawBobFocusBackdrop(float intensity)
	{
		float fade = SmoothStep((m_fT - 20.0) / 1.2);
		float a = intensity * fade;
		PushRect(0, 0, m_fCanvasW, m_fCanvasH, ARGBi((int)(96.0 * a), 3, 0, 13));

		float plateW = m_fCanvasW * 0.62;
		float plateH = m_fCanvasH * 0.40;
		float plateX = m_fCanvasW * 0.5 - plateW * 0.5;
		float plateY = m_fCanvasH * 0.25;
		PushRect(plateX, plateY, plateW, plateH, ARGBi((int)(128.0 * a), 0, 0, 0));
		PushRect(plateX + plateW * 0.08, plateY + plateH * 0.12, plateW * 0.84, plateH * 0.76, ARGBi((int)(72.0 * a), 0, 18, 26));
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawBobLogoParticles(float intensity, float sceneT)
	{
		if (!m_aBobX || m_aBobX.Count() < BOB_COUNT)
			InitBobParticles();

		float localT = sceneT;
		if (localT < 0)
			localT = 0;

		float pull = SmoothStep((localT - 1.0) / 5.0);
		float explode = SmoothStep((localT - 11.0) / 4.0);
		float gravity = 0.45 + explode * 0.95;
		float damping = 0.955;
		float bottom = 1.18;
		float scale = m_fCanvasH * 0.54;
		float focal = 2.85;
		float cx = m_fCanvasW * 0.5;
		float cy = m_fCanvasH * 0.46;
		float rot = m_fT * 0.95;
		float rotS = Math.Sin(rot);
		float rotC = Math.Cos(rot);

		PushRect(m_fCanvasW * 0.18, m_fCanvasH * 0.18, m_fCanvasW * 0.64, m_fCanvasH * 0.52, ARGBi((int)(68.0 * intensity), 0, 0, 0));

		for (int i = 0; i < BOB_COUNT; i++)
		{
			float x = m_aBobX.Get(i);
			float y = m_aBobY.Get(i);
			float z = m_aBobZ.Get(i);
			float vx = m_aBobVX.Get(i);
			float vy = m_aBobVY.Get(i);
			float vz = m_aBobVZ.Get(i);

			float tx = m_aBobTX.Get(i);
			float ty = m_aBobTY.Get(i);
			float tz = m_aBobTZ.Get(i);
			float phase = m_aBobPhase.Get(i);
			float orbit = 1.0 - pull;
			float ox = Math.Cos(phase + m_fT * 1.9) * (1.1 + SeedRand01(i, 11) * 0.8);
			float oz = Math.Sin(phase + m_fT * 1.4) * (1.1 + SeedRand01(i, 12) * 0.8);
			float oy = Math.Sin(phase * 1.7 + m_fT * 2.2) * 0.34 - 0.15;

			float targetX = tx + (ox - tx) * orbit;
			float targetY = ty + (oy - ty) * orbit;
			float targetZ = tz + (oz - tz) * orbit;
			float attract = (2.8 + pull * 4.4) * (1.0 - explode);

			vx = vx + (targetX - x) * attract * m_fDt;
			vy = vy + (targetY - y) * attract * m_fDt;
			vz = vz + (targetZ - z) * attract * m_fDt;
			vy = vy + gravity * m_fDt;

			if (explode > 0.001)
			{
				float ex = x;
				float ey = y - 0.1;
				float ez = z;
				float mag = Math.Sqrt(ex * ex + ey * ey + ez * ez) + 0.05;
				float burst = explode * explode * 2.2 * m_fDt;
				vx = vx + (ex / mag) * burst;
				vy = vy + (ey / mag) * burst - explode * 0.35 * m_fDt;
				vz = vz + (ez / mag) * burst;
			}

			vx = vx * damping;
			vy = vy * damping;
			vz = vz * damping;
			x = x + vx * m_fDt;
			y = y + vy * m_fDt;
			z = z + vz * m_fDt;

			if (y > bottom)
			{
				y = bottom;
				if (vy > 0)
					vy = -vy * (0.48 + SeedRand01(i, 13) * 0.24);
			}

			m_aBobX.Set(i, x);
			m_aBobY.Set(i, y);
			m_aBobZ.Set(i, z);
			m_aBobVX.Set(i, vx);
			m_aBobVY.Set(i, vy);
			m_aBobVZ.Set(i, vz);

			float rx = x * rotC + z * rotS;
			float rz = -x * rotS + z * rotC;
			float depth = rz + focal;
			if (depth < 0.35)
				continue;

			float sx = cx + (rx / depth) * scale;
			float sy = cy + (y / depth) * scale;
			if (sx < -20.0 || sx > m_fCanvasW + 20.0 || sy < -20.0 || sy > m_fCanvasH + 20.0)
				continue;

			float depthLight = 1.0 / depth;
			if (depthLight > 1.0)
				depthLight = 1.0;
			float size = m_fCanvasH * (0.0042 + depthLight * 0.0071);
			DrawBobParticle(sx, sy, size, i, depthLight, intensity);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawBobParticle(float sx, float sy, float size, int idx, float depthLight, float intensity)
	{
		float hue = m_fT * 0.18 + idx * 0.013;
		float alpha = (0.46 + depthLight * 0.54) * intensity;
		if (alpha > 1.0)
			alpha = 1.0;

		float shadow = size * 1.42;
		int outlineAlpha = (int)(118.0 * intensity);
		int hotAlpha = (int)(210.0 * alpha);
		PushRect(sx - shadow * 0.5 + size * 0.48, sy + size * 0.82, shadow, size * 0.38, ARGBi((int)(82.0 * intensity), 0, 0, 0));
		PushRect(sx - size * 1.02, sy - size * 1.02, size * 2.04, size * 2.04, ARGBi((int)(72.0 * alpha), 0, 0, 0));
		PushRect(sx - size * 0.84, sy - size * 0.84, size * 1.68, size * 1.68, HSV(hue + 0.08, 0.52, 1.0, alpha * 0.28));
		PushRect(sx - size * 0.58, sy - size * 0.58, size * 1.16, size * 1.16, ARGBi(outlineAlpha, 245, 255, 225));
		PushRect(sx - size * 0.44, sy - size * 0.44, size * 0.88, size * 0.88, HSV(hue, 0.52, 1.0, alpha));
		PushRect(sx - size * 0.14, sy - size * 0.20, size * 0.26, size * 0.26, ARGBi(hotAlpha, 255, 255, 255));
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawRotoZoomer(float intensity)
	{
		float cellW = m_fCanvasW / ROTO_COLS;
		float cellH = m_fCanvasH / ROTO_ROWS;
		float aspect = m_fCanvasW / m_fCanvasH;
		float angle = m_fT * 1.38;
		float s = Math.Sin(angle);
		float c = Math.Cos(angle);
		float zoom = 1.15 + Math.Sin(m_fT * 0.62) * 0.42 + Math.Sin(m_fT * 1.17) * 0.16;
		float driftU = Math.Sin(m_fT * 0.31) * 0.34 + m_fT * 0.035;
		float driftV = Math.Cos(m_fT * 0.27) * 0.28 - m_fT * 0.026;

		for (int y = 0; y < ROTO_ROWS; y++)
		{
			for (int x = 0; x < ROTO_COLS; x++)
			{
				float nx = ((x + 0.5) / (float)ROTO_COLS) * 2.0 - 1.0;
				float ny = ((y + 0.5) / (float)ROTO_ROWS) * 2.0 - 1.0;
				nx = nx * aspect;
				float r2 = nx * nx + ny * ny;
				float wobble = 1.0 + r2 * 0.18 + Math.Sin(r2 * 7.0 - m_fT * 2.4) * 0.035;
				float u = (nx * c - ny * s) * zoom * wobble + driftU;
				float v = (nx * s + ny * c) * zoom * wobble + driftV;
				int col = RotoTextureColor(u, v, r2, intensity);
				PushRect(x * cellW, y * cellH, cellW + 1.0, cellH + 1.0, col);
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawTextureTunnel(float intensity)
	{
		float cellW = m_fCanvasW / TUNNEL_TEX_COLS;
		float cellH = m_fCanvasH / TUNNEL_TEX_ROWS;
		float aspect = m_fCanvasW / m_fCanvasH;
		float centerX = 0.5 + Math.Sin(m_fT * 0.34) * 0.08;
		float centerY = 0.46 + Math.Cos(m_fT * 0.29) * 0.07;

		for (int y = 0; y < TUNNEL_TEX_ROWS; y++)
		{
			for (int x = 0; x < TUNNEL_TEX_COLS; x++)
			{
				float nx = (x + 0.5) / (float)TUNNEL_TEX_COLS;
				float ny = (y + 0.5) / (float)TUNNEL_TEX_ROWS;
				float dx = (nx - centerX) * aspect;
				float dy = ny - centerY;
				float dist = Math.Sqrt(dx * dx + dy * dy) + 0.018;
				float angle = PseudoAngle(dx, dy);
				float inv = 1.0 / dist;
				float u = angle * 6.0 + Math.Sin(inv * 0.09 + m_fT * 0.9) * 0.16;
				float v = inv * 0.095 + m_fT * 0.84;
				int col = TunnelTextureColor(u, v, dist, intensity);
				PushRect(x * cellW, y * cellH, cellW + 1.0, cellH + 1.0, col);
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawFractalZoom(float intensity)
	{
		float zt = (m_fT - 42.0) * 0.18;
		float zoom = 1.0 + zt * zt * zt * zt;
		if (zoom < 1.0) zoom = 1.0;
		if (zoom > 95.0) zoom = 95.0;

		float centerX = -0.7435 + Math.Sin(m_fT * 0.07) * 0.010;
		float centerY = 0.1314 + Math.Sin(m_fT * 0.09) * 0.008;
		float scale = 2.8 / zoom;
		float cellW = m_fCanvasW / FRACTAL_COLS;
		float cellH = m_fCanvasH / FRACTAL_ROWS;
		float aspect = m_fCanvasW / m_fCanvasH;

		for (int py = 0; py < FRACTAL_ROWS; py++)
		{
			for (int px = 0; px < FRACTAL_COLS; px++)
			{
				float fx = (px / (float)FRACTAL_COLS) * 2.0 - 1.0;
				float fy = (py / (float)FRACTAL_ROWS) * 2.0 - 1.0;
				float cr = centerX + fx * scale * aspect;
				float ci = centerY + fy * scale;
				float zr = 0;
				float zi = 0;
				int iter = 0;
				int maxIter = 22;

				while (iter < maxIter)
				{
					float zr2 = zr * zr - zi * zi + cr;
					float zi2 = 2.0 * zr * zi + ci;
					zr = zr2;
					zi = zi2;
					if ((zr * zr + zi * zi) > 4.0)
						break;
					iter++;
				}

				float k = iter / (float)maxIter;
				float alpha = intensity * 0.38;
				if (iter >= maxIter)
					alpha = intensity * 0.12;
				int col = HSV(k * 0.75 + m_fT * 0.08, 0.85, 1.0 - k * 0.25, alpha);
				PushRect(px * cellW, py * cellH, cellW + 1.0, cellH + 1.0, col);
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawMetaballBlobs(float intensity)
	{
		float cellW = m_fCanvasW / METABALL_COLS;
		float cellH = m_fCanvasH / METABALL_ROWS;
		float bx0 = 0.25 + Math.Sin(m_fT * 0.8) * 0.16;
		float by0 = 0.50 + Math.Cos(m_fT * 0.7) * 0.18;
		float bx1 = 0.72 + Math.Sin(m_fT * 1.1 + 1.2) * 0.15;
		float by1 = 0.42 + Math.Sin(m_fT * 0.9) * 0.15;
		float bx2 = 0.50 + Math.Cos(m_fT * 0.6 + 2.0) * 0.20;
		float by2 = 0.68 + Math.Sin(m_fT * 1.3 + 0.4) * 0.13;

		for (int y = 0; y < METABALL_ROWS; y++)
		{
			for (int x = 0; x < METABALL_COLS; x++)
			{
				float nx = (x + 0.5) / METABALL_COLS;
				float ny = (y + 0.5) / METABALL_ROWS;
				float v = BlobField(nx, ny, bx0, by0, 0.035) + BlobField(nx, ny, bx1, by1, 0.030) + BlobField(nx, ny, bx2, by2, 0.026);
				if (v < 0.65)
					continue;
				float band = v - Math.Floor(v);
				float alpha = intensity * 0.16;
				if (v > 1.35) alpha = intensity * 0.30;
				if (v > 2.10) alpha = intensity * 0.44;
				PushRect(x * cellW, y * cellH, cellW + 1.0, cellH + 1.0, HSV(band + m_fT * 0.12, 0.9, 1.0, alpha));
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawPlasma(float intensity)
	{
		float cw = m_fCanvasW / PLASMA_COLS;
		float ch = m_fCanvasH / PLASMA_ROWS;
		float t = m_fT;
		float midC = PLASMA_COLS * 0.5;
		float midR = PLASMA_ROWS * 0.5;
		for (int r = 0; r < PLASMA_ROWS; r++)
		{
			for (int c = 0; c < PLASMA_COLS; c++)
			{
				float dxp = c - midC;
				float dyp = r - midR;
				float rad = Math.Sqrt(dxp * dxp + dyp * dyp);
				float v = Math.Sin(c * 0.30 + t * 2.0)
				        + Math.Sin(r * 0.40 + t * 1.7)
				        + Math.Sin((c + r) * 0.20 + t * 1.3)
				        + Math.Sin(rad * 0.40 - t * 2.0);
				float hue = (v + 4.0) / 8.0 + t * 0.04;
				PushRect(c * cw, r * ch, cw + 1.0, ch + 1.0, HSV(hue, 0.75, 1.0, 0.6 * intensity));
			}
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawStarfield(float intensity)
	{
		float focal = m_fCanvasH * 0.4;
		float cx = m_fCanvasW * 0.5;
		float cy = m_fCanvasH * 0.5;
		for (int i = 0; i < STAR_COUNT; i++)
		{
			float z = m_aStarZ.Get(i) - m_fDt * 0.35;
			if (z <= 0.02)
			{
				z = 1.0;
				m_aStarX.Set(i, Math.RandomFloat(-1.0, 1.0));
				m_aStarY.Set(i, Math.RandomFloat(-1.0, 1.0));
			}
			m_aStarZ.Set(i, z);

			float sx = cx + (m_aStarX.Get(i) / z) * focal;
			float sy = cy + (m_aStarY.Get(i) / z) * focal;
			if (sx < 0 || sx >= m_fCanvasW || sy < 0 || sy >= m_fCanvasH)
				continue;

			float b = 1.0 - z;
			if (b < 0) b = 0;
			float sz = 1.0 + b * 3.0;
			int bi = (int)(b * 255.0 * intensity);
			PushRect(sx, sy, sz, sz, ARGBi(255, bi, bi, bi));
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawLogoZoomer(float intensity)
	{
		if (!m_pLogo || !m_pLogo.IsValid())
			return;

		float intro = m_fT / 20.0;
		if (intro < 0) intro = 0;
		if (intro > 1) intro = 1;
		float grow = SmoothStep(intro / 0.55);
		float exit = SmoothStep((intro - 0.58) / 0.18);
		float scale = 0.34 + grow * 0.68;
		scale = scale * (1.0 - exit * 0.70);
		float size = (m_fCanvasH * 0.46) * scale;
		float stretchX = 1.0 + Math.Sin(m_fT * 3.4) * 0.10 + exit * 0.62;
		float stretchY = 1.0 + Math.Cos(m_fT * 2.6) * 0.07 - exit * 0.28;
		float cx = m_fCanvasW * 0.5;
		float cy = m_fCanvasH * 0.39 + Math.Sin(m_fT * 1.45) * m_fCanvasH * 0.06;
		float spiral = exit * exit;
		cx = cx + Math.Cos(m_fT * 14.0) * m_fCanvasW * 0.26 * spiral;
		cy = cy - m_fCanvasH * 0.28 * spiral + Math.Sin(m_fT * 14.0) * m_fCanvasH * 0.19 * spiral;

		int a = (int)(intensity * 255.0);
		if (a < 0) a = 0; if (a > 255) a = 255;

		ImageDrawCommand img = new ImageDrawCommand();
		img.m_pTexture = m_pLogo;
		img.m_iColor = ARGBi(a, 255, 255, 255);
		img.m_iFlags = WidgetFlags.STRETCH | WidgetFlags.BLEND;
		img.m_Position = Vector(cx - size * stretchX * 0.5, cy - size * stretchY * 0.5, 0);
		img.m_Size = Vector(size * stretchX, size * stretchY, 0);
		img.m_fRotation = Math.Sin(m_fT * 1.25) * 13.0 + exit * m_fT * 360.0;
		img.m_Pivot = Vector(cx, cy, 0);                  // rotate about screen-space center
		m_aDrawCommands.Insert(img);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawScroller(float intensity)
	{
		if (!m_bScrollInit)
		{
			m_fScrollX = m_fCanvasW;
			m_bScrollInit = true;
		}

		float charW = m_fCanvasH * 0.052;
		float fontSize = m_fCanvasH * 0.075;
		float baseY = m_fCanvasH * 0.74;
		int len = SCROLL_TEXT.Length();
		float totalW = len * charW;

		m_fScrollX -= m_fDt * (m_fCanvasW * 0.28);
		if (m_fScrollX < -totalW)
			m_fScrollX = m_fCanvasW;

		for (int i = 0; i < len; i++)
		{
			float x = m_fScrollX + i * charW;
			if (x < -charW || x > m_fCanvasW)
				continue;
			string ch = SCROLL_TEXT.Substring(i, 1);
			float y = baseY + Math.Sin(m_fT * 3.0 + i * 0.4) * m_fCanvasH * 0.05;
			int col = HSV(i * 0.03 + m_fT * 0.3, 0.7, 1.0, intensity);
			PushText(ch, x, y, fontSize, col);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawMorphShape(float intensity)
	{
		float cx = m_fCanvasW * 0.5;
		float cy = m_fCanvasH * 0.43;
		float scale = m_fCanvasH * 0.40;
		float dist = 3.6;
		float localT = m_fT - 32.0;
		if (localT < 0) localT = 0;
		float segment = 7.5;
		int shapeRaw = (int)Math.Floor(localT / segment);
		int currentShape = shapeRaw - (shapeRaw / SHAPE_COUNT) * SHAPE_COUNT;
		int nextShape = currentShape + 1;
		if (nextShape >= SHAPE_COUNT)
			nextShape = 0;
		float phase = localT / segment;
		phase = phase - Math.Floor(phase);
		float blend = 0;
		if (phase > 0.58)
			blend = SmoothStep((phase - 0.58) / 0.42);

		float ay = m_fT * 1.45;
		float ax = m_fT * 1.08;
		float az = Math.Sin(m_fT * 0.42) * 0.55;

		float sx[48];
		float sy[48];
		for (int i = 0; i < MORPH_POINTS; i++)
		{
			vector a = BuildMorphTarget(currentShape, i);
			vector b = BuildMorphTarget(nextShape, i);
			vector p = Vector(
				a[0] + (b[0] - a[0]) * blend,
				a[1] + (b[1] - a[1]) * blend,
				a[2] + (b[2] - a[2]) * blend);

			float slime = 1.0 + Math.Sin(m_fT * 4.4 + i * 0.37) * 0.08;
			p[0] = p[0] * slime;
			p[1] = p[1] * slime;
			p[2] = p[2] * slime;

			vector r = RotatePoint(p, ax, ay, az);
			float pz = r[2] + dist;
			if (pz < 0.2) pz = 0.2;
			sx[i] = cx + (r[0] / pz) * scale;
			sy[i] = cy + (r[1] / pz) * scale;
		}

		float haloW = m_fCanvasH * 0.82;
		float haloH = m_fCanvasH * 0.70;
		PushRect(cx - haloW * 0.5, cy - haloH * 0.5, haloW, haloH, ARGBi((int)(86.0 * intensity), 0, 0, 0));
		PushRect(cx - haloW * 0.34, cy - haloH * 0.34, haloW * 0.68, haloH * 0.68, ARGBi((int)(72.0 * intensity), 0, 0, 0));

		int faceCol = HSV(m_fT * 0.12, 0.55, 1.0, intensity * 0.24);
		for (int rFace = 0; rFace < MORPH_ROWS - 1; rFace += 2)
		{
			for (int cFace = 0; cFace < MORPH_COLS; cFace += 2)
			{
				int p0 = rFace * MORPH_COLS + cFace;
				int cFaceNext = cFace + 1;
				if (cFaceNext >= MORPH_COLS)
					cFaceNext = 0;
				int p1 = rFace * MORPH_COLS + cFaceNext;
				int p2 = (rFace + 1) * MORPH_COLS + cFaceNext;
				int p3 = (rFace + 1) * MORPH_COLS + cFace;
				PushPoly4(sx[p0], sy[p0], sx[p1], sy[p1], sx[p2], sy[p2], sx[p3], sy[p3], faceCol);
			}
		}

		int glowCol = HSV(m_fT * 0.18 + 0.55, 0.8, 1.0, intensity * 0.48);
		int lineCol = HSV(m_fT * 0.22, 0.55, 1.0, intensity);
		float th = m_fCanvasH * 0.0048;
		for (int rr = 0; rr < MORPH_ROWS; rr++)
		{
			for (int cc = 0; cc < MORPH_COLS; cc++)
			{
				int idx = rr * MORPH_COLS + cc;
				int ccNext = cc + 1;
				if (ccNext >= MORPH_COLS)
					ccNext = 0;
				int right = rr * MORPH_COLS + ccNext;
				PushLine(sx[idx], sy[idx], sx[right], sy[right], th * 2.6, glowCol);
				PushLine(sx[idx], sy[idx], sx[right], sy[right], th, lineCol);
				if (rr < MORPH_ROWS - 1)
				{
					int down = (rr + 1) * MORPH_COLS + cc;
					PushLine(sx[idx], sy[idx], sx[down], sy[down], th * 2.6, glowCol);
					PushLine(sx[idx], sy[idx], sx[down], sy[down], th, lineCol);
				}
			}
		}

		for (int sp = 0; sp < MORPH_POINTS; sp += 5)
		{
			float spark = 3.0 + Math.Sin(m_fT * 9.0 + sp) * 2.0;
			PushRect(sx[sp] - spark * 0.5, sy[sp] - spark * 0.5, spark, spark, HSV(m_fT * 0.35 + sp * 0.02, 0.9, 1.0, intensity));
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawImpossibleCube(float intensity)
	{
		float cx = m_fCanvasW * 0.72;
		float cy = m_fCanvasH * 0.34;
		float s = m_fCanvasH * 0.13;
		float wobble = Math.Sin(m_fT * 1.8) * s * 0.12;
		float x0 = cx - s;
		float y0 = cy - s * 0.62;
		float x1 = cx + s;
		float y1 = cy - s * 0.62;
		float x2 = cx + s * 1.45;
		float y2 = cy;
		float x3 = cx;
		float y3 = cy + s * 0.62;
		float x4 = cx - s * 1.45;
		float y4 = cy;

		int shadow = HSV(0.08 + m_fT * 0.05, 0.7, 1.0, intensity * 0.20);
		int line = HSV(0.10 + m_fT * 0.09, 0.65, 1.0, intensity * 0.92);
		float th = m_fCanvasH * 0.005;

		PushLine(x0 + wobble, y0, x1, y1 - wobble, th * 3.0, shadow);
		PushLine(x1, y1 - wobble, x2, y2, th * 3.0, shadow);
		PushLine(x2, y2, x3 - wobble, y3, th * 3.0, shadow);
		PushLine(x3 - wobble, y3, x4, y4, th * 3.0, shadow);
		PushLine(x4, y4, x0 + wobble, y0, th * 3.0, shadow);

		PushLine(x0 + wobble, y0, x1, y1 - wobble, th, line);
		PushLine(x1, y1 - wobble, x2, y2, th, line);
		PushLine(x2, y2, x3 - wobble, y3, th, line);
		PushLine(x3 - wobble, y3, x4, y4, th, line);
		PushLine(x4, y4, x0 + wobble, y0, th, line);

		float inner = s * 0.52;
		PushLine(cx - inner, cy - inner * 0.40, cx + inner, cy - inner * 0.40, th, line);
		PushLine(cx + inner, cy - inner * 0.40, cx + inner * 1.45, cy + inner * 0.10, th, line);
		PushLine(cx + inner * 1.45, cy + inner * 0.10, cx + inner * 0.08, cy + inner * 0.58, th, line);
		PushLine(cx + inner * 0.08, cy + inner * 0.58, cx - inner * 1.20, cy + inner * 0.08, th, line);
		PushLine(cx - inner * 1.20, cy + inner * 0.08, cx - inner, cy - inner * 0.40, th, line);

		PushLine(x0 + wobble, y0, cx + inner * 1.45, cy + inner * 0.10, th, line);
		PushLine(x2, y2, cx - inner * 1.20, cy + inner * 0.08, th, line);
		PushLine(x3 - wobble, y3, cx + inner, cy - inner * 0.40, th, line);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawNeonGrid(float intensity)
	{
		float horizon = m_fCanvasH * 0.55;
		float cx = m_fCanvasW * 0.5;
		int linesH = 14;
		int linesV = 16;
		int colH = HSV(0.50, 0.9, 1.0, 0.8 * intensity);   // cyan
		int colV = HSV(0.85, 0.9, 1.0, 0.8 * intensity);   // magenta
		float th = m_fCanvasH * 0.003;

		float scroll = m_fT * 0.5;
		scroll = scroll - Math.Floor(scroll);
		for (int i = 0; i < linesH; i++)
		{
			float frac = (i + scroll) / linesH;
			if (frac >= 1.0) frac -= 1.0;
			float yy = horizon + (frac * frac) * (m_fCanvasH - horizon);
			PushLine(0, yy, m_fCanvasW, yy, th, colH);
		}
		for (int j = 0; j <= linesV; j++)
		{
			float fx = (j / (float)linesV) * 2.0 - 1.0;
			float bx = cx + fx * m_fCanvasW * 0.5;
			PushLine(bx, m_fCanvasH, cx, horizon, th, colV);
		}
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawFinaleFlash(float intensity)
	{
		// Soft beat-synced colour bloom (no harsh white flash): low-alpha hue-cycling wash.
		float beat = m_fT * (CRACKTRO_BPM / 60.0);
		float bf = beat - Math.Floor(beat);
		float pulse = 1.0 - bf;
		pulse = pulse * pulse;
		float a = pulse * 0.16 * intensity;
		PushRect(0, 0, m_fCanvasW, m_fCanvasH, HSV(m_fT * 0.5, 0.85, 1.0, a));
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawTitle(float intensity)
	{
		string t = "ARGH";
		float fs = m_fCanvasH * 0.18;
		float tw = t.Length() * fs * 0.5;
		int col = HSV(m_fT * 0.5, 0.85, 1.0, intensity);
		PushText(t, m_fCanvasW * 0.5 - tw * 0.5, m_fCanvasH * 0.40, fs, col);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawScanlines()
	{
		int step = 4;
		for (int y = 0; y < m_fCanvasH; y += step)
			PushRect(0, y, m_fCanvasW, 1.0, 0x33000000);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawCreditsVignette()
	{
		float fade = SmoothStep((m_fT - CREDITS_START) / 3.0);
		PushRect(m_fCanvasW * 0.12, 0, m_fCanvasW * 0.76, m_fCanvasH, ARGBi((int)(95.0 * fade), 0, 0, 0));
		PushRect(0, 0, m_fCanvasW, m_fCanvasH * 0.10, ARGBi((int)(90.0 * fade), 0, 0, 0));
		PushRect(0, m_fCanvasH * 0.90, m_fCanvasW, m_fCanvasH * 0.10, ARGBi((int)(110.0 * fade), 0, 0, 0));
	}

	//------------------------------------------------------------------------------------------------
	protected void UpdateCreditsRoll()
	{
		if (!m_wCreditsRoll)
			return;

		if (!m_bCreditsTextInit)
		{
			m_wCreditsRoll.SetText(GetCreditsText());
			m_bCreditsTextInit = true;
		}

		WorkspaceWidget ws = GetGame().GetWorkspace();
		if (!ws)
			return;

		float font = m_fCanvasH * 0.030;
		if (font < 18.0) font = 18.0;
		if (font > 34.0) font = 34.0;

		float rollW = m_fCanvasW * 0.70;
		float rollH = m_fCanvasH * 3.80;
		float rollX = m_fCanvasW * 0.5 - rollW * 0.5;
		float startY = m_fCanvasH * 1.05;
		float endY = -rollH - m_fCanvasH * 0.08;
		float denom = CRACKTRO_DURATION - CREDITS_START;
		if (denom < 1.0) denom = 1.0;
		float p = (m_fT - CREDITS_START) / denom;
		if (p < 0) p = 0;
		if (p > 1) p = 1;
		float rollY = startY + (endY - startY) * p;
		float alpha = SmoothStep((m_fT - CREDITS_START) / 2.0);

		if (m_fT < CREDITS_START)
		{
			m_wCreditsRoll.SetVisible(false);
			return;
		}

		m_wCreditsRoll.SetVisible(true);
		m_wCreditsRoll.SetOpacity(alpha);
		m_wCreditsRoll.SetExactFontSize((int)font);
		FrameSlot.SetPos(m_wCreditsRoll, ws.DPIUnscale(rollX), ws.DPIUnscale(rollY));
		FrameSlot.SetSize(m_wCreditsRoll, ws.DPIUnscale(rollW), ws.DPIUnscale(rollH));
	}

	//------------------------------------------------------------------------------------------------
	protected string GetCreditsText()
	{
		string text = "CREDITS\n\n";
		text += "Music recovered from a corrupted Cold War floppy disk found inside a broken FIA arcade cabinet.\n\n";
		text += "Built in honour of HorribleGoat, who asked the only question that mattered:\n";
		text += "\"Can it play DOOM?\"\n\n";
		text += "Darc approved this, somehow.\n\n";
		text += "Drift just wanted arcade games, which was honestly the most reasonable request in the entire operation.\n\n";
		text += "Sentry is probably sitting there wondering why I am doing any of this instead of making more Tiberian Genesis stuff already. Fair point. ";
		text += "The Tiberium must spread, but apparently first it needed a Cold War arcade machine.\n\n";
		text += "This project was proudly made instead of doing the smart thing and continuing work on the drone. Procrastination remains one of humanity's greatest engines of innovation.\n\n";
		text += "It was also made instead of finishing the horse and animal systems, because apparently giving life to creatures in Enfusion was less urgent ";
		text += "than seeing how far I could bully .layout files into pretending they were a game engine.\n\n";
		text += "Additional engineering by:\n";
		text += "One sleep-deprived bloke arguing with Arma Reforger .layout files\n";
		text += "Three broken widgets\n";
		text += "A menu system held together with hope\n";
		text += "And whatever tiny amount of UI juice could still be squeezed out of Enfusion before it started fighting back\n\n";
		text += "Special thanks to:\n";
		text += "The squad leader who said \"hold fire\" after everyone fired\n";
		text += "The medic who arrived 14 minutes too late\n";
		text += "The pilot who absolutely meant to land like that\n";
		text += "And the one AI soldier still walking into a wall since 1985\n\n";
		text += "No civilians were harmed during production.\n";
		text += "The same cannot be said for the UI editor.";
		return text;
	}

	//------------------------------------------------------------------------------------------------
	protected vector BuildMorphTarget(int mode, int idx)
	{
		int row = idx / MORPH_COLS;
		int col = idx - row * MORPH_COLS;
		float u = col / (float)MORPH_COLS;
		float v = row / (float)(MORPH_ROWS - 1);
		float theta = u * Math.PI2;
		float phi = -Math.PI * 0.5 + v * Math.PI;
		float cp = Math.Cos(phi);
		float dx = Math.Cos(theta) * cp;
		float dy = Math.Sin(phi);
		float dz = Math.Sin(theta) * cp;

		if (mode == SHAPE_SPHERE_LATTICE)
			return Vector(dx, dy, dz);

		if (mode == SHAPE_CONE)
		{
			float radius = (1.0 - v) * 1.05;
			return Vector(Math.Cos(theta) * radius, v * 2.0 - 1.0, Math.Sin(theta) * radius);
		}

		if (mode == SHAPE_PYRAMID)
		{
			float square = Math.Max(Math.AbsFloat(Math.Cos(theta)), Math.AbsFloat(Math.Sin(theta)));
			if (square < 0.01) square = 0.01;
			float pr = (1.0 - v) * 1.08;
			return Vector((Math.Cos(theta) / square) * pr, v * 2.0 - 1.0, (Math.Sin(theta) / square) * pr);
		}

		if (mode == SHAPE_SUPERELLIPSOID)
		{
			float box = 0.70 + 0.30 * Math.Sin(theta * 4.0 + m_fT * 1.2);
			float sx = CurveSigned(dx, box);
			float sy = CurveSigned(dy, 0.45);
			float sz = CurveSigned(dz, box);
			return Vector(sx, sy, sz);
		}

		if (mode == SHAPE_IMPOSSIBLE_CUBE)
		{
			vector cube = BuildMorphTarget(SHAPE_CUBE, idx);
			float skew = Math.Sin(col * 1.7 + row * 0.9) * 0.22;
			cube[0] = cube[0] + cube[1] * 0.38 + skew;
			cube[2] = cube[2] - cube[0] * 0.18 + Math.Sin(m_fT + idx) * 0.08;
			return cube;
		}

		if (mode == SHAPE_NESTED_POLYHEDRA)
		{
			int rowParity = row - (row / 2) * 2;
			float ring = 0.45 + 0.55 * (rowParity + 1) * 0.5;
			int sideOffset = col - (col / 5) * 5;
			float sides = 3.0 + sideOffset;
			float snap = Math.Floor(u * sides) / sides * Math.PI2;
			float pulse = 0.75 + Math.Sin(m_fT * 1.6 + idx * 0.4) * 0.22;
			return Vector(Math.Cos(snap) * ring * pulse, (v - 0.5) * 1.8, Math.Sin(snap) * ring * pulse);
		}

		float maxAxis = Math.Max(Math.AbsFloat(dx), Math.Max(Math.AbsFloat(dy), Math.AbsFloat(dz)));
		if (maxAxis < 0.01) maxAxis = 0.01;
		return Vector(dx / maxAxis, dy / maxAxis, dz / maxAxis);
	}

	//------------------------------------------------------------------------------------------------
	protected vector RotatePoint(vector p, float ax, float ay, float az)
	{
		float sinY = Math.Sin(ay);
		float cosY = Math.Cos(ay);
		float x1 = p[0] * cosY + p[2] * sinY;
		float z1 = -p[0] * sinY + p[2] * cosY;

		float sinX = Math.Sin(ax);
		float cosX = Math.Cos(ax);
		float y1 = p[1] * cosX - z1 * sinX;
		float z2 = p[1] * sinX + z1 * cosX;

		float sinZ = Math.Sin(az);
		float cosZ = Math.Cos(az);
		float x2 = x1 * cosZ - y1 * sinZ;
		float y2 = x1 * sinZ + y1 * cosZ;
		return Vector(x2, y2, z2);
	}

	//------------------------------------------------------------------------------------------------
	protected float CurveSigned(float v, float amount)
	{
		float a = Math.AbsFloat(v);
		float curved = a * (1.0 + amount) / (amount + a);
		if (v < 0)
			return -curved;
		return curved;
	}

	//------------------------------------------------------------------------------------------------
	protected float BlobField(float x, float y, float cx, float cy, float strength)
	{
		float dx = x - cx;
		float dy = y - cy;
		float d = dx * dx + dy * dy + 0.001;
		return strength / d;
	}

	//------------------------------------------------------------------------------------------------
	protected int Reverse5(int v)
	{
		int result = 0;
		int value = v;
		for (int i = 0; i < 5; i++)
		{
			int bit = value - (value / 2) * 2;
			result = result * 2 + bit;
			value = value / 2;
		}
		return result - (result / 32) * 32;
	}

	//------------------------------------------------------------------------------------------------
	protected vector BuildBobLogoTarget(int idx)
	{
		for (int attempt = 0; attempt < 36; attempt++)
		{
			int seed = idx + attempt * BOB_COUNT;
			float nx = SeedRand01(seed, 21);
			float ny = SeedRand01(seed, 22);
			if (LogoMaskPoint(nx, ny))
			{
				float wx = (nx - 0.5) * 3.05;
				float wy = (ny - 0.48) * 1.62;
				float wz = Math.Sin(idx * 0.31) * 0.26 + (SeedRand01(seed, 23) - 0.5) * 0.18;
				return Vector(wx, wy, wz);
			}
		}

		float a = SeedRand01(idx, 24) * Math.PI2;
		float r = 0.55 + SeedRand01(idx, 25) * 0.75;
		return Vector(Math.Cos(a) * r, (SeedRand01(idx, 26) - 0.5) * 0.8, Math.Sin(a) * r);
	}

	//------------------------------------------------------------------------------------------------
	protected float SeedRand01(int seed, int salt)
	{
		float v = Math.Sin(seed * 12.9898 + salt * 78.233) * 43758.5453;
		v = v - Math.Floor(v);
		if (v < 0)
			v = v + 1.0;
		return v;
	}

	//------------------------------------------------------------------------------------------------
	protected int RotoTextureColor(float u, float v, float r2, float intensity)
	{
		float wu = WrapFloat(u);
		float wv = WrapFloat(v);
		int tx = (int)Math.Floor(wu * 12.0);
		int ty = (int)Math.Floor(wv * 12.0);
		int parity = WrapInt(tx + ty, 2);
		float fu = WrapFloat(wu * 12.0);
		float fv = WrapFloat(wv * 12.0);
		float edge = 0.0;
		if (fu < 0.08 || fu > 0.92 || fv < 0.08 || fv > 0.92)
			edge = 1.0;

		float sat = 0.62;
		float val = 0.42;
		if (parity == 1)
			val = 0.68;
		if (edge > 0.5)
			val = 1.0;
		if (LogoMaskPoint(wu, wv))
		{
			sat = 0.20;
			val = 1.0;
		}

		float fade = 1.0 - r2 * 0.11;
		fade = ClampFloat(fade, 0.25, 1.0);
		float alpha = (0.32 + edge * 0.20) * intensity * fade;
		return HSV(wu * 0.18 + wv * 0.36 + m_fT * 0.06, sat, val, alpha);
	}

	//------------------------------------------------------------------------------------------------
	protected int TunnelTextureColor(float u, float v, float dist, float intensity)
	{
		float wu = WrapFloat(u);
		float wv = WrapFloat(v);
		int ring = (int)Math.Floor(wv * 18.0);
		int spoke = (int)Math.Floor(wu * 14.0);
		int parity = WrapInt(ring + spoke, 2);
		float fu = WrapFloat(wu * 14.0);
		float fv = WrapFloat(wv * 18.0);
		float grid = 0.0;
		if (fu < 0.055 || fu > 0.945 || fv < 0.060 || fv > 0.940)
			grid = 1.0;

		float depth = ClampFloat(dist * 1.55, 0.0, 1.0);
		float alpha = intensity * (0.18 + depth * 0.42 + grid * 0.24);
		float val = 0.28 + depth * 0.36;
		if (parity == 1)
			val = val + 0.14;
		if (grid > 0.5)
			val = 1.0;
		return HSV(wu * 0.24 + wv * 0.08 + m_fT * 0.035, 0.72 - depth * 0.28, val, alpha);
	}

	//------------------------------------------------------------------------------------------------
	protected bool LogoMaskPoint(float x, float y)
	{
		x = WrapFloat(x);
		y = WrapFloat(y);

		if (y >= 0.20 && y <= 0.56)
		{
			float ly = (y - 0.20) / 0.36;
			if (x >= 0.12 && x <= 0.29)
				return LetterMask(0, (x - 0.12) / 0.17, ly);
			if (x >= 0.31 && x <= 0.48)
				return LetterMask(1, (x - 0.31) / 0.17, ly);
			if (x >= 0.50 && x <= 0.67)
				return LetterMask(2, (x - 0.50) / 0.17, ly);
			if (x >= 0.70 && x <= 0.87)
				return LetterMask(3, (x - 0.70) / 0.17, ly);
		}

		if (y >= 0.66 && y <= 0.79)
		{
			float lx = (x - 0.13) / 0.74;
			float ly2 = (y - 0.66) / 0.13;
			if (lx >= 0.0 && lx <= 1.0)
				return SmallLogoMask(lx, ly2);
		}

		return false;
	}

	//------------------------------------------------------------------------------------------------
	protected bool LetterMask(int letter, float x, float y)
	{
		if (x < 0 || x > 1 || y < 0 || y > 1)
			return false;

		bool left = x < 0.16;
		bool right = x > 0.84;
		bool top = y < 0.15;
		bool mid = y > 0.42 && y < 0.56;
		bool bottom = y > 0.84;

		if (letter == 0)
			return left || right || top || mid;

		if (letter == 1)
		{
			bool upperRight = right && y < 0.56;
			bool leg = x > 0.50 && y > 0.48 && Math.AbsFloat((x - 0.50) - (y - 0.48)) < 0.15;
			return left || top || mid || upperRight || leg;
		}

		if (letter == 2)
		{
			bool lowerRight = right && y > 0.48;
			bool bite = x > 0.52 && y > 0.42 && y < 0.58;
			return left || top || bottom || lowerRight || bite;
		}

		return left || right || mid;
	}

	//------------------------------------------------------------------------------------------------
	protected bool SmallLogoMask(float x, float y)
	{
		if (y < 0.18 || y > 0.82)
			return false;

		int cell = (int)Math.Floor(x * 34.0);
		int row = (int)Math.Floor(y * 5.0);
		int gate = WrapInt(cell + row * 3, 5);
		if (gate == 0)
			return false;

		if (row == 0 || row == 4)
			return true;

		int gap = WrapInt(cell, 7);
		return gap != 3;
	}

	//------------------------------------------------------------------------------------------------
	protected float PseudoAngle(float x, float y)
	{
		float ax = Math.AbsFloat(x);
		float ay = Math.AbsFloat(y);
		float denom = ax + ay + 0.0001;
		float q = ay / denom;
		if (x >= 0)
		{
			if (y >= 0)
				return q * 0.25;
			return 1.0 - q * 0.25;
		}

		if (y >= 0)
			return 0.5 - q * 0.25;
		return 0.5 + q * 0.25;
	}

	//------------------------------------------------------------------------------------------------
	protected int WrapInt(int value, int limit)
	{
		if (limit <= 0)
			return 0;
		int wrapped = value - (value / limit) * limit;
		if (wrapped < 0)
			wrapped = wrapped + limit;
		return wrapped;
	}

	//------------------------------------------------------------------------------------------------
	protected float WrapFloat(float value)
	{
		float wrapped = value - Math.Floor(value);
		if (wrapped < 0)
			wrapped = wrapped + 1.0;
		return wrapped;
	}

	//------------------------------------------------------------------------------------------------
	protected float ClampFloat(float value, float lo, float hi)
	{
		if (value < lo)
			return lo;
		if (value > hi)
			return hi;
		return value;
	}

	//------------------------------------------------------------------------------------------------
	protected float SmoothStep(float x)
	{
		if (x < 0) x = 0;
		if (x > 1) x = 1;
		return x * x * (3.0 - 2.0 * x);
	}

	//------------------------------------------------------------------------------------------------
	protected float TunnelShapeRadius(float angle, int mode)
	{
		if (mode == 1)
			return PolygonRadius(angle, 4, Math.PI * 0.25);
		if (mode == 2)
			return PolygonRadius(angle, 3, -Math.PI * 0.5);
		if (mode == 3)
			return PolygonRadius(angle, 6, Math.PI * 0.16);
		return 1.0;
	}

	//------------------------------------------------------------------------------------------------
	protected float PolygonRadius(float angle, int sides, float rotation)
	{
		float sector = Math.PI2 / sides;
		float a = angle + rotation;
		a = a - Math.Floor(a / sector) * sector;
		a = a - sector * 0.5;
		float denom = Math.Cos(a);
		if (denom < 0.08)
			denom = 0.08;
		return Math.Cos(sector * 0.5) / denom;
	}

	//============================================================================================
	// DRAW PRIMITIVES + HELPERS
	//============================================================================================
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
	protected void PushLine(float x0, float y0, float x1, float y1, float width, int color)
	{
		LineDrawCommand ln = new LineDrawCommand();
		ln.m_iColor = color;
		ln.m_fWidth = width;
		ln.m_Vertices = new array<float>();
		ln.m_Vertices.Insert(x0); ln.m_Vertices.Insert(y0);
		ln.m_Vertices.Insert(x1); ln.m_Vertices.Insert(y1);
		m_aDrawCommands.Insert(ln);
	}

	//------------------------------------------------------------------------------------------------
	protected void PushPoly4(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, int color)
	{
		PolygonDrawCommand poly = new PolygonDrawCommand();
		poly.m_iColor = color;
		poly.m_Vertices = new array<float>();
		poly.m_Vertices.Insert(x0); poly.m_Vertices.Insert(y0);
		poly.m_Vertices.Insert(x1); poly.m_Vertices.Insert(y1);
		poly.m_Vertices.Insert(x2); poly.m_Vertices.Insert(y2);
		poly.m_Vertices.Insert(x3); poly.m_Vertices.Insert(y3);
		m_aDrawCommands.Insert(poly);
	}

	//------------------------------------------------------------------------------------------------
	protected void DrawPolygonRing(float cx, float cy, float radius, int sides, float angle, int color, float width)
	{
		if (sides < 3)
			return;

		float firstX = 0;
		float firstY = 0;
		float prevX = 0;
		float prevY = 0;
		for (int i = 0; i < sides; i++)
		{
			float a = angle + (i / (float)sides) * Math.PI2;
			float r = radius;
			int vertexParity = i - (i / 2) * 2;
			if ((sides == 5 || sides == 8) && vertexParity != 0)
				r = radius * 0.68;
			float x = cx + Math.Cos(a) * r;
			float y = cy + Math.Sin(a) * r;
			if (i == 0)
			{
				firstX = x;
				firstY = y;
			}
			else
			{
				PushLine(prevX, prevY, x, y, width, color);
			}
			prevX = x;
			prevY = y;
		}
		PushLine(prevX, prevY, firstX, firstY, width, color);
	}

	//------------------------------------------------------------------------------------------------
	// Filled square centred at (cx,cy), half-extent 'half', rotated by 'ang' radians.
	protected void PushQuadRot(float cx, float cy, float half, float ang, int color)
	{
		float s = Math.Sin(ang);
		float c = Math.Cos(ang);
		float xs[4];
		float ys[4];
		xs[0] = -half; ys[0] = -half;
		xs[1] =  half; ys[1] = -half;
		xs[2] =  half; ys[2] =  half;
		xs[3] = -half; ys[3] =  half;

		PolygonDrawCommand poly = new PolygonDrawCommand();
		poly.m_iColor = color;
		poly.m_Vertices = new array<float>();
		for (int i = 0; i < 4; i++)
		{
			float rx = xs[i] * c - ys[i] * s;
			float ry = xs[i] * s + ys[i] * c;
			poly.m_Vertices.Insert(cx + rx);
			poly.m_Vertices.Insert(cy + ry);
		}
		m_aDrawCommands.Insert(poly);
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
	protected int ARGBi(int a, int r, int g, int b)
	{
		if (a < 0) a = 0; if (a > 255) a = 255;
		if (r < 0) r = 0; if (r > 255) r = 255;
		if (g < 0) g = 0; if (g > 255) g = 255;
		if (b < 0) b = 0; if (b > 255) b = 255;
		return (a << 24) | (r << 16) | (g << 8) | b;
	}

	//------------------------------------------------------------------------------------------------
	// h wraps 0..1, s/v/alpha in 0..1.
	protected int HSV(float h, float s, float v, float alpha)
	{
		h = h - Math.Floor(h);
		float i = Math.Floor(h * 6.0);
		float f = h * 6.0 - i;
		float p = v * (1.0 - s);
		float q = v * (1.0 - f * s);
		float tt = v * (1.0 - (1.0 - f) * s);
		float r = 0; float g = 0; float b = 0;
		int iiRaw = (int)i;
		int ii = iiRaw - (iiRaw / 6) * 6;
		if (ii < 0) ii += 6;
		if (ii == 0)      { r = v;  g = tt; b = p; }
		else if (ii == 1) { r = q;  g = v;  b = p; }
		else if (ii == 2) { r = p;  g = v;  b = tt; }
		else if (ii == 3) { r = p;  g = q;  b = v; }
		else if (ii == 4) { r = tt; g = p;  b = v; }
		else              { r = v;  g = p;  b = q; }
		return ARGBi((int)(alpha * 255.0), (int)(r * 255.0), (int)(g * 255.0), (int)(b * 255.0));
	}

	//------------------------------------------------------------------------------------------------
	// Envelope: 0 before start, ramps in over fadeIn, holds 1, ramps out over fadeOut ending at end.
	protected float Ramp(float t, float start, float fadeIn, float end, float fadeOut)
	{
		if (t < start || t > end)
			return 0;
		float a = 1.0;
		if (t < start + fadeIn)
			a = (t - start) / fadeIn;
		if (t > end - fadeOut)
		{
			float b = (end - t) / fadeOut;
			if (b < a) a = b;
		}
		if (a < 0) a = 0;
		if (a > 1) a = 1;
		return a;
	}
}
