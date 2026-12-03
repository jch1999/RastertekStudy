#include "displayplaneclass.h"

DisplayPlaneClass::DisplayPlaneClass()
{
    m_vertexBuffer = 0;
    m_indexBuffer = 0;
}

DisplayPlaneClass::DisplayPlaneClass(const DisplayPlaneClass& other)
{
}

DisplayPlaneClass::~DisplayPlaneClass()
{
}

bool DisplayPlaneClass::Initialize(ID3D11Device* device, float width, float height)
{
    bool result;
    
    // 버튼의 지오메트리를 담을 정점·인덱스 버퍼를 초기화한다.
    result = InitializeBuffers(device, width, height);
    if(!result)
    {
        return false;
    }

    return true;
}

void DisplayPlaneClass::Shutdown()
{
    // 정점·인덱스 버퍼를 해제한다.
    ShutdownBuffers();

    return;
}

void DisplayPlaneClass::Render(ID3D11DeviceContext* deviceContext)
{
    // 정점·인덱스 버퍼를 그래픽 파이프라인에 올려 그릴 준비를 한다.
    RenderBuffers(deviceContext);

    return;
}

int DisplayPlaneClass::GetIndexCount()
{
    return m_indexCount;
}

bool DisplayPlaneClass::InitializeBuffers(ID3D11Device* device, float width, float height)
{
    VertexType* vertices;
    unsigned long* indices;
    D3D11_BUFFER_DESC vertexBufferDesc, indexBufferDesc;
    D3D11_SUBRESOURCE_DATA vertexData, indexData;
    HRESULT result;
    int i;

    // 정점 배열의 정점 개수를 설정한다.
    m_vertexCount = 6;

    // 인덱스 배열의 인덱스 개수를 설정한다.
    m_indexCount = m_vertexCount;
    // 정점 배열을 생성한다.
    vertices = new VertexType[m_vertexCount];
    
    // 인덱스 배열을 생성한다.
    indices = new unsigned long[m_indexCount];
    
    // 정점 배열에 데이터를 채운다.
    // 첫번째 삼각형.
    vertices[0].position = XMFLOAT3(-width, height, 0.0f);
    vertices[0].texture = XMFLOAT2(0.0f, 0.0f);
    
    vertices[1].position = XMFLOAT3(width, -height, 0.0f);
    vertices[1].texture = XMFLOAT2(1.0f, 1.0f);
    
    vertices[2].position = XMFLOAT3(-width, -height, 0.0f);
    vertices[2].texture = XMFLOAT2(0.0f, 1.0f);
    
    // 두번째 삼각형.
    vertices[3].position = XMFLOAT3(-width, height, 0.0f);
    vertices[3].texture = XMFLOAT2(0.0f, 0.0f);
    
    vertices[4].position = XMFLOAT3(width, height, 0.0f);
    vertices[4].texture = XMFLOAT2(1.0f, 0.0f);
    
    vertices[5].position = XMFLOAT3(width, -height, 0.0f);
    vertices[5].texture = XMFLOAT2(1.0f, 1.0f);
    
    // 인덱스 배열에 데이터를 채운다.
    for (i = 0; i < m_indexCount; i++)
    {
        indices[i] = i;
    }
    
    // 정점 버퍼의 설명 구조체를 설정한다.
    vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    vertexBufferDesc.ByteWidth = sizeof(VertexType) * m_vertexCount;
    vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vertexBufferDesc.CPUAccessFlags = 0;
    vertexBufferDesc.MiscFlags = 0;
    vertexBufferDesc.StructureByteStride  = 0;
    
    // 서브리소스 구조체에 정점 데이터의 포인터를 저장한다.
    vertexData.pSysMem = vertices;
    vertexData.SysMemPitch = 0;
    vertexData.SysMemSlicePitch = 0;
    
    // 이제 마지막으로 정접 버퍼를 생성한다.
    result = device->CreateBuffer(&vertexBufferDesc, &vertexData, &m_vertexBuffer);
    if (FAILED(result))
    {
        return false;
    }
    
    // 인덱스 버퍼의 설명 구조체를 설정한다.
    indexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
    indexBufferDesc.ByteWidth = sizeof(unsigned long) * m_indexCount;
    indexBufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    indexBufferDesc.CPUAccessFlags = 0;
    indexBufferDesc.MiscFlags = 0;
    indexBufferDesc.StructureByteStride = 0;
    
    // 서브리소스 구조체에 인덱스 데이터의 포인터를 지정하낟.
    indexData.pSysMem = indices;
    indexData.SysMemPitch = 0;
    indexData.SysMemSlicePitch = 0;
    
    // 인덱스 버퍼를 생성한다.
    result = device->CreateBuffer(&indexBufferDesc, &indexData, &m_indexBuffer);
    if (FAILED(result))
    {
        return false;
    }
    
    // 정점/인덱스 버퍼를 생성하고 채웠으니 배열을 해제한다.
    delete[] vertices;
    vertices = 0;
    
    delete[] indices;
    indices = 0;
    
    return true;
}

void DisplayPlaneClass::ShutdownBuffers()
{
    // 인덱스 버퍼를 해제한다.
    if(m_indexBuffer)
    {
        m_indexBuffer->Release();
        m_indexBuffer = 0;
    }

    // 정점 버퍼를 해제한다.
    if(m_vertexBuffer)
    {
        m_vertexBuffer->Release();
        m_vertexBuffer = 0;
    }

    return;
}

void DisplayPlaneClass::RenderBuffers(ID3D11DeviceContext* deviceContext)
{
    unsigned int stride;
    unsigned int offset;
    
    // 정점 버퍼의 스트라이드와 오프셋을 설정한다.
    stride = sizeof(VertexType);
    offset = 0;

    // 렌더링할 수 있도록 입력 어셈블러에서 정점 버퍼를 활성화한다.
    deviceContext->IASetVertexBuffers(0, 1, &m_vertexBuffer, &stride, &offset);

    // 렌더링할 수 있도록 입력 어셈블러에서 인덱스 버퍼를 활성화한다.
    deviceContext->IASetIndexBuffer(m_indexBuffer, DXGI_FORMAT_R32_UINT, 0);

    // 이 정점 버퍼로 그릴 프리미티브 종류를 설정한다(여기서는 삼각형).
    deviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    return;
}
