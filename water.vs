////////////////////////////////////////////////////////////////////////////////
// Filename: water.vs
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
cbuffer ReflectionBuffer
{
    matrix reflectionMatrix;
}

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
    float4 position :SV_POSITION;
    float2 tex :TEXCOORD0;
    float4 reflectionPosition : TEXCOORD1;
    float4 refractionPosition : TEXCOORD2;
};

////////////////////////////////////////////////////////////////////////////////
// Vertex Shader
////////////////////////////////////////////////////////////////////////////////
PixelInputType WaterVertexShader(VertexInputType input)
{
    PixelInputType output;
    matrix reflectProjectWorld;
    matrix viewProjectWorld;
    
    //올바른 행렬 계산을 위해 위치 백터를 4성분으로 만든다.
    input.position.w = 1.0f;
    
    // 월드, 뷰, 행렬에 대해 정점의 위치를 계산한다.
    output.position = mul(input.position, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
    
    // 픽셀 셰이더를 위해 텍스처 좌표를 저장한다.
    output.tex = input.tex;
    
    // 반사 투영 월드 행렬ㄹ을 만든다(relfection x projection x world)
    reflectProjectWorld = mul(reflectionMatrix, projectionMatrix);
    reflectProjectWorld = mul(worldMatrix, reflectProjectWorld);
    
    // 입력 위치를 reflectProjectWorld 행렬로 변환해 투영 반사 위치를 구한다.
    output.reflectionPosition = mul(input.position, reflectProjectWorld);
    
    // 굴절용 뷰 투영 월드 행렬을 만든다(일반 카메라 시점).
    viewProjectWorld = mul(viewMatrix, projectionMatrix);
    viewProjectWorld = mul(worldMatrix, viewProjectWorld);
    
    // 정점을 뷰 투영 월드 행렬로 변환해 굴절 좌표를 구한다.
    output.refractionPosition = mul(input.position, viewProjectWorld);
    
    return output;
};