#include "shadermanagerclass.h"

ShaderManagerClass::ShaderManagerClass()
{
    m_TextureShader = 0;
    m_LightShader = 0;
    m_NormalMapShader = 0;
    m_SpecMapShader = 0;
    m_FontShader = 0;
    m_FogShader = 0;
    m_ClipPlaneShader = 0;
    m_TranslateShader = 0;
    m_TransparentShader = 0;
    m_ReflectionShader = 0;
    m_RefractionShader = 0;
    m_WaterShader = 0;
    m_GlassShader = 0;
    m_FireShader = 0;
    m_DepthShader = 0;
}

ShaderManagerClass::ShaderManagerClass(const ShaderManagerClass&)
{
}

ShaderManagerClass::~ShaderManagerClass()
{
}

bool ShaderManagerClass::Initialize(ID3D11Device* device, HWND hwnd)
{
    bool result;
    
    // 텍스처 셰이더 객체를 생성하고 초기화한다.
    m_TextureShader = new TextureShaderClass;

    result = m_TextureShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 라이트 셰이더 객체를 생성하고 초기화한다.
    m_LightShader = new LightShaderClass;

    result = m_LightShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 노멀 맵 셰이더 객체를 생성하고 초기화한다.
    m_NormalMapShader = new NormalMapShaderClass;

    result = m_NormalMapShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 스페큘러 맵 셰이더 객체를 생성하고 초기화한다.
    m_SpecMapShader = new SpecMapShaderClass;

    result = m_SpecMapShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    //  폰트 맵 셰이더 객체를 생성하고 초기화한다.
    m_FontShader = new FontShaderClass;

    result = m_FontShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 안개 셰이더 객체를 생성하고 초기화한다.
    m_FogShader = new FogShaderClass;

    result = m_FogShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 클립 평면 셰이더 객체를 생성하고 초기화한다.
    m_ClipPlaneShader = new ClipPlaneShaderClass;

    result = m_ClipPlaneShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 텍스처 이동 셰이더 객체를 생성하고 초기화한다.
    m_TranslateShader = new TranslateShaderClass;

    result = m_TranslateShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 투명 셰이더 객체를 생성하고 초기화한다.
    m_TransparentShader = new TransparentShaderClass;

    result = m_TransparentShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 반사 셰이더 객체를 생성하고 초기화한다.
    m_ReflectionShader = new ReflectionShaderClass;

    result = m_ReflectionShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 굴절 셰이더 객체를 생성하고 초기화한다.
    m_RefractionShader = new RefractionShaderClass;

    result = m_RefractionShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 물 셰이더 객체를 생성하고 초기화한다.
    m_WaterShader = new WaterShaderClass;

    result = m_WaterShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 유리/얼음 셰이더 객체를 생성하고 초기화한다.
    m_GlassShader = new GlassShaderClass;

    result = m_GlassShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 불 셰이더 객체를 생성하고 초기화한다.
    m_FireShader = new FireShaderClass;

    result = m_FireShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    // 깊이 셰이더 객체를 생성하고 초기화한다.
    m_DepthShader = new DepthShaderClass;

    result = m_DepthShader->Initialize(device, hwnd);
    if(!result)
    {
        return false;
    }
    
    return true;
}

void ShaderManagerClass::Shutdown()
{
    // 깊이 셰이더 객체를 해제한다.
    if (m_DepthShader)
    {
        m_DepthShader->Shutdown();
        delete m_DepthShader;
        m_DepthShader = 0;
    }
    
    // 불 셰이더 객체를 해제한다.
    if (m_FireShader)
    {
        m_FireShader->Shutdown();
        delete m_FireShader;
        m_FireShader = 0;
    }
    
    // 유리/얼음 셰이더 객체를 해제한다.
    if (m_GlassShader)
    {
        m_GlassShader->Shutdown();
        delete m_GlassShader;
        m_GlassShader = 0;
    }
    
    // 물 셰이더 객체를 해제한다.
    if (m_WaterShader)
    {
        m_WaterShader->Shutdown();
        delete m_WaterShader;
        m_WaterShader = 0;
    }
    
    // 굴절 셰이더 객체를 해제한다.
    if(m_RefractionShader)
    {
        m_RefractionShader->Shutdown();
        delete m_RefractionShader;
        m_RefractionShader = 0;
    }
    // 반사 셰이더 객체를 해제한다.
    if(m_ReflectionShader)
    {
        m_ReflectionShader->Shutdown();
        delete m_ReflectionShader;
        m_ReflectionShader = 0;
    }
    
    // 투명 셰이더 객체를 해제한다.
    if(m_TranslateShader)
    {
        m_TranslateShader->Shutdown();
        delete m_TranslateShader;
        m_TranslateShader = 0;
    }
    
    // 텍스처 이동 셰이더 객체를 해제한다.
    if(m_TranslateShader)
    {
        m_TranslateShader->Shutdown();
        delete m_TranslateShader;
        m_TranslateShader = 0;
    }
    
    // 클립 평면 셰이더 객체를 해제한다.
    if(m_ClipPlaneShader)
    {
        m_ClipPlaneShader->Shutdown();
        delete m_ClipPlaneShader;
        m_ClipPlaneShader = 0;
    }
    
    // 안개 셰이더 객체를 해제한다.
    if(m_FogShader)
    {
        m_FogShader->Shutdown();
        delete m_FogShader;
        m_FogShader = 0;
    }
    
    // 폰트 셰이더 객체를 해제한다.
    if(m_FontShader)
    {
        m_FontShader->Shutdown();
        delete m_FontShader;
        m_FontShader = 0;
    }
    
    // 스페큘러 맵 셰이더 객체를 해제한다.
    if(m_SpecMapShader)
    {
        m_SpecMapShader->Shutdown();
        delete m_SpecMapShader;
        m_SpecMapShader = 0;
    }
    
    // 노멀 맵 셰이더 객체를 해제한다.
    if(m_NormalMapShader)
    {
        m_NormalMapShader->Shutdown();
        delete m_NormalMapShader;
        m_NormalMapShader = 0;
    }

    // 라이트 셰이더 객체를 해제한다.
    if(m_LightShader)
    {
        m_LightShader->Shutdown();
        delete m_LightShader;
        m_LightShader = 0;
    }

    // 텍스처 셰이더 객체를 해제한다.
    if(m_TextureShader)
    {
        m_TextureShader->Shutdown();
        delete m_TextureShader;
        m_TextureShader = 0;
    }

    return;
}

bool ShaderManagerClass::RenderTextureShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* texture)
{
    bool result;
    
    result = m_TextureShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderLightShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* texture, XMFLOAT3 lightDirection, XMFLOAT4 diffuseColor)
{
    bool result;

    result = m_LightShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, lightDirection, diffuseColor);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderNormalMapShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* colorTexture, ID3D11ShaderResourceView* normalTexture, XMFLOAT3 lightDirection, XMFLOAT4 diffuseColor)
{
    bool result;
    
    result = m_NormalMapShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, colorTexture, normalTexture, lightDirection, diffuseColor);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderSpecMapShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* colorTexture, ID3D11ShaderResourceView* normalTexture, ID3D11ShaderResourceView* specularTexture, XMFLOAT3 lightDirection, XMFLOAT4 diffuseColor,
    XMFLOAT3 cameraPosition, XMFLOAT4 specularColor, float specularPower)
{
    bool result;
    
    result = m_SpecMapShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, colorTexture, normalTexture, specularTexture,
        lightDirection, diffuseColor,cameraPosition, specularColor, specularPower);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderFontShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* texture, XMFLOAT4 pixelColor)
{
    bool result;
    
    result = m_FontShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, pixelColor);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderFogShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture, float fogStart,
    float fogEnd, float fogDensity, FogMode fogMode)
{
    bool result;
    
    result = m_FogShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, fogStart, fogEnd, fogDensity, fogMode);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderClipPlaneShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix,
                                               XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture, XMFLOAT4 clipPlane)
{
    bool result;
    
    result = m_ClipPlaneShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, clipPlane);
    if(!result)
    {
        return false;
    }

    return true;
}


bool ShaderManagerClass::RenderTranslateShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix,
                                  XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture, float translation)
{
    bool result;
    
    result = m_TranslateShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, translation);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderTransparentShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix,
                                  XMMATRIX projectionMatrix, ID3D11ShaderResourceView* texture, float blend)
{
    bool result;
    
    result = m_TransparentShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, blend);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderReflectionShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
    ID3D11ShaderResourceView* texture, ID3D11ShaderResourceView* reflectionTexture, XMMATRIX reflectionMatrix)
{
    bool result;
    
    result = m_ReflectionShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, reflectionTexture, reflectionMatrix);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderRefractionShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
                                   ID3D11ShaderResourceView* texture, XMFLOAT3 lightDirection, XMFLOAT4 ambientColor, XMFLOAT4 diffuseColor, XMFLOAT4 clipPlane)
{
    bool result;
    
    result = m_RefractionShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, texture, lightDirection, ambientColor, diffuseColor, clipPlane);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderWaterShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix, XMMATRIX reflectionMatrix,
    ID3D11ShaderResourceView* reflectionTexture, ID3D11ShaderResourceView* refractionTexture, ID3D11ShaderResourceView* normalTexture, float waterTranslation, float reflectRefractScale)
{
    bool result;
    
    result = m_WaterShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, reflectionMatrix, reflectionTexture, refractionTexture, normalTexture, waterTranslation, reflectRefractScale);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderGlassShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix, ID3D11ShaderResourceView* colorTexture,
    ID3D11ShaderResourceView* normalTexture, ID3D11ShaderResourceView* refractionTexture, float refractionScale)
{
    bool result;
    
    result = m_GlassShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, colorTexture,
        normalTexture, refractionTexture, refractionScale);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderFireShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix,
                             ID3D11ShaderResourceView* fireTexture, ID3D11ShaderResourceView* noiseTexture, ID3D11ShaderResourceView* alphaTexture, float frameTime,
                             XMFLOAT3 scrollSpeeds, XMFLOAT3 scales, XMFLOAT2 distortion1, XMFLOAT2 distortion2, XMFLOAT2 distortion3, 
                             float distortionScale, float distortionBias)
{
    bool result;
    
    // 렌더링에 사용할 셰이더 매개변수를 설정한다.
    result = m_FireShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix, fireTexture, noiseTexture, alphaTexture, frameTime,
                                 scrollSpeeds, scales, distortion1, distortion2, distortion3, distortionScale, distortionBias);
    if(!result)
    {
        return false;
    }

    return true;
}

bool ShaderManagerClass::RenderDepthShader(ID3D11DeviceContext* deviceContext, int indexCount, XMMATRIX worldMatrix, XMMATRIX viewMatrix, XMMATRIX projectionMatrix)
{
    bool result;
    
    // 렌더링에 사용할 셰이더 매개변수를 설정한다.
    result = m_DepthShader->Render(deviceContext, indexCount, worldMatrix, viewMatrix, projectionMatrix);
    if(!result)
    {
        return false;
    }

    return true;
}
