
//////////////
// INCLUDES //
//////////////
#include <iostream>
#include <fstream>
using namespace std;

//////////////
// TYPEDEFS //
//////////////
typedef struct
{
	float x, y, z;
}VertexType;

typedef struct
{
	int vIndex1, vIndex2, vIndex3;
	int tIndex1, tIndex2, tIndex3;
	int nIndex1, nIndex2, nIndex3;
}FaceType;

/////////////////////////
// FUNCTION PROTOTYPES //
/////////////////////////
void GetModelfilename(char*);
bool ReadFileCounts(char*, int&, int&, int&, int&);
bool LoadDataStructures(char*, int, int, int, int);

//////////////////
// MAIN PROGRAM //
//////////////////
int main()
{
	bool result;
	char filename[256];
	int vertexCount, textureCount, normalCount, faceCount;
	char garbage;
	
	// 모델 파일의 이름을 읽어 들인다.
	GetModelfilename(filename);
	
	// 정점/텍스쳐 좌표/법선/면의 개수를 읽어 들여 자료 구조를 필요한 크기로 정확히 초기화할 수 있게 한다.
	result = ReadFileCounts(filename, vertexCount, textureCount, normalCount, faceCount);
	if (!result)
	{
		return -1;
	}
	
	// 참고용으로 개수를 화면에 표시한다.
	cout << "\n";
	cout<< "Vertices: " << vertexCount << "\n";
	cout<< "UVs: " << textureCount << "\n";
	cout<< "Normals: " << normalCount << "\n";
	cout<< "Faces: " << faceCount << "\n";
	
	// 이제 파일에서 자료 구조로 데이터를 읽어 들인 뒤 우리 모델 평식으로 출력한다.
	result = LoadDataStructures(filename, vertexCount, textureCount, normalCount, faceCount);
	if (!result)
	{
		return -1;
	}
	
	// 모델 변환이 끝났음을 사용자에게 알린다.
	cout << "\nFile has been converted. \n";
	cout << "\nDo you wish to exit (y/n) ";
	cin >> garbage;
	
	return 0;
}

void GetModelfilename(char* filename)
{
	bool done;
	ifstream fin;
	
	// 파일 이름을 얻을 때까지 반복한다.
	done = false;
	while (!done)
	{
		// 사용자에게 파일 이름을 묻는다.
		cout << "Enter model file name: ";
		// 파일 이름을 읽어 들인다.
		cin >> filename;
		
		// 파일 열기를 시도한다.
		fin.open(filename);
		
		if (fin.good())
		{
			// 파일이 존재하고 문제가 없으면 파일 이름을 얻었으니 루프를 빠져나간다.
			done = true;
		}
		else
		{
			// 파일이 없거나 여는데 문제가 있으면 사용자에게 알리고 과정을 반복한다.
			fin.clear();
			cout << "\n";
			cout<<"File " << filename <<" could not be opened.\n\n";
		}
	}
	
	return;
}


bool ReadFileCounts(char* filename, int& vertexCount, int& textureCount, int& normalCount, int& faceCount)
{
	ifstream fin;
	char input;
	
	// 개수들을 초기호한다.
	vertexCount = 0;
	textureCount = 0;
	normalCount = 0;
	faceCount = 0;
	
	// 파일을 연다.
	fin.open(filename);
	
	// 파일 열기에 성공했는지 확인한다.
	if (fin.fail() == true)
	{
		return false;
	}
	
	// 파일 끝에 도달할 때까지 계속 읽는다.
	fin.get(input);
	while (!fin.eof())
	{
		// 줄이 'v'로 시작하면 정점, 텍스터 좌표, 법선 백터 중 해당하는 것을 센다.
		if (input == 'v')
		{
			fin.get(input);
			
			if (input == ' ') {vertexCount++;}
			if (input == 't') {textureCount++;}
			if (input == 'n') {normalCount++;}
		}
		
		// 줄이 'f'로 시작하면 면 개수를 증가시킨다.
		if (input == 'f')
		{
			fin.get(input);
			
			if (input == ' ') {faceCount++;}
		}
		
		// 그 외에는 줄의 나머지를 읽어 들인다,.
		while (input != '\n' && !fin.eof())
		{
			fin.get(input);
		}
		
		// 다음 줄의 시작부터 읽기 시작한다.
		fin.get(input);
	}
	
	// 파일을 닫는다.
	fin.close();
	
	return true;
}

bool LoadDataStructures(char* filename, int vertexCount, int textureCount, int normalCount, int faceCount)
{
	VertexType *vertices, *texcoords, *normals;
	FaceType *faces;
	ifstream fin;
	int vertexIndex, texcoordIndex, normalIndex, faceIndex, vIndex, tIndex, nIndex;
	char input, input2;
	ofstream fout;
	
	// 네 개의 자료 구조를 초기화한다.
	vertices = new VertexType[vertexCount];
	texcoords = new VertexType[textureCount];
	normals = new VertexType[normalCount];
	faces = new FaceType[faceCount];
	
	// 인덱스들을 초기화한다.
	vertexIndex = 0;
	texcoordIndex = 0;
	normalIndex = 0;
	faceIndex = 0;
	
	// 파일을 연다.
	fin.open(filename);
	
	// 파일 열기에 성공했는지 확인한다.
	if (fin.fail() == true)
	{
		return false;
	}
	
	// 정점/텍스처 좌표/법선을 자료 구조로 읽어 들인다.
	// 중요 : Maya는 오른손 좌표계를 쓰므로 왼손 좌표계로도 변환한다.
	fin.get(input);
	while (!fin.eof())
	{
		if (input == 'v')
		{
			fin.get(input);
			
			// 정점들을 읽어 들인다.
			if (input == ' ')
			{
				fin >> vertices[vertexIndex].x >> vertices[vertexIndex].y >> vertices[vertexIndex].z;
				
				// 왼손 좌표계로 바꾸기 위해 정점의 Z를 뒤집는다.
				vertices[vertexIndex].z = vertices[vertexIndex].z * -1.0f;
				vertexIndex++;
			}
		
			// 텍스처 UV 좌표를 읽어 들인다.
			if (input == 't')
			{
				fin >> texcoords[texcoordIndex].x >> texcoords[texcoordIndex].y;
			
				// 왼손 좌표계에 맞게 v 텍스처 좌표를 뒤집는다.
				texcoords[texcoordIndex].y = 1.0f - texcoords[texcoordIndex].y;
				texcoordIndex++;
			}
		
			// 법선들을 읽어 들인다.
			if (input == 'n')
			{
				fin >> normals[normalIndex].x >> normals[normalIndex].y >> normals[normalIndex].z;
			
				// 왼손 좌표계로 바꾸기 위해 법ㅂ선의 z를 뒤집는다.
				normals[normalIndex].z = normals[normalIndex].z * -1.0f;
				normalIndex++;
			}
		}
		
		// 면들을 읽어 들인다.
		if (input == 'f')
		{
			fin.get(input);
			if (input == ' ')
			{
				// 오른손 좌표계에서 왼손 좌표계로 변환하기 위해 면 데이터를 역순으로 읽습니다.
				fin >> faces[faceIndex].vIndex3 >> input2 >> faces[faceIndex].tIndex3 >> input2 >> faces[faceIndex].nIndex3
				>> faces[faceIndex].vIndex2 >> input2 >> faces[faceIndex].tIndex2 >> input2 >> faces[faceIndex].nIndex2
				>> faces[faceIndex].vIndex1 >> input2 >> faces[faceIndex].tIndex1 >> input2 >> faces[faceIndex].nIndex1;
				faceIndex++;
			}
		}
		
		// 줄의 나머지를 읽어 들인다.
		while (input != '\n' && !fin.eof())
		{
			fin.get(input);
		}
		
		// 다음 줄의 시작부터 읽기 시작한다.
		fin.get(input);
	}
	
	// 파일을 닫는다.
	fin.close();
	
	// 출력 파일을 연다.
	fout.open("model.txt");
	
	// 우리 모델 형식이 쓰는 파일 헤더르 출력한다.
	fout << "Vertex Count: " << (faceCount * 3) << "\n\n";
	fout<<"Data: \n\n";
	
	// 이제 모든 면을 순회하며 면마다 정점 3개를 출력한다.
	for (int i = 0; i < faceIndex; i++)
	{
		// obj는 인덱스가 1부터 시작하니 0부터 시작하는 것으로 맞추기 위해 1 빼주기
		vIndex = faces[i].vIndex1 - 1;
		tIndex = faces[i].tIndex1 - 1;
		nIndex = faces[i].nIndex1 - 1;
		
		fout << vertices[vIndex].x << ' ' << vertices[vIndex].y << ' ' << vertices[vIndex].z << ' '
			<< texcoords[tIndex].x << ' ' << texcoords[tIndex].y << ' '
			<< normals[nIndex].x << ' ' << normals[nIndex].y << ' ' << normals[nIndex].z << ' ' << '\n';
		
		vIndex = faces[i].vIndex2 - 1;
		tIndex = faces[i].tIndex2 - 1;
		nIndex = faces[i].nIndex2 - 1;
		
		fout << vertices[vIndex].x << ' ' << vertices[vIndex].y << ' ' << vertices[vIndex].z << ' '
			<< texcoords[tIndex].x << ' ' << texcoords[tIndex].y << ' '
			<< normals[nIndex].x << ' ' << normals[nIndex].y << ' ' << normals[nIndex].z << ' ' << '\n';
		
		vIndex = faces[i].vIndex3 - 1;
		tIndex = faces[i].tIndex3 - 1;
		nIndex = faces[i].nIndex3 - 1;
		
		fout << vertices[vIndex].x << ' ' << vertices[vIndex].y << ' ' << vertices[vIndex].z << ' '
			<< texcoords[tIndex].x << ' ' << texcoords[tIndex].y << ' '
			<< normals[nIndex].x << ' ' << normals[nIndex].y << ' ' << normals[nIndex].z << ' ' << '\n';
		
	}

	// 출력 파일을 닫는다.
	fout.close();

	// 네 개의 자료 구조를 해제한다.
	if(vertices)
	{
		delete [] vertices;
		vertices = 0;
	}
	if(texcoords)
	{
		delete [] texcoords;
		texcoords = 0;
	}
	if(normals)
	{
		delete [] normals;
		normals = 0;
	}
	if(faces)
	{
		delete [] faces;
		faces = 0;
	}

	return true;
}