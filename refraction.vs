////////////////////////////////////////////////////////////////////////////////
// Filename: refraction.vs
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
cbuffer ClipPlaneBuffer
{
	float4 clipPlane;
};

//////////////
// TYPEDEFS //
//////////////
struct VertexInputType
{
	float4 position : POSITION;
	float2 tex : TEXCOORD0;
	float3 normal : NORMAL;
};
struct PixelInputType
{
	float4 position : SV_POSITION;
	float2 tex : TEXCOORD0;
	float3 normal : NORMAL;
	float clip : SV_ClipDistance0;
};

////////////////////////////////////////////////////////////////////////////////
// Vertex Shader
////////////////////////////////////////////////////////////////////////////////
PixelInputType RefractionVertexShader(VertexInputType input)
{
	PixelInputType output;
	
	// 올바른 행렬 계산을 위해 위치 벡터를 4성분으로 만든다.
	input.position.w = 1.0f;

	// 월드, 뷰, 투영 행렬에 대해 정점의 위치를 계산한다.
	output.position = mul(input.position, worldMatrix);
	output.position = mul(output.position, viewMatrix);
	output.position = mul(output.position, projectionMatrix);
    
    // 픽셀 셰이더를 위해 텍스처 좌표를 저장한다.
    output.tex = input.tex;
    	
    // 법선 벡터를 월드 행렬에 대해서만 계산한다.
    output.normal = mul(input.normal, (float3x3)worldMatrix);
    
    // 법선 백터를 정규화한다.
    output.normal = normalize(output.normal);
    
    // 클리핑 평면을 설정한다(월드 위치와 평면의 내적 = 부호 있는 거리).
    output.clip = dot(mul(input.position, worldMatrix), clipPlane);
    
    return output;
}