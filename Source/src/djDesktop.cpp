//---------------------------------------------------------------------------
// djDesktop.cpp
//
// Copyright (C) 2001-2004 David Joffe
// http://www.scorpioncity.com/
//---------------------------------------------------------------------------

#include "djDesktop.h"
#include "djSettings.h"

CdjDesktop *g_pScreen = NULL;

#define SETTING_FULLSCREENMODE	"DesktopFullScreenMode"
#define SETTING_SHOWDEBUGINFO	"DesktopShowDebugInfo"

CdjDesktop::CdjDesktop()
{
	g_Settings.SetDefaultSettingBool(SETTING_FULLSCREENMODE, false);
	m_bFullScreen = g_Settings.GetSettingBool(SETTING_FULLSCREENMODE);
	g_Settings.SetDefaultSettingBool(SETTING_SHOWDEBUGINFO, false);
	m_bShowDebugInfo = g_Settings.GetSettingBool(SETTING_SHOWDEBUGINFO);
	m_nMouseX = 0;
	m_nMouseY = 0;
	m_nMouseXPrev = 0;
	m_nMouseYPrev = 0;
	m_nMouseButtons = 0;
	m_pSurface = NULL;
	m_pCursor = NULL;
	m_pFont = NULL;
	m_pFont8x13 = NULL;
	m_bRunning = true;
	m_bShowCursor = true;
	m_fFPS = 0;
}

CdjDesktop::~CdjDesktop()
{
	Destroy();
}

bool CdjDesktop::Initialize()
{
	InitSurface();
	if (m_pSurface==NULL)
		return false;

	m_pFont = new CdjFont;
	m_pFont->LoadFont("data/font.bmp", 8, 8);
	m_pFont8x13 = new CdjFont;
	m_pFont8x13->LoadFont("data/font8x13bold.bmp", 8, 13);
	
	// Disable built-in mouse cursor
	SDL_HideCursor();

	SetName("Desktop");
	
	return LoadMouseCursor("data/cursor.bmp");
}

bool CdjDesktop::LoadMouseCursor(const char *szFilename)
{
	SDL_Surface *pSurface = SDL_LoadBMP(szFilename);
	if (pSurface!=NULL)
	{
		SDL_SetSurfaceColorKey(pSurface, SDL_SRCCOLORKEY|SDL_RLEACCEL, SDL_MapSurfaceRGB(pSurface, 255, 0, 255));
		m_pCursor = SDL_DisplayFormat(pSurface);
		SDL_DestroySurface(pSurface);
		return true;
	}
	return false;
}

bool CdjDesktop::Destroy()
{
	if (m_pCursor!=NULL) SDL_DestroySurface(m_pCursor);
	m_pCursor = NULL;
	djDEL(m_pFont8x13);
	djDEL(m_pFont);
	return true;
}

bool CdjDesktop::OnEvent(SDL_Event &Event, SDLMod ModState)
{
	if (Event.type == SDL_EVENT_QUIT)
	{
		m_bRunning = false;
		return true;
	}

	if (Event.type == SDL_EVENT_MOUSE_MOTION)
	{
		g_pScreen->SetMousePos(Event.motion.x, Event.motion.y);
		UpdateMouseAll(this);
	}
	
	if (Event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
	{
		switch (Event.button.button)
		{
		case SDL_BUTTON_LEFT:	m_nMouseButtons |= 1; break;
		case SDL_BUTTON_MIDDLE:	m_nMouseButtons |= 2; break;
		case SDL_BUTTON_RIGHT:	m_nMouseButtons |= 4; break;
		}
		UpdateMouseButtonDownAll(this, Event.button.button);
	}
	if (Event.type == SDL_EVENT_MOUSE_BUTTON_UP)
	{
		UpdateMouseButtonUpAll(this, Event.button.button);
		switch (Event.button.button)
		{
		case SDL_BUTTON_LEFT:	m_nMouseButtons &= ~1; break;
		case SDL_BUTTON_MIDDLE:	m_nMouseButtons &= ~2; break;
		case SDL_BUTTON_RIGHT:	m_nMouseButtons &= ~4; break;
		}
	}
	
	if (Event.type == SDL_EVENT_KEY_DOWN)
	{
		if (Event.key.type == SDL_EVENT_KEY_DOWN)
		{
			switch (Event.key.key)
			{
			case SDLK_TAB:
				{
					// Ctrl+TAB - toggle debug info
					// FIXME: Ctrl doesn't have to be down??
					if ((ModState & SDL_KMOD_RCTRL) || (ModState & SDL_KMOD_LCTRL))
					{
						m_bShowDebugInfo = !m_bShowDebugInfo;
						g_Settings.SetSettingBool(SETTING_SHOWDEBUGINFO, m_bShowDebugInfo);
						(m_bShowDebugInfo ) ? SDL_ShowCursor() : SDL_HideCursor();
						return true;
					}
				}
				break;
			case SDLK_ESCAPE: m_bRunning = false; return true; // "Are you sure?" "yes".
			case SDLK_RETURN:
				{
					// Alt+enter - toggle fullscreen
					if ((ModState & SDL_KMOD_RALT) || (ModState & SDL_KMOD_LALT))
					{
						SetFullScreen(!m_bFullScreen);
						InitSurface();
						return true;
					}
				}
				break;
			default: // gcc, stop whining about unhandled enum values.
				break;
			}
		}
	}
	return false;
}

void CdjDesktop::SetFullScreen(bool bFullScreen)
{
	m_bFullScreen = bFullScreen;
	g_Settings.SetSettingBool(SETTING_FULLSCREENMODE, m_bFullScreen);
}

int CdjDesktop::InitSurface()
{
	if (m_pSurface!=NULL) SDL_DestroySurface(m_pSurface);

	const int nWIDTH = 800;
	const int nHEIGHT = 600;
	const int nDEPTH = 32;

	if (m_bFullScreen)
	{
		m_pSurface = SDL_SetVideoMode(nWIDTH, nHEIGHT, nDEPTH, SDL_HWSURFACE|SDL_DOUBLEBUF|SDL_FULLSCREEN);
		// If failed, try some more conservative options ..
		if (m_pSurface==NULL)
		{
			m_pSurface = SDL_SetVideoMode(nWIDTH, nHEIGHT, nDEPTH, SDL_SWSURFACE|SDL_DOUBLEBUF|SDL_FULLSCREEN);
			if (m_pSurface==NULL)
			{
				SetFullScreen(false);
				m_pSurface = SDL_SetVideoMode(nWIDTH, nHEIGHT, nDEPTH, SDL_SWSURFACE);
			}
		}
	}
	else
	{
		m_pSurface = SDL_SetVideoMode(nWIDTH, nHEIGHT, nDEPTH, SDL_HWSURFACE|SDL_DOUBLEBUF);
		if (m_pSurface==NULL)
			m_pSurface = SDL_SetVideoMode(nWIDTH, nHEIGHT, nDEPTH, SDL_SWSURFACE|SDL_DOUBLEBUF);
	}
	SetSize(nWIDTH, nHEIGHT);
	return 0;
}

bool CdjDesktop::Update(float dt)
{
	
	return true;
}

bool CdjDesktop::UpdateAfter(float dt)
{
	m_fFPS = 1.0f / (dt<0.001f ? 0.001f : dt);
		
	return true;
}

void CdjDesktop::DrawWidgetDebugInfo(CdjItem *pItem, int nScreenX, int nScreenY)
{
	// This
	//djLog("%s (%d,%d) (%d,%d %d,%d)", pItem->GetName()?pItem->GetName():"UNNAMED", nScreenX, nScreenY, pItem->m_nX, pItem->m_nY, pItem->m_nW, pItem->m_nH);
	if (pItem->m_nW>0 && pItem->m_nH>0)
	{
		djDrawRect(m_pSurface, nScreenX, nScreenY, pItem->m_nW, pItem->m_nH, SDL_MapSurfaceRGB(m_pSurface, 255,255,255));
	}

	// Children
	for ( UINT i=0; i<pItem->GetNumChildren(); i++ )
	{
		CdjItem *pChild = pItem->GetChild(i);
		DrawWidgetDebugInfo(pChild, nScreenX + pChild->m_nX, nScreenY + pChild->m_nY);
	}
}

void CdjDesktop::Draw(SDL_Surface *pSurface, int nX, int nY)
{
	// Clear background
	djDrawFilledRect(pSurface, nX, nY, m_nW, m_nH, SDL_MapSurfaceRGB(pSurface,0,0,0));
}

void CdjDesktop::DrawAll()
{
	CdjItem::DrawAll(m_pSurface, 0, 0);

	if (m_bShowDebugInfo)
	{
		// FPS indicator
		char sbuf[1024];
		sprintf(sbuf, "%.2f", m_fFPS);
		m_pFont->DrawText(m_pSurface, 2, 2, sbuf);
		DrawWidgetDebugInfo(this);
	}
}
