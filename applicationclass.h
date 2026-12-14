#pragma once
////////////////////////////////////////////////////////////////////////////////
// Filename: applicationclass.h
////////////////////////////////////////////////////////////////////////////////

///////////////////////
// MY CLASS INCLUDES //
///////////////////////
#include "d3dclass.h"
#include "cameraclass.h"
#include "modelclass.h"
#include "lightclass.h"
#include "inputclass.h"
#include "shadermanagerclass.h"
#include "fontclass.h"
#include "textclass.h"
// #include "modellistclass.h"
#include "timerclass.h"
#include "positionclass.h"
#include "frustumclass.h"
#include "rendertextureclass.h"
#include "displayplaneclass.h"

//////////////
// INCLUDES //
//////////////
#include <windows.h>

/////////////
// GLOBALS //
/////////////
const bool FULL_SCREEN = false;
const bool VSYNC_ENABLED = true;
const float SCREEN_DEPTH = 1000.0f;
const float SCREEN_NEAR = 0.3f;


////////////////////////////////////////////////////////////////////////////////
// Class name: ApplicationClass
////////////////////////////////////////////////////////////////////////////////
class ApplicationClass
{
public:
	ApplicationClass();
	ApplicationClass(const ApplicationClass&);
	~ApplicationClass();

	bool Initialize(int, int, HWND);
	void Shutdown();
	bool Frame(InputClass*);

private:
	bool Render(/*float, float, float*/);
	// bool UpdateRenderCountString(int);
	// bool RenderSceneToTexture(float);
	bool RenderReflectionToTexture();
	bool RenderRefractionToTexture();
private:
	D3DClass* m_Direct3D;
	CameraClass* m_Camera;
	ModelClass* m_GroundModel, *m_WallModel, *m_BathModel, *m_WaterModel;
	LightClass* m_Light;
	ShaderManagerClass* m_ShaderManager;
	// FontClass* m_Font;
	
	// TextClass* m_RenderCountString;
	// ModelListClass* m_ModelList;
	// TimerClass* m_Timer;
	// PositionClass* m_Position;
	// FrustumClass* m_Frustum;
	XMMATRIX m_baseViewMatrix;
	RenderTextureClass* m_ReflectionTexture, *m_RefractionTexture;
	// DisplayPlaneClass* m_DisplayPlane;
	float m_modelPositionZ;
	float m_waterTranslation;
	float m_waterHeight;
};