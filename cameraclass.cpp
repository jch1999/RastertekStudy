////////////////////////////////////////////////////////////////////////////////
// Filename: cameraclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "cameraclass.h"

CameraClass::CameraClass()
{
    m_positionX = 0.0f;
    m_positionY = 0.0f;
    m_positionZ = 0.0f;

    m_rotationX = 0.0f;
    m_rotationY = 0.0f;
    m_rotationZ = 0.0f;
}

CameraClass::CameraClass(const CameraClass&)
{
}

CameraClass::~CameraClass()
{
}

void CameraClass::SetPosition(float x, float y, float z)
{
    m_positionX = x;
    m_positionY = y;
    m_positionZ = z;
    
    return;
}

void CameraClass::SetRotation(float x, float y, float z)
{
    m_rotationX = x;
    m_rotationY = y;
    m_rotationZ = z;
    
    return;
}

XMFLOAT3 CameraClass::GetPosition()
{
    return XMFLOAT3(m_positionX, m_positionY, m_positionZ);
}

XMFLOAT3 CameraClass::GetRotation()
{
    return XMFLOAT3(m_rotationX, m_rotationY, m_rotationZ);
}

void CameraClass::Render()
{
    XMFLOAT3 up, position, lookAt;
    XMVECTOR upVector, positionVector, lookAtVector;
    float yaw, pitch, roll;
    XMMATRIX rotationMatrix;
    
    // 위쪽을 향하는 백터 설정
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    
    // XMVECTOR 구조체에 담기
    upVector = XMLoadFloat3(&up);
    
    // 월드 상에서의 카메라 위치 설정
    position.x = m_positionX;
    position.y = m_positionY;
    position.z = m_positionZ;
    
    // XMVECTOR 구조체에 담기
    positionVector = XMLoadFloat3(&position);
    
    // 카메라가 기본적으로 바라보는 곳을 설정
    lookAt.x = 0.0f;
    lookAt.y = 0.0f;
    lookAt.z = 1.0f;
    
    // XMVECTOR 구조체에 담기
    lookAtVector = XMLoadFloat3(&lookAt);
    
    // yaw, pitch, roll rotation들을 라디안으로 변경
    pitch = m_rotationX * 0.0174532925f;
    yaw = m_rotationY * 0.0174532925f;
    roll = m_rotationZ * 0.0174532925f;
    
    // yaw, pitch, rool 값으로 회전 행렬 만들기
    rotationMatrix = XMMatrixRotationRollPitchYaw(pitch, yaw, roll);
    
    // 시야가 원점에서 제대로 회전되도록, 바라보는 곳과 위 방향 백터를 회전 행렬로 변환하기
    lookAtVector = XMVector3TransformCoord(lookAtVector, rotationMatrix);
    upVector = XMVector3TransformCoord(upVector, rotationMatrix);
    
    // 회전된 카메라의 위치를 보는 이의 위치로 이동
    lookAtVector = XMVectorAdd(positionVector, lookAtVector);
    
    // 마지막으로 세 업데이트된 백터들로 화면 행렬을 생성한다.
    m_viewMatrix = XMMatrixLookAtLH(positionVector, lookAtVector, upVector);
    
    return;
}

void CameraClass::GetViewMatrix(XMMATRIX& viewMatrix)
{
    viewMatrix = m_viewMatrix;
    return;
}

void CameraClass::RenderReflection(float height)
{
    XMFLOAT3 up, position, lookAt;
    XMVECTOR upVector, positionVector, lookAtVector;
    float yaw, pitch, roll;
    XMMATRIX rotationMatrix;
    
    // 위를 가리키는 벡터를 설정한다.
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;

    // XMVECTOR 구조체에 적재한다.
    upVector = XMLoadFloat3(&up);

    // 월드 공간에서 카메라의 위치를 설정한다.
    /*position.x = m_positionX;
    position.y = -m_positionY + (height * 2.0f);
    position.z = m_positionZ;*/
    position.x = m_positionX;
    position.y = m_positionY;
    position.z = -m_positionZ + (height * 2.0f);
    
    // XMVECTOR 구조체에 적재한다.
    positionVector = XMLoadFloat3(&position);

    // 카메라가 기본으로 바라보는 방향을 설정한다.
    lookAt.x = 0.0f;
    lookAt.y = 0.0f;
    lookAt.z = 1.0f;

    // XMVECTOR 구조체에 적재한다.
    lookAtVector = XMLoadFloat3(&lookAt);

    // yaw(Y축)·pitch(X축)·roll(Z축) 회전을 라디안으로 설정한다.
    /*pitch = (-1.0f * m_rotationX) * 0.0174532925f; // 반사를 위해 반전
    yaw = m_rotationY * 0.0174532925f;*/
    pitch = m_rotationX * 0.0174532925f;
    yaw = XM_PI - (m_rotationY * 0.0174532925f);
    roll = m_rotationZ * 0.0174532925f;

    // yaw·pitch·roll 값으로 회전 행렬을 만든다.
    rotationMatrix = XMMatrixRotationRollPitchYaw(pitch, yaw, roll);

    // 시점이 원점에서 올바르게 회전하도록 lookAt과 up 벡터를 회전 행렬로 변환한다.
    lookAtVector = XMVector3TransformCoord(lookAtVector, rotationMatrix);
    upVector = XMVector3TransformCoord(upVector, rotationMatrix);

    // 회전된 카메라 위치를 관찰자의 위치로 이동한다.
    lookAtVector = XMVectorAdd(positionVector, lookAtVector);

    // 마지막으로 갱신된 세 벡터로 뷰 행렬을 만든다.
    m_reflectionViewMatrix = XMMatrixLookAtLH(positionVector, lookAtVector, upVector);

    return;
}

void CameraClass::GetReflectionViewMatrix(XMMATRIX& reflectionViewMatrix)
{
    reflectionViewMatrix = m_reflectionViewMatrix;
    return;
}
