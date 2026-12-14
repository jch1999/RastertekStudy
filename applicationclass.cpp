////////////////////////////////////////////////////////////////////////////////
// Filename: applicationclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "applicationclass.h"

#include "lightshaderclass.h"


ApplicationClass::ApplicationClass()
{
	m_Direct3D = 0;
	m_Camera = 0;
	m_Light = 0;
	m_ShaderManager = 0;
	
	// m_Font = 0;
	// m_RenderCountString = 0;
	m_GroundModel = 0, m_WallModel = 0, m_BathModel = 0, m_WaterModel = 0;
	// m_ModelList = 0;
	// m_Timer = 0;
	// m_Position = 0;
	// m_Frustum = 0;
	// m_DisplayPlane = 0;
	m_ReflectionTexture = 0;
	m_RefractionTexture = 0;
	m_modelPositionZ = 0.0f;
}


ApplicationClass::ApplicationClass(const ApplicationClass& other)
{
}


ApplicationClass::~ApplicationClass()
{
}


bool ApplicationClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
	char modelFileName1[128], textureFileName1[128], textureFileName2[128], textureFileName3[128];
	bool result;

	// Direct3D 객체 생성 및 초기화
	m_Direct3D = new D3DClass;
	if(!m_Direct3D)
	{
		return false;
	}
	
	result = m_Direct3D->Initialize(screenWidth, screenHeight, VSYNC_ENABLED, hwnd, FULL_SCREEN, SCREEN_DEPTH, SCREEN_NEAR);
	if (!result)
	{
		MessageBox(hwnd, L"Could not initialize Direct3D", L"Error", MB_OK);
		return false;
	}
	
	// Camera 객체 생성
	m_Camera = new CameraClass;
	
	// 카메라 초기 위치 설정
	m_Camera->SetPosition(-10.0f, 6.0f, -10.0f);
	m_Camera->SetRotation(0.0f, 45.0f, 0.0f);
	m_Camera->Render();
	
	// 2D 렌더링에 사용할 고정 뷰 행렬을 저장한다.
	m_Camera->GetViewMatrix(m_baseViewMatrix);
	
	// 도델 및 텍스처 파일 이름을 설정한다.
	strcpy_s(modelFileName1, "data/ground.txt");
	strcpy_s(textureFileName1, "data/ground01.tga");
	strcpy_s(textureFileName2, "data/blue01.tga");
	strcpy_s(textureFileName3, "data/spec02.tga");
	
	// 모델 객체를 생성하고 초기화한다.
	m_GroundModel = new ModelClass;

	result = m_GroundModel->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), modelFileName1, textureFileName1, textureFileName2, textureFileName3);
	if (!result)
	{
		return false;
	}
	
	// file names of the wall model를 설정한다.
	strcpy_s(modelFileName1, "data/wall.txt");
	strcpy_s(textureFileName1, "data/wall01.tga");
	
	m_WallModel = new ModelClass;

	result = m_WallModel->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), modelFileName1, textureFileName1, textureFileName2, textureFileName3);
	if (!result)
	{
		return false;
	}
	
	// file names of the bath model를 설정한다.
	strcpy_s(modelFileName1, "data/bath.txt");
	strcpy_s(textureFileName1, "data/marble01.tga");
	
	m_BathModel = new ModelClass;

	result = m_BathModel->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), modelFileName1, textureFileName1, textureFileName2, textureFileName3);
	if (!result)
	{
		return false;
	}
	
	// file names of the water model를 설정한다.
	strcpy_s(modelFileName1, "data/water.txt");
	strcpy_s(textureFileName1, "data/water01.tga");
	
	m_WaterModel = new ModelClass;

	result = m_WaterModel->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), modelFileName1, textureFileName1, textureFileName2, textureFileName3);
	if (!result)
	{
		return false;
	}
	
	// 빛 객체를 생성하고 초기화한다.
	m_Light = new LightClass;
	
	m_Light->SetAmbientColor(0.15f, 0.15f, 0.15f, 1.0f);
	m_Light->SetDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Light->SetDirection(0.0f, 0.0f, 1.0f);
	m_Light->SetSpecularColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_Light->SetSpecularPower(2.0f);
	
	// 노멀 맵 셰이더 객체를 생성하고 초기화한다.
	m_ShaderManager = new ShaderManagerClass;

	result = m_ShaderManager->Initialize(m_Direct3D->GetDevice(), hwnd);
	if(!result)
	{
		return false;
	}
	
	/*// 폰트 객체를 생성하고 초기화한다.
	m_Font = new FontClass;

	result = m_Font->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), 0);
	if(!result)
	{
		return false;
	}
	
	// initial render count string를 설정한다.
	strcpy_s(renderString, "Render Count: 0");

	// text object for the render count string를 생성하고 초기화한다.
	m_RenderCountString = new TextClass;
	
	result = m_RenderCountString->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), screenWidth, screenHeight, 32, m_Font, renderString, 10, 10, 1.0f, 1.0f, 1.0f);
	if(!result)
	{
		return false;
	}*/
	
	/*// model list 객체를 생성하고 초기화한다.
	m_ModelList = new ModelListClass;
	m_ModelList->Initialize(1);*/
	
	/*// timer 객체를 생성하고 초기화한다.
	m_Timer = new TimerClass;

	result = m_Timer->Initialize();
	if(!result)
	{
		return false;
	}
	
	// position class 객체를 생성한다.
	m_Position = new PositionClass;
	
	// frustum class 객체를 생성한다.
	m_Frustum = new FrustumClass;*/
	
	// render to texture 객체를 생성하고 초기화한다.
	m_ReflectionTexture = new RenderTextureClass;

	result = m_ReflectionTexture->Initialize(m_Direct3D->GetDevice(), 256, 256, SCREEN_DEPTH, SCREEN_NEAR, 1);
	if(!result)
	{
		return false;
	}
	
	m_RefractionTexture = new RenderTextureClass;

	result = m_RefractionTexture->Initialize(m_Direct3D->GetDevice(), 256, 256, SCREEN_DEPTH, SCREEN_NEAR, 1);
	if(!result)
	{
		return false;
	}
	
	// 물의 높이를 설정한다.
	m_waterHeight = 2.75f;
	
	// 물의 위치를 설정한다.
	m_waterTranslation = 0.0f;
	
	return true;
}

void ApplicationClass::Shutdown()
{
	/*// frustum class 객체를 해제한다.
	if(m_Frustum)
	{
		delete m_Frustum;
		m_Frustum = 0;
	}
	
	// position 객체를 해제한다.
	if(m_Position)
	{
		delete m_Position;
		m_Position = 0;
	}
	
	// timer 객체를 해제한다.
	if(m_Timer)
	{
		delete m_Timer;
		m_Timer = 0;
	}
	
	if(m_Font)
	{
		m_Font->Shutdown();
		delete m_Font;
		m_Font = 0;
	}*/
	/*// display plane 객체를 해제한다.
	if(m_DisplayPlane)
	{
		m_DisplayPlane->Shutdown();
		delete m_DisplayPlane;
		m_DisplayPlane = 0;
	}*/
	
	// render to texture 객체를 해제한다.
	if(m_RefractionTexture)
	{
		m_RefractionTexture->Shutdown();
		delete m_RefractionTexture;
		m_RefractionTexture = 0;
	}
	
	if(m_ReflectionTexture)
	{
		m_ReflectionTexture->Shutdown();
		delete m_ReflectionTexture;
		m_ReflectionTexture = 0;
	}
	
	/*// model list 객체를 해제한다.
	if(m_ModelList)
	{
		m_ModelList->Shutdown();
		delete m_ModelList;
		m_ModelList = 0;
	}*/

	/*// text objects for the render count string를 해제한다.
	if(m_RenderCountString)
	{
		m_RenderCountString->Shutdown();
		delete m_RenderCountString;
		m_RenderCountString = 0;
	}*/
	
	// shader manager 객체를 해제한다.
	if(m_ShaderManager)
	{
		m_ShaderManager->Shutdown();
		delete m_ShaderManager;
		m_ShaderManager = 0;
	}
	
	// light 객체를 해제한다.
	if(m_Light)
	{
		delete m_Light;
		m_Light = 0;
	}
	
	// model 객체 해제
	if (m_WaterModel)
	{
		m_WaterModel->Shutdown();
		delete m_WaterModel;
		m_WaterModel = 0;
	}
	
	if (m_BathModel)
	{
		m_BathModel->Shutdown();
		delete m_BathModel;
		m_BathModel = 0;
	}
	
	if (m_WallModel)
	{
		m_WallModel->Shutdown();
		delete m_WallModel;
		m_WallModel = 0;
	}
	
	if (m_GroundModel)
	{
		m_GroundModel->Shutdown();
		delete m_GroundModel;
		m_GroundModel = 0;
	}
	
	// Camera 객체 해제
	if (m_Camera)
	{
		delete m_Camera;
		m_Camera = 0;
	}
	
	// Direct3D 객체 해제.
	if (m_Direct3D)
	{
		m_Direct3D->Shutdown();
		delete m_Direct3D;
		m_Direct3D = 0;
	}

	return;
}

bool ApplicationClass::Frame(InputClass* Input)
{
	static float rotation = 0.0f;
	// float rotationY;
	bool result, keyDown;
	static float textureTranslation = 0.0f;
	
	// m_Timer->Frame();
	
	// 사용자가 종료를 원해 ESC를 눌렀는지 확인한다.
	if(Input->IsEscapePressed())
	{
		return false;
	}
	
	// frame time for calculating the updated position를 설정한다.
	// m_Position->SetFrameTime(m_Timer->GetTime());
	
	// 좌우 방향키가 눌렸는지 확인하고, 눌렸으면 카메라를 그에 맞게 회전한다.
	keyDown = Input->IsLeftArrowPressed();
	// m_Position->TurnLeft(keyDown);
	/*if (keyDown)
	{
		m_modelPositionZ -= 0.05f;
		keyDown = false;
	}*/
	
	keyDown = Input->IsRightArrowPressed();
	// m_Position->TurnRight(keyDown);
	/*if (keyDown)
	{
		m_modelPositionZ += 0.05f;
		keyDown = false;
	}*/
	
	// 큐브 회전값을 매 프레임 갱신.
	/*rotation -= 0.0174532925f * 0.25f;
	if(rotation < 0.0f)
	{
		rotation += 360.0f;
	}*/
	
	// 물의 위치(노멀맵 스크롤)를 매 프레임 갱신해 움직임을 만든다.
	m_waterTranslation += 0.001f;
	if(m_waterTranslation > 1.0f)
	{
		m_waterTranslation -= 1.0f;
	}
	
	// 1) 굴절을 텍스처로  2) 반사를 텍스처로  3) 씬+물을 백버퍼로.
	result = RenderRefractionToTexture();
	if(!result)
	{
		return false;
	}

	result = RenderReflectionToTexture();
	if(!result)
	{
		return false;
	}

	// 최종 그래픽 씬을 백버퍼에 렌더한다.
	result = Render(/*rotation, m_modelPositionZ, textureTranslation*/);
	if(!result)
	{
		return false;
	}
	
	return true;
}


bool ApplicationClass::Render(/*float rotation, float modelPositionZ, float textureTranslation*/)
{
	XMMATRIX worldMatrix, viewMatrix, projectionMatrix, orthoMatrix;
	XMMATRIX rotationMatrix, translationMatrix, reflectionViewMatrix;
	bool result;
	
	// 씬 시작을 위해 버퍼 비우기
	m_Direct3D->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);
	
	// position of the camera for viewing the display planes with the render textures on them를 설정한다.
	// 카메라 위치에 기반해서 뷰 행렬 생성하기
	// m_Camera->SetPosition(5.0f, 0.0f, -10.0f);
	// m_Camera->SetRotation(0.0f, -22.6f, 0.0f);
	m_Camera->Render();
	
	// 카메라와 d3d 객체에서 world, view, projection, ortho 행렬 가져오기
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Camera->GetViewMatrix(viewMatrix);
	m_Direct3D->GetProjectionMatrix(projectionMatrix);
	m_Direct3D->GetOrthoMatrix(orthoMatrix);
	
	// ground model를 렌더링할 위치로 이동한다.
	worldMatrix = XMMatrixTranslation(0.0f, 1.0f, 0.0f);

	// ground model의 정점·인덱스 버퍼를 그래픽 파이프라인에 올려 그릴 준비를 한다.
	m_GroundModel->Render(m_Direct3D->GetDeviceContext());
	
	result = m_ShaderManager->RenderTextureShader(m_Direct3D->GetDeviceContext(), m_GroundModel->GetIndexCount(),
		worldMatrix, viewMatrix, projectionMatrix, m_GroundModel->GetTexture(0));
	if (!result)
	{
		return false;
	}

	// 월드 행렬을 리셋한다.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	
	// wall model를 렌더링할 위치로 이동한다.
	worldMatrix = XMMatrixTranslation(0.0f, 6.0f, 8.0f);
	
	// wall model의 정점·인덱스 버퍼를 그래픽 파이프라인에 올려 그릴 준비를 한다.
	m_WallModel->Render(m_Direct3D->GetDeviceContext());

	// wall model using the light shader를 렌더링한다.
	result = m_ShaderManager->RenderLightShader(m_Direct3D->GetDeviceContext(), m_WallModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_WallModel->GetTexture(0),
								   m_Light->GetDirection()/*, m_Light->GetAmbientColor()*/, m_Light->GetDiffuseColor());
	if(!result)
	{
		return false;
	}

	// 월드 행렬을 리셋한다.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	
	// bath model를 렌더링할 위치로 이동한다.
	worldMatrix = XMMatrixTranslation(0.0f, 2.0f, 0.0f);

	// bath model의 정점·인덱스 버퍼를 그래픽 파이프라인에 올려 그릴 준비를 한다.
	m_BathModel->Render(m_Direct3D->GetDeviceContext());

	// bath model using the light shader를 렌더링한다.
	result = m_ShaderManager->RenderLightShader(m_Direct3D->GetDeviceContext(), m_BathModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_BathModel->GetTexture(0),
								   m_Light->GetDirection()/*, m_Light->GetAmbientColor()*/, m_Light->GetDiffuseColor());
	if(!result)
	{
		return false;
	}

	// 월드 행렬을 리셋한다.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	
	// 물은 반사 뷰 행렬을 함께 넘긴다(물 정점 셰이더의 반사 좌표 계산용).
	m_Camera->GetReflectionViewMatrix(reflectionViewMatrix);

	// 물 평면을 수면 높이에 놓고 렌더.
	worldMatrix = XMMatrixTranslation(0.0f, m_waterHeight, 0.0f);

	// water model의 정점·인덱스 버퍼를 그래픽 파이프라인에 올려 그릴 준비를 한다.
	m_WaterModel->Render(m_Direct3D->GetDeviceContext());

	// 반사 텍스처 + 굴절 텍스처 + 물 노멀맵(water01.tga) + 스크롤값 + 잔물결 세기(0.01f).
	result = m_ShaderManager->RenderWaterShader(m_Direct3D->GetDeviceContext(), m_WaterModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, reflectionViewMatrix,
								   m_ReflectionTexture->GetShaderResourceView(), m_RefractionTexture->GetShaderResourceView(), m_WaterModel->GetTexture(0),
								   m_waterTranslation, 0.01f);
	if (!result)
	{
		return false;
	}
	
	// 씬에 랜더된 씬을 투영하기
	m_Direct3D->EndScene();

	return true;
}

bool ApplicationClass::RenderRefractionToTexture()
{
	XMMATRIX worldMatrix, viewMatrix, projectionMatrix;
	XMFLOAT4 clipPlane;
	bool result;
	
	// 수면 높이 기준으로 클립 평면을 만들어 수면 위를 전부 잘라낸다.
	clipPlane = XMFLOAT4(0.0f, -1.0f, 0.0f, m_waterHeight + 0.1f);

	// 렌더 타깃을 굴절 텍스처로 바꾸고 지운다.
	m_RefractionTexture->SetRenderTarget(m_Direct3D->GetDeviceContext());
	m_RefractionTexture->ClearRenderTarget(m_Direct3D->GetDeviceContext(), 0.0f, 0.0f, 0.0f, 1.0f);

	// 카메라의 위치를 기반으로 뷰 행렬을 생성한다.
	m_Camera->Render();

	// 카메라와 d3d 객체로부터 월드·뷰·투영 행렬을 가져온다.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Camera->GetViewMatrix(viewMatrix);
	m_Direct3D->GetProjectionMatrix(projectionMatrix);

	// bath model를 렌더링할 위치로 이동한다.
	worldMatrix = XMMatrixTranslation(0.0f, 2.0f, 0.0f);

	// bath model using the refraction shader를 렌더링한다.
	m_BathModel->Render(m_Direct3D->GetDeviceContext());

	result = m_ShaderManager->RenderRefractionShader(m_Direct3D->GetDeviceContext(), m_BathModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_BathModel->GetTexture(0),
										m_Light->GetDirection(), m_Light->GetAmbientColor(), m_Light->GetDiffuseColor(), clipPlane);
	if(!result)
	{
		return false;
	}

	// 렌더 타깃을 더 이상 렌더 투 텍스처가 아니라 원래 백버퍼로 되돌린다. 그리고 뷰포트도 원래대로 되돌린다.
	m_Direct3D->SetBackBufferRenderTarget();
	m_Direct3D->ResetViewport();

	return true;
}

bool ApplicationClass::RenderReflectionToTexture(/*float rotation*/)
{
	XMMATRIX worldMatrix, reflectionViewMatrix, projectionMatrix;
	bool result;
	
	// 렌더 타깃을 렌더 텍스처로 설정하고 지운다.
	m_ReflectionTexture->SetRenderTarget(m_Direct3D->GetDeviceContext());
	m_ReflectionTexture->ClearRenderTarget(m_Direct3D->GetDeviceContext(), 0.0f, 0.0f, 0.0f, 1.0f);
	
	/*m_Camera->SetPosition(5.0f, 0.0f, -10.0f);
	m_Camera->SetRotation(0.0f, -22.6f, 0.0f);*/
	
	// 수면 높이로 반사 뷰 행렬을 만든다(카메라를 수면 기준으로 뒤집음).
	m_Camera->RenderReflection(m_waterHeight);

	// camera reflection view matrix instead of the normal view matrix를 얻는다.
	m_Camera->GetReflectionViewMatrix(reflectionViewMatrix);

	// world and projection matrices from the d3d object를 얻는다.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Direct3D->GetProjectionMatrix(projectionMatrix);
	
	// wall model를 렌더링할 위치로 이동한다.
	worldMatrix = XMMatrixTranslation(0.0f, 6.0f, 8.0f);

	// wall model using the light shader and the reflection view matrix를 렌더링한다.
	m_WallModel->Render(m_Direct3D->GetDeviceContext());

	result = m_ShaderManager->RenderTextureShader(m_Direct3D->GetDeviceContext(), m_WallModel->GetIndexCount(), worldMatrix, reflectionViewMatrix, projectionMatrix, m_WallModel->GetTexture(0));
	if(!result)
	{
		return false;
	}
	
	m_Direct3D->SetBackBufferRenderTarget();
	m_Direct3D->ResetViewport();
	
	return true;
}

/*
bool ApplicationClass::UpdateRenderCountString(int renderCount)
{
	char tempString[16], finalString[32];
	bool result;

	// 렌더 카운트 정수를 문자열로 변환한다.
	sprintf_s(tempString, "%d", renderCount);

	// render count string를 설정한다.
	strcpy_s(finalString, "Render Count: ");
	strcat_s(finalString, tempString);

	/#1#/ 새 문자열 정보로 문장 정점 버퍼를 갱신한다.
	result = m_RenderCountString->UpdateText(m_Direct3D->GetDeviceContext(), m_Font, finalString, 10, 10, 1.0f, 1.0f, 1.0f);
	if(!result)
	{
		return false;
	}#1#

	return true;
}
*/

/*
bool ApplicationClass::RenderSceneToTexture(float rotation)
{
	XMMATRIX worldMatrix, viewMatrix, projectionMatrix;
	bool result;
	
	// 렌더 타깃을 렌더 텍스처로 설정하고 지운다.
	m_RenderTexture->SetRenderTarget(m_Direct3D->GetDeviceContext());
	m_RenderTexture->ClearRenderTarget(m_Direct3D->GetDeviceContext(),0.0f, 0.5f, 1.0f, 1.0f);
	
	// 큐브를 바라볼 카메라의 위치를 설정한다.
	m_Camera->SetPosition(0.0f, 0.0f, -5.0f);
	m_Camera->Render();
	
	// 행렬들을 가져온다.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Camera->GetViewMatrix(viewMatrix);
	m_RenderTexture->GetProjectionMatrix(projectionMatrix);
	
	// 큐브가 회전하도록 회전 값으로 월드 행렬을 회전시킨다.
	worldMatrix = XMMatrixRotationY(rotation);
	
	// 텍스처 셰이더를 사용해 모델을 렌더링한다.
	m_Model->Render(m_Direct3D->GetDeviceContext());
	
	result = m_ShaderManager->RenderTextureShader(m_Direct3D->GetDeviceContext(), m_Model->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_Model->GetTexture(0));
	if (!result)
	{
		return false;
	}
	
	// 렌더 타깃을 더 이상 렌더 투 텍스처가 아니라 원래 백버퍼로 되돌린다. 그리고 뷰포트도 원래대로 되돌린다.
	m_Direct3D->SetBackBufferRenderTarget();
	m_Direct3D->ResetViewport();
	
	return true;
}
*/
