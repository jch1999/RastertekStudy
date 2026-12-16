////////////////////////////////////////////////////////////////////////////////
// Filename: fire.vs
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
cbuffer NoiseBuffer
{
    float frameTime;
    float3 scrollSpeeds;
    float3 scales;
    float padding;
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
	float2 texCoords1 : TEXCOORD1;
	float2 texCoords2 : TEXCOORD2;
	float2 texCoords3 : TEXCOORD3;
};

////////////////////////////////////////////////////////////////////////////////
// Vertex Shader
////////////////////////////////////////////////////////////////////////////////
PixelInputType FireVertexShader(VertexInputType input)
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
	
	// 첫 노이즈 좌표: scales.x로 타일 + frameTime*scrollSpeeds.x 만큼 위로 스크롤
	output.texCoords1 = (input.tex * scales.x);
	output.texCoords1.y = output.texCoords1.y + (frameTime * scrollSpeeds.x);
	
	// 둘째 노이즈 좌표(스케일·속도 다름).
	output.texCoords2 = (input.tex * scales.z);
    output.texCoords2.y = output.texCoords2.y + (frameTime * scrollSpeeds.y);
    
	// 셋째 노이즈 좌표.
    output.texCoords3 = (input.tex * scales.z);
    output.texCoords3.y = output.texCoords3.y + (frameTime * scrollSpeeds.z);
    	
	return output;
};