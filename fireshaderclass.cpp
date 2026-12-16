////////////////////////////////////////////////////////////////////////////////
// Filename: fireshaderclass.cpp
////////////////////////////////////////////////////////////////////////////////
#include "fireshaderclass.h"

FireShaderClass::FireShaderClass()
{
    m_vertexShader = 0;
    m_pixelShader = 0;
    m_layout = 0;
    m_matrixBuffer = 0;
    m_noiseBuffer = 0;
    m_distortionBuffer = 0;
    m_sampleStateWrap = 0;
    m_sampleStateClamp = 0;
}

FireShaderClass::FireShaderClass(const FireShaderClass& other)
{
}

FireShaderClass::~FireShaderClass()
{
}

bool FireShaderClass::Initialize(ID3D11Device* device, HWND hwnd)
{
    wchar_t vsFilename[128], psFilename[128];
    int error;
    bool result;
    
    // 정점 셰이더 파일의 이름을 설정한다.
    error = wcscpy_s(vsFilename, 128, L"fire.vs");
    if(error != 0)
    {
        return false;
    }

    // 픽셀 셰이더 파일의 이름을 설정한다.
    error = wcscpy_s(psFilename, 128, L"fire.ps");
    if(error != 0)
    {
        return false;
    }

    // 정점·픽셀 셰이더를 초기화한다.
    result = InitializeShader(device, hwnd, vsFilename, psFilename);
    if(!result)
    {
        return false;
    }

    return true;
}

void FireShaderClass::Shutdown()
{
    // 정점·픽셀 셰이더와 관련 객체들을 해제한다.
    ShutdownShader();

    return;
}

bool FireShaderClass::Render(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
                             ID3D11ShaderResourceView* fireTexture, ID3D11ShaderResourceView* noiseTexture, ID3D11ShaderResourceView* alphaTexture, float frameTime,
                             XMFLOAT3 scrollSpeeds, XMFLOAT3 scales, XMFLOAT2 distortion1, XMFLOAT2 distortion2, XMFLOAT2 distortion3, 
                             float distortionScale, float distortionBias)
{
    bool result;
    
    // 렌더링에 사용할 셰이더 매개변수를 설정한다.
    result = SetShaderParameters(deviceContext, worldMatrix, viewMatrix, projectionMatrix, fireTexture, noiseTexture, alphaTexture, frameTime,
                                 scrollSpeeds, scales, distortion1, distortion2, distortion3, distortionScale, distortionBias);
    if(!result)
    {
        return false;
    }

    // 준비된 버퍼를 셰이더로 렌더링한다.
    RenderShader(deviceContext, indexCount);

    return true;
}

bool FireShaderClass::InitializeShader(ID3D11Device* device, HWND hwnd, WCHAR* vsFilename, WCHAR* psFilename)
{
	HRESULT result;
	ID3D10Blob* errorMessage;
	ID3D10Blob* vertexShaderBuffer;
	ID3D10Blob* pixelShaderBuffer;
	D3D11_INPUT_ELEMENT_DESC polygonLayout[2];
	unsigned int numElements;
	D3D11_BUFFER_DESC matrixBufferDesc;
	D3D11_BUFFER_DESC noiseBufferDesc;
	D3D11_BUFFER_DESC distortionBufferDesc;
	D3D11_SAMPLER_DESC samplerDescWrap;
	D3D11_SAMPLER_DESC samplerDescClamp;

	// 이 함수에서 사용할 포인터들을 null로 초기화한다.
	errorMessage = 0;
	vertexShaderBuffer = 0;
	pixelShaderBuffer = 0;
	// 정점 셰이더 코드를 컴파일한다.
	result = D3DCompileFromFile(vsFilename, NULL, NULL, "FireVertexShader", "vs_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
								&vertexShaderBuffer, &errorMessage);
	if(FAILED(result))
	{
		// 셰이더 컴파일에 실패하면 오류 메시지에 무언가 기록되어 있을 것이다.
		if(errorMessage)
		{
			OutputShaderErrorMessage(errorMessage, hwnd, vsFilename);
		}
		// 오류 메시지가 비어 있으면 셰이더 파일 자체를 찾지 못한 것이다.
		else
		{
			MessageBox(hwnd, vsFilename, L"Missing Shader File", MB_OK);
		}

		return false;
	}
	// 픽셀 셰이더 코드를 컴파일한다.
	result = D3DCompileFromFile(psFilename, NULL, NULL, "FirePixelShader", "ps_5_0", D3D10_SHADER_ENABLE_STRICTNESS, 0,
								&pixelShaderBuffer, &errorMessage);
	if(FAILED(result))
	{
		// 셰이더 컴파일에 실패하면 오류 메시지에 무언가 기록되어 있을 것이다.
		if(errorMessage)
		{
			OutputShaderErrorMessage(errorMessage, hwnd, psFilename);
		}
		// 오류 메시지가 비어 있으면 파일 자체를 찾지 못한 것이다.
		else
		{
			MessageBox(hwnd, psFilename, L"Missing Shader File", MB_OK);
		}

		return false;
	}

	// 버퍼로부터 정점 셰이더를 생성한다.
	result = device->CreateVertexShader(vertexShaderBuffer->GetBufferPointer(), vertexShaderBuffer->GetBufferSize(), NULL, &m_vertexShader);
	if(FAILED(result))
	{
		return false;
	}

	// 버퍼로부터 픽셀 셰이더를 생성한다.
	result = device->CreatePixelShader(pixelShaderBuffer->GetBufferPointer(), pixelShaderBuffer->GetBufferSize(), NULL, &m_pixelShader);
	if(FAILED(result))
	{
		return false;
	}

	// 정점 입력 레이아웃 설명 구조체를 생성한다.
	polygonLayout[0].SemanticName = "POSITION";
	polygonLayout[0].SemanticIndex = 0;
	polygonLayout[0].Format = DXGI_FORMAT_R32G32B32_FLOAT;
	polygonLayout[0].InputSlot = 0;
	polygonLayout[0].AlignedByteOffset = 0;
	polygonLayout[0].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	polygonLayout[0].InstanceDataStepRate = 0;

	polygonLayout[1].SemanticName = "TEXCOORD";
	polygonLayout[1].SemanticIndex = 0;
	polygonLayout[1].Format = DXGI_FORMAT_R32G32_FLOAT;
	polygonLayout[1].InputSlot = 0;
	polygonLayout[1].AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
	polygonLayout[1].InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	polygonLayout[1].InstanceDataStepRate = 0;

	// 레이아웃의 요소 개수를 구한다.
	numElements = sizeof(polygonLayout) / sizeof(polygonLayout[0]);

	// 정점 입력 레이아웃을 생성한다.
	result = device->CreateInputLayout(polygonLayout, numElements, vertexShaderBuffer->GetBufferPointer(), 
									   vertexShaderBuffer->GetBufferSize(), &m_layout);
	if(FAILED(result))
	{
		return false;
	}

	// 더 이상 필요 없는 정점 셰이더 버퍼와 픽셀 셰이더 버퍼를 해제한다.
	vertexShaderBuffer->Release();
	vertexShaderBuffer = 0;

	pixelShaderBuffer->Release();
	pixelShaderBuffer = 0;

	// 정점 셰이더에 있는 동적 행렬 상수 버퍼의 설명 구조체를 설정한다.
	matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
	matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	matrixBufferDesc.MiscFlags = 0;
	matrixBufferDesc.StructureByteStride = 0;

	// 이 클래스에서 정점 셰이더의 상수 버퍼에 접근할 수 있도록 상수 버퍼 포인터를 생성한다.
	result = device->CreateBuffer(&matrixBufferDesc, NULL, &m_matrixBuffer);
	if(FAILED(result))
	{
		return false;
	}
	
	// 정점 셰이더에 있는 동적 노이즈 상수 버퍼의 설명 구조체를 설정한다.
	noiseBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	noiseBufferDesc.ByteWidth = sizeof(NoiseBufferType);
	noiseBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	noiseBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	noiseBufferDesc.MiscFlags = 0;
	noiseBufferDesc.StructureByteStride = 0;
	
	// 이 클래스에서 정점 셰이더의 상수 버퍼에 접근할 수 있도록 상수 버퍼 포인터를 생성한다.
	result = device->CreateBuffer(&noiseBufferDesc, NULL, &m_noiseBuffer);
	if(FAILED(result))
	{
		return false;
	}
	
	// 픽셀 셰이더에 있는 동적 왜곡 상수 버퍼의 설명 구조체를 설정한다.
	distortionBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	distortionBufferDesc.ByteWidth = sizeof(DistortionBufferType);
	distortionBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	distortionBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	distortionBufferDesc.MiscFlags = 0;
	distortionBufferDesc.StructureByteStride = 0;
	
	// 이 클래스에서 픽셀 셰이더의 상수 버퍼에 접근할 수 있도록 상수 버퍼 포인터를 생성한다.
	result = device->CreateBuffer(&distortionBufferDesc, NULL, &m_distortionBuffer);
	if(FAILED(result))
	{
		return false;
	}

	// 랩(wrap) 텍스처 샘플러 상태 설명 구조체를 생성한다.
	samplerDescWrap.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDescWrap.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDescWrap.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDescWrap.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDescWrap.MipLODBias = 0.0f;
	samplerDescWrap.MaxAnisotropy = 1;
	samplerDescWrap.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	samplerDescWrap.BorderColor[0] = 0;
	samplerDescWrap.BorderColor[1] = 0;
	samplerDescWrap.BorderColor[2] = 0;
	samplerDescWrap.BorderColor[3] = 0;
	samplerDescWrap.MinLOD = 0;
	samplerDescWrap.MaxLOD = D3D11_FLOAT32_MAX;

	// 텍스처 샘플러 상태를 생성한다.
	result = device->CreateSamplerState(&samplerDescWrap, &m_sampleStateWrap);
	if(FAILED(result))
	{
		return false;
	}
	// 클램프(clamp) 텍스처 샘플러 상태 설명 구조체를 생성한다.
	samplerDescClamp.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDescClamp.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDescClamp.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDescClamp.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDescClamp.MipLODBias = 0.0f;
	samplerDescClamp.MaxAnisotropy = 1;
	samplerDescClamp.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	samplerDescClamp.BorderColor[0] = 0;
	samplerDescClamp.BorderColor[1] = 0;
	samplerDescClamp.BorderColor[2] = 0;
	samplerDescClamp.BorderColor[3] = 0;
	samplerDescClamp.MinLOD = 0;
	samplerDescClamp.MaxLOD = D3D11_FLOAT32_MAX;

	// 텍스처 샘플러 상태를 생성한다.
	result = device->CreateSamplerState(&samplerDescClamp, &m_sampleStateClamp);
	if(FAILED(result))
	{
		return false;
	}

	return true;
}

void FireShaderClass::ShutdownShader()
{
    // 샘플러 상태들을 해제한다.
    if(m_sampleStateClamp)
    {
        m_sampleStateClamp->Release();
        m_sampleStateClamp = 0;
    }

    if(m_sampleStateWrap)
    {
        m_sampleStateWrap->Release();
        m_sampleStateWrap = 0;
    }

    // 왜곡 상수 버퍼를 해제한다.
    if(m_distortionBuffer)
    {
        m_distortionBuffer->Release();
        m_distortionBuffer = 0;
    }

    // 노이즈 상수 버퍼를 해제한다.
    if(m_noiseBuffer)
    {
        m_noiseBuffer->Release();
        m_noiseBuffer = 0;
    }

    // 행렬 상수 버퍼를 해제한다.
    if(m_matrixBuffer)
    {
        m_matrixBuffer->Release();
        m_matrixBuffer = 0;
    }

    // 레이아웃을 해제한다.
    if(m_layout)
    {
        m_layout->Release();
        m_layout = 0;
    }

    // 픽셀 셰이더를 해제한다.
    if(m_pixelShader)
    {
        m_pixelShader->Release();
        m_pixelShader = 0;
    }

    // 정점 셰이더를 해제한다.
    if(m_vertexShader)
    {
        m_vertexShader->Release();
        m_vertexShader = 0;
    }

    return;
}


void FireShaderClass::OutputShaderErrorMessage(ID3D10Blob* errorMessage, HWND hwnd, WCHAR* shaderFilename)
{
    char* compileErrors;
    unsigned long long bufferSize, i;
    ofstream fout;


    // 오류 메시지 텍스트 버퍼의 포인터를 얻는다.
    compileErrors = (char*)(errorMessage->GetBufferPointer());

    // 메시지의 길이를 얻는다.
    bufferSize = errorMessage->GetBufferSize();

    // 오류 메시지를 기록할 파일을 연다.
    fout.open("shader-error.txt");

    // 오류 메시지를 기록한다.
    for(i=0; i<bufferSize; i++)
    {
        fout << compileErrors[i];
    }

    // 파일을 닫는다.
    fout.close();

    // 오류 메시지를 해제한다.
    errorMessage->Release();
    errorMessage = 0;

    // 컴파일 오류가 텍스트 파일에 있으니 확인하라고 사용자에게 알리는 메시지 박스를 띄운다.
    MessageBox(hwnd, L"Error compiling shader.  Check shader-error.txt for message.", shaderFilename, MB_OK);

    return;
}

bool FireShaderClass::SetShaderParameters(ID3D11DeviceContext* deviceContext, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
										  ID3D11ShaderResourceView* fireTexture, ID3D11ShaderResourceView* noiseTexture, ID3D11ShaderResourceView* alphaTexture, 
										  float frameTime, XMFLOAT3 scrollSpeeds, XMFLOAT3 scales, XMFLOAT2 distortion1, XMFLOAT2 distortion2, XMFLOAT2 distortion3,
										  float distortionScale, float distortionBias)
{
	HRESULT result;
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	MatrixBufferType* dataPtr;
	NoiseBufferType* dataPtr2;
	DistortionBufferType* dataPtr3;
	unsigned int bufferNumber;
	
	// 셰이더에 넘기기 위해 행렬을 전치한다.
	worldMatrix = XMMatrixTranspose(worldMatrix);
	viewMatrix = XMMatrixTranspose(viewMatrix);
	projectionMatrix = XMMatrixTranspose(projectionMatrix);
	
	// 상수 버퍼에 쓸 수 있도록 잠근다.
	result = deviceContext->Map(m_matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	if(FAILED(result))
	{
		return false;
	}

	// 상수 버퍼 내부 데이터의 포인터를 얻는다.
	dataPtr = (MatrixBufferType*)mappedResource.pData;

	// 행렬들을 상수 버퍼에 복사한다.
	dataPtr->world = worldMatrix;
	dataPtr->view = viewMatrix;
	dataPtr->projection = projectionMatrix;

	// 상수 버퍼의 잠금을 해제한다.
	deviceContext->Unmap(m_matrixBuffer, 0);

	// 정점 셰이더에서 상수 버퍼의 위치를 설정한다.
	bufferNumber = 0;

	// 마지막으로 갱신된 값으로 정점 셰이더의 상수 버퍼를 설정한다.
	deviceContext->VSSetConstantBuffers(bufferNumber, 1, &m_matrixBuffer);
	
	// 노이즈 상수 버퍼에 쓸 수 있도록 잠근다.
	result = deviceContext->Map(m_noiseBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	if(FAILED(result))
	{
		return false;
	}

	// 노이즈 상수 버퍼 내부 데이터의 포인터를 얻는다.
	dataPtr2 = (NoiseBufferType*)mappedResource.pData;

	// 데이터를 노이즈 상수 버퍼에 복사한다.
	dataPtr2->frameTime = frameTime;
	dataPtr2->scrollSpeeds = scrollSpeeds;
	dataPtr2->scales = scales;
	dataPtr2->padding = 0.0f;

	// 노이즈 상수 버퍼의 잠금을 해제한다.
	deviceContext->Unmap(m_noiseBuffer, 0);

	// 정점 셰이더에서 노이즈 상수 버퍼의 위치를 설정한다.
	bufferNumber = 1;

	// 노이즈 버퍼는 정점 셰이더 1번 슬롯.
	deviceContext->VSSetConstantBuffers(bufferNumber, 1, &m_noiseBuffer);
	
	// 픽셀 셰이더에 색(t0)·노멀맵(t1)·굴절 텍스처(t2)를 바인딩한다.
	deviceContext->PSSetShaderResources(0, 1, &fireTexture);
	deviceContext->PSSetShaderResources(1, 1, &noiseTexture);
	deviceContext->PSSetShaderResources(2, 1, &alphaTexture);
	
	// 왜곡 상수 버퍼에 쓸 수 있도록 잠근다.
	result = deviceContext->Map(m_distortionBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	if(FAILED(result))
	{
		return false;
	}

	// 왜곡 상수 버퍼 내부 데이터의 포인터를 얻는다.
	dataPtr3 = (DistortionBufferType*)mappedResource.pData;

	// 데이터를 왜곡 상수 버퍼에 복사한다.
	dataPtr3->distortion1 = distortion1;
	dataPtr3->distortion2 = distortion2;
	dataPtr3->distortion3 = distortion3;
	dataPtr3->distortionScale = distortionScale;
	dataPtr3->distortionBias = distortionBias;

	// 왜곡 상수 버퍼의 잠금을 해제한다.
	deviceContext->Unmap(m_distortionBuffer, 0);

	// 픽셀 셰이더에서 왜곡 상수 버퍼의 위치를 설정한다.
	bufferNumber = 0;

	// 왜곡 버퍼(픽셀)와 Wrap(s0)·Clamp(s1) 샘플러 두 개를 설정.
	deviceContext->PSSetConstantBuffers(bufferNumber, 1, &m_distortionBuffer);

	return true;
}

void FireShaderClass::RenderShader(ID3D11DeviceContext* deviceContext, int indexCount)
{
	// 정점 입력 레이아웃을 설정한다.
	deviceContext->IASetInputLayout(m_layout);
	
	// 지오메트리를 렌더링하는 데 사용할 정점/픽셀 셰이더를 설정한다.
	deviceContext->VSSetShader(m_vertexShader, NULL, 0);
	deviceContext->PSSetShader(m_pixelShader, NULL, 0);
	
	// 픽셀 셰이더에 샘플러 상태들을 설정한다.
	deviceContext->PSSetSamplers(0, 1, &m_sampleStateWrap);
	deviceContext->PSSetSamplers(1,1, &m_sampleStateClamp);
	
	// 지오메트리를 렌더링한다.
	deviceContext->DrawIndexed(indexCount, 0, 0);
	
	return;
}
