#include "positionclass.h"

#include <ctime>

PositionClass::PositionClass()
{
    m_frameTime = 0.0f;
    m_positionX = 0.0f;
    m_positionY = 0.0f;
    m_positionZ = 0.0f;
    m_rotationX = 0.0f;
    m_rotationY = 0.0f;
    m_rotationZ = 0.0f;
    m_leftTurnSpeed  = 0.0f;
    m_rightTurnSpeed = 0.0f;
    m_leftMoveSpeed = 0.0f;
    m_rightMoveSpeed = 0.0f;
}

PositionClass::PositionClass(const PositionClass& other)
{
}

PositionClass::~PositionClass()
{
}

void PositionClass::SetFrameTime(float time)
{
    m_frameTime = time;
    return;
}

void PositionClass::SetPosition(float x, float y, float z)
{
    m_positionX = x;
    m_positionY = y;
    m_positionZ = z;
    return;
}

void PositionClass::SetRotation(float x, float y, float z)
{
    m_rotationX = x;
    m_rotationY = y;
    m_rotationZ = z;
    return;
}

void PositionClass::GetPosition(float& x, float& y, float& z)
{
    x = m_positionX;
    y = m_positionY;
    z = m_positionZ;
    
    return;
}

void PositionClass::GetRotation(float& x, float& y, float& z)
{
    x = m_rotationX;
    y = m_rotationY;
    z = m_rotationZ;
    
    return;
}

void PositionClass::TurnLeft(bool keydown)
{
	// 키가 눌려 있으면 카메라가 왼쪽으로 도는 속도를 높이고, 아니면 회전 속도를 늦춘다.
    if (keydown)
    {
        m_leftTurnSpeed += m_frameTime * 1.5f;
        
        if (m_leftTurnSpeed > (m_frameTime * 200.0f))
        {
            m_leftTurnSpeed = m_frameTime * 200.0f;
        }
    }
    else
    {
        m_leftTurnSpeed -= m_frameTime * 1.0f;
        
        if (m_leftTurnSpeed < 0.0f)
        {
            m_leftTurnSpeed = 0.0f;
        }
    }
    
    // 회전 속도로 회전 값을 갱신한다.
    m_rotationY -= m_leftTurnSpeed;
    if (m_rotationY < 0.0f)
    {
        m_rotationY = 0.0f;
    }
    
    return;
}

void PositionClass::TurnRight(bool keydown)
{
	// 키가 눌려 있으면 카메라가 오른쪽으로 도는 속도를 높이고, 아니면 회전 속도를 늦춘다.
    if (keydown)
    {
        m_rightTurnSpeed += m_frameTime * 1.5f;
        
        if (m_rightTurnSpeed > (m_frameTime * 200.0f))
        {
            m_rightTurnSpeed = m_frameTime * 200.0f;
        }
    }
    else
    {
        m_rightTurnSpeed -= m_frameTime * 1.0f;
        
        if (m_rightTurnSpeed < 0.0f)
        {
            m_rightTurnSpeed = 0.0f;
        }
    }
    
    // 회전 속도로 회전 값을 갱신한다.
    m_rotationY += m_rightTurnSpeed;
    if (m_rotationY > 360.0f)
    {
        m_rotationY -= 360.0f;
    }
    
    return;
}

void PositionClass::MoveLeft(bool keydown)
{
    float radians;
    
    // 사용자가 키를 누르고 있냐에 따라 farmeTime에 기반하여 이동 속도를 갱신한다.
    if (keydown)
    {
        m_leftMoveSpeed += m_frameTime * 0.25f;
        
        if (m_leftMoveSpeed > (m_frameTime * 50.0f))
        {
            m_leftMoveSpeed = m_frameTime * 50.0f;
        }
    }
    else
    {
        m_leftMoveSpeed -= m_frameTime * 0.25f;
        
        if (m_leftMoveSpeed < 0.0f)
        {
            m_leftMoveSpeed = 0.0f;
        }
    }
    
    // 회전각(도)을 라이안으로 변환한다.
    radians = m_rotationY * 0.0174532925f;

    // 바라보는 방향 기준 왼쪽으로 이동 — cos/sin으로 x·z를 갱신한다.
    m_positionX -= cosf(radians) * m_leftMoveSpeed;
    m_positionZ -= sinf(radians) * m_leftMoveSpeed;

    return;
}

void PositionClass::MoveRight(bool keydown)
{
    float radians;
    
    // 사용자가 키를 누르고 있냐에 따라 farmeTime에 기반하여 이동 속도를 갱신한다.
    if (keydown)
    {
        m_rightMoveSpeed += m_frameTime * 0.25f;
        
        if (m_rightMoveSpeed > (m_frameTime * 50.0f))
        {
            m_rightMoveSpeed = m_frameTime * 50.0f;
        }
    }
    else
    {
        m_rightMoveSpeed -= m_frameTime * 0.25f;
        
        if (m_rightMoveSpeed < 0.0f)
        {
            m_rightMoveSpeed = 0.0f;
        }
    }
    
    // 회전각(도)을 라이안으로 변환한다.
    radians = m_rotationY * 0.0174532925f;

    // 바라보는 방향 기준 왼쪽으로 이동 — cos/sin으로 x·z를 갱신한다.
    m_positionX += cosf(radians) * m_rightMoveSpeed;
    m_positionZ += sinf(radians) * m_rightMoveSpeed;

    return;
}
