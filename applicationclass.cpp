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
	m_CubeModel = 0, m_FloorModel = 0;
	// m_ModelList = 0;
	// m_Timer = 0;
	// m_Position = 0;
	// m_Frustum = 0;
	
	m_RenderTexture = 0;
	// m_DisplayPlane = 0;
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
	char modelFileName1[128], modelFileName2[128], textureFileName1[128], textureFileName2[128], textureFileName3[128], renderString[32];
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
	m_Camera->SetPosition(0.0f, 0.0f, -10.0f);
	m_Camera->Render();
	
	// 2D 렌더링에 사용할 고정 뷰 행렬을 저장한다.
	m_Camera->GetViewMatrix(m_baseViewMatrix);
	
	// 도델 파일 이름을 설정한다.
	strcpy_s(modelFileName1, "data/cube.txt");
	strcpy_s(modelFileName2, "data/floor.txt");
	
	// file name of the textures를 설정한다.
	strcpy_s(textureFileName1, "data/stone01.tga");
	strcpy_s(textureFileName2, "data/blue01.tga");
	strcpy_s(textureFileName3, "data/spec02.tga");
	
	// 모델 객체를 생성하고 초기화한다.
	m_CubeModel = new ModelClass;

	result = m_CubeModel->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), modelFileName1, textureFileName1, textureFileName2, textureFileName3);
	if (!result)
	{
		return false;
	}
	
	m_FloorModel = new ModelClass;

	result = m_FloorModel->Initialize(m_Direct3D->GetDevice(), m_Direct3D->GetDeviceContext(), modelFileName2, textureFileName2, textureFileName1, textureFileName3);
	if (!result)
	{
		return false;
	}
	
	// 빛 객체를 생성하고 초기화한다.
	m_Light = new LightClass;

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
	m_RenderTexture = new RenderTextureClass;

	result = m_RenderTexture->Initialize(m_Direct3D->GetDevice(), 256, 256, SCREEN_DEPTH, SCREEN_NEAR, 1);
	if(!result)
	{
		return false;
	}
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
	if(m_RenderTexture)
	{
		m_RenderTexture->Shutdown();
		delete m_RenderTexture;
		m_RenderTexture = 0;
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
	if (m_CubeModel)
	{
		m_CubeModel->Shutdown();
		delete m_CubeModel;
		m_CubeModel = 0;
	}
	
	if (m_FloorModel)
	{
		m_FloorModel->Shutdown();
		delete m_FloorModel;
		m_FloorModel = 0;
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
	if (keyDown)
	{
		m_modelPositionZ -= 0.05f;
		keyDown = false;
	}
	
	keyDown = Input->IsRightArrowPressed();
	// m_Position->TurnRight(keyDown);
	if (keyDown)
	{
		m_modelPositionZ += 0.05f;
		keyDown = false;
	}
	// current view point rotation를 얻는다.
	// m_Position->GetRotation(rotationY);

	// rotation of the camera를 설정한다.
	// m_Camera->SetRotation(0.0f, rotationY, 0.0f);
	// m_Camera->Render();
	
	// 큐브 회전값을 매 프레임 갱신.
	rotation -= 0.0174532925f * 0.25f;
	if(rotation < 0.0f)
	{
		rotation += 360.0f;
	}
	
	/*// 텍스처 평행이동 값을 증가시킨다.
	textureTranslation += 0.01f;
	if(textureTranslation > 1.0f)
	{
		textureTranslation -= 1.0f;
	}*/
	
	/*// scene to a render texture를 렌더링한다.
	result = RenderSceneToTexture(rotation);
	if(!result)
	{
		return false;
	}*/

	/*result = Render(rotation, m_modelPositionZ, textureTranslation);
	if (!result)
	{
		return false;
	}*/

	// 먼저 씬 전체를 반사로서 텍스처에 렌더한다.
	result = RenderReflectionToTexture(rotation);
	if(!result)
	{
		return false;
	}

	// 최종 그래픽 씬을 백버퍼에 렌더한다.
	result = Render(rotation, m_modelPositionZ, textureTranslation);
	if(!result)
	{
		return false;
	}
	
	return true;
}


bool ApplicationClass::Render(float rotation, float modelPositionZ, float textureTranslation)
{
	XMMATRIX worldMatrix, viewMatrix, projectionMatrix, orthoMatrix;
	bool renderModel, result;
	XMMATRIX rotationMatrix, translationMatrix, reflectionViewMatrix;
	float blendAmount;
	
	// 블렌딩 양을 50%로 설정한다.
	blendAmount = 0.5f;
	
	// 씬 시작을 위해 버퍼 비우기
	m_Direct3D->BeginScene(0.0f, 0.0f, 0.0f, 1.0f);
	
	// position of the camera for viewing the display planes with the render textures on them를 설정한다.
	// 카메라 위치에 기반해서 뷰 행렬 생성하기
	m_Camera->SetPosition(5.0f, 0.0f, -10.0f);
	m_Camera->SetRotation(0.0f, -22.6f, 0.0f);
	m_Camera->Render();
	
	// 카메라와 d3d 객체에서 world, view, projection, ortho 행렬 가져오기
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Camera->GetViewMatrix(viewMatrix);
	m_Direct3D->GetProjectionMatrix(projectionMatrix);
	m_Direct3D->GetOrthoMatrix(orthoMatrix);
	
	// 큐브 회전 및 이동
	rotationMatrix = XMMatrixRotationY(rotation);
	translationMatrix = XMMatrixTranslation(0.0f, 0.0f, modelPositionZ);

	//worldMatrix = rotationMatrix * translationMatrix;
	worldMatrix = rotationMatrix;
	
	m_CubeModel->Render(m_Direct3D->GetDeviceContext());
	
	result = m_ShaderManager->RenderTextureShader(m_Direct3D->GetDeviceContext(), m_CubeModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_CubeModel->GetTexture(0));
	if (!result)
	{
		return false;
	}
	
	// 월드 행렬을 다시 얻어 바닥이 큐브 아래에 오도록 이동시킨다.
	/*m_Direct3D->GetWorldMatrix(worldMatrix);
	worldMatrix = XMMatrixTranslation(0.0f, -1.5f, 0.0f);
	*/

	// 바닥 모델을 X축으로 90도 회전시켜 세운다.
	rotationMatrix = XMMatrixRotationX(-XM_PIDIV2);

	// 세워진 모델을 Z 평면의 위치로 이동한다.
	translationMatrix = XMMatrixTranslation(0.0f, 0.0f, 2.0f);

	// 회전한 다음 이동한다.
	worldMatrix = rotationMatrix * translationMatrix;
	
	// 반사 셰이더용 카메라 반사 뷰 행렬을 가져온다.
	m_Camera->GetReflectionViewMatrix(reflectionViewMatrix);

	// 반사 셰이더·반사 텍스처·반사 뷰 행렬로 바닥 모델을 렌더한다.
	m_FloorModel->Render(m_Direct3D->GetDeviceContext());

	result = m_ShaderManager->RenderReflectionShader(m_Direct3D->GetDeviceContext(), m_FloorModel->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix, m_FloorModel->GetTexture(0), m_RenderTexture->GetShaderResourceView(), reflectionViewMatrix);
	if (!result)
	{
		return false;
	}
	
	/*// 뷰 프러스텀을 구성한다.
	m_Frustum->ConstructFrustum(viewMatrix, projectionMatrix, SCREEN_DEPTH);
	
	// 렌더될 모델의 개수를 얻는다
	modelCount = m_ModelList->GetModelCount();
	
	// 렌더된 모델의 개수를 초기화한다.
	renderCount = 0;
	
	// 모든 모델을 순회하며 카메라 사이에 보이는 것만 렌더링한다.
	for (i = 0; i < modelCount; i++)
	{
		// 이 인덱스에서 구체 모델의 위치와 색상을 얻는다.
		m_ModelList->GetData(i, positionX, positionY, positionZ);
		
		// 이미 알려진 값이므로 구의 반지름을 1.0으로 설정합니다.
		radius = 1.0f;
		
		// 구 모델이 뷰 프러스텀 안에 있는지 검사한다.
		renderModel = m_Frustum->CheckSphere(positionX, positionY, positionZ, radius);
		
		// 보이면 렌더링하고, 아니면 이 모델을 건너뛰고 다음 구를 검사한다.
		if (renderModel)
		{
			// 모델응 렌더링할 위치로 이동한다.
			worldMatrix = XMMatrixTranslation(positionX, positionY, positionZ);
			
			// 라이스 셰이더로 모델을 렌더링한다.
			m_Model->Render(m_Direct3D->GetDeviceContext());
			
			result = m_ShaderManager->RenderLightShader(m_Direct3D->GetDeviceContext(), m_Model->GetIndexCount(), worldMatrix, viewMatrix, projectionMatrix,
				m_Model->GetTexture(0), m_Light->GetDirection(), m_Light->GetDiffuseColor());
			if(!result)
			{
				return false;
			}
			
			// 이 모델을 렌더링했으므로 이번 프레임의 카운트를 증가시킨다.
			renderCount++;
		}
	}
	
	// render count text를 갱신한다.
	result = UpdateRenderCountString(renderCount);
	if(!result)
	{
		return false;
	}
	
	// 2D 렌더링을 위해 Z 버퍼를 끄고 알파 블렌딩을 켠다.
	m_Direct3D->TurnZBufferOff();
	m_Direct3D->EnableAlphaBlending();
	
	// 월드 행렬을 리셋한다.
	m_Direct3D->GetWorldMatrix(worldMatrix);

	// render count text string using the font shader를 렌더링한다.
	m_RenderCountString->Render(m_Direct3D->GetDeviceContext());
	
	result = m_ShaderManager->RenderFontShader(m_Direct3D->GetDeviceContext(), m_RenderCountString->GetIndexCount(), worldMatrix, m_baseViewMatrix, orthoMatrix,
								  m_Font->GetTexture(), m_RenderCountString->GetPixelColor());
	if(!result)
	{
		return false;
	}
	
	// 2D 렌더링이 완료되었으니 Z 버퍼를 키고 알파 블렌딩을 끈다.
	m_Direct3D->TurnZBufferOn();
	m_Direct3D->DisableAlphaBlending();
	*/
	// 씬에 랜더된 씬을 투영하기
	m_Direct3D->EndScene();

	return true;
}

bool ApplicationClass::RenderReflectionToTexture(float rotation)
{
	XMMATRIX worldMatrix, reflectionViewMatrix, projectionMatrix;
	bool result;
	
	// 렌더 타깃을 렌더 텍스처로 설정하고 지운다.
	m_RenderTexture->SetRenderTarget(m_Direct3D->GetDeviceContext());
	m_RenderTexture->ClearRenderTarget(m_Direct3D->GetDeviceContext(), 0.0f, 0.0f, 0.0f, 1.0f);
	
	m_Camera->SetPosition(5.0f, 0.0f, -10.0f);
	m_Camera->SetRotation(0.0f, -22.6f, 0.0f);
	
	// 카메라로 반사 행렬을 계산한다(바닥 높이 -1.5).
	// m_Camera->RenderReflection(-1.5f);
	m_Camera->RenderReflection(2.0f);

	// camera reflection view matrix instead of the normal view matrix를 얻는다.
	m_Camera->GetReflectionViewMatrix(reflectionViewMatrix);

	// world and projection matrices를 얻는다.
	m_Direct3D->GetWorldMatrix(worldMatrix);
	m_Direct3D->GetProjectionMatrix(projectionMatrix);
	
	// 큐브가 회전하도록 회전 값으로 월드 행렬을 회전시킨다.
	worldMatrix = XMMatrixRotationY(rotation);

	// cube model using the texture shader and the reflection view matrix를 렌더링한다.
	m_CubeModel->Render(m_Direct3D->GetDeviceContext());

	result = m_ShaderManager->RenderTextureShader(m_Direct3D->GetDeviceContext(), m_CubeModel->GetIndexCount(), worldMatrix, reflectionViewMatrix, projectionMatrix, m_CubeModel->GetTexture(0));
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
