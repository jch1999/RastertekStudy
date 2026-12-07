////////////////////////////////////////////////////////////////////////////////
// Filename: fog.vs
////////////////////////////////////////////////////////////////////////////////


/////////////
// GLOBALS //
/////////////
cbuffer MatrixBuffer
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

cbuffer FogBuffer
{
    float fogStart;
    float fogEnd;
    float fogDensity;
    uint fogMode;
};

//////////////
// TYPEDEFS //
//////////////
struct VertexInputType
{
    float4 position : POSITION;
    float2 tex : TEXCOORD0;
};

struct PixelInputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float fogFactor : FOG;
};

////////////////////
// Fog Calculator //
////////////////////
float CalculateFogFactor(float distance, uint mode)
{
    float fogFactor = 1.0f;
    
    switch(mode)
    {
        case 0: // Linear
        {
            fogFactor = (fogEnd - distance) / (fogEnd - fogStart);
            break;
        }
        case 1: // Exponential
        {
            fogFactor = exp(-fogDensity * distance);
            break;
        }
        case 2: // Exponential Squared
        {
            float densityDistance = fogDensity * distance; 
            fogFactor = exp(-(densityDistance * densityDistance));
            break;
        }
        default:
        {
            break;
        }
    }
    
    return saturate(fogFactor);
}

////////////////////////////////////////////////////////////////////////////////
// Vertex Shader
////////////////////////////////////////////////////////////////////////////////
PixelInputType FogVertexShader(VertexInputType input)
{
    PixelInputType output;
    float4 cameraPosition;
        
    // 올바른 행렬 계산을 위해 위치 백터를 4성분으로 만든다.
    input.position.w = 1.0f;
    
    // 월드, 뷰, 투영 행렬에 대해 정점의 위치를 계산한다.
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    // 픽셀 셰이더를 위해 텍스처 좌표를 저장한다.
    output.tex = input.tex;
    
    // 카메라(뷰) 공간에서의 위치를 계산한다.
    cameraPosition = mul(input.position, worldMatrix);
    cameraPosition = mul(cameraPosition, viewMatrix);
    
    // 선형 안개를 계산한다.
    output.fogFactor = CalculateFogFactor(cameraPosition.z, fogMode);
    
    return output;
}